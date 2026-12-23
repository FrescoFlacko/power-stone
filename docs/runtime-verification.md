# Runtime verification: retail, rebuilt and `+0x20`-shifted disc in Flycast v2.7

Power Stone (USA), commit `92d43ccbf22e84b418bfb9790e83721b39dc27c1`. Run on 2026-12-22.

**Result:** the build relocated by `+0x20` boots and plays in Flycast v2.7: Capcom logo, attract intro, title, mode menu,
arcade opening, character select, stage select and 90 seconds of live combat, plus the options, save/load and
collections screens. Its telemetry and screenshots are identical to those of the retail disc under the same
script, apart from the two code pointers that the shift moves on purpose. No crash, stall or visual
difference was seen.

Scope: this checks the matching build (`build/out.bin`, byte-identical to `1ST_READ.BIN`) and its `+0x20` relocation
(`make shift-disc`, [shift-relocatability.md](shift-relocatability.md)). It ran in an emulator with the high-level (HLE) BIOS, not on
a Dreamcast.

## 1. Images

| Disc | Executable | SHA-256 of the executable |
|---|---|---|
| Retail | `1ST_READ.BIN` | `66003bf4aa549c8b78692080b46ffa1446432762609da9bc8c323633079546a5` |
| Rebuilt | `build/out.bin` | `66003bf4aa549c8b78692080b46ffa1446432762609da9bc8c323633079546a5` |
| Shifted | `build/shift/shifted_boot.bin` | `3ff31ec2571baa2baaa92afaaf7fed7e2fdde0e3077380e4ac0ce028322804b0` |

The rebuilt executable equals the retail one, so the rebuilt disc is the retail disc, sector for sector (the
data tracks have the same SHA-256). Its runs therefore repeat the retail runs and show that the script is
deterministic; they are not independent evidence.

## 2. Runs

`tools/9-runtime/flycast_verify.py` starts each disc cold in its own Flycast folder, plays it with scripted pad input
and logs 27 fields of game state once a second and at every state change.

| Scenario | Discs | V-blanks | Outcome |
|---|---|---:|---|
| `boot`: cold boot to the mode menu | retail, rebuilt, shifted | 2,082 | reached, 0 stalls |
| `battle`: arcade game, 90 s of combat | retail, rebuilt, shifted | 11,017 | 3 rounds started, the computer opponent won 2 by knock-out, 0 stalls |
| `menus`: options, save/load, collections | retail, shifted | 3,492 | all three entered and left, 0 stalls |
| `attract`: no input for 4 minutes | retail, shifted | 14,400 | attract loop ran on, 0 stalls |

Every check of every run passed: script finished, no Lua error, main loop never went back or stalled, both image
pointers moved by the same amount, full health seen at the start, real damage, both fighters moved, game objects
live, sound voices and commands active, no blank screenshot.

## 3. Comparison with the retail disc

`tools/9-runtime/compare_runs.py` compares two runs sample by sample. It takes each run's own shift off the two code
pointers and requires every other field to be equal as logged. Screenshots are compared pixel by pixel.

| Pair | Telemetry samples | Events | Screenshots |
|---|---:|---:|---:|
| `boot`, retail and shifted | 46 of 46 identical | 1 of 1 | 5 of 5 identical |
| `boot`, retail and rebuilt | 46 of 46 identical | 1 of 1 | 5 of 5 identical |
| `battle`, retail and shifted | 252 of 252 identical | 11 of 11 | 13 of 13 identical |
| `battle`, retail and rebuilt | 252 of 252 identical | 11 of 11 | 13 of 13 identical |
| `menus`, retail and shifted | 79 of 79 identical | 7 of 7 | 8 of 8 identical |
| `attract`, retail and shifted | 256 of 256 identical | 1 of 1 | 8 of 8 identical |

The fields include scene and step counters, main-loop and tick counters, health, fighter states, forms, stones,
positions, object lists, the sound queue and active voices. Equal positions and health through 90 seconds of combat
mean that the shifted game did not drift from the retail one.

The shift is really in effect: at run time the main loop is `0x0C0615D0` on the shifted disc and `0x0C0615B0` on the
retail one, and the object handler table holds `0x0C08C4EA` and `0x0C08C4CA`.

## 4. Screenshots of the shifted disc

Read from video memory by the script, in [`docs/images/runtime/`](images/runtime/).

| | | |
|---|---|---|
| ![Capcom logo](images/runtime/01_capcom_logo.png) | ![Attract intro](images/runtime/02_attract_intro.png) | ![Title](images/runtime/03_title.png) |
| ![Mode menu](images/runtime/04_mode_menu.png) | ![Arcade opening](images/runtime/05_arcade_opening.png) | ![Character select](images/runtime/06_character_select.png) |
| ![Stage select](images/runtime/07_stage_select.png) | ![Combat, 5 s](images/runtime/08_match_5s.png) | ![Combat, 15 s](images/runtime/09_match_15s.png) |
| ![Combat, 30 s](images/runtime/10_match_30s.png) | ![Combat, 60 s](images/runtime/11_match_60s.png) | ![Combat, 90 s](images/runtime/12_match_90s.png) |
| ![Game options](images/runtime/13_game_options.png) | ![Save and load](images/runtime/14_save_load.png) | ![Collections](images/runtime/15_collections.png) |

## 5. What was not checked

- **The Sega logo and licence screen.** The console's boot ROM draws them. The HLE BIOS skips them, so they appear on
  none of the three discs.
- Real Dreamcast hardware, or a real boot ROM in the emulator.
- Writing or loading a save: the save/load screen was opened, not used.
- Two-player versus games, the ending, other stages and characters than the ones the script met.
- Sound by ear: voices and commands were counted, no audio was recorded.
- Shifts other than `+0x20` at run time. `make shift` proves `+0x40` statically.

After the script ends, Flycast often stays open; the launcher then closes it. Every log was complete by then.

## 6. Repeat it

```sh
./build.sh
make shift-disc GDI="/path/to/Power Stone (USA).gdi"
python3 tools/9-runtime/flycast_verify.py --flycast "$FLYCAST_EXE" --gdi "build/disc-shifted/Power Stone (USA).gdi" \
    --out runs/shifted_battle --name battle --scenario battle --combat 90 --shots
python3 tools/9-runtime/compare_runs.py runs/retail_battle/battle.json runs/shifted_battle/battle.json
```

`docs/runtime-verification.json` binds this result to the two SHA-256 sums above. `tools/runtime_status.py` drops back to
`UNTESTED` as soon as a build no longer has them.
