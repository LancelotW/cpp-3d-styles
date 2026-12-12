# Whale Fall

[Night Shift](../README.md#the-films) · 15 · 3:16 · 1824 × 1200 · 19 shots · third cut

A humpback hangs just below the surface. Far beneath it, a world is waiting.

[![Light ripples over the eye of a humpback whale.](frame.jpg)](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/15-whale-fall.mp4)

[Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/15-whale-fall.mp4) · [Edit](cut.json) · [Score](dub/render.cpp) · [MIT](../LICENSE)

Stay on the eye as it closes. [Scars on the lid](breath/hide.h) move with the skin. A [ten-second phrase](dub/eye.hpp) follows the last movement. Much later, a [different camera](gill/framing.h) finds life around the bones.

## Render this moment

The still is frame 496 of the finished film, frame 88 of shot `02b`. Run these commands from [the Night Shift directory](../). The first saves a PNG. The second renders the shot with sound.

```sh
python3 tools/studio.py 15 --preview 02b --frame 88
python3 tools/studio.py 15 --preview 02b
```

[Requirements and full render](../BUILD.md) · [Camera](breath/)

## Shot list

Starts are minutes, seconds and frames at 24 fps. Use the ID exactly as shown with `--preview`.

| ID | Start | Frames | Action | Source |
| --- | --- | ---: | --- | --- |
| `01` | 00:00:00 | 192 | markings | [blue](blue/) |
| `02` | 00:08:00 | 216 | still | [blue](blue/) |
| `02b` | 00:17:00 | 240 | vigil | [breath](breath/) |
| `03` | 00:27:00 | 288 | below | [blue](blue/) |
| `04` | 00:39:00 | 240 | weight | [blue](blue/) |
| `05` | 00:49:00 | 264 | veil | [blue](blue/) |
| `06` | 01:00:00 | 264 | touch | [dark](dark/) |
| `07` | 01:11:00 | 216 | scent | [dark](dark/) → [pressure](pressure/) |
| `08` | 01:20:00 | 216 | mouth | [dark](dark/) |
| `09` | 01:29:00 | 192 | pulse | [dark](dark/) |
| `10` | 01:37:00 | 312 | winter | [dark](dark/) → [pressure](pressure/) |
| `11` | 01:50:00 | 240 | vault | [dark](dark/) → [pressure](pressure/) |
| `12` | 02:00:00 | 240 | bloom | [gill](gill/) |
| `13` | 02:10:00 | 288 | breathe | [gill](gill/) |
| `14` | 02:22:00 | 216 | drift | [gill](gill/) |
| `15` | 02:31:00 | 240 | parish | [dark](dark/) |
| `16` | 02:41:00 | 240 | city | [dark](dark/) |
| `17` | 02:51:00 | 408 | breath | [blue](blue/) |
| `18` | 03:08:00 | 192 | last | [pressure](pressure/) |
