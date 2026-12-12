# Right of Way

[Night Shift](../README.md#the-films) · 10 · 1:42 · 2112 × 880 · 29 shots · third cut

Two rivals on a wet mountain pass. One of them sees something the other can’t.

[![Red tail lights streak across the wet road behind two sports cars.](frame.jpg)](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/10-right-of-way.mp4)

[Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/10-right-of-way.mp4) · [Edit](cut.json) · [Score](dub/render.cpp) · [MIT](../LICENSE)

The spray is hiding something from one driver. Start with the [wet road](pass/water/spray.hpp), follow the [choice of line](intercept/choice.hpp), then listen to how the [engine notes](dub/engines.hpp) change with the camera.

## Render this moment

The still is frame 6 of the finished film, frame 6 of shot `01`. Run these commands from [the Night Shift directory](../). The first saves a PNG. The second renders the shot with sound.

```sh
python3 tools/studio.py 10 --preview 01 --frame 6
python3 tools/studio.py 10 --preview 01
```

[Requirements and full render](../BUILD.md) · [Camera](pass/)

## Shot list

Starts are minutes, seconds and frames at 24 fps. Use the ID exactly as shown with `--preview`.

| ID | Start | Frames | Action | Source |
| --- | --- | ---: | --- | --- |
| `01` | 00:00:00 | 144 | pursuit | [pass](pass/) |
| `02` | 00:06:00 | 120 | bridges | [pass](pass/) |
| `03` | 00:11:00 | 72 | rubber | [pass](pass/) |
| `04` | 00:14:00 | 144 | pines | [pass](pass/) |
| `05` | 00:20:00 | 120 | boxing | [pass](pass/) |
| `06` | 00:25:00 | 72 | breath | [pass](pass/) |
| `07` | 00:28:00 | 168 | bend | [pass](pass/) |
| `08` | 00:35:00 | 96 | slit | [pass](pass/) |
| `09` | 00:39:00 | 72 | door | [pass](pass/) |
| `10` | 00:42:00 | 48 | inches | [pass](pass/) |
| `11` | 00:44:00 | 144 | outside | [pass](pass/) |
| `B01` | 00:50:00 | 24 | prize | [intercept](intercept/) |
| `B02` | 00:51:00 | 24 | discover | [intercept](intercept/) |
| `B03` | 00:52:00 | 30 | pin | [intercept](intercept/) |
| `B04` | 00:53:06 | 18 | warn | [intercept](intercept/) |
| `B05` | 00:54:00 | 24 | blind | [intercept](intercept/) |
| `B06` | 00:55:00 | 24 | glass | [intercept](intercept/) |
| `B07` | 00:56:00 | 18 | target | [intercept](intercept/) |
| `B08` | 00:56:18 | 54 | barrage | [intercept](intercept/) |
| `B09` | 00:59:00 | 24 | doorway | [intercept](intercept/) |
| `B10` | 01:00:00 | 24 | broadside | [intercept](intercept/) |
| `B11` | 01:01:00 | 24 | space | [intercept](intercept/) |
| `B12` | 01:02:00 | 96 | shelter | [intercept](intercept/) |
| `B13` | 01:06:00 | 72 | reverse | [intercept](intercept/) |
| `B14` | 01:09:00 | 96 | jump | [intercept](intercept/) |
| `B15` | 01:13:00 | 120 | gate | [intercept](intercept/) |
| `B16` | 01:18:00 | 192 | pilgrims | [intercept](intercept/) |
| `B17` | 01:26:00 | 240 | goodnight | [intercept](intercept/) |
| `19` | 01:36:00 | 144 | last | [light](light/) |
