# Toolchains

There are two builds with separate compilers. You only need the tools for the one you want.

| Build | Compiler | Command | Result |
|---|---|---|---|
| [Matching](#the-matching-build) | Hitachi SHC 5.x | `make` | `build/out.bin`, identical to your `1ST_READ.BIN` |
| [Dreamcast GCC port](#the-gcc-toolchain) | `sh-elf-gcc` 16.2.0 + SH4ZAM | `make dc` | `build/dc/1ST_READ.BIN`, a playable port ([PORTS.md](PORTS.md)) |

`make check` needs neither, only a C compiler and Python ([TESTING.md](TESTING.md)).

## The matching build

Power Stone was compiled with Hitachi's SHC, assembled with `asmsh` and linked with `lnk`. The build uses the same programs, because another compiler produces different bytes.

Most units use SHC 5.0 Release 32. The others name their release in the first line, such as `@shc 5.1r13`, because their library was built with it:

| Release | Units | Kodachi folder |
|---|---:|---|
| 5.0 Release 32 (default) | 797 | `r32` |
| 5.1 Release 13 | 27 | `r13` |
| 5.0 Release 10 | 10 | `r10` |
| 5.1 Release 01 | 6 | `r01` |
| 5.0 Release 28 | 1 | `r28` |

The tools are Windows programs. There are three ways to run them, and all three must end in `MATCH`:

| Backend | How to select it | You need |
|---|---|---|
| Docker (default) | nothing to set | Docker, a Katana SDK, the SHC releases above |
| wibo | `DC_LOCAL=1` | [wibo](https://github.com/decompals/wibo) on `PATH`, a Katana SDK, the SHC releases above |
| Kodachi | `USE_KODACHI=1` | a [Kodachi](https://github.com/reshaped/kodachi) checkout |

[README.md](README.md#build) covers the SDK, `.env` and wibo.

### Native builds with Kodachi

[Kodachi](https://github.com/reshaped/kodachi) builds SHC, `asmsh` and `lnk` as native Linux programs. With it the matching build needs no SDK, wibo or Docker, and it runs in parallel.

```sh
# in the Kodachi checkout, once (its README covers what this needs)
make RELEASE=all

# here
USE_KODACHI=1 KODACHI_DIR=/path/to/kodachi make
```

`KODACHI_DIR` on its own also turns it on. `USE_KODACHI=0` turns it off again, and `USE_KODACHI=1` on its own looks in `~/kodachi`. With neither set, `build.sh` doesn't touch Kodachi. `JOBS=4` limits it to four jobs; the default is one per core.

[`tools/kodachi_build.py`](tools/kodachi_build.py) looks for `$KODACHI_DIR/build/<release>/shc` in the folders listed above, and for `asmsh` and `lnk` in `r32` (or the first other release that has them). It uses the flags and the unit layout step of the normal build. Its objects go to `build/kodachi/`, so you can switch back and forth without mixing them.

Measured on a 24-thread machine that was busy with other work, so treat the times as rough:

| | wibo | Kodachi, 4 jobs |
|---|---:|---:|
| From clean (5,716 assembly files, 841 C units) | 17 min 39 s | 1 min 25 s |
| One C file changed | 3.7 s | 3.9 s |
| Nothing changed | 3.4 s | 3.9 s |

Only a clean build gains. There the wibo build starts one emulated tool at a time, and Kodachi runs native ones in parallel.

Kodachi replaces only the build. `make shift`, `tools/equiv.py`, `tools/progress.py` and the matching tools still run the Windows programs through wibo or Docker.

## The GCC toolchain

The Dreamcast port uses pinned versions, and the build refuses any other:

| Piece | Version | Looked for in |
|---|---|---|
| gcc | 16.2.0, target `sh-elf` | `$SH_ELF`, `~/dc-tools/sh-elf`, `tools/sh-elf` |
| binutils | 2.47 | the same folder |
| [SH4ZAM](https://github.com/gyrovorbis/sh4zam) | commit `ff39547` | `$SH4ZAM`, `~/dc-tools/sh4zam`, `tools/sh4zam` |

```sh
make dc-toolchain
```

This downloads the sources, checks them against [`dc/SHA256SUMS`](dc/SHA256SUMS), builds binutils and gcc into `tools/sh-elf`, and unpacks SH4ZAM into `tools/sh4zam`. It needs a host C and C++ compiler, make and curl. Git ignores both folders.

To use a toolchain you already have, pass it: `make dc SH_ELF=/opt/sh-elf SH4ZAM=/opt/sh4zam`. `JOBS=N` sets the number of parallel jobs (default 4).

SH4ZAM supplies the matrix and vector instructions behind SHC's `ftrv`, `ld_ext` and `st_ext` intrinsics, through [`dc/dc_sh4zam_glue.c`](dc/dc_sh4zam_glue.c). [docs/dc-gcc-port.md](docs/dc-gcc-port.md) covers the compiler flags, the runtime and the linker.
