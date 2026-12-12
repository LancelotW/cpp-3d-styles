# Fetch

[Night Shift](../README.md#the-films) · 12 · 1:45.5 · 1920 × 1080 · 12 shots · sixth cut

The doors of the museum have shut for the night. Somebody’s about to let the dog out.

[![A black dog chases a red ball over the crest of a woodblock wave.](frame.jpg)](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/12-fetch.mp4)

[Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/12-fetch.mp4) · [Edit](cut.json) · [Score](hush/render.cpp) · [MIT](../LICENSE)

The dog plants a paw on the carpet while its back feet are still splashing in the painting. The [footfall table](sea/footfalls.hpp) keeps the animation, reflections and sound together. See [how the crossing works](passage/CROSSING.md) and [how the score follows the cut](hush/CUT.md).

## Render this moment

The still is frame 1,511 of the finished film, frame 131 of shot `06`. Run these commands from [the Night Shift directory](../). The first saves a PNG. The second renders the shot with sound.

```sh
python3 tools/studio.py 12 --preview 06 --frame 131
python3 tools/studio.py 12 --preview 06
```

[Requirements and full render](../BUILD.md) · [Camera](hound/)

## Shot list

Starts are minutes, seconds and frames at 24 fps. Use the ID exactly as shown with `--preview`.

| ID | Start | Frames | Action | Source |
| --- | --- | ---: | --- | --- |
| `01` | 00:00:00 | 37 | closing | [salon](salon/) |
| `01b` | 00:01:13 | 23 | closing | [salon](salon/) |
| `02` | 00:02:12 | 168 | freedom | [hound](hound/) |
| `03` | 00:09:12 | 384 | fray | [hound](hound/) |
| `04` | 00:25:12 | 384 | stairs | [hound](hound/) |
| `05` | 00:41:12 | 384 | axis | [hound](hound/) |
| `06` | 00:57:12 | 359 | wave | [hound](hound/) |
| `06b` | 01:12:11 | 121 | crossing | [passage](passage/) |
| `07` | 01:17:12 | 240 | return | [hound](hound/) |
| `08` | 01:27:12 | 144 | morning | [again](again/) |
| `09` | 01:33:12 | 192 | enough | [again](again/) |
| `10` | 01:41:12 | 96 | epilogue | [glass](glass/) |
