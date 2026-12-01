## Context

Shadow the Hedgehog has two kinds of scene, and both skip on Start only
when the save has already seen them (addresses from `default.xbe`; the
study is in the private notes `notes/shadow-skip/`):

- **In-engine events** (`E0xxx`). The event manager at `0x541F20` holds the
  event player at `+0`. The player's update `sub_00228740` sets the skip
  request `player+0x34` when all of these hold:
  - the fade manager (`[0x5399B4]`) is idle (`+0x14 == 0`);
  - the pad edge word `[0x535698]` has Start (`0x400`);
  - the manager's firstTime byte `[0x541F28]` is 0;
  - the story's "may skip here" byte `[0x54DE01]` is set.
  With the request and the player running (`+0x28 == 5`), the stock code
  stops the voices, fades out and hands over to whatever follows.
  firstTime is set from the save's seen bits (`0x546ED4..`) as the event
  starts, and the bit is then written for this event.
- **Movies** (CRI Sofdec, `E1001.sfd` and the other films). The movie task's
  update `sub_00171770` reads Start and, when its own first-time field
  `+0x18` is 0, kills the player: `or byte [[0x541808]+0xC], 1`. The movie
  ends on the next Sofdec poll and the task moves on as it does at the
  film's end.

The mod only widens these gates. It never writes the seen bits: the game
writes them as the scene starts, so a skipped scene leaves the save as a
watched one does.

## Decisions

### D1: Events by firstTime (path A), not by a forced request

Clearing `[0x541F28]` while an event player runs (`+0x28 == 5`) makes the game's own gate take
Start, with every other condition as stock: the story's `0x54DE01`, the
fade and the running state. A rebound control raises the same request
(`player+0x34 = 1`) only when those same conditions hold (`event_skippable`),
so a press of the rebound button skips exactly when Start would.

Rejected: writing the request on any press (path B). It would cut scenes
the story keeps from being skipped (`0x54DE01` clear), such as the ones
that set up a Hero/Dark choice, and could leave the next scene waiting on
state the skipped one never set.

### D2: Movies by the stock kill request, not a `+0x18` hook

The movie task lives on the heap and is reached only from its own update,
so clearing its first-time field would need a hook slot on
`sub_00171770` (a regen and a `game.toml [mods]` row). The Sofdec player is
at a fixed pointer, `[0x541808]`, and the task's own Start path is one bit
on it. The mod sets that bit on the press edge (Start or the control),
from the frame hook that runs after the pad update. The result is the
same as the stock skip of a seen movie: the task sees the player stop and
goes on as at the film's end. There is no hook, no generated-code change
and nothing to keep in step with the task's layout.

### D3: A BUTTON control and a port-0 watch (toolkit, mod API v11)

The control defaults to Start because that is the game's skip button.
An ACTION cannot default to Start: the pad map gives every source the
game reads to the game, and an action would steal it. A BUTTON control is
read through `control_value`, which until v10 answered only while the mod
held a capture of port 0, and a capture gives the title a neutral pad.

The toolkit's new `input_watch(mod, on)` lets a mod read port 0 without
taking it:

- While any mod watches and no capture holds port 0, `control_value`
  answers BUTTON and STICK controls from the title's own read of port 0.
  The title keeps its pad.
- A capture wins while it holds port 0.
- A record from before the watch started never reads: each watch from
  an empty mask starts a new epoch.
- The watch is dropped when the mod is turned off or fails.

The mod asks for the watch every frame while it is on, and does not cache
it. The toolkit drops the watch on the menu thread when the mod is turned
off, so an off-on toggle between two pad ticks (or during a load, with the
pad task stopped) would leave a cached "on" with no watch, and the rebound
control dead. The call is idempotent.

It is game-agnostic: any mod that follows a game button (a skip, a
photo key, a "hold to run" helper) can use it. Test:
`tests/input_actions` (`test_record_watch`). On a runtime before v11 the
mod still works with Start, which needs no watch, and a rebinding is
ignored.

### D4: The frame hook on the pad task

Shadow had no per-frame mod call. `src/recomp_manual.c` overrides the pad
task `sub_002A7CF0` (the generated body becomes `sub_002A7CF0_gen` through
`game.toml exclude_manual`) and calls `xbox_mod_frame()` after it. This
point runs once per frame, during movies and events too, on the guest
thread, after the edge word is written and before the event and movie
updates read it. A poke made there acts in the same frame.

### D5: The legend is the mod's status card

The legend text is `Press {ctl:skip} to skip`, set with `api->status`.
The toolkit's status panel draws it on the overlay's STATUS layer:

- at native display resolution, sized by `overlay.ui_scale`;
- on Metal and D3D11 alike;
- with the token expanded at each draw to the binding's glyph for the
  device in use, so it reads "Start" on a pad and the key on a keyboard.

The mod sets the text only while a skip would work (`event_skippable` or
`movie_skippable`) and clears it otherwise. The `legend` setting turns it
off. The panel hides itself while the menu is open.

### D6: No skip while the menu is open

`control_value` reads a bound key or mouse button straight from the host,
and the menu does not pause the game, so a key the menu also uses would
skip the scene under it. The mod drops the press edge while
`enhance_menu_is_open()`, and keeps following the held state, so a key
still down as the menu closes does not fire either. This sits in the mod,
not in `control_value`: `mod.c` does not depend on the menu today, and
every mod test that links it would need a menu stub; other mods may want
the raw read.

### D7: Movies are the story films only

Every `.sfd` on the disc is a story film at the root (`Op`, `E1001`,
`E4101`, `E4102`, `E4201`, `E5022`, `E5024`, `E8003`, `E8201`); no stage
folder has one, and in the Westopolis runs the mod saw a Sofdec player only
for `Op` and `E1001`, none during play (to flip 12025).
The stages' screens are textures, not Sofdec, so Start in a stage (the
pause) never meets a running Sofdec player. No further gate is needed.

## Risks

- **A rebound pad button is untested at runtime.** The mod reads the
  control from the toolkit's port-0 record, which `xbox_InputGetState`
  writes from the host pad. A `pad_script` press is applied later, to the
  USB report, so a scripted Back never reaches the mod: a Mac run with
  Back bound showed the legend with the Back glyph, but the scripted Back
  did not skip E1001. The record and watch are covered by
  `tests/input_actions` (`test_record_watch`). A real pad was not tried.
  A follow-up could have the pad script feed the record.

- A scene whose `0x54DE01` is clear stays unskippable, as stock. The log
  line `event NNNN (may skip G, first F)` names each event as it starts,
  so such a scene shows in a run's log.
- Skipping an event cuts its voice lines through the stock path, which
  stops them as it does for a seen event. **Untested at runtime**: the one
  real event skip ran silent (`SDL_AUDIODRIVER=dummy`, no WAV capture).
- **Events are untested in story order.** No in-engine event comes before
  the end of Westopolis, so the event path ran once, on an event started
  by hand: a throwaway build called the game's own start
  (`sub_00226B00(1101)`, `this = 0x541F20`) from the pad task, mid-stage,
  headless. There `0x54DE01` read 1, firstTime started at 1 and the mod
  cleared it, the legend condition held, Start skipped at the press (flip
  5100), and the player ended 252 flips later after the stock fade and
  handover. The stage kept running to the end of the run (flip 12025).
  Three windowed runs of the same injection stalled while loading the
  event's files. That is put down to the injection (a load started
  inside the pad task's call), not to the skip, but it is not proven.
  Still open: the gate values across the story, voice and music after a
  skip, theater playback, and a Hero/Dark choice scene (no soft-lock,
  same flags as watching).
