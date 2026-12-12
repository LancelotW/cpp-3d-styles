# A Room of One’s Own

[Night Shift](../README.md#the-films) · 04 · 1:38 · 2016 × 864 · 18 shots · fourth cut

A young hermit crab has seconds to find shelter. A battered blue bottle cap will have to do.

[![A hermit crab shelters under a blue bottle cap beside a spiral shell.](frame.jpg)](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/04-a-room-of-ones-own.mp4)

[Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/04-a-room-of-ones-own.mp4) · [Edit](cut.json) · [Score](cove/render.cpp) · [MIT](../LICENSE)

A beak narrowly misses the crab. The second time it comes down, the crab has a different roof. Look at the bird’s [head](thief/hood.h) and [bill](thief/bill.h), then follow the crab’s feet into the score. The [contact calculation](cove/footprints.cpp) produces the [timed steps](cove/steps.hpp).

## Render this moment

The still is frame 1,599 of the finished film, frame 15 of shot `09`. Run these commands from [the Night Shift directory](../). The first saves a PNG. The second renders the shot with sound.

```sh
python3 tools/studio.py 04 --preview 09 --frame 15
python3 tools/studio.py 04 --preview 09
```

[Requirements and full render](../BUILD.md) · [Camera](thief/)

## Shot list

Starts are minutes, seconds and frames at 24 fps. Use the ID exactly as shown with `--preview`.

| ID | Start | Frames | Action | Source |
| --- | --- | ---: | --- | --- |
| `010` | 00:00:00 | 120 | naked | [run](run/) |
| `011` | 00:05:00 | 144 | scramble | [run](run/) |
| `012` | 00:11:00 | 120 | found | [run](run/) |
| `02` | 00:16:00 | 144 | beach | [wash](wash/) |
| `03` | 00:22:00 | 144 | windfall | [wash](wash/) |
| `04` | 00:28:00 | 192 | tooBig | [borrow](borrow/) |
| `05` | 00:36:00 | 144 | landlord | [borrow](borrow/) |
| `06` | 00:42:00 | 168 | queue | [borrow](borrow/) |
| `07` | 00:49:00 | 168 | first | [borrow](borrow/) |
| `08` | 00:56:00 | 240 | chain | [borrow](borrow/) |
| `09` | 01:06:00 | 144 | fits | [thief](thief/) |
| `10` | 01:12:00 | 108 | notice | [gift](gift/) |
| `11` | 01:16:12 | 72 | return | [gift](gift/) |
| `12` | 01:19:12 | 66 | heave | [gift](gift/) |
| `13` | 01:22:06 | 48 | shield | [gift](gift/) |
| `14` | 01:24:06 | 96 | listen | [gift](gift/) |
| `15` | 01:28:06 | 90 | touch | [gift](gift/) |
| `16` | 01:32:00 | 144 | together | [gift](gift/) |
