# The Trespasser

[Night Shift](../README.md#the-films) · 16 · 1:24 · 1998 × 1080 · 21 shots · fourth cut

An officer gets sent up to the roof of the World Trade Center. He has a report to write.

[![A wire walker crosses between two towers high above the city.](frame.jpg)](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/16-the-trespasser.mp4)

[Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/16-the-trespasser.mp4) · [Edit](cut.json) · [Score](dub/render.cpp) · [MIT](../LICENSE)

The view down the wire shares the screen with a police report. Look at the [officer’s hand](gazette/lean.h), the [typewriter keys](report/keys.csv) and the matching [sound cues](dub/type-cues.csv).

## Render this moment

The still is frame 1,129 of the finished film, frame 1 of shot `16`. Run these commands from [the Night Shift directory](../). The first saves a PNG. The second renders the shot with sound.

```sh
python3 tools/studio.py 16 --preview 16 --frame 1
python3 tools/studio.py 16 --preview 16
```

[Requirements and full render](../BUILD.md) · [Camera](gazette/)

## Shot list

Starts are minutes, seconds and frames at 24 fps. Use the ID exactly as shown with `--preview`.

| ID | Start | Frames | Action | Source |
| --- | --- | ---: | --- | --- |
| `01` | 00:00:00 | 156 | address | [report](report/) |
| `02` | 00:06:12 | 108 | shoes | [gazette](gazette/) |
| `03` | 00:11:00 | 168 | reveal | [gazette](gazette/) |
| `04` | 00:18:00 | 84 | order | [report](report/) |
| `05` | 00:21:12 | 108 | beckon | [beat](beat/) |
| `06` | 00:26:00 | 168 | reach | [beat](beat/) |
| `07` | 00:33:00 | 96 | return | [beat](beat/) |
| `08` | 00:37:00 | 48 | one | [report](report/) |
| `09` | 00:39:00 | 48 | pass2 | [gazette](gazette/) → [report](report/) |
| `10` | 00:41:00 | 24 | three | [report](report/) |
| `11` | 00:42:00 | 36 | pass3 | [gazette](gazette/) → [report](report/) |
| `12` | 00:43:12 | 12 | four | [report](report/) |
| `13` | 00:44:00 | 24 | pass4 | [gazette](gazette/) → [report](report/) |
| `14` | 00:45:00 | 24 | pass5 | [gazette](gazette/) → [report](report/) |
| `15` | 00:46:00 | 24 | pass6 | [gazette](gazette/) → [report](report/) |
| `16` | 00:47:00 | 24 | pass7 | [gazette](gazette/) → [report](report/) |
| `17` | 00:48:00 | 108 | hush | [beat](beat/) → [report](report/) |
| `18` | 00:52:12 | 72 | quiet | [report](report/) |
| `19` | 00:55:12 | 288 | bow | [gazette](gazette/) |
| `20` | 01:07:12 | 180 | correction | [report](report/) |
| `21` | 01:15:00 | 216 | air | [beat](beat/) → [report](report/) |
