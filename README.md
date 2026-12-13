# Sparking! ZERO Thor Companion

A second-screen companion for **DRAGON BALL Sparking! ZERO** for [Peanuts Native](https://github.com/igawa6/peanuts-native) and [Eden Duo](https://github.com/igawa6/eden-duo), made for dual-screen Android handhelds such as the AYN Thor. Developed and played on an AYN Thor with Peanuts Native. The bottom screen becomes a live, touchable panel for the fight on the top screen.

This is an unofficial fan project. It is not affiliated with or endorsed by Bandai Namco, Spike Chunsoft, Bird Studio, Shueisha or Toei Animation. DRAGON BALL and Sparking! ZERO are trademarks of their owners.

## What it shows

- **HUD**: both fighters' health, Ki, Skill Count, Sparking! state, switch and transform readiness. While this tab is open, the game's own HUD on the top screen is hidden, so the fight has the whole screen.
- **Battle**: your Blasts, Ultimate, Skills, transformations and team switches as touch buttons, with their costs, what you still need, and which moves you can use right now.
- **Objectives**: Zen-Oh's Orders, counted live during real battles, plus the current Episode Battle's objectives and routes.
- **Stats**: this battle's numbers for your team and the opponent, and your all-time Battle Record.

Until your save has loaded, every tab shows one "Waiting for game data" screen.

## Screenshots

Top: the game. Bottom: the companion on the second screen.

<table><tr><td align="center"><img src="screenshots/hud.jpg" width="112" alt="HUD"><br>HUD</td><td align="center"><img src="screenshots/battle.jpg" width="112" alt="Battle"><br>Battle</td></tr></table>

<table><tr><td align="center"><img src="screenshots/objectives.jpg" width="112" alt="Objectives"><br>Objectives</td><td align="center"><img src="screenshots/stats.jpg" width="112" alt="Stats"><br>Stats</td></tr></table>

### Objectives: All orders or My fighters

During a battle, Objectives lists the Zen-Oh's Orders that can still move in it, closest to done first, counting this battle's progress live. Tap **My fighters** to keep only the orders for the fighters on your team (their proficiency and their own moves); **All orders** shows the rest again.

<table><tr><td align="center"><img src="screenshots/objectives.jpg" width="112" alt="All orders"><br>All orders</td><td align="center"><img src="screenshots/objectives-my-fighters.jpg" width="112" alt="My fighters"><br>My fighters</td></tr></table>

### Stats: Battle or Global

In a battle, Stats opens on **Battle**: this battle's numbers for your team (or one fighter, tap their card) against the opponent's. Tap **Global** for your all-time Battle Record. Outside a battle, Stats shows the Battle Record.

<table><tr><td align="center"><img src="screenshots/stats.jpg" width="112" alt="Battle"><br>Battle</td><td align="center"><img src="screenshots/stats-global.jpg" width="112" alt="Global"><br>Global</td></tr></table>

### Episode Battle

<table><tr><td align="center"><img src="screenshots/episode-objectives.jpg" width="112" alt="Battle objectives"><br>Battle objectives</td><td align="center"><img src="screenshots/episode-map-routes.jpg" width="112" alt="Routes on the map"><br>Routes on the map</td></tr></table>

On the Episode map, touch and hold an episode in Routes to open its details; tap anywhere to close them.

<table><tr><td align="center"><img src="screenshots/episode-details-battle.jpg" width="112" alt="Battle episode"><br>Battle episode</td><td align="center"><img src="screenshots/episode-details-story.jpg" width="112" alt="Story episode"><br>Story episode</td></tr></table>

## Requirements

- [Peanuts Native](https://github.com/igawa6/peanuts-native) or [Eden Duo](https://github.com/igawa6/eden-duo), current builds (companion package runtime 17 or newer). Both use the same companion format.
- An AYN Thor or another dual-screen Android handheld (Android arm64 module).
- Your own copy of DRAGON BALL Sparking! ZERO (title `010035F022078000`) with update **2.0.76** (executable build ID `68EDAFD68C7BC1A1AF50B82AAC838018`). Other game versions are not supported: the companion shows "Needs game update 2.0.76" and does nothing else.

## Install

1. Download `010035F022078000.dsmod.zip` from the Releases page and copy it to the device.
2. Install it:
   - **Peanuts Native:** Settings → Screens → Dual-screen companions → **Install from file**, then pick the `.dsmod.zip`.
   - **Eden Duo:** open the game's **Add-ons** menu and install the package.
3. Start the game. The companion appears on the second screen.

## How it works

- The package contains a layout and a native module, which carries the memory map for the supported game build. **It contains no game artwork, text, fonts or keys.**
- Every picture is drawn on your device by the module, from your own installed game: it reads the game's fonts, English text tables and a few UI textures from your game files at runtime, and follows drawing steps stored in the module.
- To read those files the module finds the game's own pak key in the running game's code. No key is stored in the package or in this repository.
- **This companion changes your game.** While the HUD tab is open in a battle, it hides the game's own HUD on the first screen by writing the visibility byte of each top-level HUD widget, and turns off the game's UI invalidation flag so that change is drawn. It puts both back when you leave the tab or the battle, or close the companion.
- The move buttons send the same controller inputs you would press. Nothing else is written, and your save is not changed. The companion is meant for offline play: don't use the move buttons in online matches.

## Building from source

The native module is in `module/`.

```sh
NDK=/path/to/android-ndk-r27c EDEN_SRC=/path/to/eden-duo sh module/build-android.sh
```

`EDEN_SRC` is an [Eden Duo](https://github.com/igawa6/eden-duo) source checkout (headers only). The result is `module/out/010035F022078000.so`. Package it with the files in `package/` using `tools/build_dualscreen_package.py` from [eden-duo-companions](https://github.com/igawa6/eden-duo-companions):

```sh
python build_dualscreen_package.py --package package --output out --title-id 010035F022078000 \
  --name "Sparking Zero Thor companion" --version 0.40.12 --min-runtime 17 \
  --module android-arm64-v8a=module/out/010035F022078000.so --build-id 68EDAFD68C7BC1A1AF50B82AAC83801800000000000000000000000000000000
```

### Regenerating the generated files

`package/dualscreen/manifest.json` and the generated headers in `module/` (`*_gen.h`) are built by the scripts in `companion/` and `tools/` from files extracted from **your own** copy of the game. None of those files are included here, and they must never be committed: the outputs refer to game text by table key and to textures by name only. [`tools/GENERATORS.md`](tools/GENERATORS.md) lists every input, the order to run the scripts in, and which file each one writes.

## License

GPL-3.0-or-later (see `LICENSE`). The module includes ooz, which is GPLv3-or-later. Third-party code and its licenses are listed in `THIRD_PARTY_NOTICES.md`.
