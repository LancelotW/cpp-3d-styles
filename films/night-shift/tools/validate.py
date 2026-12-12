#!/usr/bin/env python3
"""Check the delivered media, including every displayed timestamp and the complete sound track."""

import argparse
import re
import statistics as stats
import subprocess as sp
from fractions import Fraction
from pathlib import Path

from studio import Movie, audio_hash, check, film_number, log, read, save, sha, width


def audit(m, p=None, verbose=True):
    p = Path(p or m.print)
    vdata = check(p, m.w, m.h, m.n, m.fps, True)
    v, _ = vdata["streams"]
    assert v["color_range"] == "tv" and v["codec_tag_string"] == "avc1"
    assert audio_hash(p) == audio_hash(m.dest / "mix.m4a")
    pts = sp.check_output(
        [
            "ffprobe",
            "-v",
            "error",
            "-select_streams",
            "v:0",
            "-show_entries",
            "packet=pts",
            "-of",
            "csv=p=0",
            p,
        ],
        text=True,
    )
    times = sorted(int(q) for q in pts.splitlines() if q.strip())
    assert len(times) == m.n
    step = 1 / (Fraction(v["time_base"]) * m.fps)
    bad = [(k, q) for k, q in enumerate(times) if k * step != q]
    assert not bad, ("Non-uniform video timestamps", bad[:3])
    aud = (
        sp.run(
            [
                "ffmpeg",
                "-nostdin",
                "-hide_banner",
                "-nostats",
                "-v",
                "info",
                "-xerror",
                "-i",
                p,
                "-vn",
                "-af",
                "ebur128=peak=true",
                "-f",
                "null",
                "-",
            ],
            check=True,
            stderr=sp.PIPE,
        )
        .stderr.decode()
        .split("Summary:")[-1]
    )

    def number(exp):
        return float(re.search(exp, aud).group(1))

    mix = {
        "integrated_lufs": number(r"I:\s*([-\d.]+) LUFS"),
        "range_lu": number(r"LRA:\s*([-\d.]+) LU"),
        "true_peak_dbtp": number(r"Peak:\s*([-\d.]+) dBFS"),
    }
    assert -31 < mix["integrated_lufs"] < -12 and mix["true_peak_dbtp"] < -0.45, mix
    w = 128
    h = round(m.h / m.w * 128)
    plane_size = w * h
    args = [
        "ffmpeg",
        "-nostdin",
        "-loglevel",
        "error",
        "-xerror",
        "-threads",
        "3",
        "-i",
        p,
        "-map",
        "0:v:0",
        "-filter_threads",
        "1",
        "-vf",
        f"scale={w}:{h}:flags=area,format=gray",
        "-fps_mode",
        "passthrough",
        "-f",
        "rawvideo",
        "pipe:1",
    ]
    rows = []
    flags = []
    firsts = []
    previous = None
    off = 0
    with sp.Popen(args, stdout=sp.PIPE) as vpipe:
        for s in m.shots:
            luma = []
            motion = []
            dark = []
            hold = run = 0
            cut = None
            for i in range(s["frames"]):
                data = vpipe.stdout.read(plane_size)
                assert len(data) == plane_size, (s["id"], i)
                y = sum(data) / plane_size
                luma.append(y)
                if max(data) < 6:
                    dark.append(i)
                if off + i < m.fps:
                    firsts.append(y)
                if previous is not None:
                    dif = sum(abs(a - b) for a, b in zip(previous, data)) / plane_size
                    if i:
                        motion.append(dif)
                        run = run + 1 if dif < 0.011 else 0
                        hold = max(run, hold)
                    else:
                        cut = round(dif, 3)
                previous = data
            med = stats.median(motion) if motion else 0
            top = max(motion) if motion else 0
            peak = round((off + motion.index(top) + 1) / m.fps, 4) if motion else None
            shot = {
                "id": s["id"],
                "scene": s["shot"],
                "first": off,
                "count": s["frames"],
                "mean_luma": round(stats.mean(luma), 3),
                "min_luma": round(min(luma), 3),
                "max_luma": round(max(luma), 3),
                "at_cut": cut,
                "median_delta": round(med, 3),
                "maximum_delta": round(top, 3),
                "delta_at_seconds": peak,
                "black": dark,
                "held": hold,
            }
            rows.append(shot)
            if verbose:
                print(
                    s["id"],
                    s["shot"],
                    shot["mean_luma"],
                    shot["median_delta"],
                    shot["maximum_delta"],
                    "at",
                    peak,
                    "black",
                    len(dark),
                    "hold",
                    hold,
                )
            if s["unit"] != "card":
                if dark and (off + s["frames"] < m.n - 120 or min(dark) < s["frames"] - 24):
                    flags.append([s["shot"], "dark", len(dark)])
                if hold > 3:
                    flags.append([s["shot"], "hold", hold])
                if top > max(9 * med, 19):
                    flags.append([s["shot"], "check change", peak])
            off += s["frames"]
        assert vpipe.stdout.read(1) == b"" and vpipe.wait() == 0
    assert off == m.n
    assert firsts[0] > 4 and rows[0]["black"][:1] != [0], ("black opening", firsts[:3])
    if firsts[0] < 0.55 * stats.median(firsts[-6:]):
        flags.append(["opening", "check", firsts[0]])
    sha256 = sha(p)
    receipt = m.dest / "print.json"
    if receipt.is_file():
        assert read(receipt)["sha256"] == sha256
    report = {
        "file": p.name,
        "sha256": sha256,
        "metadata": vdata,
        "timestamps": len(times),
        "audio": mix,
        "opening_luma": [round(i, 3) for i in firsts],
        "shots": rows,
        "review": flags,
    }
    log(m.num, "verified", m.n, "frames at", m.fps, "fps, opens", round(firsts[0], 2), mix, flags)
    return report


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("films", nargs="+", type=film_number)
    ap.add_argument("--width", type=width)
    opts = ap.parse_args()
    for arg in opts.films:
        m = Movie(arg, opts.width)
        if not m.print.is_file() or not (m.dest / "mix.m4a").is_file():
            ap.error(f"render film {m.num} at width {m.w} before validation")
        save(m.dest / "audit.json", audit(m, verbose=len(opts.films) == 1))
