# Definition of Done: a function converted to matching C

A function is **done** when the unit that holds it is **Matched**: every clause below
holds, the evidence is recorded, and the unit is committed. A unit is the address range
one `src/<unit>.c` replaces (`/* @unit <start>-<end> ... */`); its functions are done
together or not at all. `tools/matchpipe/dod.py` checks every clause and writes the
evidence to `state/w3/matchpipe/jobs/<unit>/dod.json`.

Equivalent C (behaviour) remains the project's completion tier for *all* code. This
document defines the stronger, byte-level tier.

## Matched: required clauses

| # | Clause | What must hold | Checked by |
|---|---|---|---|
| M1 | **Bytes** | The unit's compiled code, literal pools, alignment gaps and padding (and its `@data` range, if any) are byte-identical to the original over the whole span. | `diagnose.py` = IDENTICAL, then `gates.py` unit gate = PASS |
| M2 | **Location** | The unit starts and ends on existing `functions.txt` boundaries; it is compiled and linked **at the original address**; every function's exported symbol lands at its original address; every relocation expression in the unit is witnessed against the original bytes. `functions.txt` boundaries are not moved to make a unit fit. | `diagnose.py` span checks; `gates.py` exports + frozen relocation witnesses |
| M3 | **Whole image, no regression** | With the unit in the build, `bash build.sh` prints `MATCH`, and the integrated full-image gate plus the frozen **replay** of every previously matched unit pass, against a baseline frozen from the current tree (not the stale committed one). | `build.sh`; `inventory.py` → `gates.py --freeze` → `gates.py` replay |
| M4 | **Recipe** | Toolchain and global compiler flags are unchanged. The `@unit` header uses only the established per-unit options (`@fill`, `@poolalign`, `@data`, `-align16`, `-extra=a=400`). `-extra=a=400` appears exactly when the span's code shows it (`common.unit_options`; see below). | `gates.py` toolchain identity; `dod.py` header check |
| M5 | **Honest source** | No inline assembly or `#pragma`, except `#pragma inline_asm` helpers for instructions SHC cannot emit from C (see below); no numeric addresses for calls or function pointers; **no numeric address that points inside the executable image** (`BASE` up to its end): code and image data are referenced by symbol, so the C stays correct when the layout moves. RAM addresses beyond the image may stay numeric. No `volatile` added beyond what the Equivalent C had. | `diagnose.py` source audit; `dod.py` address and volatile scan (the pipeline names image addresses itself and re-proves M1) |
| M6 | **Interface** | The definition agrees with original-binary ABI evidence: incoming integer/FP registers and stack arguments, and observed result registers. No dummy parameters to steer allocation. Unused generated prototypes are not evidence. Historical extra-argument calls keep their witnessed call shape and are documented explicitly. | `matching/signatures.py` → pinned `signatures.json`; `dod.py` |
| M7 | **Behaviour cases** | The unit carries its functions' dev and holdout cases (`tests/<unit>/`), and `tools/equiv.py src/<unit>.c` reports every function EQUIVALENT. Byte identity already implies this; the check catches mis-bound cases and keeps `tests/equivalent.txt` true. | `equiv.py` |
| M9 | **Named** | Every function of the unit that was `FUN_…`/`thunk_FUN_…` gets a real name: lower_snake_case, two to six words, at most 48 characters, subsystem first, not generic, not already used, each with a one-sentence reason. The unit file gets one too. The rename is applied repo-wide (`tools/rename.py`: `functions.txt`, every caller, cases, docs), `asm/` is regenerated, every gate below runs on the renamed tree, the names and reasons go into `docs/names.md`, and each rename goes into the rename ledger `docs/matching/renames.json` (the only name changes the frozen-evidence validators accept; see `tools/renames.py`). Names from SDK signatures or earlier work are kept. | `dod.py` name rules; `rename.py`; the gates |
| M8 | **Recorded** | The regenerated registry counts every function of the unit as `matching_C`; `tools/consistency.py` is clean; the unit is committed alone (source, cases, any `symbols.txt` lines) with its evidence summary in the message. | `registry.py --evidence`; `consistency.py`; git |

Clauses run in this order: M9 validation, M5, M4–M6 static checks, M7 case move, the M9
rename, M7 `equiv.py`, M3 build, M1–M3 gates, M8. A unit that passes M1 but fails a later
clause is **not done**, and the tree is restored exactly. The pipeline returns it to
the agent stage with the failure (M5 or M6 usually), or parks it with the reason.

## What "done" deliberately does not claim

- **Runtime.** An in-place byte-identical unit runs exactly as the original. That is a
  consequence of M1–M3, not a separate emulator test. Nothing here says the game is
  playable from C.
- **A historical source file.** A unit is a range the compiler reproduces, not a proven
  original `.c` file. `docs/tumap.md` holds the translation-unit hypotheses.
- **Relocation.** M5 keeps the C relocatable, but a relink of the SHC objects at a new layout,
  where functions move relative to each other, is not done or proven here (`make shift` proves a
  uniform shift only).

## Tiers beyond Matched (tracked, not required)

| Tier | Meaning | Measure |
|---|---|---|
| **TU-complete** | Every function in the enclosing `docs/tumap.json` span is Matched, so the units together cover a whole compilation-unit hypothesis. | `matchpipe.py report` |
| **Data named** | The data the unit touches has meaningful names, not `data_…` (function names are already required by M9). | `symbols.txt` |

## Gaps this closes, relative to the existing gates

1. **Image addresses written as numbers.** The registry only screens numeric call
   targets. Numeric pointers into the image (tables such as `0x0c25d654`) pass every byte
   gate but break once the layout moves (M5).
2. **Interfaces.** Byte identity alone can admit dummy parameters and scratch-register
   returns. M6 checks incoming values and actual caller use in the binary. Generated
   reference prototypes often contain four unused placeholder parameters; agreement
   with those declarations is not a proof. See [signature evidence](signatures.md).
3. **Stale baseline.** The committed `docs/matching/baseline.json` is frozen against
   another worktree's `build.sh`, so `gates.py` fails on `main` without a fresh freeze (M3).
4. **Stale generated assembly.** `asm/` is gitignored and goes stale when `functions.txt`
   changes; the build then fails before any gate. The pipeline regenerates it.
5. **Positional nearness.** The retry queue's score drops to near 0 after one inserted
   instruction. The pipeline ranks by aligned instruction distance instead.

## `-extra=a=400`

SHC's hidden option `-extra=a=400` works around an SH-4 bug from the SHC 5.0 R07 release note
(a `MOV Rm,R0` directly followed by an instruction that uses R0 implicitly). With it, SHC 5.1
Release08 writes a `NOP` after every `MOV Rm,R0` outside a delay slot and schedules the copy
next to its use. Capcom compiled some modules with it: of the 10,150 functions, 1,983 show only
that NOP after their copies into R0, 727 show only plain copies, 5 show both, and the rest have
no evidence either way. A unit takes the option exactly when one of its functions shows the NOP
and none shows a plain copy (`common.unit_options`); a span with both is refused at intake.
Copies in a delay slot, before padding, or from R15 count for neither. The pipeline writes the
choice into the header, and `dod.py` checks that the header matches the code. Evidence:
`work/shc-r11` `notes/a400-search.md` (entity_set_mode_and_timer byte-identical with the option, cost 3
without); source: reshaped/shckit `docs/patches.md#drop-r0-move-nop`.

## Inline assembly (M5 exception)

Some original code uses FPU bank and matrix instructions that SHC does not emit from C:
`FRCHG`, `FSCHG`, `FTRV`, `FIPR` and `FMOV` with `DR`/`XD` registers (106 functions, about
50 KB, mostly SDK vector/matrix code). Such a unit may contain `#pragma inline_asm(name)`
helper functions, called from its C. Each helper body must contain at least one of those
instructions and at most 24 instructions; everything else in the unit is C, and no other
inline assembly or `#pragma` is allowed. `matching.registry.inline_asm_issues` checks this
for the gates, the registry and `dod.py`.

These units count as Matching C, and are also reported on their own: the registry's
`matching_C_inline_asm` count, a line in `tools/progress.py` and the registry summary. So the
share produced by pure C stays visible. The intake screen no longer refuses FPU bank code;
the brief lists the unit's FPU instructions and shows the helper form. The method follows the
Sonic Adventure decompilation, which writes its Ninja vector/matrix members this way
(github.com/reshaped/sonic-adventure, e.g. `sdk/ninja/njCalcVector.c` at 25a3d315), and
counts such bodies as assembly.

