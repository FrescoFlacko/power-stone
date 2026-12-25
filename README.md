# power-stone

[![check](https://github.com/FrescoFlacko/power-stone/actions/workflows/check.yml/badge.svg)](https://github.com/FrescoFlacko/power-stone/actions/workflows/check.yml)

A matching C decompilation of *Power Stone* for the Sega Dreamcast (Capcom, 1999 — USA release, `T-1201N`). Built on top of [`Subarasheese/powerstone-decomp`](https://github.com/Subarasheese/powerstone-decomp), which provided the baseline build pipeline, executable/asset maps, and 100% Equivalent C reference suite.

**100.00% of game code (3,929 / 3,929 functions, 792,466 bytes) and 99.98% of all can-be-C code (5,515 / 5,516 functions, 100.00% of can-be-C bytes) rebuilds `1ST_READ.BIN` byte for byte with Hitachi SHC 5.0r32.**

<!-- accounting -->
| | Binaries | Code bytes | C | Assembly |
|---|---:|---:|---:|---:|
| Main executable | 1 | 1,068,896 | 97.5% | 2.5% |

| | Count | Bytes | Share |
|---|---:|---:|---:|
| Functions compiled from C | 5,515 of 5,671 | 984,582 | 97.62% of function bytes |
| Functions kept as assembly | 156 of 5,671 | 23,946 | 2.37% of function bytes |
| Executable built from the C units | 843 units | 1,049,630 | 30.74% of the file |
| Executable read from your disc | | 2,364,714 | 69.25% of the file |

Every byte of `1ST_READ.BIN`, by the build input that supplies it:

| Source | Bytes | Share |
|---|---:|---:|
| Compiled from C: function code | 982,658 | 28.78% |
| C units: `#pragma inline_asm` lines (36 units) | 1,924 | 0.05% |
| C units: instructions patched after compiling | 0 | 0.00% |
| C units: literal pools, alignment and fill between functions | 60,368 | 1.76% |
| C units: constant data | 4,680 | 0.13% |
| From your disc: the 156 functions with no C | 23,946 | 0.70% |
| From your disc: data | 2,340,768 | 68.55% |
| **`1ST_READ.BIN`** | **3,414,344** | |
<!-- /accounting -->

- **Named & documented:** **99.95%** named (`5,668 / 5,671` functions; `100.00%` of game functions), **96.7%** documented in `docs/`, **97.25%** test coverage across `tests/`.
- **Shift-relocatable & runtime verified:** `make shift` shifts `26,991` pointer words at `+0x20` and `+0x40` with `0` bad deltas; both the matching rebuild and `+0x20`-shifted disc are verified pixel-identical to retail in Flycast v2.7 HLE ([docs/runtime-verification.md](docs/runtime-verification.md)).
- **No game code, data, or SDK files are included.** Supply your own USA `.gdi` disc; `make setup` extracts disc-derived pieces locally and `.gitignore` keeps them out of git.

## Gameplay Showcase

Recorded from the rebuilt byte-identical `1ST_READ.BIN` running in Flycast v2.7 HLE:

| Title → Character Select → Fight Start | Power Change → Super → K.O. |
| :---: | :---: |
| ![Title to fight](docs/images/showcase/title_to_fight.gif) | ![Power Change and KO](docs/images/showcase/gameplay_action.gif) |

<details>
<summary><b>More live gameplay screenshots (Falcon, Ryoma, Ayame, Gunrock, Wang-Tang, Galuda)</b></summary>

| | |
| :---: | :---: |
| ![Character Select](docs/images/showcase/01_character_select.png)<br>*Character Select* | ![Falcon vs Ryoma Clash](docs/images/showcase/02_falcon_vs_ryoma_clash.png)<br>*Falcon vs. Ryoma* |
| ![Falcon Power Change](docs/images/showcase/03_falcon_power_change.png)<br>*Falcon Power Change* | ![Power Falcon Rocket](docs/images/showcase/04_power_falcon_rocket.png)<br>*Power Falcon Special* |
| ![Power Fusion Beam](docs/images/showcase/05_power_fusion_beam.png)<br>*Power Fusion Beam* | ![K.O.](docs/images/showcase/06_ko.png)<br>*K.O. Finish* |
| ![Power Ayame Combo](docs/images/showcase/07_power_ayame_combo.png)<br>*Power Ayame vs. Gunrock* | ![Power Ayame Super](docs/images/showcase/08_power_ayame_super.png)<br>*Power Ayame Super* |
| ![Galuda vs Wang-Tang](docs/images/showcase/09_garuda_hits_wangtang.png)<br>*Galuda vs. Wang-Tang* | ![Power Galuda Shot](docs/images/showcase/10_power_garuda_shot.png)<br>*Power Galuda Special* |

</details>

## Build

You need your own copy of *Power Stone (USA, `T-1201N`)* as a `.gdi` with tracks, Python 3, and either Docker (any OS), Linux x86-64 with [wibo](https://github.com/decompals/wibo) + Katana SHC 5.0r32 (`DC_LOCAL=1`), or a native Linux [Kodachi](https://github.com/reshaped/kodachi) build (`USE_KODACHI=1`).

```sh
make setup GDI="path/to/Power Stone (USA).gdi"   # once: extract disc pieces locally
echo 'SDK_PATH="/path/to/katana-shc-5.0r32"' > .env
make                                             # rebuild 1ST_READ.BIN and check MATCH
USE_KODACHI=1 make                               # optional native Linux fast rebuild (~45 s clean)
make check                                       # disc-free host + script + unit checks (~2 s)
make dc-check                                    # disc-free sh-elf-gcc + SH4ZAM compile check
```

`make` ends with `MATCH: build/out.bin is byte-identical to 1ST_READ.BIN`. Matching binaries establish identical machine-code output, not original source text. See [TOOLCHAIN.md](TOOLCHAIN.md) and [TESTING.md](TESTING.md) for details.

## Dreamcast GCC Port

The modern Dreamcast port builds all **843** C units with `sh-elf-gcc 16.2.0` and [SH4ZAM](https://github.com/gyrovorbis/sh4zam) (zero Hitachi tools):

```sh
make dc-toolchain   # once: build sh-elf-gcc + fetch SH4ZAM
make dc-disc        # build a playable Dreamcast .gdi in build/dc/disc/
```

It adds an in-game **16:9 widescreen view** (`L+R+D-pad Right`) and a **frame/performance meter** (`L+R+D-pad Up`). With both options off, the port is verified pixel-identical to the retail disc across opening and combat runs in Flycast v2.7 ([PORTS.md](PORTS.md)).

## Layout

```text
src/game/   reorganized game C units (604 units across 18 subsystems)
src/lib/    Katana, Shinobi, Kamui, NAOMI, CRI ADX/Sofdec, and SHC libc units
include/    unified game headers (ps1_types.h, ps1_globals.h, ps1_protos.h, subsystem headers)
dc/         Dreamcast sh-elf-gcc + SH4ZAM port, linker script, 16:9 & frame meter
docs/       engine notes, function index, runtime verification, and showcase media
overlays/   ARM AICA sound driver notes and proof of no SH-4 code overlays
tools/      build, matching verification, shift relocatability, Kodachi, and test runners
tests/      directed behavior tests (97.25% instruction coverage) and host/port tests
```

Some files under `src/` keep odd C on purpose: `if (0U)` blocks that never run, `goto`s, `register`, repeated assignments.
They steer the register and scheduling choices of Hitachi's SHC, so that the build stays byte-identical to the retail game.
Don't tidy them away: removing one usually changes the generated code (`./build.sh` then no longer prints `MATCH`).
Replacing one with natural C that still matches is welcome ([CONTRIBUTING.md](CONTRIBUTING.md#dead-blocks)).

## Read on

- [ENGINE.md](ENGINE.md) — subsystem architecture and `src/game/` organization
- [PORTS.md](PORTS.md) — Dreamcast `sh-elf-gcc` + SH4ZAM port, 16:9 widescreen, and frame meter
- [TOOLCHAIN.md](TOOLCHAIN.md) — SHC 5.0r32, `wibo`/Docker, and native Kodachi (`USE_KODACHI=1`) builds
- [TESTING.md](TESTING.md) — disc-free `make check` / `make dc-check`, `make shift`, and Flycast verification
- [MODDING.md](MODDING.md) — modifying game C and building custom discs
- [CONTRIBUTING.md](CONTRIBUTING.md) — workflow, `.clang-format`, and verification checklist

## Credits and acknowledgements

- **[Subarasheese](https://github.com/Subarasheese/powerstone-decomp)** — created the original *Power Stone* decompilation repository that this fork builds directly on, including the day-1 byte-matching build pipeline, executable & asset maps, function boundaries, initial matching units, and the complete 100% Equivalent C reference & test suite that enabled reaching full matching C.
- **[consolesplayingconsoles](https://github.com/consolesplayingconsoles)** (Francesc Montserrat) — [dc-decomp-kickoff](https://github.com/consolesplayingconsoles/dc-decomp-kickoff) v2.0, which bootstrapped this repository, its baseline splitting, SH-4 equivalence harness, asset maps, and build pipeline.
- **[reshaped](https://github.com/reshaped)** — [sonic-adventure](https://github.com/reshaped/sonic-adventure) and [sonic-adventure-2](https://github.com/reshaped/sonic-adventure-2): direct inspiration and reference for the `src/` layout, `.clang-format` style, developer docs (`ENGINE.md` / `MODDING.md` / `CONTRIBUTING.md`), SHC matching patterns, readability standards, and the `sh-elf-gcc` + SH4ZAM Dreamcast port.
- **[decompals](https://github.com/decompals)** — [wibo](https://github.com/decompals/wibo), which runs Hitachi's Windows SHC toolchain natively on Linux and makes the matching build possible.
- **[Kodachi](https://github.com/reshaped/kodachi)** (reshaped) — native Linux builds of SHC, `asmsh`, and `lnk`, the optional fast backend of `build.sh` (`USE_KODACHI=1`).
- **[decomp.me](https://decomp.me)** — [decompme/compilers](https://github.com/decompme/compilers), which maintains the compiler archive hosting the Hitachi SHC 5.x releases used by this build.
- **Falco Girgis and contributors** — [SH4ZAM](https://github.com/gyrovorbis/sh4zam), supplying the SH-4 SIMD/matrix/math routines used by the modern `sh-elf-gcc` Dreamcast port (`dc/`).
- **[Flycast](https://github.com/flyinghead/flycast)** (flyinghead and contributors) — Dreamcast emulator used to test and verify both the matching build and the modern GCC + SH4ZAM port.
- **[GNU GCC](https://gcc.gnu.org/)** and **[GNU Binutils](https://www.gnu.org/software/binutils/)** — the open-source `sh-elf` cross-toolchain powering `make dc-disc`.
- **[Ghidra](https://github.com/NationalSecurityAgency/ghidra)** (NSA) — used for initial binary analysis and symbol recovery.

## License

The build system, tooling, tests, and Dreamcast port harness (`Makefile`, `build.sh`, `tools/`, `dc/`, `tests/`) are under the [MIT license](LICENSE), except where a file carries its own notice. No license is granted for the decompiled game or SDK code. This project is not affiliated with or endorsed by Capcom or SEGA.
