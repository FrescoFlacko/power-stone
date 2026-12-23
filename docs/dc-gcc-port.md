# The Dreamcast build with sh-elf-gcc and SH4ZAM

Power Stone (USA) rebuilt for the Dreamcast from the decompiled C with open-source tools only: gcc 16.2.0, binutils 2.47 and [SH4ZAM](https://github.com/gyrovorbis/sh4zam). No Hitachi program and no wibo runs in it. [PORTS.md](../PORTS.md) is the guide for players, [TOOLCHAIN.md](../TOOLCHAIN.md) covers the versions, [TESTING.md](../TESTING.md) the checks.

```text
src/**/*.c (841 units)  -> tools/dc_gcc_prepare.py -> build/dc/src/ -> sh-elf-gcc -> build/dc/obj/ --.
dc/dc_runtime.c, dc/port/*.c, dc/dc_sh4zam_glue.c, SH4ZAM -----------> sh-elf-gcc ------------------|
asm/*.src (retained pieces) -> tools/dc_asm2gas.py -> build/dc/asm/ -> sh-elf-as ------------------|
                                       tools/dc_gcc_link.py: pack, dc/dc.ld, sh-elf-ld, check <------'
                                          -> build/dc/1ST_READ.BIN (3,414,344 bytes, the retail size)
```

`src/` and `asm/` are only read. Everything is written under `build/dc/`.

## Layout

The executable is 3,414,344 bytes at `0x0C010000`. Everything that has no C form keeps its retail address:

| Part | Pieces | Bytes |
|---|---:|---:|
| C units, compiled by gcc into the ranges SHC's code leaves (39 holes) | 841 | 1,046,340 available, 958,607 used |
| Pieces that start with hand-written assembly | 166 | 144,140 |
| Data (textures, tables, the sound driver) and data behind C units | 29 | 2,223,864 |

Keeping these pieces in place keeps every absolute address in them right, including those of the BSS, the heap and the stacks.

- **Packing.** Units are compiled with `-ffunction-sections -fdata-sections`. `tools/dc_gcc_link.py` packs the 6,196 sections into the holes, largest first, and names each one in the linker script.
- **Pointers.** `tools/dc_asm2gas.py` turns the 1,030 words of retained data that point to a C function into relocations. All other words must stay byte-identical to the retail executable, and the link step checks that on the finished image.
- **Entry stub.** One retained piece branches (`BSR`) straight into a C function, `_xtostr_round_digits`. A stub at its retail address jumps on to gcc's code with all registers intact.
- **Translation.** Every retained piece is assembled on its own by the unit tests and compared with the disc: 195 of 195 are identical.

## Compiling SHC's C with gcc

`dc/Makefile` explains each flag. `-mrenesas -mnomacsave -m4-single-only` is SHC's calling convention and its 4-byte `double`. The nine units of the 64-bit floating-point runtime use `-m4-single` instead.

gcc reads some of the C differently from SHC. `tools/dc_gcc_prepare.py` writes a scratch copy of each unit with those places rewritten, and `build/dc/prepare.json` counts them:

| Rewrite | Count | Why |
|---|---:|---|
| Calls whose arguments depend on each other's order | 278 | SHC evaluates arguments right to left, gcc left to right |
| Products (see [below](#floating-point)) | 298 | SHC fuses additions only |
| Hardware registers behind plain pointers become `volatile` | 82 | gcc would merge or drop the accesses |
| `#pragma inline_asm` bodies become assembly functions | 61 | gcc has no such pragma |
| `a % b` becomes `a % ((b) ?: 1)` | 48 | SHC's runtime gives 0 for `x % 0` |
| Polling loops read their variable as `volatile` | 11 | gcc would keep it in a register and wait forever |
| Values used without being set | 9 | They get what the retail code leaves there |
| `va_start` | 6 | The game's macro relies on SHC's stack frame |
| `volatile` on a function type | 1 | To gcc it means "never returns" |

Division goes to the game's own Hitachi routine (`dc/dc_runtime.c`), so `x / 0` is 0 as on the disc. `-fno-inline -fno-ipa-pure-const -fno-ipa-modref` keep gcc from assuming what a called function leaves alone, because SHC assumes nothing.

### Floating point

The SH-4's `FMAC` computes `a * b + c` with one rounding instead of two. Whether the compiler uses it decides the last bit of the result, and a last bit in a fighter's position grows into a different match.

SHC 5.0 uses `FMAC` for a product that is added within one expression, and never for a subtraction. `a * b - 1.5f` counts as an addition of `-1.5f`. gcc's `-ffp-contract=on` works within one expression too, but it also fuses subtractions, and it misses `x += f() * y` because it stores the right side first. The prepare step wraps the products that must stay apart in `__dc_unfused()` and gives the other case two temporaries.

One difference is left. SHC can also reorder a sum of three or more terms: `a - b + c * d` becomes `(a + c * d) - b`. The port doesn't copy that. None of the functions compared with their retail code on recorded inputs gave another result because of it, but some input could.

## Runtime and SH4ZAM

- `dc/dc_machine.h` defines SHC's intrinsics. `fipr` and the status-register ones are single instructions; `ftrv`, `ld_ext` and `st_ext` go through `dc/dc_sh4zam_glue.c` to SH4ZAM.
- gcc never allocates the second float bank, so C, inline assembly and the retained renderer share the one matrix in it, as on the retail disc.

## The port's hooks

`dc/port/dc_port.c` implements the options and lists its hooks. In `src/game/` they are lines inside `#ifdef PS1_DC_PORT`. A unit test removes those lines and checks that the rest is the plain source.

At 4:3 every hook passes its arguments on unchanged. At 16:9:

- the perspective call gets 4/3 times the aspect ratio, and the frustum planes follow from it. The game takes one culling margin from the vertical scale; it is replaced by the larger, horizontal one;
- 2D sprites are drawn through a virtual screen that is 853 columns wide and moved 107 columns to the right, so rotated sprites keep their shape;
- points the game projects to place a sprite are converted back first, so they aren't narrowed twice.

`dc/port/dc_port_logic.c` holds the rules without any hardware access, and `make check` tests it on the host.

## Finding a runtime difference

`make dc RETAIL_UNITS=file` keeps the units named in `file` as their retail bytes. Halving the list finds the unit whose gcc code behaves differently.

`make dc-verify GDI="your disc.gdi" VERIFY_FLAGS="--runs lockstep"` says at which game tick a match first differs from your disc.
