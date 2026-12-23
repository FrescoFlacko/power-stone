#!/usr/bin/env python3
"""Render the matching baseline inventory and attach compact measured gate results."""
import argparse
import collections
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from matching.core import identity
from matching.gates import ROOT
import srcpaths  # noqa: E402  C files anywhere under src/
import casefiles  # noqa: E402  tests/<file>/<function>.json or .json.gz
import relocation_claim  # noqa: E402  the relocation claim, worded once


def render(b, report):
    d = b['denominators']
    funcs = b['functions']
    lines = ['# Original-layout Matching-C baseline', '',
             'Owner direction: **Matching C is the main baseline.** This is an inventory and reproducible '
             'byte-matching gate delivery, not a new C decompilation or a playable full-C build.', '',
             'Baseline: `f437765c385588b542e0121a445e028bf765ce2e` on `work/matching-baseline`. '
             'No game source, layout, budget, cases, build recipe or existing tool behavior changed. '
             + relocation_claim.MARKDOWN + ' '
             'No shrink, relocation repair, emulator, installation or runtime work was performed.', '',
             '## Artifact and disc identity', '',
             '`%s` is **%d bytes**, SHA-256 `%s`.' % (b['artifact']['path'], b['artifact']['size'], b['artifact']['sha256']), '',
             'Three complete local GDI packages were read in place. Each GDI and every track, including audio, '
             'has the same size/hash across the three packages. The ISO9660 reader `tools/gdi_read.py` '
             'finds `/1ST_READ.BIN` at LBA 547487, with exactly the executable hash above. '
             'No game data was copied into this repository.', '',
             '| Component | Bytes | SHA-256 |', '|---|---:|---|']
    for f in b['packages'][0]['files']:
        lines.append('| `%s` | %d | `%s` |' % (Path(f['path']).name, f['size'], f['sha256']))
    lines += ['', 'Package locations:', '']
    lines += ['- `%s`'%p['files'][0]['path'] for p in b['packages']]
    lines += ['', 'Discovery: recursive readable `$HOME` search for GDI/CHD/CDI and track files. '
              'A broader mounted-filesystem search was stopped after permission failures/large Windows mounts; '
              'there is no claim of exhaustive host-wide absence. These three complete packages are sufficient '
              'for unchanged whole-package component identity. **A new full-C packaged image and a runtime '
              'playability result are NOT AVAILABLE.** No repackaging was performed. A missing GDI/track is '
              'reported as `NOT AVAILABLE`, never as a packaging pass.', '',
              '## Compiler and exact recipe', '', '| Tool | Version | SHA-256 |', '|---|---|---|']
    for t in b['toolchain']['tools'].values():
        lines.append('| `%s` | %s | `%s` |'%(Path(t['path']).name, t['version'], t['sha256']))
    lines += ['', 'The compiler version comes from its embedded EXE version string; the other versions also '
              'appear in command banners. All files next to SHC, including compiler components, are hashed '
              'in `baseline.json`. Execution uses the existing local wibo relay. Every shell sources '
              '`$DC_TOOLS/relay/codex-env.sh`.', '',
              '```text', 'shc src/<unit>.c -code=asm -object=<unit>.s',
              '    '+' '.join(b['toolchain']['compiler_flags']),
              '    <unit options, appended in order>',
              'fill.py <unit>.s <filled>.s <start> <end> [data piece/range/name]',
              '    --fill=<unit fill> --pool-align=<unit alignment>',
              'asmsh <filled>.s -object=<unit>.obj -cpu=sh4 -endian=little',
              'lnk -subcommand=build\\link.sub',
              'elf2bin -s 0C010000 build\\out.elf', '```', '',
              'A `-goptimize` unit is compiled with `-code=machinecode -object=<unit>.obj` and linked as is (no '
              '`fill.py`, no `asmsh`): SHC silently drops `-goptimize` under `-code=asm`, so that unit\'s `-code=asm` '
              'text is not the code the build links. `-code=asm` text is deterministic; an `.obj` also carries '
              'its compile time and output file name, so compare section bytes, not object files.', '',
              'The link subcommand file contains `elf`, `start P(0C010000)`, output, one `input` per object '
              'in `units.py objects.txt` order, C-used external symbol defines, and `exit`; no link optimization '
              'is added. Fresh gates preserve these directives/defines/order and add a map output while '
              'substituting freshly compiled C object paths. Retained assembler objects are the existing '
              'build objects, each hashed as a link input. The final full-image comparison checks all their bytes. '
              'The read-only gate does not independently reassemble every retained object.', '',
              '`make`/`make match` runs `bash build.sh`. Exact recipe/input hashes and ordered object '
              'list are in `baseline.json`; unit flags/fill/pool options appear below.', '',
              'SDK assembler diagnostics 816, 817, 874 and 875 are retained in the evidence. They arise '
              'with the existing `ALIGN=2` placement convention and defer section-relative boundary/displacement '
              'checks. Matching gates require exact linked bytes and symbol addresses. SHC warning 1300 '
              'is accepted only for the two declared CPU overrides (`-cpu=sh4` then `-cpu=sh3`); '
              'both flags are retained. Other warnings, errors, undefined symbols and linker diagnostics '
              'fail. This handling certifies no relocated/native-alignment safety.', '',
              '## True C-generated matching coverage', '',
              '| Exclusive function provenance | Functions / %d | Original function bytes / %d |' % (d['all_functions'], d['original_function_bytes']),
              '|---|---:|---:|']
    names = dict(compiled_C_matching='Compiled Matching C', compiled_C_inline_asm='C container with inline assembly',
                 retained_game_C_reference='Retained game asm, C reference exists',
                 retained_SDK_C_reference='Retained SDK/library asm, C reference exists',
                 retained_game_no_C='Retained game asm, no C definition',
                 retained_SDK_no_C='Retained SDK/library asm, no C definition',
                 retained_no_C_form='Retained no-C-form routines')
    for k, label in names.items():
        v = b['categories'].get(k, dict(functions=0, original_function_bytes=0))
        lines.append('| %s | %d | %d |'%(label, v['functions'], v['original_function_bytes']))
    lines += ['', 'The **403 functions / 40,450 function bytes** in **265 units** are freshly compiled, '
              'individually linked and compared against the original, then linked together with the retained '
              'complement. This is **3.97% of all functions and 2.15% of listed function bytes**. '
              'The complete image `MATCH` remains a mixed C/asm result.', '',
              '| Scope (`sdk.txt` classification) | All functions | All function bytes | Matching C functions | Matching C function bytes |',
              '|---|---:|---:|---:|---:|']
    for scope in ('game', 'SDK'):
        fs = [f for f in funcs if f[4] == scope]
        cs = [f for f in fs if f[3] == 'compiled_C_matching']
        lines.append('| %s | %d | %d | %d | %d |'%(scope, len(fs), sum(f[1] for f in fs), len(cs), sum(f[1] for f in cs)))
    lines += ['', '| Image/storage accounting | Bytes |', '|---|---:|',
              '| Entire executable | %d |'%d['executable_bytes'],
              '| C pipeline spans (including layout fill/pools/padding) | %d |'%d['C_pipeline_span_bytes'],
              '| Retained assembly image complement | %d |'%d['retained_image_bytes'],
              '| Listed function spans, including their literal pools | %d |'%d['original_function_bytes'],
              '| Outside listed function spans | %d |'%d['nonfunction_bytes'],
              '| Separate C `@data` spans in this baseline | 0 |',
              '| File-backed BSS bytes | 0 |',
              '| ELF load zero-fill (`memsz - filesz`) | 0 |', '',
              'The single loaded `P` section covers `[0C010000,0C304399)`. Its lack of separate data/BSS '
              'sections does not make every byte code: original data, tables, strings and padding remain '
              'inside retained P blobs and function pools. The 1,216,637-byte nonfunction complement is '
              '**not asserted to be entirely data**; startup/unlisted code may occur there. Runtime BSS '
              'outside the executable is not a stored byte range and is not covered by executable identity. '
              'The 46,320 C pipeline bytes are 1.50% of the image; 5,870 of these lie outside listed '
              'function sizes and are not credited as function bytes. No unit contains inline assembly. '
              'Machine-readable per-function provenance and exact unit/image spans are in `baseline.json`.', '',
              'Reconciliation: README reports `403 / 10010 (4.03%)`, using only functions that can be C. '
              'This inventory uses all 10,146 functions as its principal denominator, with the 136 no-C-form '
              'routines (62,264 bytes) separate. Of those, 91/20,620 bytes are game and 45/41,644 bytes SDK. '
              'All 10,010 Equivalent markers and corresponding documentation entries remain behavioral '
              'reference evidence only. There are no literal `MATCHING` tokens in `src/*.c`; the build '
              'selects 265 first-line `@unit` headers. `sdk-verified.txt` has no verified entries, and '
              '`sdk-identical.txt` is absent. Nothing from those markers is added to generated-C coverage.', '',
              'Established Equivalent case-file ownership split: generated 6,039 functions / 441,276 bytes; '
              'hand-written or named-file 3,971 / 1,377,320. This is not an authorship audit or byte-match '
              'proof. No new generated or hand-written game C was integrated this round.', '',
              '## Preserved branch assessment', '',
              '| Source state | Changed src files from main | Changed Matching-unit sources | Rebuilt here |',
              '|---|---:|---:|---|']
    for br in b['branches']:
        lines.append('| `%s` (%s) | %d | %d | %s |'%(br['revision'][:7], br['label'], br['changed_source_count'],
                      len(br['changed_matching_unit_sources']), 'yes' if br['artifact_rebuilt_this_round'] else 'no'))
    lines += ['', '**Use `f437765` as the reversible matching baseline.** All 265 existing Matching-unit '
              'source blobs are identical in the other two states, but their nonmatching C references differ. '
              '`aa824e7` explicitly integrates size-targeted shrink rounds and changes Makefile/relocation '
              'layout inputs. `218ffbd` contains progress/ABI/source changes. No other branch artifact was '
              'rebuilt or certified here. Their unchanged `@unit` blobs are evidence of preserved source '
              'identity, not proof of the rest of those trees. Keep their reference sources separately; '
              'do not import shrink rewrites as byte-match evidence. Per-file changes, git tree fingerprints '
              'and shrink commit subjects are recorded in JSON.', '',
              '## Reproducible gates and first-divergence diagnostics', '',
              '```sh', '. $DC_TOOLS/relay/codex-env.sh',
              'python3 tools/matching/gates.py --baseline docs/matching/baseline.json \\',
              '  --work state/w6/mbase1/replay',
              '# A single-unit check (also checks the frozen disc packages):',
              'python3 tools/matching/gates.py --baseline docs/matching/baseline.json \\',
              '  --work state/w6/mbase1/single --unit runtime_strcmp',
              'python3 -m unittest discover -s tools/tests', 'bash build.sh', '```', '',
              'Each invocation emits `gates.json` and `gates.md`; each compiled unit also emits '
              '`<unit>/result.json` and `.md`. These contain compiler versions/flags, input/output hashes, '
              'section hashes, symbol addresses and first-divergence diagnostics (unit, section, offset, '
              'expected/actual bytes, nearest symbol). Reports are under the requested `state/w6/` directory.', '',
              '1. **Per unit:** fresh C → SHC asm → existing fill.py → assembler → independent fixed-address '
              'link; compare every code and optional data byte against the original and all exports against '
              'expected addresses. Resolve every symbolic data operand independently against original bytes. '
              'Compare frozen symbolic instruction/data relocation expressions, sites and widths.',
              '2. **Integrated sections/symbols/bytes:** fresh C objects replace only their original object '
              'paths. Check frozen link order/recipe, nonoverlapping ELF load extents, every listed '
              'function/data symbol, and every original image byte. Missing/ambiguous file-backed bytes '
              'and BSS reads fail closed.',
              '3. **Executable identity:** compare both the fresh gate-linked binary and ordinary '
              '`build/out.bin` with the original, including length and SHA-256.',
              '4. **Packaging identity:** hash GDI plus every data/audio track and compare the disc '
              'executable with the repo original; a missing input is explicitly `NOT AVAILABLE`. '
              'This is unchanged package identity, not a newly constructed disc.', '',
              '**Relocation limit:** the original executable has no historical relocation records. '
              'The frozen expressions come from a fresh compile whose linked bytes match the original. '
              'They are expected relocation-site witnesses, not a reconstructed historical Hitachi '
              'object table. Link bytes, symbols and expression-shape checks are independent checks '
              'of the encoded result. A same-valued symbol alias expression change is detected even '
              'when final bytes alone would be unchanged.', '',
              '`--freeze` is explicit baseline creation/promotion, never an automatic repair. It stores '
              'new relocation witnesses only after the applicable original-byte gates pass; it never '
              'updates expected original bytes. Normal replay omits it. To regenerate an inventory '
              'without touching the frozen baseline:', '', '```sh',
              'python3 tools/matching/inventory.py --out state/w6/mbase1/inventory.json \\',
              '  --work state/w6/mbase1/inventory \\',
              '  --gdi "/path/to/games/powerstone1/Power Stone (USA).gdi"', '```', '',
              'Negative tests include real SDK synthetic fixtures: code byte mutation first offset **0**; '
              'data mutation **4**; external relocation target mutation **8**; reversed linked object '
              'order **0**. Additional tests detect alias-expression changes at relocation offset **2**, '
              'order metadata before linking, truncation/extension, overlapping/missing loads, and '
              'unmodeled assembly directives. Fixtures contain synthetic bytes, not game data.', '',
              '## Proposed single Matching-C pilot (not implemented)', '',
              '**`runtime_app_sins`, `[0C1A2A44,0C1A2A68)`, 36 pipeline bytes / 32 function bytes.** '
              'The preceding `_app_coss` unit ends at 0C1A2A44 after its complete pool. This helper '
              'has no calls/BSRs, one six-iteration polynomial loop, one private four-byte pool entry '
              'at 0C1A2A64, and the next `_add` entry begins at 0C1A2A68. Existing Equivalent C is '
              'in `src/gen_d.c`; retained asm currently supplies the bytes. The adjacent Matching-C '
              '`src/_app_coss.c` provides a concrete compiler-style lead.', '',
              'Difficulty: small/moderate. SHC must choose the original float registers, `FMAC` operand '
              'order and delay-slot schedule, and keep the final multiply separate. Do not replace '
              'the FMAC behavior with separately rounded arithmetic or weaken cases. The coefficient '
              'table at 0C20AD3C needs a named binding (proposed `app_sin_coefficients`) in a future '
              'authorized pilot; this round adds no binding or C. Size/classification/pool checks '
              'reported correct size, C-feasible with FMAC caution, and that unbound data target.', '',
              'Freeze `tests/gen_d/runtime_app_sins.json`: **18 dev, then 18 holdout**; SHA-256 '
              '`a923b00f10aaf045284a03c59bb32a1cdc6eef58c1cc1d9a728a0cd01e65a9d5`. '
              'Existing documentation reports **16/16 instructions** reached. Those are existing '
              'records, not a new equivalence run this round. Frozen source/case/neighbor hashes are '
              'attached in JSON. Any further cases must add evidence without replacing this frozen set.', '',
              'After a future authorized extraction into `src/runtime_sin_poly.c` with '
              '`/* @unit 0c1a2a44-0c1a2a68 @fill 00 */`, the named coefficient binding and unchanged cases, '
              'the exact proof commands are:', '', '```sh',
              '. $DC_TOOLS/relay/codex-env.sh',
              'python3 tools/1-2-baseline/checksizes.py runtime_app_sins',
              'python3 tools/5-generated/classify.py runtime_app_sins',
              'python3 tools/6-agentic/poollist.py runtime_app_sins',
              '# Keep original cases in tests/runtime_sin_poly/runtime_app_sins.json byte-for-byte.',
              '# Dev must pass before holdout; equiv.py enforces that sequence:',
              'prlimit --as=6000000000 timeout 1800 python3 tools/equiv.py src/runtime_sin_poly.c',
              'bash build.sh',
              'python3 tools/matching/inventory.py --out state/w6/pilot/candidate.json \\',
              '  --work state/w6/pilot/inventory \\',
              '  --gdi "/path/to/games/powerstone1/Power Stone (USA).gdi"',
              'python3 tools/matching/gates.py --baseline state/w6/pilot/candidate.json \\',
              '  --work state/w6/pilot/unit --unit runtime_sin_poly --freeze',
              'python3 tools/matching/gates.py --baseline state/w6/pilot/candidate.json \\',
              '  --work state/w6/pilot/full --freeze',
              'python3 tools/matching/gates.py --baseline state/w6/pilot/candidate.json \\',
              '  --work state/w6/pilot/replay',
              'python3 -m unittest discover -s tools/tests', 'bash build.sh', '```', '',
              'The pilot is accepted only when all these gates pass; a mixed `MATCH` by itself is '
              'insufficient. No pilot source extraction or equivalence run was performed here.', '',
              '## Measured delivery results', '',
              'All 265 per-unit gates, integrated load/symbol/byte checks, both executable comparisons '
              'and all three package gates **PASS**. The integrated map checks **10,146 required symbols** '
              '(10,147 total exports, including the base blob) and one original-size P load. '
              'The full unittest suite passes **147 tests**, including the four real SDK negative fixtures '
              'and a separate-data/cross-piece-relocation fixture. '
              '`bash build.sh` prints **MATCH**. No memory limit was hit; no cases or step budgets were changed. '
              'Progress was read with its optional README/badge writes redirected to scratch. '
              'No runtime, whole-C playability or relocation-layout safety follows from these results.', '',
              'Full machine evidence: `%s` (SHA-256 `%s`).' % (report['path'], report['sha256']), '',
              '## Per-unit inventory', '',
              'All spans below are freshly verified C pipeline spans. Function counts/bytes use '
              '`functions.txt`; spans include literal pools and selected fill. All units have no separate '
              '`@data` range here. Common compiler flags are above; options shown are appended.', '',
              '| Unit | Span | Functions | Function bytes | Fill | Pool align | Extra flags |',
              '|---|---|---:|---:|---|---|---|']
    for u in b['units']:
        fs = [f for f in funcs if u['start'] <= f[0] < u['end']]
        lines.append('| `%s` | `%08X-%08X` | %d | %d | `%s` | %s | `%s` |'%(
            u['name'], u['start'], u['end'], len(fs), sum(f[1] for f in fs),
            u['fill'], u['poolalign'], ' '.join(u['options']) or '—'))
    return '\n'.join(lines)+'\n'


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--baseline', type=Path, required=True)
    p.add_argument('--gates', type=Path, required=True)
    p.add_argument('--markdown-only', action='store_true', help='render without changing the frozen JSON input')
    a = p.parse_args()
    b = json.loads(a.baseline.read_text())
    report = json.loads(a.gates.read_text())
    if report['status'] != 'PASS':
        p.error('a passing gate result is required')
    spans, at = [], int((ROOT/'BASE').read_text(), 16)
    for u in sorted(b['units'], key=lambda u: u['start']):
        if at < u['start']:
            spans.append([at, u['start'], 'retained_asm', None])
        spans.append([u['start'], u['end'], 'C_pipeline', u['name']])
        at = u['end']
    end = int((ROOT/'BASE').read_text(), 16)+b['artifact']['size']
    if at < end:
        spans.append([at, end, 'retained_asm', None])
    b['image_span_columns'] = ['start', 'end_exclusive', 'provenance', 'unit']
    b['image_spans'] = spans
    b['pilot'] = dict(function='runtime_app_sins', unit='runtime_sin_poly', span=[0x0c1a2a44, 0x0c1a2a68],
                      implemented=False, source=identity(srcpaths.source('gen_d', ROOT) or ROOT/'src/gen_d.c'),
                      cases=identity(casefiles.find(ROOT/'tests/gen_d/runtime_app_sins.json')
                                     or ROOT/'tests/gen_d/runtime_app_sins.json'),
                      dev=18, holdout=18, recorded_instruction_coverage=[16, 16],
                      neighbor=identity(srcpaths.source('_app_coss', ROOT) or ROOT/'src/_app_coss.c'),
                      needed_future_binding=dict(name='app_sin_coefficients', address=0x0c20ad3c))
    b['measured_gate_summary'] = dict(evidence=identity(a.gates), status=report['status'],
        gate_counts=dict(collections.Counter(g['status'] for g in report['gates'])),
        nonunit_results=[{k: v for k, v in g.items() if k not in ('inputs',)}
                         for g in report['gates'] if not g['gate'].startswith('unit:')])
    b['recipe']['compiler'] = 'shc src/<unit>.c -code=asm -object=<unit>.s <common flags> <unit options>'
    if not a.markdown_only:
        b['validation'] = {name: identity(ROOT/'state/w6/mbase1'/name) for name in
                           ('unittest.log', 'unittest.exit', 'build-match.log', 'build-match.exit', 'progress.log')}
        a.baseline.write_text(json.dumps(b, separators=(',', ':'))+'\n')
    a.baseline.with_suffix('.md').write_text(render(b, identity(a.gates)))


if __name__ == '__main__':
    main()
