# Bread

[Night Shift](../README.md#the-films) · 11 · 1:41 · 1998 × 1080 · 14 shots · fifth cut

In a house above the bay of Naples, a loaf comes out of the oven. Nobody has sat down to eat.

[![A stamped loaf gives off steam on a wooden board.](frame.jpg)](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/11-bread.mp4)

[Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/11-bread.mp4) · [Edit](cut.json) · [Score](footsteps/render.cpp) · [MIT](../LICENSE)

The baker’s [stamp](bakery/dough/seal.h) connects the oven to the [museum case](napoli/vitrine.hpp). Between them, [two simulations](caldera/build.sh) carry ash down the mountain and along the street. The two seconds of black in shot `12a` are part of the edit.

## Render this moment

The still is frame 933 of the finished film, frame 189 of shot `05`. Run these commands from [the Night Shift directory](../). The first saves a PNG. The second renders the shot with sound.

```sh
python3 tools/studio.py 11 --preview 05 --frame 189
python3 tools/studio.py 11 --preview 05
```

[Requirements and full render](../BUILD.md) · [Camera](bakery/)

## Shot list

Starts are minutes, seconds and frames at 24 fps. Use the ID exactly as shown with `--preview`.

| ID | Start | Frames | Action | Source |
| --- | --- | ---: | --- | --- |
| `01` | 00:00:00 | 168 | stamp | [bakery](bakery/) |
| `02` | 00:07:00 | 192 | coast | [bay](bay/) → [credit](credit/) |
| `03` | 00:15:00 | 216 | oven | [bakery](bakery/) |
| `04` | 00:24:00 | 168 | terrace | [bay](bay/) |
| `05` | 00:31:00 | 216 | hearth | [bakery](bakery/) |
| `06` | 00:40:00 | 168 | table | [bakery](bakery/) |
| `07` | 00:47:00 | 240 | tree | [caldera](caldera/) |
| `08r` | 00:57:00 | 192 | run | [caldera](caldera/) |
| `09` | 01:05:00 | 144 | tremor | [fallout](fallout/) |
| `10` | 01:11:00 | 216 | surge | [caldera](caldera/) |
| `11` | 01:20:00 | 120 | blast | [fallout](fallout/) |
| `12a` | 01:25:00 | 48 | absence | [veil](veil/) |
| `13a` | 01:27:00 | 216 | naples | [napoli](napoli/) |
| `14a` | 01:36:00 | 120 | label | [napoli](napoli/) |
