#!/usr/bin/env python3
"""Inventory original-layout matching provenance. Does not run equivalence or edit progress."""
import argparse
import collections
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from matching.core import digest, elf_loads, identity, sections
from matching.gates import ROOT, SDK, command, packaging, units
import srcpaths


def git(*args):
    top = command(['git', 'rev-parse', '--show-toplevel'])
    if top.returncode:
        raise ValueError('Git repository unavailable from %s: %s' % (ROOT, top.stderr.strip()))
    r = command(['git', '-C', top.stdout.strip(), *args])
    if r.returncode:
        raise ValueError('Git lookup failed in %s (%s): %s' % (
            top.stdout.strip(), ' '.join(args), r.stderr.strip()))
    return r.stdout


def tree(ref, prefix):
    return {p: h for _, h, p in re.findall(r'^(\d+) blob (\w+)\t(.*)$',
                                         git('ls-tree', '-r', ref, '--', prefix), re.M)}


def branches(us):
    legacy = [('f437765', 'main / work/matching-baseline'),
              ('aa824e7', 'work/wt (held shrink integration)'),
              ('218ffbd', 'work/w2 (progress/ABI branch)')]
    refs = []
    for ref, label in legacy:
        try:
            git('rev-parse', '--verify', ref + '^{commit}')
            refs.append((ref, label))
        except ValueError:
            pass
    if not refs:
        refs = [('HEAD', 'main')]
    base = refs[0][0]
    original = tree(base, 'src/')
    out = []
    for ref, label in refs:
        sources = tree(ref, 'src/')
        changed = sorted(p for p in original.keys() | sources.keys() if original.get(p) != sources.get(p))
        # By stem: a unit's file may sit in any folder under src/ at either revision.
        by_stem = lambda t: {Path(p).stem: h for p, h in t.items() if p.endswith('.c')}
        old_stems, new_stems = by_stem(original), by_stem(sources)
        unit_changed = sorted(srcpaths.source_rel(u['name'], ROOT) for u in us
                              if old_stems.get(u['name']) != new_stems.get(u['name']))
        tools = git('diff', '--name-only', base, ref, '--', 'build.sh', 'Makefile', 'layout.txt', 'layout-reloc.txt', 'functions.txt', 'symbols.txt').splitlines()
        history = git('log', '--format=%h %s', base+'..'+ref)
        out.append(dict(label=label, revision=git('rev-parse', ref).strip(),
                        changed_source_files=changed, changed_source_count=len(changed),
                        changed_matching_unit_sources=unit_changed,
                        changed_build_and_layout_inputs=tools,
                        shrink_history=[x for x in history.splitlines() if re.search(r'shrink|hoist|size|reduction', x, re.I)],
                        source_tree_sha256=digest(json.dumps(sources, sort_keys=True).encode()),
                        artifact_rebuilt_this_round=ref == base))
    return out


def inventory(work, gdis):
    sys.path.insert(0, str(ROOT/'tools'))
    import toolpath  # noqa: F401: use the project's read-only definition/classifier helpers
    import consistency
    import classify
    us = units()
    exe = (ROOT/'1ST_READ.BIN').read_bytes()
    base = int((ROOT/'BASE').read_text(), 16)
    funcs = []
    for line in (ROOT/'functions.txt').read_text().splitlines():
        p = line.split()
        if p and p[0] == 'F':
            funcs.append((int(p[1], 16), int(p[2]), p[3]))
    defs = consistency.definitions()
    eq = set((ROOT/'tests/equivalent.txt').read_text().split())
    sdk_ranges, sdk_at = [], set()
    for line in (ROOT/'sdk.txt').read_text().splitlines():
        p = line.split()
        if p and p[0] == 'range':
            sdk_ranges.append((int(p[1], 16), int(p[2], 16)))
        elif p and p[0] == 'func':
            sdk_at.add(int(p[1], 16))
    rows, buckets, reasons = [], collections.defaultdict(lambda: [0, 0]), {}
    ownership = bytearray(len(exe))
    for u in us:
        u['inline_assembly'] = '#pragma inline_asm' in Path(u['source']['path']).read_text()
        u['functions'] = []
    # Clamp tail-shared / multi-entry function spans to the next listed start (matches split_asm.py)
    funcs = sorted(funcs, key=lambda x: x[0])
    clamped = []
    for idx_f, (address, size, name) in enumerate(funcs):
        if idx_f + 1 < len(funcs) and address + size > funcs[idx_f + 1][0]:
            size = funcs[idx_f + 1][0] - address
        clamped.append((address, size, name))
    funcs = clamped
    for address, size, name in funcs:
        u = next((u for u in us if u['start'] <= address < u['end']), None)
        library = address in sdk_at or any(lo <= address < hi for lo, hi in sdk_ranges)
        no_c = []
        if u:
            category = 'compiled_C_inline_asm' if u['inline_assembly'] else 'compiled_C_matching'
            u['functions'].append(name)
            files = [u['name']]
        else:
            files = defs.get(name, [])
            if not (name in eq):
                no_c = classify.no_c_form(exe, base, address, size)
            category = ('retained_no_C_form' if no_c else
                        ('retained_SDK_C_reference' if files else 'retained_SDK_no_C') if library else
                        ('retained_game_C_reference' if files else 'retained_game_no_C'))
        if no_c:
            reasons[name] = no_c
        if not base <= address <= address+size <= base+len(exe):
            raise ValueError('invalid function bounds '+name)
        if any(ownership[address-base:address-base+size]):
            raise ValueError('overlapping function sizes '+name)
        ownership[address-base:address-base+size] = b'\x01'*size
        buckets[category][0] += 1
        buckets[category][1] += size
        rows.append([address, size, name, category, 'SDK' if library else 'game', files, name in eq])
    r = command([sys.executable, ROOT/'tools/1-2-baseline/units.py', 'objects.txt'])
    if r.returncode:
        raise ValueError(r.stderr)
    c_spans = sum(u['end']-u['start']+((u['data'][1]-u['data'][0]) if u['data'] else 0) for u in us)
    artifacts = [identity(ROOT/p) for p in ('1ST_READ.BIN', 'build/out.bin', 'build/out.elf')]
    inputs = [identity(ROOT/p) for p in ('BASE', 'build.sh', 'Makefile', 'functions.txt', 'symbols.txt',
                                        'objects.txt', 'sdk.txt', 'tools/1-2-baseline/units.py',
                                        'tools/1-2-baseline/fill.py', 'tests/equivalent.txt')]
    inputs += [identity(ROOT/p) for p in ('tools/hooks/pre-commit', 'tools/buildcache.py')
               if (ROOT/p).is_file()]
    # Every file under src/ (recursively) and include/.
    source_inputs = [identity(p) for folder in srcpaths.INCLUDE_DIRS if (ROOT/folder).is_dir()
                     for p in sorted((ROOT/folder).rglob('*')) if p.is_file()]
    source_inputs.sort(key=lambda x: x['path'])
    asm_inputs = [identity(ROOT/'asm'/p) for p in (ROOT/'objects.txt').read_text().split()]
    packages = [packaging(x) for x in gdis]
    markers = []
    for p in srcpaths.c_files(ROOT):
        if re.search(r'\bMATCHING\b', p.read_text(errors='replace')):
            markers.append(dict(file=str(p.relative_to(ROOT)), unit=any(p.stem == u['name'] for u in us)))
    doc = (ROOT/'README.md').read_text()
    readme_matching = next((l for l in doc.splitlines() if l.startswith('| Matching C |')), None)
    eq_doc = (ROOT/'docs/equivalent.md').read_text()
    documented = re.findall(r'^### (\w+) .*?`(src/[^`]+)`', eq_doc, re.M)
    result = dict(schema=1, task='mbase1', revision=git('rev-parse', 'HEAD').strip(),
                  artifact=artifacts[0], artifacts=artifacts, inputs=inputs,
                  source_inputs=source_inputs,
                  # Hash each retained source without embedding game bytes in documentation.
                  asm_input_count=len(asm_inputs),
                  asm_inputs_manifest_sha256=digest(json.dumps(asm_inputs, sort_keys=True).encode()),
                  toolchain=SDK(work).evidence(), units=us,
                  function_columns=['address', 'original_function_bytes', 'name', 'provenance', 'scope', 'C_files', 'Equivalent_marker'],
                  functions=rows, no_C_form_reasons=reasons,
                  categories={k: dict(functions=v[0], original_function_bytes=v[1]) for k, v in sorted(buckets.items())},
                  denominators=dict(all_functions=len(funcs), original_function_bytes=sum(s for _, s, _ in funcs),
                                    executable_bytes=len(exe), C_pipeline_span_bytes=c_spans,
                                    nonfunction_bytes=len(exe)-sum(ownership),
                                    unit_function_bytes=sum(s for a, s, n in funcs if any(u['start'] <= a < u['end'] for u in us)),
                                    retained_image_bytes=len(exe)-c_spans),
                  recipe=dict(build=identity(ROOT/'build.sh'), makefile=identity(ROOT/'Makefile'),
                              link_sub=identity(ROOT/'build/link.sub'),
                              compiler='shc src/<unit>.c -code=asm -object=<unit>.s <common flags> <unit options>',
                              compile_flags='common flags + each unit options (in order, last option wins)',
                              fill='fill.py: declared range, fill pattern, pool alignment; optional separate @data piece',
                              assembler='asmsh <filled.s> -object=<unit>.obj -cpu=sh4 -endian=little',
                              linker='lnk -subcommand=build/link.sub (elf, start P(BASE), objects in frozen order, defines, exit)',
                              converter='elf2bin -s BASE build/out.elf',
                              make_match='bash build.sh'),
                  link_order=r.stdout.splitlines(), sections=sections(elf_loads((ROOT/'build/out.elf').read_bytes())),
                  packages=packages, branches=branches(us),
                  reconciliation=dict(README_matching_row=readme_matching, MATCHING_markers=markers,
                                      docs_equivalent_entries=len(documented),
                                      equivalent_markers=len(eq),
                                      warning='Equivalent records and SDK identical/source markers do not establish C in the final image.'),
                  qualifications=['Original function sizes include literal pools; these are not instruction-only byte counts.',
                                  'C pipeline spans include fill.py alignment/reserve/tail bytes, not all compiler instruction bytes.',
                                  'Nonfunction complement contains data/padding and unlisted/startup bytes; not asserted to be all data.',
                                  'Original-layout output has no ELF section headers; program-header loads and fresh linker map supply section/symbol checks.',
                                  'BSS is not stored in 1ST_READ.BIN; zero-fill is measured as memsz-filesz per load, not inferred from symbol names.',
                                  'No-C-form classification is run on retained functions without an Equivalent marker, matching progress.py scope.',
                                  'Other branch sources are inspected by git objects, not checked out, compiled or certified.'])
    # Keep the per-function table compact while retaining every denominator/owner.
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--out', type=Path, required=True)
    p.add_argument('--work', type=Path, required=True)
    p.add_argument('--gdi', action='append', default=[])
    a = p.parse_args()
    a.work = a.work.resolve()
    if not a.work.is_relative_to(ROOT/'state/w6'):
        p.error('--work must be under state/w6/')
    a.work.mkdir(parents=True, exist_ok=True)
    result = inventory(a.work, a.gdi)
    a.out.parent.mkdir(parents=True, exist_ok=True)
    # Arrays avoid a multi-megabyte repetition of column names.
    a.out.write_text(json.dumps(result, separators=(',', ':'))+'\n')
    print(json.dumps(dict(categories=result['categories'], denominators=result['denominators']), indent=2))


if __name__ == '__main__':
    main()
