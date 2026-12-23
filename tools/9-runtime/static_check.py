#!/usr/bin/env python3
"""Compare a flat Dreamcast executable with the original, before runtime testing.

static_check.py ORIGINAL.bin REBUILT.bin [layout.txt | --no-layout] [--pointer-map moves.json]
Without layout, requires byte identity. With layout, permits game/fill changes only.
Optional pointer-map: {"old_function_address_hex": "new_function_address_hex"}.
Only aligned words naming known game function entries can follow that map; all
other bytes outside game/fill must be identical. No proof of C provenance is made.
"""
import argparse
import hashlib
import json
from pathlib import Path
import struct

ROOT = Path(__file__).resolve().parents[2]
MASK = 0x1fffffff


def hexint(value):
    return int(value, 16) if isinstance(value, str) else int(value)


def canonical(address):
    return address & MASK


def read_layout(path, base, size):
    if path is None:
        return {}
    regions = {}
    for line in Path(path).read_text().splitlines():
        fields = line.split('#', 1)[0].split()
        if not fields:
            continue
        if len(fields) not in (2, 3) or fields[0] in regions:
            raise ValueError('malformed/duplicate layout region: ' + line)
        lo = hexint(fields[1])
        hi = hexint(fields[2]) if len(fields) == 3 else None
        if hi is not None and lo >= hi:
            raise ValueError('empty/reversed layout region: ' + line)
        regions[fields[0]] = (lo, hi)
    if 'game' not in regions:
        raise ValueError('layout must define a game region')
    for name in ('game', 'fill'):
        if name in regions:
            lo, hi = regions[name]
            if hi is None or not base <= lo < hi <= base + size:
                raise ValueError(name + ' must be a bounded region inside the executable')
    if 'fill' in regions:
        a, b = regions['fill'], regions['game']
        if max(a[0], b[0]) < min(a[1], b[1]):
            raise ValueError('game and fill overlap')
    if 'spare' in regions:
        raise ValueError('spare RAM layout is a test build, not a same-size release candidate')
    return regions


def elf_metadata(path, binary=None, base=None):
    data = Path(path).read_bytes()
    if len(data) < 52 or data[:7] != b'\x7fELF\x01\x01\x01':
        raise ValueError('expected ELF32 little endian version 1: ' + str(path))
    fields = struct.unpack_from('<HHIIIIIHHHHHH', data, 16)
    kind, machine, version, entry, phoff, shoff, flags, ehsize, phsize, phnum, shsize, shnum, names = fields
    if kind != 2 or machine != 42 or version != 1 or ehsize != 52:
        raise ValueError('expected an SH executable ELF: ' + str(path))
    if shnum and (shsize != 40 or names >= shnum or shoff + shsize * shnum > len(data)):
        raise ValueError('invalid/unsupported ELF section table')
    sections = [struct.unpack_from('<IIIIIIIIII', data, shoff + i * shsize) for i in range(shnum)]
    if sections:
        string_section = sections[names]
        strings = data[string_section[4]:string_section[4] + string_section[5]]
    result = []
    for section in sections:
        name, typ, flg, addr, offset, size, link, info, align, entsize = section
        if typ != 8 and offset + size > len(data):
            raise ValueError('ELF section outside file')
        if name >= len(strings):
            raise ValueError('ELF section name outside string table')
        result.append({'name': strings[name:].split(b'\0', 1)[0].decode('ascii', 'replace'),
                       'type': typ, 'flags': flg, 'address': '%08x' % addr,
                       'size': size, 'alignment': align})
    if not phnum or phsize != 32 or phoff + phsize * phnum > len(data):
        raise ValueError('invalid/unsupported ELF program table')
    programs = []
    loaded = bytearray(len(binary)) if binary is not None else None
    for i in range(phnum):
        typ, offset, addr, physical, filesz, memsz, flg, align = struct.unpack_from('<IIIIIIII', data, phoff + i * phsize)
        if filesz > memsz or offset + filesz > len(data):
            raise ValueError('invalid ELF program extent')
        programs.append({'type': typ, 'address': '%08x' % addr, 'physical': '%08x' % physical,
                         'file_size': filesz, 'memory_size': memsz, 'flags': flg, 'alignment': align})
        if typ == 1 and filesz and binary is not None:
            start = addr - base
            if start < 0 or start + filesz > len(binary) or data[offset:offset + filesz] != binary[start:start + filesz]:
                raise ValueError('ELF LOAD bytes do not match the supplied flat BIN')
            loaded[start:start + filesz] = b'\1' * filesz
    if binary is not None and (not base <= entry < base + len(binary) or not loaded[entry - base]):
        raise ValueError('ELF entry is outside initialized LOAD data')
    return {'entry': '%08x' % entry, 'machine': machine, 'flags': flags,
            'sections': result, 'programs': programs,
            'section_note': 'ELF has no section table; compare LOAD segments and layout regions' if not sections else 'Section table present'}


def check(original, rebuilt, base, regions, moves=None, entries=None, entry=None, entry_bytes=32):
    errors = []
    result = {'original_size': len(original), 'rebuilt_size': len(rebuilt),
              'original_sha256': hashlib.sha256(original).hexdigest(),
              'rebuilt_sha256': hashlib.sha256(rebuilt).hexdigest(),
              'base': '%08x' % base, 'regions': [], 'pointer_changes': [],
              'unexpected_changes': [], 'errors': errors,
              'format': 'flat BIN: no section table or encoded entry; layout supplies regions',
              'c_provenance': 'Not checked: build owner must audit proven-C/no-C-form selection.'}
    if not original or len(original) != len(rebuilt):
        errors.append('nonempty original/rebuilt sizes must be equal')
        return result
    entry = base if entry is None else entry
    if entry_bytes < 2 or entry_bytes % 2 or entry % 2 or not base <= entry < entry + entry_bytes <= base + len(original):
        raise ValueError('invalid entry address/size')
    offset = entry - base
    result['entry'] = {'address': '%08x' % entry, 'bytes_checked': entry_bytes,
                       'unchanged': original[offset:offset + entry_bytes] == rebuilt[offset:offset + entry_bytes],
                       'basis': 'caller-specified raw entry, default BASE; optional ELF entry checked separately'}
    if not result['entry']['unchanged']:
        errors.append('entry instructions changed')
    mutable = bytearray(len(original))
    for name in ('game', 'fill'):
        if name not in regions:
            continue
        lo, hi = regions[name]
        start, end = lo - base, hi - base
        mutable[start:end] = b'\1' * (end - start)
        a, b = original[start:end], rebuilt[start:end]
        result['regions'].append({'name': name, 'start': '%08x' % lo, 'end': '%08x' % hi,
                                  'size': end - start,
                                  'changed_bytes': sum(x != y for x, y in zip(a, b)),
                                  'original_sha256': hashlib.sha256(a).hexdigest(),
                                  'rebuilt_sha256': hashlib.sha256(b).hexdigest()})
    moves = moves or {}
    if moves and (not regions or entries is None):
        raise ValueError('pointer map requires layout and known function entries')
    game = regions.get('game', (0, 0))
    for old, new in moves.items():
        if old not in entries or not game[0] <= old < game[1]:
            raise ValueError('mapped old address is not a known game function: %08x' % old)
        if new % 2 or not any(lo <= new < hi for name, (lo, hi) in regions.items() if name in ('game', 'fill')):
            raise ValueError('mapped destination is not an aligned game/fill code address: %08x' % new)
    accepted = bytearray(len(original))
    # Verify every original pointer with a mapping, including pointers accidentally left stale.
    for i in range(0, len(original) - 3, 4):
        if any(mutable[i:i + 4]):
            continue
        old, new = struct.unpack_from('<I', original, i)[0], struct.unpack_from('<I', rebuilt, i)[0]
        if old >> 24 not in (0x0c, 0x8c, 0xac):
            continue
        physical = canonical(old)
        if physical not in moves:
            continue
        expected = (old & ~MASK) | moves[physical]
        if new != expected:
            errors.append('pointer at %08x: expected %08x, got %08x' % (base + i, expected, new))
        elif old != new:
            accepted[i:i + 4] = b'\1' * 4
            result['pointer_changes'].append({'address': '%08x' % (base + i),
                                               'old': '%08x' % old, 'new': '%08x' % new})
    count = 0
    for i, (old, new) in enumerate(zip(original, rebuilt)):
        if old != new and not mutable[i] and not accepted[i]:
            count += 1
            if len(result['unexpected_changes']) < 32:
                result['unexpected_changes'].append({'address': '%08x' % (base + i), 'old': old, 'new': new})
    result['unexpected_changed_bytes'] = count
    result['unchanged_data_bytes'] = sum(not mutable[i] and not accepted[i] for i in range(len(original)))
    if count:
        errors.append('%d unexpected changed bytes outside game/fill and exact mapped pointer words' % count)
    result['changed_bytes'] = sum(a != b for a, b in zip(original, rebuilt))
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('original', type=Path)
    p.add_argument('rebuilt', type=Path)
    p.add_argument('layout', nargs='?', type=Path)
    p.add_argument('--no-layout', action='store_true',
                   help='ignore layout.txt and require complete byte identity')
    p.add_argument('--base', type=hexint, default=hexint((ROOT / 'BASE').read_text().strip()))
    p.add_argument('--entry', type=hexint)
    p.add_argument('--entry-bytes', type=int, default=32)
    p.add_argument('--pointer-map', type=Path)
    p.add_argument('--functions', type=Path, default=ROOT / 'functions.txt')
    p.add_argument('--original-elf', type=Path)
    p.add_argument('--rebuilt-elf', type=Path)
    args = p.parse_args()
    try:
        a, b = args.original.read_bytes(), args.rebuilt.read_bytes()
        if args.no_layout and args.layout:
            raise ValueError('pass a layout or --no-layout, not both')
        layout = None if args.no_layout else (
            args.layout or (ROOT / 'layout.txt' if (ROOT / 'layout.txt').exists() else None))
        regions = read_layout(layout, args.base, len(a))
        entries = {hexint(line.split()[1]) for line in args.functions.read_text().splitlines() if line.startswith('F ')}
        moves = {hexint(k): hexint(v) for k, v in json.loads(args.pointer_map.read_text()).items()} if args.pointer_map else {}
        result = check(a, b, args.base, regions, moves, entries, args.entry, args.entry_bytes)
        result['layout'] = str(layout) if layout else None
        if bool(args.original_elf) != bool(args.rebuilt_elf):
            raise ValueError('pass both ELF files or neither')
        if args.original_elf:
            first = elf_metadata(args.original_elf, a, args.base)
            second = elf_metadata(args.rebuilt_elf, b, args.base)
            result['elf'] = {'original': first, 'rebuilt': second,
                             'sections_identical': first['sections'] == second['sections'],
                             'programs_identical': first['programs'] == second['programs']}
            if first['entry'] != second['entry'] or first['flags'] != second['flags']:
                result['errors'].append('ELF entry/architecture flags changed')
            if hexint(first['entry']) != (args.entry if args.entry is not None else args.base):
                result['errors'].append('raw entry address disagrees with ELF entry')
        result['passed'] = not result['errors']
        print(json.dumps(result, indent=2))
        return 0 if result['passed'] else 1
    except (OSError, ValueError, KeyError, TypeError, struct.error) as e:
        p.exit(2, 'ERROR: %s\n' % e)


if __name__ == '__main__':
    raise SystemExit(main())
