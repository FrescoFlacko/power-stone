# Contributing

Contributions are welcome. Nearly every function in the game already has C that rebuilds its original bytes, but plenty of that C still needs to be understood.

These are all worth sending:

- a name for a `FUN_<address>`, a `data_<address>` or an `f<offset>` field, with the evidence for it
- a local struct replaced by the shared type in `include/ps1_*.h`
- a clearer C spelling of a function that still matches, above all where an `if (0U)` block is left
- a comment that explains what the game does
- cases that reach instructions no case ran yet
- an improvement to the tools

Not sure about something? Open an issue, or a draft pull request with what you have. [ENGINE.md](ENGINE.md) explains the code and [MODDING.md](MODDING.md) covers changing the game.

## Setting up

You need:

- your own copy of the disc, Power Stone (USA), as a `.gdi` with its track files
- Python 3
- the Hitachi tools: `shc` 5.0 Release 32 with its `asmsh`, `lnk` and `elf2bin`
- the other SHC releases some library units need, under `DC_SDK_ROOT` (default `~/sdk`). `SDK_SHC` in [`units.py`](tools/1-2-baseline/units.py) lists the folder names
- Docker, or [`wibo`](https://github.com/decompals/wibo) on `PATH` on Linux x86_64

```sh
make setup GDI="path/to/your disc.gdi"            # 1ST_READ.BIN (SHA-1 checked), asm/ and objects.txt
echo 'SDK_PATH="/path/to/katana-sdk"' > .env
export DC_LOCAL=1                                 # only to use wibo instead of Docker
make                                              # must end with MATCH
git config core.hooksPath tools/hooks             # once per clone: the pre-commit checks
```

The [pre-commit hook](tools/hooks/pre-commit) refuses a commit in these cases:

- `build.sh` doesn't print `MATCH`
- a function's C returns its result in a different register than the original (`tools/8-build/retcheck.py`)
- a staged `src/*.c` doesn't pass `tools/equiv.py`
- `tests/equivalent.txt` names a function with no C behind it

After those checks it refreshes the progress block in README.md. Expect a few seconds per changed file.

## The tree

| Path | What |
|---|---|
| [`src/game/`](src/game) | The game, by subsystem: `actor`, `ai`, `camera`, `debug`, `demo`, `effect`, `flow`, `hit`, `item`, `math`, `menu`, `render`, `resource`, `sound`, `stage`, `system`, `ui`, `vmu` |
| [`src/lib/`](src/lib) | The libraries it links: Katana SDK, `nl`, CRI ADX, the C runtime |
| [`include/`](include) | Shared types (`ps1_*.h`), data (`ps1_globals.h`) and functions (`ps1_protos.h`) |
| [`tests/`](tests) | Behaviour cases, `tests/<file>/<function>.json`, and [`tests/equivalent.txt`](tests/equivalent.txt) |
| [`functions.txt`](functions.txt), [`symbols.txt`](symbols.txt) | Every function's address, size and name; addresses the C uses that no file defines |
| `asm/`, `objects.txt` | Generated from your disc by `make setup`; never committed |
| [`tools/`](tools/README.md) | Tools by decomp step |
| [`docs/`](docs) | Modules, structures, matching notes and proofs |

A file whose first line is `/* @unit <start>-<end> ... */` is part of the build. The files in `src/reference/` are not: they are C with the behaviour of functions the build takes from your disc as assembly. [`src/README.md`](src/README.md) explains the names.

## Sending a change

Send pull requests against `main`. Keep one change per commit, with a subject that says what changes. In the pull request, say what changed, which [checks](#checks) you ran and what's still uncertain.

Contributions are under the terms in [LICENSE](LICENSE): MIT for the tools, tests, docs and build files, and no license for `src/` and `include/`. Never commit the disc's files, or anything extracted or built from them: `1ST_READ.BIN`, `asm/`, `objects.txt`, `build/`, `state/` and `.env` are git-ignored for that reason.

## Checks

Run the checks in every row that applies.

| What changed | Run | Must show |
|---|---|---|
| Anything | `bash build.sh` | `MATCH: build/out.bin is byte-identical to 1ST_READ.BIN` |
| A file in `src/` | `python3 tools/equiv.py -q --jobs 4 <files>` | `0 DIFFERS` for each file |
| `src/` | `python3 tools/8-build/retcheck.py` | `0 definition(s) return in the other register` |
| `src/`, `tests/`, names | `python3 tools/consistency.py` | `consistent` |
| Pointers, data tables, `symbols.txt`, assembly | `make shift` | `+0x00` equals `1ST_READ.BIN`, 0 bad deltas at `+0x20` and `+0x40` |
| What counts as done | `python3 tools/progress.py` before and after | The changes you expect, and no others |
| How the game runs | [`tools/9-runtime/flycast_verify.py`](tools/9-runtime/flycast_verify.py) | Every check of the scenario passes |

### Matching rules

- **Bytes.** `build.sh` compiles every `@unit` file with SHC, lays it out at its original address and links the image. Only `MATCH` merges. Never change an expected hash or a recorded result to accept a difference.
- **Header.** Keep a unit's first line on one line. Its options are part of the recipe, and the compiler flags in `build.sh` don't change.
- **Names, not numbers.** Refer to code and image data by symbol, so the C survives `make shift`.
- **Assembly.** No inline assembly except `#pragma inline_asm` helpers for instructions SHC can't emit.
- **Short paths.** SHC's command line overflows at about 270 characters (`3320 (F) Command parameter buffer overflow`). For a game unit, the path, the file's stem and the options in its header must stay below 75 characters together.

[docs/matching/definition-of-done.md](docs/matching/definition-of-done.md) lists every clause and the tool that checks it. [docs/matching.md](docs/matching.md) collects what has been measured about the compiler: read it first when a unit won't match.

### Dead blocks

Some units still hold an `if (0U) { ... }` or `if (1U)` that never does anything. It steers the compiler's register choice, and nobody has found the natural C yet. Leave it in place unless you have a replacement that still prints `MATCH`: deleting one, or the `goto`, `register` or repeated assignment beside it, usually breaks the build. Most have no known natural spelling, so expect many builds per block. It is a task for someone who knows SHC, not a first contribution. Don't add new ones to `src/game/` if any natural spelling works.

## Writing for this tree

All of `src/` is C89 for SHC 5.x: declarations before statements and `/* */` comments. Byte fields keep the signedness the code reads them with, because `exts.b` and `extu.b` are different instructions.

**Shared declarations.** Start a unit with `#include "game/globals.h"` and `#include "game/protos.h"`. When the shared type of a name changes the code, define `OWN_<name>` before the `#include` and declare your own. [docs/externs.md](docs/externs.md) explains why and lists the names.

**Formatting.** [`.clang-format`](.clang-format) and [`.editorconfig`](.editorconfig) give the style of `src/game` and `include/`: 4-space indents, 100 columns and Linux braces. The comments in `.clang-format` say which files are left out. clang-format never sorts includes, because SHC's register choice can depend on the order of the declarations. Layout alone doesn't change the bytes, but run `bash build.sh` after formatting.

**Comments.** A comment says what the code can't: a reason, a unit or a hardware detail. Don't assign an intent the bytes don't show.

### Names

- Keep `FUN_<address>` until the code's uses establish a role.
- A name is `lower_snake_case`, subsystem first, two to six words and at most 48 characters. A file's stem has at most 32 and is unique in `src/`.
- Rename with [`tools/rename.py`](tools/rename.py): it changes every caller, case file and document.
- Names from SDK signatures keep their SDK spelling.

## What passing means

- `MATCH` shows that the build is the retail executable. It says nothing about a changed build.
- `tools/equiv.py` checks behaviour on the cases only. Its report says how many of the original's instructions they ran. An instruction no case ran is a branch nobody checked.
- `make shift` checks every word of three links. A claim about how the game runs needs a Flycast run, and a claim about hardware needs a console. [docs/runtime-verification.md](docs/runtime-verification.md) records what has been run.
