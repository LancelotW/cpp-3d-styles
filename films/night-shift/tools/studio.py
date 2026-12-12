#!/usr/bin/env python3
"""List the Night Shift films, preview an edited shot or build a complete MP4."""

import argparse
import hashlib
import json
import os
import shutil
import subprocess as sp
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from contextlib import contextmanager
from fractions import Fraction
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
lock = threading.Lock()


def log(*a):
    with lock:
        print(time.strftime("%H:%M:%S"), *a, flush=True)


def sha(p):
    digest = hashlib.sha256()
    with Path(p).open("rb") as f:
        for block in iter(lambda: f.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def read(p):
    return json.loads(Path(p).read_bytes())


def save(p, data):
    p = Path(p)
    tmp = p.with_suffix(".writing.json")
    tmp.write_text(json.dumps(data, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    tmp.replace(p)


def cmd(args, **kw):
    return sp.run([str(a) for a in args], check=True, **kw)


def probe(p):
    return json.loads(
        sp.check_output(
            [
                "ffprobe",
                "-v",
                "error",
                "-show_entries",
                "stream=codec_name,codec_tag_string,codec_type,width,height,pix_fmt,duration,avg_frame_rate,nb_frames,start_time,time_base,sample_rate,channels,color_range,color_space,color_transfer,color_primaries,profile,level:format=duration,size",
                "-of",
                "json",
                p,
            ]
        )
    )


def audio_hash(p):
    return sp.check_output(
        [
            "ffmpeg",
            "-nostdin",
            "-v",
            "error",
            "-i",
            p,
            "-map",
            "0:a:0",
            "-c",
            "copy",
            "-f",
            "hash",
            "-hash",
            "sha256",
            "-",
        ],
        text=True,
    ).strip()


def check(p, w, h, n, rate, sound=False):
    data = probe(p)
    v = data["streams"][0]
    dur = n / rate
    assert (
        v["codec_name"] == "h264"
        and v["width"] == w
        and v["height"] == h
        and v["pix_fmt"] == "yuv420p"
        and v["color_space"] == "bt709"
    ), v
    assert (
        int(v["nb_frames"]) == n
        and abs(float(v["duration"]) - dur) < 0.0006
        and Fraction(v["avg_frame_rate"]) == rate
        and float(v["start_time"]) == 0
    ), v
    if sound:
        a = data["streams"][1]
        assert (
            a["codec_name"] == "aac"
            and float(a["start_time"]) == 0
            and int(a["channels"]) == 2
            and int(a["sample_rate"]) == 48000
            and abs(float(a["duration"]) - dur) < 0.008
        ), a
    return data


@contextmanager
def exclusive(file):
    import fcntl

    file.parent.mkdir(exist_ok=True, parents=True)
    with open(file, "w") as f:
        fcntl.flock(f, fcntl.LOCK_EX)
        try:
            yield
        finally:
            fcntl.flock(f, fcntl.LOCK_UN)


def pipe(parts, logfile):
    ps = []
    prev = sp.DEVNULL
    try:
        with Path(logfile).open("wb") as err:
            for j, (d, c) in enumerate(parts):
                p = sp.Popen(
                    list(map(str, c)),
                    cwd=d,
                    stdin=prev,
                    stdout=sp.PIPE if j + 1 < len(parts) else sp.DEVNULL,
                    stderr=err,
                )
                if ps:
                    prev.close()
                ps.append(p)
                prev = p.stdout
            result = [(p.wait(), p.args[:6]) for p in ps[::-1]]
        if any(q[0] for q in result):
            raise RuntimeError(
                f"{result} · {logfile} · {Path(logfile).read_text(errors='replace')[-800:]}"
            )
    finally:
        for p in ps:
            if p.poll() is None:
                p.terminate()
        for p in ps:
            p.wait()


def numbers():
    return sorted(p.parent.name[-2:] for p in ROOT.glob("film[0-9][0-9]/cut.json"))


def film_number(text):
    num = text.zfill(2)
    if num not in numbers():
        raise argparse.ArgumentTypeError(f"unknown film {text!r}. Use --list to see the programme")
    return num


def width(text):
    value = int(text)
    if not 320 <= value <= 3840 or value % 2:
        raise argparse.ArgumentTypeError("width must be even, from 320 to 3840")
    return value


def positive(text):
    value = int(text)
    if value < 1:
        raise argparse.ArgumentTypeError("expected a positive integer")
    return value


def timecode(frames, fps):
    seconds, frame = divmod(frames, fps)
    return f"{seconds // 60:02}:{seconds % 60:02}:{frame:02}"


def compiler():
    return os.environ.get("CXX") or ("g++" if sys.platform.startswith("linux") else "clang++")


def score_env():
    # Leave solo, gain and alternate performance switches to direct runs of a score.
    controls = {"SCORE_STEM", "SOUND_STEM", "SOUND_GAIN", "SILK_ACCEPTED"}
    return {k: v for k, v in os.environ.items() if k not in controls}


class Movie:
    def __init__(self, num, override=None, tag=None, crf=None, threads=2):
        self.num = str(num).zfill(2)
        self.unit = ROOT / ("film" + self.num)
        self.cut = read(self.unit / "cut.json")
        self.sound_unit = self.cut.get("audio_unit", "sound")
        self.fps = self.cut.get("fps", 24)
        self.shots = self.cut["shots"]
        self.title = self.cut["title"]
        native, height = self.cut["size"]
        self.w = override or native
        self.h = 2 * round(self.w * height / native / 2)
        self.quality = self.cut.get("crf", 16.5) if crf is None else crf
        self.threads = threads
        self.dest = ROOT / "work" / self.num / (tag or str(self.w))
        self.print = (
            ROOT / "cinema" / f"{self.num} - {self.cut.get('file', self.title)}.mp4"
            if self.w == native
            else self.dest / "preview.mp4"
        )
        self.offsets = {}
        self.n = 0
        for shot in self.shots:
            if (
                shot["id"] in self.offsets
                or not isinstance(shot["frames"], int)
                or shot["frames"] <= 0
            ):
                raise ValueError(f"Invalid shot {shot['id']}")
            self.offsets[shot["id"]] = self.n
            self.n += shot["frames"]
        self.dur = self.n / self.fps

    def units(self, shots, sound=False):
        names = {k for s in shots for k in [s["unit"], *s.get("layers", [])]}
        if any(not s.get("raw") for s in shots):
            names.add("@print")
        if sound:
            names.add(self.sound_unit)
        return sorted(names)

    def shot(self, key):
        # Exact matches first. Both 010 and 10 are in the edit for film 04.
        for target in [key, key.zfill(2)]:
            for s in self.shots:
                if s["id"] == target:
                    return s
        raise ValueError(f"unknown shot {key!r}. Use {self.num} --list to see shot IDs")

    def list_shots(self):
        for s in self.shots:
            start = timecode(self.offsets[s["id"]], self.fps)
            units = "+".join([s["unit"], *s.get("layers", [])])
            print(f"{s['id']:<5} {start}  {s['frames']:3}f  {units:<18} {s['shot']}")

    def directory(self, name):
        if name == "@print":
            return ROOT / "common"
        return self.unit / name

    def build(self, units):
        for name in units:
            f = self.directory(name)
            log("building", f.name)
            with exclusive(
                ROOT
                / "work"
                / "locks"
                / (f.relative_to(ROOT).as_posix().replace("/", "-") + ".lock")
            ):
                cmd(["sh", "build.sh"], cwd=f, env={**os.environ, "CXX": compiler()})

    def grade(self, s):
        """The print clock and grain seed belong to the edit, even when the take is trimmed."""
        grade = dict(self.cut.get("grade", {}))
        grade.update(self.cut.get("units", {}).get(s["unit"], {}))
        grade.update(s.get("grade", {}))
        return [
            grade.get(k, v)
            for k, v in [
                ("ev", 0),
                ("contrast", 1),
                ("sat", 1),
                ("grain", 1.8),
                ("bloom", 0.037),
                ("fall", 0.052),
                ("temp", 0),
                ("black", 0.0012),
                ("soft", 0.066),
                ("head", 0),
                ("tail", 0),
            ]
        ] + [int(self.num) * 12317 + int(s.get("grain_start", self.offsets[s["id"]]))]

    def commands(self, s, offset=0, count=None):
        """Route scene time through each camera layer, then grade at shot-local time."""
        a = s.get("start", 0)
        n = s["frames"]
        total = s.get("total", n)
        count = count if count is not None else n
        assert 0 <= a <= a + n <= total and 0 <= offset < offset + count <= n
        layers = [
            (self.directory(k), ["./render", s["shot"], self.w, self.h, total, a + offset, count])
            for k in [s["unit"]] + s.get("layers", [])
        ]
        if not s.get("raw", False):
            layers.append(
                (ROOT / "common", ["./render", self.w, self.h, n, offset, count, *self.grade(s)])
            )
        return layers

    def recipe(self, s):
        parts = self.commands(s)
        return {
            **({"tagging": self.cut["tagging"]} if "tagging" in self.cut else {}),
            "id": s["id"],
            "clip": s["shot"],
            "width": self.w,
            "height": self.h,
            "rate": self.fps,
            "quality": self.quality,
            # Some cameras dispatch to several executables behind one short shell script.
            "passes": [
                {
                    "unit": d.name,
                    "binary": sha(d / c[0]),
                    "argv": c[1:],
                    "helpers": {p.name: sha(p) for p in sorted(d.glob("render-*")) if p.is_file()},
                }
                for d, c in parts
            ],
        }

    def base(self, s):
        return self.dest / (s["id"] + "-" + s["shot"])

    def still(self, s, idx, path):
        parts = self.commands(s, idx, 1)
        path = Path(path).resolve()
        path.parent.mkdir(parents=True, exist_ok=True)
        parts.append(
            (
                ROOT,
                [
                    "ffmpeg",
                    "-v",
                    "error",
                    "-nostdin",
                    "-y",
                    "-f",
                    "rawvideo",
                    "-pix_fmt",
                    "rgb24",
                    "-s",
                    f"{self.w}x{self.h}",
                    "-i",
                    "pipe:0",
                    "-frames:v",
                    "1",
                    "-threads",
                    "1",
                    "-update",
                    "1",
                    "-q:v",
                    "2",
                    path,
                ],
            )
        )
        pipe(parts, path.with_suffix(".log"))

    def render(self, s, force=False):
        base = self.base(s)
        p = base.with_suffix(".mp4")
        m = base.with_suffix(".json")
        with exclusive(base.with_suffix(".lock")):
            cfg = self.recipe(s)
            if not force and p.is_file() and m.is_file():
                prev = read(m)
                if prev.get("recipe") == cfg and prev.get("sha256") == sha(p):
                    log(self.num, s["id"], "retaining", s["shot"])
                    return
            tmp = base.with_suffix(".writing.mp4")
            if shutil.disk_usage(self.dest).free < 176 * 1048576:
                raise RuntimeError("Under 176 MiB free. Retain completed clips and free space.")
            parts = self.commands(s)
            parts.append(
                (
                    ROOT,
                    [
                        "ffmpeg",
                        "-nostdin",
                        "-loglevel",
                        "error",
                        "-y",
                        "-f",
                        "rawvideo",
                        "-framerate",
                        self.fps,
                        "-pixel_format",
                        "rgb24",
                        "-s",
                        f"{self.w}x{self.h}",
                        "-i",
                        "pipe:0",
                        "-an",
                        "-filter_threads",
                        "1",
                        "-vf",
                        "scale=in_range=full:out_range=tv:out_color_matrix=bt709:flags=lanczos+accurate_rnd+full_chroma_int,format=yuv420p,setparams=range=limited:color_primaries=bt709:color_trc=bt709:colorspace=bt709",
                        "-color_range",
                        "tv",
                        "-colorspace",
                        "bt709",
                        "-color_primaries",
                        "bt709",
                        "-color_trc",
                        "bt709",
                        "-c:v",
                        "libx264",
                        "-preset",
                        "medium",
                        "-threads",
                        self.threads,
                        "-profile:v",
                        "high",
                        "-crf",
                        self.quality,
                        "-x264-params",
                        "keyint=48:min-keyint=12:aq-mode=3:aq-strength=0.87:rc-lookahead=20",
                        "-movie_timescale",
                        24000,
                        "-video_track_timescale",
                        24000,
                        tmp,
                    ],
                )
            )
            st = time.monotonic()
            log(self.num, s["id"], "exposing", s["shot"], s["frames"], "frames")
            pipe(parts, base.with_suffix(".log"))
            frameinfo = check(tmp, self.w, self.h, s["frames"], self.fps)["streams"][0]
            assert (
                frameinfo.get("color_range") == "tv"
                and frameinfo.get("color_transfer") == frameinfo.get("color_primaries") == "bt709"
            ), frameinfo
            if cfg != self.recipe(s):
                raise RuntimeError(
                    f"Renderer changed while exposing {p.name}. Render the shot again."
                )
            sec = round(time.monotonic() - st, 2)
            tmp.replace(p)
            save(m, {"recipe": cfg, "sha256": sha(p), "seconds": sec, "bytes": p.stat().st_size})
            log(
                self.num,
                s["id"],
                "ok",
                s["shot"],
                sec,
                "s",
                round(p.stat().st_size / 1048576, 1),
                "MiB",
            )

    def sound(self, shot=None):
        """Score the complete timeline so envelopes and seeded instruments stay in sync."""
        first = 0 if shot is None else self.offsets[shot["id"]]
        frames = self.n if shot is None else shot["frames"]
        a = self.directory(self.sound_unit)
        ready = self.dest / "mix.m4a" if shot is None else self.base(shot).with_suffix(".m4a")
        tmp = ready.with_suffix(".writing.m4a")
        # Each frame lasts 2,000 stereo sample pairs. A full mix fits in 76 MB.
        pcm = sp.check_output(["./render", f"{self.dur:.9f}"], cwd=a, env=score_env())
        samples = 48000 // self.fps
        if len(pcm) != self.n * samples * 8:
            raise ValueError("The score length differs from the edit")
        start = first * samples * 8
        end = start + frames * samples * 8
        filters = [f"volume={self.cut.get('gain', 0)}dB"]
        preroll = self.cut.get("aac_preroll", 0) if shot is None else (-frames * samples) % 1024
        if preroll:
            if not 0 < preroll < 1024 or (frames * samples + preroll) % 1024:
                raise ValueError("Recalculate aac_preroll for this edit")
            # Fill the last AAC block, then hide the added samples before time zero.
            filters += [
                f"adelay={preroll}S:all=1",
                f"asetpts=PTS-{preroll}",
                "ebur128=peak=true:framelog=verbose",
            ]
        cmd(
            [
                "ffmpeg",
                "-v",
                "error",
                "-nostdin",
                "-y",
                "-filter_threads",
                "1",
                "-f",
                "f32le",
                "-ar",
                48000,
                "-ac",
                2,
                "-i",
                "pipe:0",
                "-af",
                ",".join(filters),
                "-c:a",
                "aac",
                "-b:a",
                "256k",
                "-threads",
                "1",
                "-movie_timescale",
                "48000",
                "-movflags",
                "+faststart",
                tmp,
            ],
            input=memoryview(pcm)[start:end],
        )
        tmp.replace(ready)
        return ready

    def join(self, shot=None):
        """Keep the H.264 shot packets and the original AAC timing through assembly."""
        if shot is None:
            shots, out, count = self.shots, self.print, self.n
            receipt = self.dest / "print.json"
        else:
            shots, out, count = [shot], self.base(shot).with_suffix(".sound.mp4"), shot["frames"]
            receipt = self.base(shot).with_suffix(".sound.json")
        out.parent.mkdir(parents=True, exist_ok=True)
        files = []
        journal = []
        for s in shots:
            b = self.base(s)
            m = read(b.with_suffix(".json"))
            p = b.with_suffix(".mp4")
            if m["sha256"] != sha(p) or m["recipe"] != self.recipe(s):
                raise RuntimeError("Stale clip " + p.name)
            files.append(p)
            journal.append(
                {
                    "clip": p.name,
                    "first": self.offsets[s["id"]],
                    "count": s["frames"],
                    "sha256": m["sha256"],
                }
            )
        audio = self.sound(shot)
        f = receipt.with_suffix(".ffconcat")
        # Round absolute boundaries once to prevent accumulated timing errors.
        starts = [0, count] if shot is not None else [*self.offsets.values(), count]
        times = [round(1e6 * i / self.fps) for i in starts]
        f.write_text(
            "ffconcat version 1.0\n"
            + "".join(
                f"file '{p.name}'\nduration {(times[j + 1] - times[j]) * 1e-6:.6f}\n"
                for j, p in enumerate(files)
            ),
            encoding="utf-8",
        )
        if (
            shutil.disk_usage(out.parent).free
            < sum(p.stat().st_size for p in files) + 72 * 1024 * 1024
        ):
            raise RuntimeError("Free space before mux")
        tmp = receipt.with_suffix(".writing.mp4")
        log(self.num, "joining", count, "frames and", count / self.fps, "seconds")
        cmd(
            [
                "ffmpeg",
                "-nostdin",
                "-y",
                "-loglevel",
                "error",
                "-xerror",
                "-f",
                "concat",
                "-safe",
                "0",
                "-i",
                f,
                "-i",
                audio,
                "-map",
                "0:v:0",
                "-map",
                "1:a:0",
                "-map_metadata",
                "-1",
                "-map_chapters",
                "-1",
                "-c",
                "copy",
                "-movflags",
                "+faststart",
                "-movie_timescale",
                24000,
                "-video_track_timescale",
                24000,
                "-metadata",
                "title=" + self.title,
                "-metadata:s:a:0",
                "language=und",
                tmp,
            ]
        )
        metadata = check(tmp, self.w, self.h, count, self.fps, True)
        if self.cut.get("tagging") == "bt709":
            v = metadata["streams"][0]
            assert (
                v.get("color_range") == "tv"
                and v.get("color_transfer") == v.get("color_primaries") == "bt709"
            ), v
        assert audio_hash(tmp) == audio_hash(audio), "sound track changed"
        cmd(
            [
                "ffmpeg",
                "-v",
                "error",
                "-nostdin",
                "-xerror",
                "-threads",
                "3",
                "-i",
                tmp,
                "-map",
                "0:v:0",
                "-map",
                "0:a:0",
                "-f",
                "null",
                "-",
            ]
        )
        if shot is None and out.is_file() and sha(tmp) != sha(out):
            archive = self.dest / "prior"
            archive.mkdir(exist_ok=True)
            prev = archive / (sha(out)[:16] + ".mp4")
            if not prev.exists():
                os.link(out, prev)
        tmp.replace(out)
        save(
            receipt,
            {
                "title": self.title,
                "file": out.name,
                "sha256": sha(out),
                "sound_sha256": sha(audio),
                "sound_packets": audio_hash(audio),
                "frames": count,
                "duration": count / self.fps,
                "sources": journal,
                "media": metadata,
            },
        )
        log(self.num, "DECODED", out.name, round(out.stat().st_size / 1048576, 1), "MiB")

        print(out)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("film", nargs="?", type=film_number, help="original two-digit film number")
    action = parser.add_mutually_exclusive_group()
    action.add_argument(
        "--list", action="store_true", help="list the films, or the shots of one film"
    )
    action.add_argument("--preview", metavar="ID", help="build one shot with sound, default 640 px")
    action.add_argument(
        "--stills", action="store_true", help="save one midpoint PNG for every shot"
    )
    action.add_argument(
        "--render", action="store_true", help="render and join the full cut at native size"
    )
    parser.add_argument(
        "--frame", type=int, help="with --preview, save one PNG at this zero-based frame"
    )
    parser.add_argument("--width", type=width, help="even output width in pixels (320 to 3840)")
    parser.add_argument(
        "--jobs", type=positive, default=1, help="number of shots to render at once"
    )
    parser.add_argument("--threads", type=positive, default=2, help="encoder threads per shot")
    parser.add_argument(
        "--no-build", action="store_true", help="reuse the existing camera and score executables"
    )
    parser.add_argument("--force", action="store_true", help="ignore cached picture clips")
    args = parser.parse_args()
    if args.frame is not None and args.preview is None:
        parser.error("--frame needs --preview ID")
    making = args.render or args.preview is not None or args.stills
    if not args.film:
        if making:
            parser.error("choose a film number from --list")
        for n in numbers():
            film = Movie(n)
            print(f"{n}  {timecode(film.n, film.fps)}  {len(film.shots):2} shots  {film.title}")
        return
    w = args.width or (None if args.render else 640)
    movie = Movie(args.film, w, threads=args.threads)
    if not making:
        movie.list_shots()
        return

    shots = movie.shots
    if args.preview is not None:
        try:
            shots = [movie.shot(args.preview)]
        except ValueError as error:
            parser.error(str(error))
        if args.frame is not None and not 0 <= args.frame < shots[0]["frames"]:
            parser.error(f"frame must be between 0 and {shots[0]['frames'] - 1}")
    still = args.stills or args.frame is not None
    for name in ("ffmpeg", "ffprobe"):
        if not shutil.which(name):
            parser.error(f"missing {name} on PATH. See README.md for requirements")
    if not args.no_build and not shutil.which(compiler()):
        parser.error(f"{compiler()} is required. See README.md for requirements")

    movie.dest.mkdir(exist_ok=True, parents=True)
    units = movie.units(shots, sound=not still)
    if args.no_build:
        for unit in units:
            if not (movie.directory(unit) / "render").is_file():
                parser.error(f"missing renderer for {unit}. Run again without --no-build")
    else:
        movie.build(units)
    if still:
        for s in shots:
            frame = args.frame if args.frame is not None else s["frames"] // 2
            path = movie.base(s).with_name(f"{s['id']}-{s['shot']}-{frame:03}.png")
            movie.still(s, frame, path)
            print(path)
        return
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        tasks = [
            pool.submit(movie.render, s, args.force)
            for s in sorted(shots, key=lambda s: -s["frames"])
        ]
        for task in as_completed(tasks):
            task.result()
    movie.join(shots[0] if args.preview is not None else None)


if __name__ == "__main__":
    main()
