# Concerto for Cellophane

The picture master runs 1,380 frames at 24 fps. Sound starts at the first sample. The look at the royal box carries across the start of the shoe pivot. The musical assembly in `dub/edit.hpp` records the original sound edit. The current sound edit is in `silk/edit.hpp`.

| Screen time | Stage clock | Camera |
|---|---|---|
| 13.75–14.75 | 18–19 | The desk player looks up |
| 14.75–16.50 | 19–20.75 | The maestro realises where the sound is coming from |
| 16.50–17.75 | 20.75–22 | We see the royal box over his shoulder |
| 17.75–20.50 | 29.25–32 | He finishes the turn, points and opens his free hand |

The conductor’s own scene clock is continuous with the first, longer cut. Look in stage/maestro/pose.h for the movement and partitura.h for the phrases. The five beats in ACTING.md use that same clock.

## How the wrapper plays

At 6.58 seconds one crease goes over centre. Smaller creases follow it down the pleat. The fingers catch again at 7.13. The same motion becomes a solo at 28 seconds. The orchestra joins at 34. The larger packet has room for a moving pocket of air and loose crisps.

The gestures live in `silk/cellophane.hpp`. Each one excites a fresh piece of film in `silk/sheet.hpp`. From the built `silk` folder, run `./render --cues` for the screen times. To hear the wrapper, taps and packet alone, make a stereo WAV with the same 48 kHz clock.

```sh
SCORE_STEM=wrapper ./render 57.5 | ffmpeg -v error -f f32le -ar 48000 -ac 2 -i pipe:0 wrapper.wav
```

In shot 12 the wrapper flicks away on local frame 64. The sweet lands on 80 and taps again on 86. The hand at impact supplies the destination of the arc. The fingertip pattern and finger curl travel with the open hand into shot 14.
