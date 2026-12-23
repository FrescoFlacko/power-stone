#!/usr/bin/env python3
"""Audit SDK ownership without changing it (stdlib only).

python3 tools/sdkclass.py --work state/w6/msdkclass1
python3 tools/sdkclass.py --rerender     (docs/sdk-classification.md again from its JSON; nothing measured)

Reads installed ELF archives, original signature results and the ROM. Byte witnesses
are reconstructed, never accepted from a prior report's status. Outputs are evidence,
not C matching coverage or authorization to reassign code. No compiler/emulator runs.
"""
import os
import argparse
from bisect import bisect_right
from collections import Counter, defaultdict
import difflib
import hashlib
import json
from pathlib import Path
import re
import struct
import subprocess
import sys
sys.path.insert(0, str(Path(__file__).resolve().parent))
import relocation_claim  # noqa: E402  the relocation claim, worded once

ROOT = Path(__file__).resolve().parents[1]
LABELS = ('SDK-proven-bytes', 'SDK-proven-signature', 'SDK-by-range-only', 'likely-game', 'unknown')
# Exact game RAM leads, not a claim that all non-SDK RAM belongs to the game.
GAME_GLOBALS = {
    0x0C5325F8: 'P1 health', 0x0C535F30: 'P2 health',
    0x0C539868: 'P3 health', 0x0C53D1A0: 'P4 health',
    0x0C535BE4: 'P1 stones', 0x0C535C50: 'P1 power meter',
    0x0C535BB0: 'P1 logic object', 0x0C532928: 'P1 matrix',
    0x0C47471C: 'money', 0x0C473D04: 'item unlocks',
    0x0C474104: 'item counts', 0x0C473F04: 'material flags',
    0x0C474304: 'material counts', 0x0C473F84: 'text unlocks',
    0x0C475A04: 'HUD health P1', 0x0C475A08: 'HUD health P2',
    0x0C475A0C: 'HUD health P3', 0x0C475A10: 'HUD health P4',
    0x0C3EE000: 'entity pool',
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def identity(path):
    data = path.read_bytes()
    return dict(path=str(path), size=len(data), sha256=sha(data))


def hx(value):
    return '%08X' % value


def canonical(address):
    return address & 0x1FFFFFFF


def entries(text):
    out = []
    for line in text.splitlines():
        p = line.split('#')[0].split()
        if p and p[0] in ('F', 'D'):
            out.append(dict(kind=p[0], address=int(p[1], 16), size=int(p[2]), name=p[3]))
    return sorted(out, key=lambda r: r['address'])


def sdk_entries(text):
    out = []
    for number, line in enumerate(text.splitlines(), 1):
        p = line.split('#')[0].split()
        if not p:
            continue
        if p[0] == 'range':
            start, end = int(p[1], 16), int(p[2], 16)
            if start >= end:
                raise ValueError('invalid SDK interval')
            out.append(dict(kind='range', start=start, end=end, line=number, text=line))
        elif p[0] == 'func':
            out.append(dict(kind='func', start=int(p[1], 16), name=p[2], line=number, text=line))
        else:
            raise ValueError('unknown sdk.txt directive')
    return out


def membership(address, scopes):
    return [s['line'] for s in scopes if s['start'] == address or
            (s['kind'] == 'range' and s['start'] <= address < s['end'])]


def archive(data):
    """MW ar has a 48-byte name and 10-byte decimal length; odd entries may be unpadded."""
    if not data.startswith(b'!<arch>\n'):
        return
    pos = 8
    while pos < len(data):
        if data[pos:pos+1] == b'\n' and data[pos+59:pos+61] == b'`\n':
            pos += 1
        if data[pos+58:pos+60] != b'`\n':
            raise ValueError('bad archive header at '+str(pos))
        size = int(data[pos+48:pos+58])
        start = pos + 60
        if start + size > len(data):
            raise ValueError('truncated archive member')
        yield data[pos:pos+48].decode('latin1').strip(), start, data[start:start+size]
        pos = start + size


def cstr(data, pos):
    return data[pos:].split(b'\0', 1)[0].decode('latin1')


def elf(data):
    if data[:6] != b'\x7fELF\x01\x01' or struct.unpack_from('<H', data, 18)[0] != 42:
        raise ValueError('not little-endian SH ELF32')
    off = struct.unpack_from('<I', data, 32)[0]
    stride, count, names = struct.unpack_from('<HHH', data, 46)
    headers = [struct.unpack_from('<10I', data, off+i*stride) for i in range(count)]
    table = data[headers[names][4]:headers[names][4]+headers[names][5]]
    secs = [dict(index=i, name=cstr(table, h[0]), type=h[1], flags=h[2], offset=h[4],
                 size=h[5], link=h[6], info=h[7], entsize=h[9]) for i, h in enumerate(headers)]
    tabs, rels = {}, []
    for sec in secs:
        if sec['type'] != 2:
            continue
        strings = secs[sec['link']]
        names = data[strings['offset']:strings['offset']+strings['size']]
        syms = []
        for at in range(sec['offset'], sec['offset']+sec['size'], sec['entsize']):
            n, v, size, info, _, si = struct.unpack_from('<IIIBBH', data, at)
            syms.append(dict(name=cstr(names, n), value=v, size=size, type=info&15, section=si))
        tabs[sec['index']] = syms
    for sec in secs:
        if sec['type'] not in (4, 9):
            continue
        for at in range(sec['offset'], sec['offset']+sec['size'], sec['entsize']):
            dest, info = struct.unpack_from('<II', data, at)
            rels.append(dict(section=sec['info'], offset=dest, type=info&255,
                             symbol=tabs[sec['link']][info>>8],
                             addend=struct.unpack_from('<i', data, at+8)[0] if sec['type'] == 4 else None))
    return secs, [s for tab in tabs.values() for s in tab], rels


def section_bases(symbols, bindings, section_count):
    anchors = defaultdict(set)
    for sym in symbols:
        if sym['name'] in bindings and 0 < sym['section'] < section_count:
            anchors[sym['section']].add(bindings[sym['name']]-sym['value'])
    return {si: next(iter(values)) for si, values in anchors.items() if len(values) == 1}


def relocate(raw, start, section, address, relocations, bases, bindings):
    """Only fully resolved SH DIR32. Values come from symbols, never ROM fitting."""
    result, proof = bytearray(raw), []
    for r in relocations:
        if r['section'] != section:
            continue
        pos = r['offset']-start
        if pos >= len(raw) or pos+4 <= 0:
            continue
        if pos < 0 or pos+4 > len(raw) or r['type'] != 1 or r['addend'] is None:
            return None, []
        sym = r['symbol']
        if sym['section'] == section:
            value, via = address-start+sym['value'], 'same-section'
        elif sym['section'] == 0xFFF1:
            value, via = sym['value'], 'absolute'
        elif sym['name'] in bindings:
            value, via = bindings[sym['name']], 'named-binding'
        elif sym['section'] in bases:
            value, via = bases[sym['section']]+sym['value'], 'unique-section-base'
        else:
            return None, []
        stored = int.from_bytes(raw[pos:pos+4], 'little')
        value = (value+stored+r['addend']) & 0xFFFFFFFF
        result[pos:pos+4] = value.to_bytes(4, 'little')
        proof.append(dict(offset=pos, symbol=sym['name'], via=via, stored_addend=stored,
                          explicit_addend=r['addend'], value=hx(value)))
    return bytes(result), proof


def byte_witnesses(functions, rom, base, sdk, bindings):
    by_name = {f['name']: f for f in functions}
    by_addr = {f['address']: f for f in functions}
    witnesses, attempts, libs = defaultdict(list), Counter(), []
    candidates_seen = defaultdict(list)
    # A bounded raw search indexes the ROM once per distinct exported library span.
    raw_seen = set()
    for path in sorted(sdk.rglob('*.lib')):
        data = path.read_bytes()
        libs.append(identity(path))
        for member, offset, content in archive(data):
            if not content.startswith(b'\x7fELF'):
                continue
            secs, symbols, rels = elf(content)
            bases = section_bases(symbols, bindings, len(secs))
            for sym in symbols:
                si, start = sym['section'], sym['value']
                if not sym['name'].startswith('_') or not 0 < si < len(secs) or not secs[si]['flags'] & 4:
                    continue
                sec = secs[si]
                end = min([s['value'] for s in symbols if s['section'] == si and
                           s['value'] > start and s['type'] in (0, 2) and s['name'].startswith('_')]+[sec['size']])
                span = min(sym['size'] or end-start, sec['size']-start)
                if span <= 0:
                    continue
                candidates = {}
                if sym['name'][1:] in by_name:
                    f = by_name[sym['name'][1:]]
                    candidates[f['address']] = (f, 'name')
                if si in bases and bases[si]+start in by_addr:
                    f = by_addr[bases[si]+start]
                    candidates.setdefault(f['address'], (f, 'section-translation'))
                raw_span = content[sec['offset']+start:sec['offset']+start+span]
                # Independent of names/ranges. No trimmed tails, masked bytes or subspan credit.
                if span >= 24 and raw_span not in raw_seen and not any(
                        r['section'] == si and start-3 <= r['offset'] < start+span for r in rels):
                    raw_seen.add(raw_span)
                    at = rom.find(raw_span)
                    while at >= 0:
                        f = by_addr.get(base+at)
                        if f and f['size'] == span:
                            candidates.setdefault(f['address'], (f, 'verbatim-export-span'))
                        at = rom.find(raw_span, at+1)
                for f, method in candidates.values():
                    candidate = dict(library=str(path), member=member, archive_offset=offset,
                                     symbol=sym['name'], method=method, member_span=span)
                    if f['size'] > span or f['size'] <= 0:
                        candidate['status'] = 'extent-rejected'
                        candidates_seen[f['address']].append(candidate)
                        attempts['extent-rejected'] += 1
                        continue
                    raw = raw_span[:f['size']]
                    patched, relproof = relocate(raw, start, si, f['address'], rels, bases, bindings)
                    expected = rom[f['address']-base:f['address']-base+f['size']]
                    if patched is None:
                        attempts['unresolved-relocation'] += 1
                        candidate['status'] = 'unresolved-relocation'
                    elif patched != expected:
                        attempts['different-bytes'] += 1
                        candidate['status'] = 'different-bytes'
                        candidate['first_difference'] = next(i for i, (x, y) in enumerate(zip(patched, expected)) if x != y)
                    else:
                        attempts['full-exact'] += 1
                        candidate['status'] = 'full-exact'
                        witnesses[f['address']].append(dict(library=str(path), member=member,
                            archive_offset=offset, member_sha256=sha(content), symbol=sym['name'],
                            section=sec['name'], section_offset=start, member_span=span,
                            compared_bytes=f['size'], method=method, raw_equal=raw == expected,
                            original_sha256=sha(expected), relocated_sha256=sha(patched), relocations=relproof))
                    candidates_seen[f['address']].append(candidate)
    return witnesses, dict(attempts), libs, candidates_seen


def signature_witnesses(results, table, functions):
    names, by_hash = defaultdict(set), defaultdict(set)
    for number, line in enumerate(table.splitlines(), 1):
        p = line.split()
        if len(p) >= 4:
            names[p[3]].add((number, p[0]))
            by_hash[p[0]].add(p[3])
    by_addr = {f['address']: f for f in functions}
    proof, rejected = {}, []
    for number, line in enumerate(results.splitlines(), 1):
        p = line.split()
        if len(p) != 3 or p[0] != 'MATCH':
            continue
        address, name = int(p[1], 16), p[2]
        f = by_addr.get(address)
        table_rows = [(n, h) for n, h in names.get(name, ()) if by_hash[h] == {name}]
        if f and f['name'] in (name, name[1:] if name.startswith('_') else name) and table_rows:
            proof[address] = dict(result_line=number, result=line,
                table_rows=[dict(line=n, full_hash=h) for n, h in sorted(table_rows)],
                qualification='Historical unique ApplySigs result; FID not freshly recomputed; not full-byte proof.')
        else:
            rejected.append(dict(line=number, result=line, reason='entry/name/table mismatch'))
    return proof, rejected


def reachable(rom, base, start, size):
    """Conservative intra-function CFG; indirect tails stop; calls are not traversed."""
    end, todo, seen, pools, branches = start+size, [start], set(), [], []
    def word(pc):
        return int.from_bytes(rom[pc-base:pc-base+2], 'little')
    def visit(pc):
        if not start <= pc < end or pc+2 > base+len(rom) or pc in seen:
            return None
        seen.add(pc)
        w = word(pc)
        if w >> 12 == 13:
            at = ((pc+4) & ~3)+(w&255)*4
            if base <= at and at+4 <= base+len(rom):
                value = int.from_bytes(rom[at-base:at-base+4], 'little')
                pools.append(dict(site=hx(pc), pool=hx(at), value=hx(value)))
        return w
    while todo:
        pc = todo.pop()
        w = visit(pc)
        if w is None:
            continue
        disp12 = (w&4095)-(4096 if w&2048 else 0)
        disp8 = (w&255)-(256 if w&128 else 0)
        if w >> 12 in (10, 11):
            target = pc+4+disp12*2
            visit(pc+2)
            branches.append(dict(site=hx(pc), target=hx(target), kind='bsr' if w >> 12 == 11 else 'bra'))
            todo.append(pc+4 if w >> 12 == 11 else target)
        elif w&0xFF00 in (0x8900, 0x8B00, 0x8D00, 0x8F00):
            delayed = w&0xFF00 in (0x8D00, 0x8F00)
            if delayed:
                visit(pc+2)
            todo.extend((pc+4+disp8*2, pc+(4 if delayed else 2)))
        elif w in (0x000B, 0x002B) or w&0xF0FF in (0x402B, 0x0023):
            visit(pc+2)
        elif w&0xF0FF in (0x400B, 0x0003):
            visit(pc+2)
            todo.append(pc+4)
        else:
            todo.append(pc+2)
    return pools, branches


def label_for(byte, signature, in_range, globals_used):
    if byte:
        return LABELS[0]
    if signature:
        return LABELS[1]
    if globals_used:
        return LABELS[3]
    return LABELS[2] if in_range else LABELS[4]


def decode_split(text):
    out = bytearray()
    for width, value in re.findall(r"\.DATA\.([WB])\s+H'([0-9A-Fa-f]+)", text):
        out.extend(int(value, 16).to_bytes(2 if width == 'W' else 1, 'little'))
    return bytes(out)


def extraction(root, work, rom, base, functions):
    """Execute the real splitter twice; compare sources and reconstruct the whole ROM."""
    dest = work/'split'
    dest.mkdir(parents=True, exist_ok=True)
    command = [sys.executable, str(root/'tools/1-2-baseline/split_asm.py'),
               str(root/'1ST_READ.BIN'), hx(base), str(root/'functions.txt'), str(dest)]
    logs = []
    def run():
        r = subprocess.run(command, capture_output=True, text=True, check=True)
        logs.append(r.stdout.strip())
        names = (dest/'objects.txt').read_text().splitlines()
        return names, [sha((dest/'asm'/n).read_bytes()) for n in names]
    names, hashes = run()
    names2, hashes2 = run()
    if names != names2 or hashes != hashes2:
        raise ValueError('split_asm.py is not deterministic')
    rebuilt, spans, existing_diffs = bytearray(), {}, []
    for name in names:
        text = (dest/'asm'/name).read_text()
        chunk = decode_split(text)
        address = int(name.split('_')[0], 16)
        if address != base+len(rebuilt):
            raise ValueError('split gap/overlap')
        rebuilt.extend(chunk)
        spans[address] = dict(start=hx(address), end=hx(address+len(chunk)), size=len(chunk),
                              rom_sha256=sha(chunk), source_sha256=sha(text.encode()))
        old = root/'asm'/name
        if old.exists() and decode_split(old.read_text()) != chunk:
            existing_diffs.append(name)
    if rebuilt != rom:
        raise ValueError('split reconstruction differs from ROM')
    return dict(status='PASS', command=command, runs=logs, files=len(names),
                rebuilt_sha256=sha(rebuilt), deterministic_source_ledger_sha256=sha('\n'.join(hashes).encode()),
                existing_asm_byte_differences=existing_diffs,
                qualification='Original-ROM extraction only. Active C ownership/coverage is not inferred from split asm.'), spans


def render(report):
    lines = ['# SDK classification audit', '', '=== Step 6 of 8: Experience-driven agentic decomp ===', '',
             'Read-only evidence; no SDK ownership changes or C-generated matching credit.', '',
             'ROM SHA-256: `'+report['original']['sha256']+'`.', '',
             '| Label | sdk.txt functions | Original function bytes | Outside sdk.txt |',
             '|---|---:|---:|---:|']
    for label in LABELS:
        counts = report['counts'][label]
        lines.append('| %s | %d | %d | %d |' % (label, counts['sdk_functions'], counts['sdk_bytes'], counts['outside_functions']))
    lines += ['', 'Every listed function is in the JSON, including functions outside sdk.txt. Intervals are half-open. Empty evidence fields are omitted; incoming-reference samples are capped at four (complete counts and scratch ledger retained).', '',
              'Byte witnesses compare the complete functions.txt span (pool/padding included) with an exported ELF member span after fully resolved DIR32 relocations. No masking, tail trimming, fitted pointers or partial-span credit. Installed SYSROF-only code is not independently decoded here; the prior map reports zero SYSROF-only full witnesses. A witness establishes identical bytes, not historical source authorship. Small shared stubs can be coincidental.', '',
              'Signature witnesses are original unique MATCH lines checked against the signature table and current entry/name. They are historical FID evidence, not fresh full-byte or C proof. A current name, sdk.txt single entry, masked/position proposal, or range membership alone never becomes a signature proof.', '',
              'Likely-game requires a reachable PC-relative literal referring to an exact game RAM lead in docs/leads.md and no library/signature witness. Caller and data-reference lists are contextual candidates, not a complete call graph: loaded function pointers need not be calls, indirect targets and computed globals remain unresolved. Range-only and unknown labels deliberately preserve uncertainty.', '',
              '## Scope and edges', '']
    for scope in report['scopes']:
        lines.append('- Line %d: `%s`: %d functions / %d bytes; labels %s.' %
                     (scope['line'], scope['text'], scope['function_count'], scope['function_bytes'], scope['labels']))
    for annotation in report['range_annotations']:
        lines += ['', 'Range `%s-%s` contains %d bytes, of which %d are listed function bytes. Earliest/latest byte or signature witness envelope: `%s`; intervening code/data is unproven.' % (annotation['start'], annotation['end'], annotation['range_bytes'], annotation['listed_function_bytes'], annotation['witnessed_entry_envelope'])]
        for marker in annotation['markers']:
            lines.append('- `%s`: `%s` (ROM string witness; no nearby function ownership inferred).' % (marker['address'], marker['text']))
    for edge in report['edges']:
        lines += ['', 'Declared range edge `%s`: exact function boundary: **%s**; containing split span: `%s`.' %
                  (edge['address'], edge['exact_function_boundary'], edge['split_span']), '',
                  '| Address | Name | Label | sdk.txt |', '|---|---|---|---|']
        for row in edge['neighbors']:
            lines.append('| %s | %s | %s | %s |' % (row['address'], row['name'], row['label'], bool(row['sdk_lines'])))
    lines += ['', '## Extraction and prior-map reconciliation', '',
              'The actual split_asm.py ran twice in scratch with identical ordered source hashes. Decoding every emitted .DATA.W/.DATA.B reconstructs the entire ROM with the original SHA-256. Each sdk.txt function records both its function-byte hash and the complete split chunk hash; these extents can differ. Existing asm byte differences: %d.' % len(report['extraction']['existing_asm_byte_differences']), '',
              'Prior map declared %s full witnesses; fresh SDK-scope replay found %d. Prior expected count in the task was 1,002; the supplied map itself says 1,001. Differences are reported rather than reconciled by assumption.' %
              (report['prior_map']['declared_full_exact'], report['summary']['sdk_byte_proven']), '',
              'The declared range ends at the ROM EOF `%s`, not at a function boundary. Its first four entries are separated by large non-function spans; range membership does not prove these bytes are SH-4 SDK code. Game-specific asset strings inside the range demonstrate mixed data content; they do not establish that its four early function entries are game functions.' % report['image_end'], '',
              'Boundary neighbor labels do not prove a contiguous library interval. No unsupported range contraction is proposed. Outside-scope proven byte/signature entries are proposed individually in sdk-classification-proposed.diff; likely-game/range-only entries remain review obligations.', '',
              '## Outside-scope SDK witnesses and unproven library candidates', '', '| Address | Name | Label | Member / result |', '|---|---|---|---|']
    for r in report['functions']:
        if not r['sdk_lines'] and (r['label'].startswith('SDK-proven') or r.get('sdk_candidate_members')):
            candidate = next(iter(r.get('byte_witnesses', r.get('sdk_candidate_members', []))), {})
            lines.append('| %s | %s | %s | %s / %s |' % (r['address'], r['name'], r['label'], candidate.get('symbol', ''), candidate.get('status', 'complete-byte equality')))
    lines += ['', '## Likely game within declared SDK scope', '', '| Address | Name | Game globals |', '|---|---|---|']
    if not any(r['sdk_lines'] and r['label'] == 'likely-game' for r in report['functions']):
        lines += ['', 'No function in declared SDK scope met the narrow exact-global rule. This does not prove the range is free of game code.', '']
    for r in report['functions']:
        if r['sdk_lines'] and r['label'] == 'likely-game':
            lines.append('| %s | %s | %s |' % (r['address'], r['name'], ', '.join(x['name'] for x in r.get('game_global_references', []))))
    lines += ['', 'No relocation, shrink, layout/budget, VMU, runtime or playability result. ' + relocation_claim.MARKDOWN, '']
    return '\n'.join(lines)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', type=Path, default=ROOT)
    p.add_argument('--sdk', type=Path, default=Path(os.environ.get('SDK_PATH', os.path.expanduser('~/sdk/katana-r9'))))
    p.add_argument('--signature-results', type=Path, default=Path(os.environ.get('DC_WORK', os.path.expanduser('~/dc-work')))/'powerstone2/applysigs.txt')
    p.add_argument('--signature-table', type=Path, default=Path(os.environ.get('DC_SDK_ROOT', os.path.expanduser('~/sdk')))/'sigs-r9/katana-sdk.sigs')
    p.add_argument('--prior-map', type=Path, default=Path(os.environ.get('DC_WORK', os.path.expanduser('~/dc-work')))/'codex-tasks/sdk-library-map.json')
    p.add_argument('--work', type=Path)
    p.add_argument('--rerender', action='store_true',
                   help='re-render docs/sdk-classification.md from the committed JSON; classifies nothing')
    a = p.parse_args()
    if a.rerender:
        dest = a.root.resolve()/'docs/sdk-classification'
        dest.with_suffix('.md').write_text(render(json.loads(dest.with_suffix('.json').read_text())))
        return
    if a.work is None:
        p.error('--work is required')
    root, work = a.root.resolve(), a.work.resolve()
    if not a.sdk.is_dir() or not any(a.sdk.rglob('*.lib')):
        p.error('installed SDK libraries are required')
    if not work.is_relative_to(root/'state/w6'):
        p.error('scratch must be under state/w6/')
    work.mkdir(parents=True, exist_ok=True)
    rom = (root/'1ST_READ.BIN').read_bytes()
    if sha(rom) != 'a3dcd09a96045839dbbc35697eb4336e4eba79b52203a46bb2f8ee9a4ba2eed8':
        raise ValueError('unexpected original ROM hash')
    base = int((root/'BASE').read_text(), 16)
    all_entries = entries((root/'functions.txt').read_text())
    functions = [f for f in all_entries if f['kind'] == 'F']
    scopes = sdk_entries((root/'sdk.txt').read_text())
    bindings = {'_'+f['name']: f['address'] for f in all_entries}
    for file in ('symbols.txt', 'globals.txt'):
        if (root/file).exists():
            for line in (root/file).read_text().splitlines():
                q = line.split('#')[0].split()
                if len(q) >= 2:
                    value = int(q[0], 16)
                    key = '_'+q[1]
                    if key in bindings and bindings[key] != value:
                        raise ValueError('conflicting binding '+key)
                    bindings[key] = value
    byte, attempts, libs, candidates = byte_witnesses(functions, rom, base, a.sdk, bindings)
    signature, rejected = signature_witnesses(a.signature_results.read_text(), a.signature_table.read_text(), functions)
    extraction_result, chunks = extraction(root, work, rom, base, functions)
    rows, incoming = [], defaultdict(list)
    for f in functions:
        addr = f['address']
        pools, branches = reachable(rom, base, addr, f['size'])
        for ref in pools:
            incoming[canonical(int(ref['value'], 16))].append(dict(function=hx(addr), name=f['name'], kind='literal-pointer', site=ref['site']))
        for ref in branches:
            incoming[int(ref['target'], 16)].append(dict(function=hx(addr), name=f['name'], kind=ref['kind'], site=ref['site']))
        game = [dict(ref, name=GAME_GLOBALS[canonical(int(ref['value'], 16))], source='docs/leads.md') for ref in pools
                if canonical(int(ref['value'], 16)) in GAME_GLOBALS]
        lines = membership(addr, scopes)
        in_range = any(s['kind'] == 'range' and s['start'] <= addr < s['end'] for s in scopes)
        label = label_for(byte.get(addr), signature.get(addr), in_range, game)
        rows.append(dict(address=hx(addr), end=hx(addr+f['size']), size=f['size'], name=f['name'],
                         label=label, sdk_lines=lines, byte_witnesses=byte.get(addr, []),
                         signature_witness=signature.get(addr), game_global_references=game,
                         reason={LABELS[0]:'complete member-span equality', LABELS[1]:'historical unique FID match',
                                 LABELS[2]:'range membership without byte/signature/game-global witness',
                                 LABELS[3]:'exact game global reached; no library/signature witness',
                                 LABELS[4]:'no qualifying witness; a name/single sdk.txt assertion alone is insufficient'}[label],
                         sdk_candidate_members=candidates.get(addr, []) if not lines else [],
                         original_sha256=sha(rom[addr-base:addr-base+f['size']]),
                         split_chunk=chunks.get(addr) if lines else None))
    for r in rows:
        refs = incoming.get(int(r['address'], 16), [])
        if r['sdk_lines'] or r['sdk_candidate_members'] or r['label'] == 'likely-game':
            r['incoming_reference_candidate_count'] = len(refs)
            r['incoming_reference_candidates'] = refs[:4]
        # Omit empty fields and repeated prose; the label definitions apply to every row.
        if not r['sdk_lines'] and not r['sdk_candidate_members'] and r['label'] == 'unknown':
            del r['original_sha256']
        del r['reason']
        for key in list(r):
            if r[key] is None or r[key] == []:
                del r[key]
        r.setdefault('sdk_lines', [])
    (work/'incoming-reference-candidates.json').write_text(json.dumps(dict(incoming), separators=(',', ':'))+'\n')
    counts = {label: dict(sdk_functions=sum(bool(r['sdk_lines']) for r in rows if r['label'] == label),
                         sdk_bytes=sum(r['size'] for r in rows if r['label'] == label and r['sdk_lines']),
                         outside_functions=sum(not r['sdk_lines'] for r in rows if r['label'] == label)) for label in LABELS}
    range_annotations = []
    for scope in scopes:
        if scope['kind'] != 'range':
            continue
        lo, hi = scope['start'], scope['end']
        body = rom[max(lo-base, 0):min(hi-base, len(rom))]
        markers = []
        for match in re.finditer(rb'[ -~]{12,}', body):
            text = match.group().decode('ascii')
            if 'POWERSTONE' in text or 'Shinobi Library' in text or 'Shinobi Ver' in text:
                markers.append(dict(address=hx(lo+match.start()), size=len(match.group()),
                                    text=text, sha256=sha(match.group())))
        proven = [r for r in rows if scope['line'] in r['sdk_lines'] and r['label'].startswith('SDK-proven')]
        range_annotations.append(dict(start=hx(lo), end=hx(hi), range_bytes=hi-lo,
            listed_function_bytes=sum(r['size'] for r in rows if scope['line'] in r['sdk_lines']),
            witnessed_entry_envelope=[proven[0]['address'], proven[-1]['end']] if proven else None,
            markers=markers, qualification='Envelope is not contiguous coverage; markers prove mixed data content, not ownership of nearby functions.'))
    edges, starts = [], [int(r['address'], 16) for r in rows]
    for s in scopes:
        selected = [r for r in rows if s['line'] in r['sdk_lines']]
        s.update(function_count=len(selected), function_bytes=sum(r['size'] for r in selected), labels=dict(Counter(r['label'] for r in selected)))
        if s['kind'] == 'range':
            for address in (s['start'], s['end']):
                idx = bisect_right(starts, address)
                span = next((v for v in chunks.values() if int(v['start'], 16) <= address < int(v['end'], 16)), None)
                edges.append(dict(address=hx(address), exact_function_boundary=address in starts,
                                  split_span=span, neighbors=rows[max(0, idx-4):idx+4]))
    prior = json.loads(a.prior_map.read_text())
    report = dict(schema=1, task='msdkclass1', mode='READ-ONLY; NO OWNERSHIP CHANGES',
                  revision=subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=root, text=True).strip(),
                  original=identity(root/'1ST_READ.BIN'), scopes=scopes, counts=counts,
                  image_end=hx(base+len(rom)), label_definitions=dict(zip(LABELS, (
                      'Complete member-span equality after fully resolved relocation.',
                      'Historical unique FID match checked against current entry/name and table.',
                      'Declared range only: no byte/signature witness or exact known game global.',
                      'Exact known game global reached and no byte/signature witness.',
                      'No qualifying witness. A name or single sdk.txt assertion alone is insufficient.'))),
                  summary=dict(functions=len(rows), sdk_functions=sum(bool(r['sdk_lines']) for r in rows),
                               sdk_byte_proven=counts[LABELS[0]]['sdk_functions']),
                  inputs=[identity(root/n) for n in ('BASE', 'functions.txt', 'sdk.txt', 'symbols.txt', 'docs/leads.md', 'tools/1-2-baseline/split_asm.py', 'tools/sdkclass.py')]+
                         [identity(path) for path in (a.signature_results, a.signature_table, a.prior_map)],
                  libraries=libs, byte_comparison_attempts=attempts, signature_rejected=rejected,
                  prior_map=dict(declared_full_exact=prior['coverage']['full_exact_functions'],
                                 qualification='Prior summary is context; all credited ELF bytes freshly reconstructed.'),
                  extraction=extraction_result, range_annotations=range_annotations, edges=edges, functions=rows)
    dest = root/'docs/sdk-classification'
    dest.with_suffix('.json').write_text(json.dumps(report, separators=(',', ':'))+'\n')
    dest.with_suffix('.md').write_text(render(report))
    original_sdk = (root/'sdk.txt').read_text()
    additions = ['func %s %s # %s; msdkclass1 witness in docs/sdk-classification.json' %
                 (r['address'].lower(), r['name'], r['label']) for r in rows
                 if not r['sdk_lines'] and r['label'].startswith('SDK-proven')]
    proposed = original_sdk.rstrip()+'\n'+ ('\n'.join(additions)+'\n' if additions else '')
    patch = ''.join(difflib.unified_diff(original_sdk.splitlines(True), proposed.splitlines(True),
                                        fromfile='a/sdk.txt', tofile='b/sdk.txt'))
    (root/'docs/sdk-classification-proposed.diff').write_text(patch)
    print(json.dumps(dict(counts=counts, summary=report['summary'], extraction=extraction_result['status'], proposed_additions=len(additions)), indent=2))


if __name__ == '__main__':
    main()
