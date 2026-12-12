#!/usr/bin/env python3
"""Build each C++ unit and prove a frame per shot plus the full 48 kHz sound track."""

import argparse
import hashlib
import math
import subprocess as sp
import sys
import time
from array import array
from concurrent.futures import ThreadPoolExecutor
from functools import partial

from studio import Movie, film_number, log, numbers, positive, save, score_env, width


def camera(argv, **kw):
    # A short bounded retry is safe for a cold process killed before any output.
    for attempt in range(4):
        p = sp.run(argv, capture_output=True, check=False, **kw)
        if p.returncode == -9 and not p.stdout and attempt < 3:
            log("interrupted at launch", kw.get("cwd"), argv[1:3], "retry", attempt + 1)
            time.sleep([2, 5, 11][attempt])
            continue
        if p.returncode:
            print(p.stderr.decode(errors="replace")[-1500:], file=sys.stderr)
            p.check_returncode()
        return p


def smoke(m, shot):
    f = shot["frames"] // 2
    expected = m.w * m.h * 3
    data = None
    for d, argv in m.commands(shot, f, 1):
        p = camera([str(x) for x in argv], input=data, cwd=d)
        data = p.stdout
        if len(data) != expected:
            raise ValueError((shot["unit"], shot["id"], shot["shot"], len(data), expected))
    return {
        "id": shot["id"],
        "shot": shot["shot"],
        "frame": f,
        "size": len(data),
        "lo": min(data),
        "hi": max(data),
        "sha256": hashlib.sha256(data).hexdigest(),
    }


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("films", type=film_number, nargs="*", help="one or more film numbers")
    ap.add_argument("--all", action="store_true", help="build and check every film")
    ap.add_argument("--width", type=width, default=512)
    ap.add_argument("--no-build", action="store_true")
    ap.add_argument("--jobs", type=positive, default=1)
    o = ap.parse_args()
    if bool(o.all) == bool(o.films):
        ap.error("choose film numbers or --all")
    if o.all:
        o.films = numbers()
    common = False
    for f in o.films:
        m = Movie(f, o.width, "checks")
        m.dest.mkdir(parents=True, exist_ok=True)
        log(m.num, m.title, len(m.shots), "shots")
        names = sorted(
            {s["unit"] for s in m.shots}
            | {p for s in m.shots for p in s.get("layers", [])}
            | {m.sound_unit}
        )
        if not o.no_build:
            if not common:
                m.build(["@print"])
                common = True
            m.build(names)
        with ThreadPoolExecutor(max_workers=o.jobs) as pool:
            checks = list(pool.map(partial(smoke, m), m.shots))
        audio = camera(
            ["./render", f"{m.dur:.9f}"],
            cwd=m.unit / m.sound_unit,
            stdin=sp.DEVNULL,
            env=score_env(),
        ).stdout
        assert len(audio) == round(48000 * m.dur) * 8, (len(audio), m.dur)
        a = array("f")
        a.frombytes(audio)
        if sys.byteorder != "little":
            a.byteswap()
        peak = max(map(abs, a))
        assert 0.00001 < peak < 5 and math.isfinite(sum(a))
        save(
            m.dest / "success.json",
            {
                "film": m.num,
                "units": names,
                "shots": checks,
                "pcm": {
                    "peak": peak,
                    "seconds": m.dur,
                    "sample_frames": len(a) // 2,
                    "bytes": len(audio),
                    "sha256": hashlib.sha256(audio).hexdigest(),
                },
            },
        )
        log("OK", m.num, len(checks), "frames", len(a) // 2, "stereo pairs", round(peak, 4), "peak")


if __name__ == "__main__":
    main()
