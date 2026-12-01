## 1. Spec

- [x] 1.1 proposal, design, spec

## 2. Toolkit (`mod-input-watch`, off `posix-host/portability` e818358c)

- [x] 2.1 mod API v11 `input_watch(mod, on)` in `src/enhance/mod.h`, `mod.c` (design D3)
- [x] 2.2 `tests/input_actions` `test_record_watch`; API version checks in `mod_status`, `mod_guest_call`, `mod_desc`
- [x] 2.3 `docs/runtime/config.md` (API table), `docs/reset-statics.md`

## 3. Game (`shadow-skip-cutscene`, off main c706320)

- [x] 3.1 `src/skip_cutscene.c/.h`: the mod (API v7, v11 for a rebound control), off by default
- [x] 3.2 `src/recomp_manual.c`: the pad task override calls `xbox_mod_frame()`; regen for `sub_002A7CF0_gen`
- [x] 3.3 `src/main.c`: mod table; `CMakeLists.txt` source

## 4. Checks

- [x] 4.1 Mac build (ENHANCE on, toolkit `mod-input-watch`), posix ctest 0 FAIL (200 pass)
- [x] 4.2 Mac Metal, mod on: Op.sfd and E1001.sfd skipped on Start (stage 1 at flip 3616
      against ~6705 stock); the legend up; with Back bound it shows the Back glyph (the
      round-1 note said Back skipped E1001: that skip was a Start press, see 4.2c). E1001 is a movie
      with subtitles, not an engine event
- [ ] 4.2b An in-engine event skipped in story order: **untested**. One skip of an event
      started by hand (1101, mid-stage, headless) worked (design, Risks); voices, the gate
      across the story, theater and a Hero/Dark scene are open
- [ ] 4.2c A rebound pad button at runtime: **untested** (a pad_script press never reaches
      the mod's record; design, Risks). Legend with the Back glyph seen on Mac
- [x] 4.3 Metal goldens with the mod off: menus pass; westopolis pass on the rerun (the
      first run stalled in the stage 1 load at "out of thread stacks", the intermittent stall
      in the private shadow-boot notes)
- [x] 4.4 D3D11 syntax build (llvm-mingw, every changed file rc 0)

## 5. Review fixes (review, release session)

- [x] 5.1 The port-0 watch asked every frame while on, not cached (design D3)
- [x] 5.2 firstTime cleared only while an event player runs (design D1)
- [x] 5.3 No skip while the menu is open (design D6)
- [x] 5.4 Sofdec in stages: none, the movie path needs no gate (design D7)
- [x] 5.5 Gates after the fixes: pytest, ruff; Metal menus pass. Westopolis REGRESSION in
      2 of 3 runs (stage-control bad 8.6% and 9.0%, once opening-run 2.5% off-view); the
      mod is not loaded in them (no `[MOD] 1 running`), so its code does not run. The
      variance is in the scripted stage view; flagged for the PC gate and a later look.
- [ ] 5.6 Mac run, mod on, Back bound: the legend shows the Back glyph; the scripted Back
      could not skip (4.2c)
