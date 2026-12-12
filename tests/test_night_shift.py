"""Check the public Night Shift edits and guides without compiling or downloading media."""

import importlib.util
import re
import subprocess
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
NIGHT = ROOT / "films/night-shift"
STUDIO = NIGHT / "tools/studio.py"
SPEC = importlib.util.spec_from_file_location("night_shift_studio", STUDIO)
studio = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(studio)
NUMBERS = ["01", "02", "03", "04", "06", "08", "10", "11", "12", "15", "16", "19", "21"]


def cli(*args):
    return subprocess.run(
        [sys.executable, "-B", STUDIO, *args], cwd=ROOT, capture_output=True, text=True, check=False
    )


class NightShift(unittest.TestCase):
    def test_programme(self):
        self.assertEqual(studio.numbers(), NUMBERS)
        result = cli("--list")
        self.assertEqual(result.returncode, 0, result.stderr)
        movies = [studio.Movie(n) for n in NUMBERS]
        self.assertEqual(len({m.title for m in movies}), 13)
        self.assertEqual(sum(len(m.shots) for m in movies), 291)
        self.assertEqual(sum(m.n for m in movies), 34176)
        self.assertEqual(
            [line.split(maxsplit=4) for line in result.stdout.splitlines()],
            [
                [m.num, studio.timecode(m.n, m.fps), str(len(m.shots)), "shots", m.title]
                for m in movies
            ],
        )

    def test_edits_and_build_inputs(self):
        for num in NUMBERS:
            with self.subTest(film=num):
                movie = studio.Movie(num)
                self.assertEqual(movie.fps, 24)
                self.assertEqual([movie.w, movie.h], movie.cut["size"])
                self.assertEqual(len(movie.offsets), len(movie.shots))
                for unit in movie.units(movie.shots, sound=True):
                    self.assertTrue((movie.directory(unit) / "build.sh").is_file(), unit)
                for key in ("source_folders", "include"):
                    for path in movie.cut.get(key, []):
                        self.assertTrue((movie.unit / path).exists(), path)
                if "aac_preroll" in movie.cut:
                    self.assertEqual(movie.cut["aac_preroll"], (-movie.n * 2000) % 1024)
                for s in movie.shots:
                    self.assertIs(movie.shot(s["id"]), s)
                    frame = s["frames"] - 1
                    passes = movie.commands(s, frame, 1)
                    cameras = [s["unit"], *s.get("layers", [])]
                    self.assertEqual(len(passes), len(cameras) + int(not s.get("raw")))
                    for (directory, command), unit in zip(passes, cameras):
                        self.assertEqual(directory, movie.unit / unit)
                        self.assertEqual(command[1], s["shot"])
                        self.assertEqual(command[4], s.get("total", s["frames"]))
                        self.assertEqual(command[5:], [s.get("start", 0) + frame, 1])
                        self.assertLess(command[5], command[4])
                    if not s.get("raw"):
                        self.assertEqual(passes[-1][0], NIGHT / "common")
                        self.assertEqual(passes[-1][1][3:6], [s["frames"], frame, 1])

    def test_trimmed_take_and_exact_ids(self):
        movie = studio.Movie("08", 640)
        s = movie.shot("7")
        self.assertEqual(movie.offsets[s["id"]], 426)
        camera, finish = movie.commands(s, 32, 1)
        self.assertEqual(camera[1], ["./render", "decision", 640, 384, 144, 110, 1])
        self.assertEqual(finish[1][3:6], [66, 32, 1])
        self.assertEqual(finish[1][-1], 8 * 12317 + 702)
        for num, key in (("04", "010"), ("04", "10"), ("02", "09b"), ("10", "B01")):
            self.assertEqual(studio.Movie(num).shot(key)["id"], key)
        self.assertEqual(
            cli("8", "--list").stdout.splitlines()[5].split()[:3], ["07", "00:17:18", "66f"]
        )

    def test_invalid_requests_do_not_build(self):
        for args in [
            ("05",),
            ("--render",),
            ("08", "--frame", "32"),
            ("08", "--preview", "06"),
            ("08", "--preview", "07", "--frame", "66"),
            ("08", "--width", "321"),
            ("08", "--jobs", "0"),
            ("08", "--stills", "--render"),
        ]:
            with self.subTest(args=args):
                result = cli(*args)
                self.assertEqual(result.returncode, 2, result.stderr)
                self.assertNotIn("building", result.stdout)

    def test_shot_lists_and_posters(self):
        index = (NIGHT / "README.md").read_text(encoding="utf-8")
        for num in NUMBERS:
            with self.subTest(film=num):
                movie = studio.Movie(num)
                guide = (movie.unit / "README.md").read_text(encoding="utf-8")
                self.assertTrue(guide.startswith("# " + movie.title + "\n"))
                self.assertIn(f"film{num}/frame.jpg", index)
                self.assertIn(f"[{num} · {movie.title}](film{num}/README.md)", index)
                self.assertIn(f"[Shot list](film{num}/README.md#shot-list)", index)
                self.assertIn("[Night Shift](../README.md#the-films)", guide)
                self.assertIn(f"[Score]({movie.sound_unit}/render.cpp)", guide)
                link = re.search(r"\[Download MP4\]\((https://[^)]+)\)", guide).group(1)
                self.assertIn(f"/releases/download/night-shift-v1.0.0/{num}-", link)
                self.assertEqual(index.count(link), 1)
                poster = re.search(
                    r"still is frame ([0-9,]+).*?frame (\d+) of shot `([A-Za-z0-9]+)`", guide
                )
                first, frame, key = poster.groups()
                self.assertEqual(movie.offsets[key] + int(frame), int(first.replace(",", "")))
                self.assertLess(int(frame), movie.shot(key)["frames"])
                self.assertIn(f"studio.py {num} --preview {key} --frame {frame}", guide)
                rows = [line for line in guide.splitlines() if line.startswith("| `")]
                self.assertEqual(len(rows), len(movie.shots))
                for row, shot in zip(rows, movie.shots):
                    start = studio.timecode(movie.offsets[shot["id"]], movie.fps)
                    self.assertEqual(
                        row.split(" | ")[1:4], [start, str(shot["frames"]), shot["shot"]]
                    )
                    self.assertTrue(row.startswith(f"| `{shot['id']}` | "))
                    for unit in [shot["unit"], *shot.get("layers", [])]:
                        self.assertIn(f"[{unit}]({unit}/)", row)

    def test_guide_links_and_licence(self):
        licence = (ROOT / "LICENSE").read_bytes()
        self.assertTrue(licence.startswith(b"MIT License\n"))
        for path in [
            NIGHT,
            NIGHT.parent,
            NIGHT.parent / "parkour",
            NIGHT.parent / "twelve-steps-from-the-sea",
        ]:
            self.assertEqual((path / "LICENSE").read_bytes(), licence)
        for path in [ROOT / "README.md", NIGHT.parent / "README.md", *NIGHT.rglob("*.md")]:
            text = path.read_text(encoding="utf-8")
            for url in re.findall(r'\]\(([^)]+)\)|<img src="([^"]+)"', text):
                href = url[0] or url[1]
                if "://" not in href:
                    # GitHub redirects folder links and drops the fragment.
                    self.assertNotIn("/#", href, path)
                target = href.split("#")[0]
                if target and "://" not in target:
                    self.assertTrue((path.parent / target).exists(), f"{path} -> {target}")
