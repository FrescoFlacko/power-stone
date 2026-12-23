# Modding

This tree rebuilds Power Stone's `1ST_READ.BIN` byte for byte, so a mod starts from source that reproduces the retail game. Change the C, rebuild, put the executable on a copy of your disc and play it. [ENGINE.md](ENGINE.md) explains where things live.

You need your own disc as a `.gdi` with its track files, and a working matching build. [CONTRIBUTING.md](CONTRIBUTING.md#setting-up) covers that: `make` must print `MATCH`. Never share the disc's files or a modified executable. Share your source changes.

## Your first mod

An item that lies on the stage starts to blink after 300 frames without contact and disappears after 360. This makes it stay twice as long.

1. Open [`src/game/item/item_free_tick.c`](src/game/item/item_free_tick.c) and find `item_free_drop_idle`:

   ```c
   if (++p->count_a >= 300) {
       if (p->count_a > 360) {
   ```

   Change `300` to `600` and `360` to `720`. Leave the first line of the file alone: `/* @unit ... */` tells the build where the unit goes and how to compile it.

2. Build, and tell the build that a difference is expected:

   ```sh
   DC_EXPECT_CHANGES=1 bash build.sh
   ```

   It ends with `DIFFERS` instead of `MATCH`. Your game is `build/out.bin`.

3. Put it on a copy of your disc. The original is only read:

   ```sh
   python3 tools/8-build/disc_patch.py "path/to/your disc.gdi" build/disc-mod 1ST_READ.BIN=build/out.bin
   ```

4. Load the `.gdi` in `build/disc-mod/` in an emulator.

To go back, undo your change (`git checkout src/game/item/item_free_tick.c`) and run `make`, which must print `MATCH` again.

## What fits

Every unit sits at its retail address, and the units around it expect it there. So a change has to fit in the unit's address range, the one in its first line:

- **The size stays the same.** Another constant, comparison or branch usually compiles to the same number of bytes.
- **The code gets shorter.** The build fills the rest of the range.
- **The code gets longer.** The build stops with an error. Make room by simplifying other code in the same unit.

A constant can change the size too: values from -128 to 127 fit in the instruction, and larger ones need a word in the literal pool.

## Fighters

| What | Where | Value |
|---|---|---|
| Starting health | `pl_reset_for_new_round` in [`fighter_setup.c`](src/game/actor/fighter_setup.c) | 240, in three places. The health gauge is drawn for 240 |
| Stones at the start of a round | the same function | 1 (the last boss: 0) |
| Power after a change | `pl_set_power_form_on` in [`state_enter_17_to_23.c`](src/game/actor/state/state_enter_17_to_23.c) | 2,400 |
| Cost of a power attack | the character's `*_attacks.c`, such as [`ryoma_attacks.c`](src/game/actor/ryoma/ryoma_attacks.c) | 240 or 360 |
| Damage formula | `hit_calc_damage` in [`hit_damage_scale.c`](src/game/hit/hit_damage_scale.c) | See [ENGINE.md](ENGINE.md#hits-and-damage) |
| Damage taken, by character | `k_hit_char_attack_scale`, 11 floats in the order of the character ids | 1.0, 1.0, 1.05, 1.0, 0.8, 0.9, 1.05, 1.0, 0.8, 0.7, 0.5 |
| Damage by combo step | `k_hit_form_attack_scale`, 16 floats | 1.0 six times, then halved each step, last 0 |

Each character's moves are in their own folder under [`src/game/actor/`](src/game/actor). A file name says what it holds: `*_attacks.c`, `*_special<n>*.c`, `*_motion_sfx.c` (which sound plays on which animation frame). The states every character shares are in [`state/`](src/game/actor/state).

## Stages

| What | Where | Value |
|---|---|---|
| Seconds on the clock, by option | `k_round_time_by_setting`, 5 ints, read in [`game_mode_frame.c`](src/game/flow/game_mode_frame.c) | 15, 30, 45, 99, 99. With the last option the clock doesn't run |
| Start positions | `g_start_pos_tab[2][11]`, one `Vec3` per player slot and stage | |
| Which objects a stage has | `g_stage_layout_tbl`: placement records (`StageRec` in [`ps1_object.h`](include/ps1_object.h)) | |
| How a stage object behaves | [`src/game/stage/`](src/game/stage), and [`gimmick/`](src/game/stage/gimmick) for the special ones, one file or more per kind | |

For example, [`gimmick21_breakable.c`](src/game/stage/gimmick/gimmick21_breakable.c) handles gimmick kind 21. When a fighter hits it, it is replaced by a second object, and `RAND(20) + 70` in `stage_gimmick_21_spawn_b` sets how many frames that object waits.

## Items

| What | Where | Value |
|---|---|---|
| Frames between two items | `item_director_phase1` to `item_director_phase4` in [`item_director.c`](src/game/item/item_director.c) | 300 |
| Which items appear | `item_director_pick_kind` in the same file. `k_item_kind_set_picks` and `k_item_kind_set_picks_locked` give the group for each of ten turns, and `k_item_kind_sets` the kinds in each group | |
| Where items appear | `k_item_spawn_spots[11][3]`: three spots per stage | |
| How long an item stays | [`item_free_tick.c`](src/game/item/item_free_tick.c) | 300 and 360 frames |
| Frames until the container opens | `item_chest_wait_and_open` in [`item_spawn_grow.c`](src/game/item/item_spawn_grow.c) | 300 |

Timers count frames: 60 frames are one second.

### Data tables

A name such as `k_hit_char_attack_scale` is a table in the executable's data. Those bytes come from your disc: `make setup` writes them to `asm/`, which is never committed. To change a table, edit a copy of your build and let [`tools/apply_bin.py`](tools/apply_bin.py) write the difference into `asm/`. This makes Falcon take half damage:

```sh
python3 - <<'PY'
import struct
image = bytearray(open("1ST_READ.BIN", "rb").read())
struct.pack_into("<f", image, 0x0C32E078 - 0x0C010000, 0.5)   # character 0
open("build/table.bin", "wb").write(image)
PY
python3 tools/apply_bin.py . 1ST_READ.BIN build/table.bin
DC_EXPECT_CHANGES=1 bash build.sh
```

Swap the two file names to undo it: `python3 tools/apply_bin.py . build/table.bin 1ST_READ.BIN`.

## Discs

| Command | Disc | Use |
|---|---|---|
| `python3 tools/8-build/disc_patch.py <gdi> <folder> 1ST_READ.BIN=build/out.bin` | Your build | Playing a mod |
| `make shift-disc GDI="your disc.gdi"` | The unmodified game, moved by `+0x20`, in `build/disc-shifted/` | Checking that nothing depends on a fixed address |

`disc_patch.py` also replaces other files on the disc: give it more `<path on disc>=<local file>` pairs. It recomputes each changed sector's error correction, which emulators ignore but optical drive emulators may not.

A port with a free compiler (`make dc-disc`) is being built separately and isn't in this tree yet.

### Relocation

`make shift` links the whole image at `+0x20` and `+0x40` and checks every word: it must move by exactly the shift or not at all. It works on the unmodified tree only, because the `+0x00` link has to equal `1ST_READ.BIN`. [docs/shift-relocatability.md](docs/shift-relocatability.md) has the details.

Keep your C relocatable all the same. Refer to functions and data by name, never by a number between `0x0C010000` and `0x0C857E40`. A number there is wrong as soon as anything moves.

## Testing in Flycast

[`tools/9-runtime/flycast_verify.py`](tools/9-runtime/flycast_verify.py) boots a disc in Flycast 2.7, plays a scenario with scripted input and checks the game's state as it goes:

```sh
python3 tools/9-runtime/flycast_verify.py --flycast /path/to/flycast --gdi "build/disc-mod/your disc.gdi" \
    --out build/flycast-mod --name battle --scenario battle --combat 60 --shots
```

The scenarios are `boot`, `battle`, `menus` and `attract`. Run the original disc with the same options and compare the two with [`compare_runs.py`](tools/9-runtime/compare_runs.py): what you didn't change should be equal. [`tools/9-runtime/README.md`](tools/9-runtime/README.md) describes the options.

An emulator doesn't stand in for a console. Test save changes with a VMU image you can lose.
