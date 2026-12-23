# Runtime verification

Run commands from the repository root. The tools use only Python's standard library, install nothing and keep the
game's files local. Results: [docs/runtime-verification.md](../../docs/runtime-verification.md).

| File | Use |
|---|---|
| `flycast_verify.py` | runs one scenario in Flycast and checks it |
| `flycast_verify.lua` | the script Flycast loads: pad input, telemetry, screenshots |
| `compare_runs.py` | compares two runs of the same scenario |
| `static_check.py` | compares a rebuilt executable with the original before it goes on a disc |
| `prepare_image.py` | puts an executable of the same size on a new copy of a disc and audits every sector |
| `inventory.py` | lists installed emulators and BIOS files by name (read-only) |
| `vmu_ls.py` | lists the files on a VMU image |
| `selftest.py` | tests `inventory`, `prepare_image` and `static_check` on made-up discs |

## Run a scenario

```bash
python3 tools/9-runtime/flycast_verify.py --flycast "$FLYCAST_EXE" \
  --gdi 'build/disc-shifted/Power Stone (USA).gdi' --out runs/shifted_battle \
  --name battle --scenario battle --combat 90 --shots
```

| Scenario | What it does |
|---|---|
| `boot` | cold boot to the mode menu |
| `battle` | one-player game: opening, character select, stage select, then `--combat` seconds of combat |
| `menus` | opens and leaves the options, save/load and collections screens |
| `attract` | no input: watches the attract loop |
| `port` | the [Dreamcast port](../../PORTS.md)'s discs only: switches 16:9 and the frame meter in the menu and in combat |
| `opening` | dumps runs of consecutive frames of the opening, for `compare_runs.py` |
| `lockstep` | a match from a fixed random seed with no input, logged by game tick, for `compare_runs.py` |

The launcher copies the script next to the Flycast executable under a unique name, and removes it afterwards. If
Flycast is still open 20 seconds after the script ended, or past `--timeout`, it is closed. The script logs 27 fields
once a second and at every state change. `--shots` makes Flycast write frames to video memory; the script dumps them
and the launcher converts them to PNG. The output is a log, a JSON summary and the screenshots. Exit status 0 means
that every check passed.

Flycast 2.7 with Lua is needed. From WSL a Windows `flycast.exe` works, with the disc and `--out` on a Windows drive.
Give each parallel run its own copy of the Flycast folder.

## Compare two runs

```bash
python3 tools/9-runtime/compare_runs.py runs/retail_battle/battle.json runs/shifted_battle/battle.json
```

The two code pointers are compared after taking off each run's own shift. All other fields must be equal as logged,
and screenshots of the same name pixel for pixel. Exit status 0 means identical.

That needs two builds with the same code. The Dreamcast port's code differs, so it reaches a match a few frames earlier
or later, with other random numbers. `opening` and `lockstep` are made for that: the first compares the pictures of
runs of frames, at most three frames apart; the second starts each round from the same random seed and frame count and
compares both fighters, the object lists, the random numbers and, with `--shots`, the pictures at the same game ticks. `make dc-verify` runs both.

## Check and prepare an executable

```bash
python3 tools/9-runtime/static_check.py 1ST_READ.BIN build/out.bin --no-layout
python3 tools/9-runtime/prepare_image.py 'path/to/your disc.gdi' build/out.bin state/image
```

`--no-layout` requires full identity. `prepare_image.py` needs an executable of the original size and an output directory
that does not exist yet. For the `+0x20` build, which is 32 bytes longer, use `make shift-disc`.
