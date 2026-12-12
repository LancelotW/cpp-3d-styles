#!/usr/bin/env python3
"""Count completed clips and estimate progress in an open H.264 file."""

import argparse
import shutil
import time

from studio import ROOT, Movie, film_number, numbers, width


def frames(p, size):
    count = 0
    with p.open("rb") as f:
        j = f.read(55).find(b"mdat") + 4
        if j <= 3:
            return 0
        while j + 7 < size:
            f.seek(j)
            buf = f.read(7)
            n = int.from_bytes(buf[:4], "big")
            if len(buf) < 6 or not n or j + 4 + n > size:
                break
            ty = buf[4] & 31
            count += int(ty in (1, 5) and buf[5] & 128 != 0)
            j += 4 + n
    return count


def status(movie):
    cut = movie.shots
    planned = movie.n
    d = movie.dest
    total = complete = byte = 0
    progress = []
    for s in cut:
        base = d / (s["id"] + "-" + s["shot"])
        p = base.with_suffix(".mp4")
        r = base.with_suffix(".writing.mp4")
        # During a forced rebuild the previous complete clip can still be present.
        # The encoder can finish and rename its file between any two checks.
        try:
            info = r.stat()
            count = frames(r, info.st_size)
        except FileNotFoundError:
            if not p.exists() or not base.with_suffix(".json").exists():
                continue
            total += s["frames"]
            complete += 1
            byte += p.stat().st_size
        else:
            b = info.st_size
            total += count
            byte += b
            started = getattr(info, "st_birthtime", None)
            elapsed = f"{(time.time() - started) / 60:.2f} min" if started else ""
            progress.append(
                (
                    base.name,
                    count,
                    s["frames"],
                    elapsed,
                    round(b / 1048576, 2),
                )
            )
    print(
        movie.num,
        movie.title,
        complete,
        "of",
        len(cut),
        "scenes and at least",
        total,
        "of",
        planned,
        f"frames encoded, {byte / 1048576:.0f} MiB",
        f"{shutil.disk_usage(ROOT).free // 1048576} MiB free",
    )
    for name, n, N, m, b in progress:
        print(f"{name:18} {n:3}/{N:3}  {m:>10}  {b:5.2f} MiB")


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description="Check full render progress on the local machine.")
    ap.add_argument("films", nargs="*", type=film_number)
    ap.add_argument("--width", type=width)
    args = ap.parse_args()
    for num in args.films or numbers():
        status(Movie(num, args.width))
