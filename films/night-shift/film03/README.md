# Second Impression

[Night Shift](../README.md#the-films) · 03 · 1:52 · 1920 × 1280 · 15 shots · fourth cut

A loose handle, a ruined print and an unexpected companion for a crane.

[![Two white cranes raise their wings against a low red sun.](frame.jpg)](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/03-second-impression.mp4)

[Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/03-second-impression.mp4) · [Edit](cut.json) · [Score](breath/render.cpp) · [MIT](../LICENSE)

The original crane stays still for the first 57 frames of the reply shot. Its smaller companion calls first. Trace the [first movement](awake/crane_act.h), the [dance](print/crane_dance.h) and the [two voices](breath/voices.hpp).

## Render this moment

The still is frame 1,558 of the finished film, frame 214 of shot `09`. Run these commands from [the Night Shift directory](../). The first saves a PNG. The second renders the shot with sound.

```sh
python3 tools/studio.py 03 --preview 09 --frame 214
python3 tools/studio.py 03 --preview 09
```

[Requirements and full render](../BUILD.md) · [Camera](print/)

## Shot list

Starts are minutes, seconds and frames at 24 fps. Use the ID exactly as shown with `--preview`.

| ID | Start | Frames | Action | Source |
| --- | --- | ---: | --- | --- |
| `01` | 00:00:00 | 168 | edition | [room](room/) |
| `02` | 00:07:00 | 120 | reject | [studio](studio/) |
| `04` | 00:12:00 | 384 | regret | [regret](regret/) |
| `05` | 00:28:00 | 144 | tension | [studio](studio/) |
| `06` | 00:34:00 | 168 | stain | [awake](awake/) |
| `07` | 00:41:00 | 168 | answer | [awake](awake/) |
| `08` | 00:48:00 | 192 | invitation | [print](print/) |
| `09` | 00:56:00 | 288 | dance | [print](print/) |
| `10` | 01:08:00 | 216 | air | [print](print/) |
| `11` | 01:17:00 | 168 | settle | [print](print/) |
| `12` | 01:24:00 | 168 | spare | [studio](studio/) |
| `13` | 01:31:00 | 120 | sign | [studio](studio/) |
| `14` | 01:36:00 | 144 | encore | [studio](studio/) |
| `15` | 01:42:00 | 144 | line | [room](room/) |
| `16` | 01:48:00 | 96 | title | [print](print/) |
