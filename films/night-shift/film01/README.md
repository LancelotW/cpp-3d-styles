# Borrowed Light

[Night Shift](../README.md#the-films) · 01 · 1:31 · 1920 × 960 · 16 shots · fourth cut

An air ambulance is still out over the water when a fishing island loses power.

[![A red and white air ambulance banks above the lights of a fishing village.](frame.jpg)](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/01-borrowed-light.mp4)

[Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/01-borrowed-light.mp4) · [Edit](cut.json) · [Score](fuse/render.cpp) · [MIT](../LICENSE)

Follow the helicopter from its [airframe](blackout/flight/airframe.h) to the [runway lights](blackout/field/). The island goes dark, but the pilot is still circling. Listen for the change from [open water](fuse/offshore.hpp) to [traffic](fuse/roads.hpp).

## Render this moment

The still is frame 53 of the finished film, frame 53 of shot `01`. Run these commands from [the Night Shift directory](../). The first saves a PNG. The second renders the shot with sound.

```sh
python3 tools/studio.py 01 --preview 01 --frame 53
python3 tools/studio.py 01 --preview 01
```

[Requirements and full render](../BUILD.md) · [Camera](blackout/)

## Shot list

Starts are minutes, seconds and frames at 24 fps. Use the ID exactly as shown with `--preview`.

| ID | Start | Frames | Action | Source |
| --- | --- | ---: | --- | --- |
| `01` | 00:00:00 | 168 | horizon | [blackout](blackout/) |
| `02` | 00:07:00 | 120 | normal | [blackout](blackout/) |
| `03` | 00:12:00 | 72 | filament | [beacon](beacon/) |
| `04` | 00:15:00 | 144 | abort | [blackout](blackout/) |
| `05` | 00:21:00 | 120 | outage | [blackout](blackout/) |
| `06` | 00:26:00 | 144 | follow | [blackout](blackout/) |
| `07` | 00:32:00 | 144 | lead | [blackout](blackout/) |
| `08` | 00:38:00 | 120 | circle | [blackout](blackout/) |
| `09` | 00:43:00 | 144 | stream | [blackout](blackout/) |
| `10` | 00:49:00 | 120 | radio | [nightcab](nightcab/) |
| `11` | 00:54:00 | 192 | runway | [blackout](blackout/) |
| `12` | 01:02:00 | 144 | inbound | [blackout](blackout/) |
| `13` | 01:08:00 | 192 | land | [blackout](blackout/) |
| `14` | 01:16:00 | 144 | answer | [blackout](blackout/) |
| `15` | 01:22:00 | 120 | wink | [blackout](blackout/) |
| `16` | 01:27:00 | 96 | title | [card](card/) |
