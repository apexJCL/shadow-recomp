## Why

Shadow the Hedgehog skips a movie or a story scene on Start, but only one
the save has already seen. On a first play, and on every new save, the
two-minute intro film and every story scene must be watched in full
(feasibility study in the private notes `notes/shadow-skip/`).
Players replaying the story on a new save, or testing a route, want them
skippable. It is an opt-in mod, off by default.

## What changes

- **The `skip_cutscene` mod** (`src/skip_cutscene.c`, mod API v7, v11 for a
  rebound skip). Off by default. On, it widens the game's own skip gates
  and nothing else:
  - In-engine events: it clears the event manager's firstTime byte
    (`0x541F28`) while a scene runs, so the game's own skip path
    (`sub_00228740`) takes Start. On the skip control's press it raises the
    same request (`player+0x34`) under the same conditions as the game.
  - Movies: on Start or the control's press while the Sofdec player runs
    (`[0x541808]`), it sets the player's kill bit
    (`or byte [[0x541808]+0xC], 1`), which is what the movie task does on
    Start for a seen movie.
- **Settings** (menu, Mods page): `mods.skip_cutscene.enable` (off|on),
  `movies`, `events` and `legend` (bools, default on).
- **Control:** "Skip cutscene", a BUTTON control, default the game's Start,
  rebindable on the Mods page.
- **Legend:** "Press <button> to skip" in the mod's status card while a
  skip would work, through the toolkit's status panel (`api->status`) and
  the `{ctl:skip}` glyph token: native display resolution, sized by
  `ui_scale`, drawn by the shared overlay on Metal and D3D11, naming the
  pad button or the key by the device in use.
- **Frame glue:** `src/recomp_manual.c` overrides the pad task
  `sub_002A7CF0` to call `xbox_mod_frame()` after the game's pad update.
  Shadow had no mod frame before.
- **Mod table:** `src/main.c` registers the mod before
  `xbox_enhance_init`.
- **Toolkit (`mod-input-watch`):** mod API v11 `input_watch(mod, on)`, so a
  mod can read a BUTTON control bound to a button the game also gets
  without taking port 0 (design D3).

## What stays

- Off (the default), the game is stock. The override calls the generated
  pad task first; `xbox_mod_frame` returns at once with every mod off.
  Goldens run with the mod off and are unchanged.
- The save's seen bits (`0x546ED4..`) are never written. The game sets a
  scene's bit when the scene starts, so a skipped scene leaves the same
  save as a watched one.
- The story's "may skip here" byte (`0x54DE01`) still gates events: where
  the game keeps a scene from being skipped, the mod does too.
- No hook slot, no game env key, no change to `golden.json`, the
  `[wizard]`, `[package]` or `[bench]` tables or `packaging/windows`.
