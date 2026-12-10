# Shadow the Hedgehog

<!-- xbr:badges -->
[![Release](https://img.shields.io/github/v/release/apexJCL/shadow-recomp)](https://github.com/apexJCL/shadow-recomp/releases/latest) ![Windows](https://img.shields.io/badge/Windows-x64-0078D6) ![macOS](https://img.shields.io/badge/macOS-Apple%20silicon-000000?logo=apple) ![Linux](https://img.shields.io/badge/Linux-x64-FCC624?logo=linux&logoColor=black) ![Steam Deck](https://img.shields.io/badge/Steam%20Deck-native-1A9FFF?logo=steamdeck)
<!-- /xbr:badges -->

![Shadow drops down a Westopolis tower at the start of the first stage, at render scale 3 on Windows (D3D11)](docs/images/hero.png)

A static recompilation of Sega's 2005 Xbox game *Shadow the Hedgehog*: the
game's own code, turned into a native program for Windows, an Apple
silicon Mac, Linux and the Steam Deck, built from your own disc, with no
disc in a drive once it is built. It is early: the intro, the menus and
Westopolis, the first stage, play, and nobody has finished the game on the
port yet ([Status](#status)).

## Highlights

- **Skip cutscenes:** an optional mod, off by default. Start (or a button
  you bind) skips the story films and the in-engine story scenes, and your
  save's seen-scene marks are never written.
- **Widescreen movies your way:** with a wide aspect ratio, the Sega logo
  and the story scenes keep black bars, stretch to fit or crop to fill.
- **Clean effects and edges:** fire and the beam effects draw without hard
  boxes round them, and a wide picture has no white bars at its edges.
- **Native on three systems:** Direct3D 11 on Windows, Metal on the Mac,
  and a native Linux build with DXVK on the Steam Deck and Linux PCs (no
  Proton).
- **Render scale with no fixed top:** the 3D drawn at any multiple of the
  Xbox's resolution your GPU can draw, picked in the wizard or changed
  while you play.
- **Widescreen (Hor+):** 16:9, 16:10 or 21:9 show more at the sides
  instead of stretching the picture.
- **Sharper textures and a clean upscale:** anisotropic filtering up to
  16x, a choice of scaling filter, and 2D art kept on the Xbox's pixel grid
  so menus and the HUD show no seams.
- **CRT and FSR shaders:** an old TV's scanlines and shadow mask, or AMD's
  upscaler, tuned and saved as profiles of your own.
- **An in-game menu (F10):** an icon rail with a help pane beside it,
  driven by the pad, over the running game: render, shaders, audio, mods,
  stats, controls, saves and files.
- **Gamepads:** an Xbox pad on Windows; Xbox, PlayStation or any pad SDL
  knows on the Mac and Linux.

![Sonic and Shadow in Westopolis at render scale 1, as on the Xbox, and at render scale 3: smoother edges on Sonic, the rings and the road markings](docs/images/pair-scale.png)

## Get started

You need your own copy of the game: there is no game data or game code in
this repository or its releases.

The Steam Deck and Linux build is made by hand for now
([below](#by-hand)).

<!-- xbr:readme:download -->
> [!TIP]
> **Get the builder:** download the wizard for your computer from the
> [latest release](https://github.com/apexJCL/shadow-recomp/releases/latest),
> point it at your own disc image, and it builds and installs the game for you.
>
> | Your computer | Download |
> |---|---|
> | Windows 10 or 11 (x86-64) | `shadow-wizard-<version>-windows-x64.zip` |
> | Mac (Apple silicon) | `shadow-wizard-<version>-macos-arm64.zip` |
<!-- /xbr:readme:download -->

<!-- xbr:readme:release -->
> [!IMPORTANT]
> **Supported game version.** This port is built for one release of
> Shadow the Hedgehog only:
>
> | | |
> |---|---|
> | Title | Shadow The Hedgehog |
> | Title ID | `0x53450086` |
> | Region | NTSC-U |
> | Version | 9 |
> | `default.xbe` sha256 | `5b16d285d60542d70f9a1e7dc1590aed4d81a4cb87f920e17a5f10b67c07b42c` |
>
> The wizard checks your copy on its Dump page before it builds; by hand,
> `./shadow fingerprint /path/to/your/disc.iso` says the same. Another
> region or version is **not supported**: it warns "another release", and
> the game may crash or misbehave. A modded copy warns too.
<!-- /xbr:readme:release -->

## How the builder works

<!-- xbr:readme:wizard -->
- Checks your computer and fetches the build tools it needs, each download
  checked against a known checksum. It sends nothing of yours.
- Checks your disc image or game folder, and says before building when it
  is another release or a modded copy.
- Builds an installer for this computer, or for another one: a Windows setup
  program or a Mac app (`.dmg`).
- Lets you pick the basic options before building:
  - Render scale
  - Start fullscreen
- Makes small updates for a device that already has a build, and reuses
  most of the work when you build again.
<!-- /xbr:readme:wizard -->

The Steam Deck and Linux build is not in the wizard yet: make it by hand
(below) with `./shadow package linux`, on a Linux PC or a Mac, and copy
the `.tar` it writes to the Deck.

### By hand

The wizard runs the same commands you can run yourself in a clone of this
repository, with your disc image beside it:

```sh
./shadow import /path/to/your/disc.iso
./shadow setup                       # the build tools, once
./shadow package windows             # or macos, or linux for the Deck
```

On Windows the commands are `shadow.cmd ...`. Each one prints what it
needs when something is missing; `./shadow doctor` checks the whole
setup.

## Status

**Released and playable.** The intro movie, the menus and Westopolis, the
first stage, play under control on all three systems below, and the
wizard builds the game for Windows and the Mac. Nobody has played the
whole game through on the port yet: if a later stage stops,
[report it](#report-a-bug).

| You play on | Graphics | State |
|---|---|---|
| Windows 10 or 11 | Direct3D 11 | Playable: the intro, the menus and Westopolis. The reference the other two are checked against. |
| Mac (Apple silicon) | Metal | Playable: the intro, the menus and Westopolis. |
| Steam Deck, Linux PC (native) | Direct3D 11 (DXVK, Vulkan) | Playable into Westopolis; tested less than the other two. A Linux program: no Proton. Built by hand, not in the wizard yet. |

Known issues:

- Only the first stage has been played; later stages may stop on code the
  port has not met yet.
- The sound has not been checked through the game yet.
- Play with a controller: the keyboard is not set up for play.

## Features in detail

![The title screen](docs/images/title.png)

![Sonic meets Shadow in the streets of Westopolis](docs/images/stage.png)

### The in-game menu

F10 on the keyboard (Guide+A, or Back+L3 held on a pad) opens a menu over
the game while it keeps running. Its sections sit on an icon rail with a
help pane beside them: Render (scale, aspect, filtering, movies), Shaders,
Audio (volume), Mods, Stats, Controls, Saves and Files. The pad drives it
all: LT and RT page between sections, the right stick scrolls the help,
and Start closes it. Most settings apply at once; Save keeps what you
changed, and resetting settings on the Files page asks first.

<!-- TODO(screenshot): the menu's Render page over the game -->
> *Screenshot to come: the in-game menu.*

### Mods and enhancements

Skip cutscenes is this game's own mod; the rest come with the toolkit.
Every one is at the Xbox's setting unless the table says otherwise. Open the
in-game menu, go to the page in the table and change the option; most
apply at once, and Save keeps them for the next start. The wizard also
asks for the render scale before it builds.

| Mod | Menu page | What it does | Default |
|---|---|---|---|
| **Render scale** | Render | Draws the 3D at a whole multiple of the Xbox's resolution, with no fixed top: sharper, slower. | 1 |
| **Aspect ratio** | Render | Widescreen: 16:9, 16:10 or 21:9 show more at the sides instead of stretching the picture (from the next start). | 4:3 |
| **Movies** | Render | With a wide aspect ratio, what the full-screen movies do: black bars at the sides, stretched to fit, or cropped to fill, the Sega logo and the story scenes included. | black |
| **Anisotropic filtering** | Render | Sharper floors and walls seen at a slant: 2, 4, 8 or 16. | 0 |
| **Overscan crop** | Render | Crops the border an old TV hid, and zooms the rest (4:3 only). | 0 |
| **2D on guest grid** | Render | Keeps 2D art on the Xbox's pixel grid at render scale 2 and up, so tiled menus and HUD show no seams. | off |
| **Scaling filter** | Render | How the picture is stretched to the window: nearest is crisp, linear smooth, integer whole multiples only. | nearest |
| **Profile** | Shaders | A shader over the picture: a CRT look for an old TV's scanlines, or FSR to upscale. | Off |
| **Skip cutscenes** | Mods | Start (or a button you bind) skips the story films and the in-engine story scenes; your save's seen-scene marks are never written. | off |

#### Render scale

Render scale 3 draws the 3D at three times the Xbox's resolution (the
comparison under [Highlights](#highlights)); the wizard asks for it, and
Render > Render scale changes it while you play.

#### Aspect ratio

Render > Aspect ratio > 16:9 keeps the game's height of view and shows
more at the sides (Hor+). It takes effect at the next start.

<!-- TODO(screenshot): Render > Aspect ratio, 4:3 and 16:9, the same moment -->
> *Screenshot to come: 4:3 and 16:9 at the same moment.*

#### Movies

No picture of its own. The game's movies are 4:3; with a wide aspect
ratio they keep black bars at the sides, or fit stretches them and fill
crops their top and bottom to fill the screen.

#### Anisotropic filtering

Render > Anisotropic filtering > 16 keeps a texture sharp where it runs
away from the camera, as a road does.

<!-- TODO(screenshot): Render > Anisotropic filtering, 0 and 16 -->
> *Screenshot to come: anisotropic filtering 0 and 16.*

#### Overscan crop

A still shows only a zoom. Its origin: a TV of the time hid a band around
the picture, so console games kept their HUD away from the border.
Overscan crop cuts that band and fills the window with the rest. It works
at 4:3 only.

#### 2D on guest grid

Above render scale 1 the 3D gets sharper, but 2D art made of tiles (menus,
the HUD, fonts) can show thin seams where the tiles meet. This keeps 2D on
the Xbox's own pixel grid, as at scale 1: no seams, blockier 2D art.

#### Scaling filter

The Xbox drew for a TV; a window is larger, so the picture is stretched to
fit. Nearest keeps every pixel sharp, linear blends them for a softer
picture, and integer scales by whole multiples only, with a border.

#### Skip cutscenes

Mods > Skip cutscenes turns it on; then Start, or a button you bind,
skips a story film or an in-engine story scene. A skipped scene's
seen-scene mark is never written to your save. Skipping in-engine scenes
is only lightly tested, and a rebound skip button is untested.

#### Profile

Shaders > Profile > crt-lottes draws the picture like an old TV, with
scanlines and a shadow mask; fsr is AMD's upscaler instead. The Shaders
page tunes each one, and saves a chain of them as a profile of your own.

<!-- TODO(screenshot): Shaders > Profile, Off and crt-lottes -->
> *Screenshot to come: no shader and crt-lottes.*

## Build requirements and common gotchas

- About 15 GB free for the build, plus room for the installer.
- To build: a Windows 10 or 11 PC or an Apple silicon Mac, or a Linux PC
  for the Linux build.
- The Steam Deck and Linux build (`./shadow package linux`) needs Docker on
  its first build, which makes the Linux libraries it builds against.
  Build it on a Linux PC or a Mac and copy the `.tar` to the Deck: stock
  SteamOS has no Docker.
- To play: Windows 10 or 11, an Apple silicon Mac, or a Steam Deck or
  Linux PC with Vulkan.
- An internet connection for the first build (the tools download once).
- Your copy is the supported version (the box above).
- A controller: an Xbox pad on Windows (others through Steam Input); Xbox,
  PlayStation or any pad SDL knows on Mac and Linux.

The failures players hit most:

- **"Another release":** your disc is another region or revision than the
  NTSC-U, version 9 one. The build may stop at the very end, or the game
  misbehave; only the supported release is.
- **Windows: SmartScreen says it protected your PC:** the wizard and the
  setup program are not signed. Click More info, then Run anyway.
- **Mac: "the app is damaged" or cannot be opened:** that is Gatekeeper.
  Right-click the app and pick Open, once.
- **Steam Deck: the game does not show in the library:** Steam was not open
  during the install. Run `./install.sh --steam` in the unpacked bundle
  again with Steam open, or add
  `~/Games/ShadowTheHedgehog-linux/ShadowTheHedgehog` as a non-Steam game.
- **The game starts but nothing moves:** plug in or pair a controller
  before starting the game; the first one is player 1.

## Report a bug

[Open a bug report](https://github.com/apexJCL/shadow-recomp/issues/new?template=bug_report.yml):
the form asks for what I need (your game version, the build version, where
you play, your settings and the logs). Never attach game files, a disc
image, a save or a built bundle. Problems with the wizard or the
`./shadow` commands themselves go to
[xboxrecomp-cli's issues](https://github.com/apexJCL/xboxrecomp-cli/issues).

## More documentation

| Document | For |
|---|---|
| [CHANGELOG.md](CHANGELOG.md) | what each release changed |
| [docs/env.md](docs/env.md) | the launcher settings (`config/launch.env`) for testing and bug hunts |
| [xboxrecomp-cli](https://github.com/apexJCL/xboxrecomp-cli) | the `./shadow` commands, the wizard, and how the recompiler works |

## Legal

This repository contains **no game data and no game code**: no game files,
assets or saves, and no lifted (recompiled) game code. `src/recomp/gen/` is
generated on your machine by the pipeline and is never committed.

To build it you need your own legally obtained copy of Shadow The
Hedgehog. The game and its assets belong to their respective owners; this
project is not affiliated with them. A bundle made by `shadow package`
contains your copy of the game and code generated from it: it is for your
own machines only, and is not yours to redistribute.

### License and credits

MIT, see [LICENSE](LICENSE). Parts of `src/main.c`, `src/recomp_manual.c`
and `CMakeLists.txt` started from xboxrecomp's MIT-licensed new-game
templates; the license file carries that notice too. The toolkit that the
build links in statically carries LGPL-2.1 APU code extracted from xemu: if
you distribute a built binary, read [NOTICE](NOTICE) first.

Built on [xboxrecomp](https://github.com/sp00nznet/xboxrecomp) by sp00nz.
