# Fifty-Seventh

[Night Shift](../README.md#the-films) · 06 · 1:36 · 2000 × 1000 · 13 shots · fourth cut

Mexico City, 1968. The stadium empties. One man is still running.

[![Runner 36 passes a mural of orange, pink and blue curves.](frame.jpg)](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/06-fifty-seventh.mp4)

[Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/06-fifty-seventh.mp4) · [Edit](cut.json) · [Score](heart/render.cpp) · [MIT](../LICENSE)

Follow the [runner’s legs](stride/actor/legs.hpp) through a stride, then compare the [footfall chart](stride/actor/footfalls.csv) with the [sound of the steps](heart/footfalls.hpp). A separate [paper pass](paper/render.cpp) finishes the picture.

## Render this moment

The still is frame 973 of the finished film, frame 109 of shot `07`. Run these commands from [the Night Shift directory](../). The first saves a PNG. The second renders the shot with sound.

```sh
python3 tools/studio.py 06 --preview 07 --frame 109
python3 tools/studio.py 06 --preview 07
```

[Requirements and full render](../BUILD.md) · [Camera](stride/)

## Shot list

Starts are minutes, seconds and frames at 24 fps. Use the ID exactly as shown with `--preview`.

| ID | Start | Frames | Action | Source |
| --- | --- | ---: | --- | --- |
| `01` | 00:00:00 | 120 | full | [stadium](stadium/) → [paper](paper/) |
| `02` | 00:05:00 | 96 | event | [press](press/) → [paper](paper/) |
| `03` | 00:09:00 | 192 | leaving | [stadium](stadium/) → [paper](paper/) |
| `04` | 00:17:00 | 120 | hour | [press](press/) → [paper](paper/) |
| `05` | 00:22:00 | 192 | road | [stride](stride/) → [paper](paper/) |
| `06` | 00:30:00 | 144 | gauze | [stadium](stadium/) → [paper](paper/) |
| `07` | 00:36:00 | 168 | wall | [stride](stride/) → [paper](paper/) |
| `08` | 00:43:00 | 192 | climb | [stride](stride/) → [paper](paper/) |
| `09` | 00:51:00 | 168 | gate | [stride](stride/) → [paper](paper/) |
| `10` | 00:58:00 | 240 | far | [stride](stride/) → [paper](paper/) |
| `11` | 01:08:00 | 192 | lift | [stride](stride/) → [paper](paper/) |
| `12` | 01:16:00 | 216 | finish | [stride](stride/) → [paper](paper/) |
| `13` | 01:25:00 | 264 | order | [press](press/) → [paper](paper/) |
