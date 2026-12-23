# Relocatability (`make shift`)

Power Stone 1 USA (`1ST_READ.BIN`, 3,414,344 bytes, base `0x0C010000`, BSS `0x0C351948`-`0x0C857E40`) links
correctly at `+0x20` and `+0x40`, and the `+0x20` image runs from a disc in Flycast v2.7
([runtime-verification.md](runtime-verification.md)).

Scope: this is a **uniform shift** of the matching link. Every function, table and BSS variable moves by the
same amount and keeps its distance to every other. A non-uniform relink of the SHC objects, where functions
move relative to each other, is **unproven**: no tool here attempts it.

## 1. Static proof (`make shift`)

```sh
./build.sh
make shift
```

1. `tools/8-build/symbolize_asm_ptrs.py` reads the retained `asm/*.src` pieces, skips the audited non-pointers
   in `tools/8-build/shift_kept.txt`, rewrites every other word that points into the image or its BSS as a
   relocatable `.DATA.L` expression, and assembles the changed pieces into `build/shift/obj/`.
   Result: **8,053** pointers in 82 pieces (1,072 to function entries, 5,303 within the same piece, 1,627 to
   other pieces, 51 into the BSS). Four C units with an `@bss` range are rebuilt the same way: 86 objects.
2. `tools/8-build/shift_verify.py --strict` links all 1,047 objects three times, at `+0x00`, `+0x20` and `+0x40`,
   and compares the three images word by word.

| Check | Result |
|---|---:|
| `+0x00` link | byte-identical to `1ST_READ.BIN` |
| Length at `+0x00`, `+0x20`, `+0x40` | 3,414,344 bytes each |
| Aligned 32-bit words | 853,586 |
| Moved by exactly `+0x20` and `+0x40` | **26,991** (22,579 into the image, 4,412 into the BSS) |
| Fixed, not an address in the image or BSS | 826,362 |
| Moved by any other amount (bad deltas) | **0** |
| Fixed, but reads as an address in the image or BSS | 233 |
| ... of which audited in `shift_kept.txt` | 233 kept, **0** unkept, **0** stale rows |

The 233 kept words are not pointers. `shift_kept.txt` gives a reason for each: the VMU mini-game image and the
AICA ARM7 sound driver (copied to other processors as they are), pairs of SH-4 instructions or switch-table
entries that happen to read as an address, model floats, and small byte tables.

SHA-256 of the three images in `build/shift/`:

| Image | SHA-256 |
|---|---|
| `base.bin` (= `1ST_READ.BIN`) | `66003bf4aa549c8b78692080b46ffa1446432762609da9bc8c323633079546a5` |
| `shift1.bin` (`+0x20`) | `44adedfc099046d91594875477d49b0032aa5132950c030a59e5d8cbc17b79f0` |
| `shift2.bin` (`+0x40`) | `acd0b30d710bbd5ebf4ac94fafab0d52ddb4001bb3d387924076f34357921199` |

### Differences from Power Stone 2

- **The BSS moves too.** On Power Stone 1 the BSS starts right at the end of the image, and the startup code
  clears it. An image that grows by 32 bytes over a BSS that stays would lose its last 32 bytes, so the BSS
  start, its end and every pointer into it shift with the code.
- **Raw addresses in C.** 20 C units used literal addresses for globals. They now use names from `symbols.txt`;
  the canonical bytes did not change.

## 2. Bootable `+0x20` disc (`make shift-disc`)

```sh
make shift-disc GDI="/path/to/Power Stone (USA).gdi"
```

`tools/8-build/build_shifted_boot.py` turns the `+0x20` link into an executable that a disc can start:

- The boot stub `0x0C010000`-`0x0C010094` stays where the console jumps to. Its 9 literals are re-pointed by `+0x20`.
- A 32-byte pad at `0x0C010094` moves everything behind the stub.
- The result is compared byte for byte with `shift1.bin`. The one difference is `0x0C3518D4`, which points at the
  stub and keeps `0x0C010000`.
- `build/shift/shifted_boot.bin`: 3,414,376 bytes, image end = BSS start `0x0C351968`, BSS end `0x0C857E60`, SHA-256
  `3ff31ec2571baa2baaa92afaaf7fed7e2fdde0e3077380e4ac0ce028322804b0`.
- `tools/8-build/disc_patch.py` writes it into a copy of the disc in `build/disc-shifted/`, updates the directory
  entry, and recomputes the EDC and ECC of the changed sectors.

The original disc is only read. Neither the images nor the discs are in git.
