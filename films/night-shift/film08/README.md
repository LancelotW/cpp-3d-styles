# Concerto for Cellophane

[Night Shift](../README.md#the-films) · 08 · 0:57.5 · 1800 × 1080 · 17 shots · fifth cut

The conductor of a very fine orchestra has an unexpected soloist in the royal box.

[![A conductor raises his baton and holds out an open hand.](frame.jpg)](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/08-concerto-for-cellophane.mp4)

[Download MP4](https://github.com/petergpt/cpp-3d-styles/releases/download/night-shift-v1.0.0/08-concerto-for-cellophane.mp4) · [Edit](cut.json) · [Score](silk/render.cpp) · [MIT](../LICENSE)

The conductor points at a seat, then opens his other hand. The reprimand becomes an invitation. Read [five decisions at the rostrum](ACTING.md) alongside the [gesture](stage/maestro/gesture.h). The [sound notes](CUT.md) show how to hear the wrapper on its own.

## Render this moment

The still is frame 603 of the finished film, frame 27 of shot `09`. Run these commands from [the Night Shift directory](../). The first saves a PNG. The second renders the shot with sound.

```sh
python3 tools/studio.py 08 --preview 09 --frame 27
python3 tools/studio.py 08 --preview 09
```

[Requirements and full render](../BUILD.md) · [Camera](stage/)

## Shot list

Starts are minutes, seconds and frames at 24 fps. Use the ID exactly as shown with `--preview`.

| ID | Start | Frames | Action | Source |
| --- | --- | ---: | --- | --- |
| `01` | 00:00:00 | 144 | overture | [stage](stage/) |
| `02` | 00:06:00 | 54 | offence | [spotlight](spotlight/) |
| `03` | 00:08:06 | 48 | ear | [stage](stage/) |
| `04` | 00:10:06 | 84 | chance | [spotlight](spotlight/) |
| `05` | 00:13:18 | 96 | volte | [queen](queen/) |
| `07` | 00:17:18 | 66 | decision | [stage](stage/) |
| `08` | 00:20:12 | 84 | who | [queen](queen/) |
| `09` | 00:24:00 | 96 | upbeat | [stage](stage/) |
| `100` | 00:28:00 | 78 | solo | [spotlight](spotlight/) |
| `101` | 00:31:06 | 30 | solo | [queen](queen/) |
| `102` | 00:32:12 | 36 | solo | [spotlight](spotlight/) |
| `11` | 00:34:00 | 96 | brio | [stage](stage/) |
| `12` | 00:38:00 | 120 | release | [spotlight](spotlight/) |
| `13` | 00:43:00 | 90 | curtain | [stage](stage/) |
| `14` | 00:46:18 | 90 | encore | [crisps](crisps/) |
| `15` | 00:50:12 | 72 | defeat | [stage](stage/) |
| `16` | 00:53:12 | 96 | title | [fin](fin/) |
