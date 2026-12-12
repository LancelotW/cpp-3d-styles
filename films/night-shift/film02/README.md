# Automatic

[Night Shift](../README.md#the-films) · 02 · 1:57 · 1998 × 1080 · 24 shots · fourth cut

A spotless hotel by the park has two new labour-saving devices. They disagree.

[![A red floor polisher faces a hotel lobby carpeted with autumn leaves.](frame.jpg)](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/02-automatic.mp4)

[Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/02-automatic.mp4) · [Edit](cut.json) · [Score](pulse/render.cpp) · [MIT](../LICENSE)

Watch where the polisher points its lamp. The [amber lens](effort/polisher_signal.h) and the [last attempt to catch a leaf](effort/last_try.h) give it a way to show what it wants. The [mechanical sounds](pulse/mechanical.hpp) follow the action.

## Render this moment

The still is frame 1,456 of the finished film, frame 28 of shot `09b`. Run these commands from [the Night Shift directory](../). The first saves a PNG. The second renders the shot with sound.

```sh
python3 tools/studio.py 02 --preview 09b --frame 28
python3 tools/studio.py 02 --preview 09b
```

[Requirements and full render](../BUILD.md) · [Camera](effort/)

## Shot list

Starts are minutes, seconds and frames at 24 fps. Use the ID exactly as shown with `--preview`.

| ID | Start | Frames | Action | Source |
| --- | --- | ---: | --- | --- |
| `01` | 00:00:00 | 168 | polish | [lobby](lobby/) |
| `02` | 00:07:00 | 144 | visitor | [lobby](lobby/) |
| `03` | 00:13:00 | 96 | notice | [lobby](lobby/) |
| `04` | 00:17:00 | 240 | catch | [lobby](lobby/) |
| `05` | 00:27:00 | 168 | collect | [lobby](lobby/) |
| `06` | 00:34:00 | 168 | again | [lobby](lobby/) |
| `07` | 00:41:00 | 144 | reach | [lobby](lobby/) |
| `08` | 00:47:00 | 216 | gust | [lobby](lobby/) |
| `09` | 00:56:00 | 30 | resign | [lobby](lobby/) |
| `09a` | 00:57:06 | 54 | cough | [effort](effort/) |
| `09b` | 00:59:12 | 96 | attack | [effort](effort/) |
| `09c` | 01:03:12 | 48 | one | [effort](effort/) |
| `09d` | 01:05:12 | 42 | dismay | [effort](effort/) |
| `09e` | 01:07:06 | 114 | resign | [effort](effort/) |
| `10` | 01:12:00 | 144 | escape | [lobby](lobby/) |
| `11` | 01:18:00 | 120 | passenger | [lobby](lobby/) |
| `11s0` | 01:23:00 | 96 | glint | [sun](sun/) |
| `11s1` | 01:27:00 | 72 | purpose | [sun](sun/) |
| `11s2` | 01:30:00 | 72 | start | [sun](sun/) |
| `11s3` | 01:33:00 | 120 | overtime | [sun](sun/) |
| `11b` | 01:38:00 | 96 | place | [tessera](tessera/) |
| `11c` | 01:42:00 | 168 | carpet | [tessera](tessera/) |
| `11d` | 01:49:00 | 120 | inspection | [tessera](tessera/) |
| `12` | 01:54:00 | 72 | title | [card](card/) |
