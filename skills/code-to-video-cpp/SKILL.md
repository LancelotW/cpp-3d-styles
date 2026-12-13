---
name: code-to-video-cpp
description: Find a C++ 3D Styles recipe or working example. Direct, animate, render and review original C++ films, including performance, camera, lighting, sound and shot revisions.
---

# Code to Video (C++)

## Find a look

Run `python3 <skill_dir>/scripts/styles.py` (where `<skill_dir>` is this skill's directory, or `python3 scripts/styles.py` from the skill folder) with one command below. Stop as soon as the request is answered. Leave the catalogue, viewer, media and other guides closed.

- **Number, exact name or viewer link** → `show 503` for one recipe. If the user pasted the recipe, use it directly.
- **Description** → `find "rain soaked neon reflections"` for up to three matches. Search for material, light or movement. Leave the new plot out of the query. Add `--simple` for restraint. Read just the chosen recipe with `show`.
- **Adapt it** → `code 503` identifies the entry points and what to keep or change. Use `extract 503 ./study` to create an editable copy in the user's current workspace. Stop there for a source handoff. When editing, inspect the indicated functions first.
- **See movement** → `sample 503 ./reference.mp4`. The full package has every clip. For alternatives, filters and builds, see [style commands](references/atlas.md).

Substitute the chosen ID. Carry the technique to the new subject. Preserve the user's story and timing.

## Make or revise a film

Follow the [production and independent review workflow](references/filmmaking.md). Start at the requested stage. Prove the hardest beat in motion, keep approved work intact and verify the final encode. Finished films require independent picture and sound review by a fresh reviewer subagent (`invoke_subagent`) inspecting the delivered encode directly with `view_file` (multimodal video/audio) and `ffprobe`. Report any unverified review.
