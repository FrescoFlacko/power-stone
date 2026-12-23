# Testing

| Command | Needs | Proves |
|---|---|---|
| [`make check`](#make-check) | Python, a C compiler | The port's logic, the game's projection and culling code, and the tools behave |
| [`make dc-check`](#make-dc-check) | the [GCC toolchain](TOOLCHAIN.md#the-gcc-toolchain) | The whole Dreamcast port compiles and links |
| [`make`](#with-your-disc) | your disc, SHC | The C rebuilds the retail executable byte for byte |
| [`make shift`](#with-your-disc) | your disc, SHC | The image can be linked at another address |
| [`make dc-verify`](#in-flycast) | your disc, Flycast 2.7 | The port boots, plays, and plays like the retail disc |

The first two need no disc and no SDK. Run them on a fresh clone. [GitHub Actions](.github/workflows/check.yml) runs both on every push and pull request.

## make check

```sh
make check                                      # everything, in a few seconds
python3 tools/check.py --list                   # what runs, and what is left out and why
python3 tools/check.py host                     # only checks with "host" in the name
```

| Part | What it tests |
|---|---|
| `host/test_dc_port_logic` | The `L`+`R`+D-pad combos, the 16:9 arithmetic, the frame timing and the meter's text |
| `host/test_dc_port_view` | The game's own projection, sphere culling and sprite code, compiled for your PC. At 4:3 the port must give exactly the retail result. At 16:9 every sphere that reaches into the view must be drawn |
| `host/test_dc_sh4zam_glue` | Element order and aliasing of the matrix intrinsics, against a plain C model of the SH-4's matrix bank |
| `python/*` | One entry per file in [`tools/tests/`](tools/tests): the source rewrites, translator and linker behind the Dreamcast port, and the Kodachi backend |
| `scripts` | Every shell and Python file parses |
| `units` | The first line of every C unit reads back as the build expects it |

Everything runs in a temporary copy of the tracked files, with SDK and toolchain paths hidden. The result is the same whether or not your checkout has a disc and builds in it.

A new `tools/tests/test_*.py` runs automatically. If it can't run without a disc, make it skip those parts, or add it to `NOT_HERE` in [`tools/check.py`](tools/check.py) with the reason. To add a host test, put the program in `tools/tests/host/` and list its sources in `HOST_TESTS`.

## make dc-check

The port links gcc's code around pieces of the retail executable. [`tools/dc_check.py`](tools/dc_check.py) stands in for those pieces with filler of the same sizes, made from `functions.txt`. It then runs the port's normal build in `build/dc-check/`, one to two minutes with four jobs, and checks that:

- every C unit compiles, and `dc/`'s own C gives no warnings;
- every C function the retail data can point to is still defined under its name;
- the ELF file is a little-endian SH executable with the right entry point, no undefined symbols, no leftover relocations and no overlapping sections;
- the code still fits the space SHC's code left.

It never reads `1ST_READ.BIN`, `asm/` or `objects.txt`, even if you have them. The image it links has no game data and can't run.

When the toolchain is installed, `python3 -m unittest tools/tests/test_dc_port_sh4.py` also runs the port's compiled SH-4 code in the simulator.

## With your disc

Set up the matching build first ([README.md](README.md#build)).

```sh
make                                            # must end in MATCH
make shift                                      # links at +0x20 and +0x40 and compares every word
python3 tools/equiv.py src/game/<folder>/<file>.c   # one file's behaviour against the original code
make -f dc/Makefile check                       # the port's assembly translation and tests against your disc
```

`make` and the port don't share output, so you can run them in any order.

## In Flycast

```sh
make dc-disc GDI="path/to/your disc.gdi"
FLYCAST_EXE=/path/to/flycast make dc-verify GDI="path/to/your disc.gdi"
```

[`dc/dc_verify.py`](dc/dc_verify.py) starts Flycast 2.7 with a Lua script that presses buttons and reads the game's memory:

| Run | What happens | Must hold |
|---|---|---|
| `battle` | Title, menus, a match, 60 seconds of combat | Fighters move and take damage, sound plays, no stall, no crash |
| `menus` | Options, save/load, collections | Each screen opens and closes |
| `attract` | No input: opening and demo loop | At least three screens pass |
| `port` | 16:9 and the frame meter are switched in the menu and in combat | The view is exactly 16:9 or 4:3 at each step, the game never sees the combo, fades cover the frame |
| `opening` | Consecutive frames of the opening, on both discs | Pixel-identical pictures, at most three frames apart |
| `lockstep` | A match from a fixed random seed with no input, on both discs | Both fighters' position bits, health and states, the object lists and the random seed are equal at every tenth tick, and sampled frames are pixel-identical |

The last two need `GDI=`, your own disc, which is only read. Without it they are left out and the summary says so. `make dc-verify VERIFY_FLAGS="--runs port"` makes only that run. Reports go to `build/dc/verify/`, screenshots to `build/dc/verify_screenshots/`. A Windows `flycast.exe` works from WSL.

[`tools/9-runtime/`](tools/9-runtime/README.md) has the script and the comparison on their own. [docs/runtime-verification.md](docs/runtime-verification.md) records the retail, rebuilt and shifted discs.

An emulator run doesn't stand in for hardware. If you claim something about the console, test it on one and say which.
