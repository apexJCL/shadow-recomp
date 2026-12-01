# Changelog

What changed for players in each release of the Shadow The Hedgehog static
recompilation, newest first, in the style of
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/). Releases are
tagged `vYEAR.MONTH.N`, with `-rc.N` for release candidates, and each
release's section (`## [YEAR.MONTH.N] - YYYY-MM-DD`, the tag without its
v) is its notes on the
[releases page](https://github.com/apexJCL/shadow-recomp/releases);
.github/workflows/release-wizard.yml stops when the tag has none.
No release contains game data: you build the game from your own disc.

## [Unreleased]

## [2026.12.0] - 2026-12-01

**Shadow The Hedgehog on Windows, Mac and Steam Deck: the first
release.** Build it from your own disc with the wizard, and play into
Westopolis on Windows, an Apple silicon Mac or the Steam Deck (a native
Linux build, no Proton).

- **Plays on Windows, macOS and the Steam Deck.** The intro movie, the
  menus and Westopolis, the first stage, run under control, with
  Direct3D 11 on Windows, Metal on the Mac and DXVK on the Deck and
  Linux. The wizard builds a Windows setup program or a Mac app.
- **Movies follow the Movies setting.** With a wide aspect ratio, the
  Sega logo and the story scenes keep black bars, stretch to fit or crop
  to fill, as Render > Movies says.
- **Clean effects and edges.** Fire and the beam effects draw without
  hard boxes round them, and a wide picture has no white side bars or
  white line at its edges.
- **Skip cutscenes (optional).** A new mod on the menu's Mods page, off
  by default: Start (or a button you bind) skips the story films and the
  in-engine story scenes. Your save's seen-scene marks are never written.
- **The toolkit's menu and enhancements:** render scale up to 4x,
  widescreen, anisotropic filtering, CRT and FSR shaders, all from the
  in-game menu (F10).

Known issues: only the first stage has been played; the sound has not been
checked through the game yet. Skipping in-engine story scenes is only
lightly tested, and a rebound skip button is untested.

### For developers

- **Pins:** xboxrecomp-cli v0.24.0 and toolkit blinx2-v0.17.0 (mod API
  v11, which the skip-cutscene mod needs for `input_watch`).
