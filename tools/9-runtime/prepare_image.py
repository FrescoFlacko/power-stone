#!/usr/bin/env python3
"""Patch ONLY 1ST_READ.BIN into a new GDI copy and audit every changed sector.

prepare_image.py ORIGINAL.gdi REBUILT.bin NEW_DIRECTORY
Outputs manifest.json with source/copy hashes, boot metadata and patch verification.
Requires equal executable size; never moves files or changes disc directory records.
"""
import argparse
import hashlib
import importlib.util
import json
from pathlib import Path
import shlex
import shutil
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.dont_write_bytecode = True
sys.path.insert(0, str(ROOT / 'tools'))
import gdi_read  # noqa: E402


def patcher():
    spec = importlib.util.spec_from_file_location('runtime_disc_patch', ROOT / 'tools/8-build/disc_patch.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def digest(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for b in iter(lambda: f.read(1024 * 1024), b''):
            h.update(b)
    return h.hexdigest()


def close_disc(disc):
    for track in disc.tracks:
        track['fh'].close()


def read_boot(disc):
    hits = [f for f in disc.files() if f[2].upper() == '/1ST_READ.BIN']
    if len(hits) != 1:
        raise ValueError('expected exactly one root /1ST_READ.BIN')
    return hits[0]


def track_rows(gdi):
    lines = gdi.read_text().splitlines()
    rows = [shlex.split(line) for line in lines[1:] if line.strip()]
    if len(rows) != int(lines[0]) or any(len(r) != 6 for r in rows):
        raise ValueError('malformed GDI track count/record')
    names = [r[4] for r in rows]
    if len(set(names)) != len(names):
        raise ValueError('duplicate GDI track filename')
    for r in rows:
        name = r[4]
        if Path(name).name != name or name in ('.', '..') or '\\' in name:
            raise ValueError('GDI track names must be plain filenames')
        if int(r[5]) != 0:
            raise ValueError('nonzero GDI track offsets are unsupported by the project reader')
        if int(r[3]) not in (2048, 2352):
            raise ValueError('unsupported sector size')
    return rows


def audit_track(src, dst, sector_size, allowed, fix_sector):
    """Hash both files in one scan; changed sectors must be exactly the expected patches."""
    before, after = hashlib.sha256(), hashlib.sha256()
    changed = 0
    with open(src, 'rb') as a, open(dst, 'rb') as b:
        index = 0
        while True:
            old, new = a.read(sector_size), b.read(sector_size)
            if not old and not new:
                break
            if len(old) != sector_size or len(new) != sector_size:
                raise ValueError('truncated/differently sized track: ' + str(src))
            before.update(old)
            after.update(new)
            if old != new:
                if index not in allowed:
                    raise ValueError('unexpected changed sector %s:%d' % (src, index))
                offset, payload = allowed[index]
                expected = bytearray(old)
                expected[offset:offset + len(payload)] = payload
                if sector_size == 2352:
                    expected = fix_sector(expected)
                if new != expected:
                    raise ValueError('unexpected bytes/ECC in patched sector %s:%d' % (src, index))
                changed += 1
            index += 1
    return {'source_sha256': before.hexdigest(), 'copy_sha256': after.hexdigest(),
            'changed_sectors': changed}


def prepare(gdi, binary, out):
    gdi, binary, out = gdi.resolve(), binary.resolve(), out.resolve()
    # Refuse ANY existing destination. No symlink/hardlink at the output can reach originals.
    if out.exists() or out.is_symlink():
        raise ValueError('destination must not exist: ' + str(out))
    if out == gdi.parent or gdi.parent in out.parents:
        raise ValueError('destination must be outside the original disc directory')
    if out == Path('~/games') or Path('~/games') in out.parents:
        raise ValueError('refusing output anywhere under ~/games')
    rows = track_rows(gdi)
    data = binary.read_bytes()
    if not data:
        raise ValueError('empty executable')
    disc = gdi_read.Disc(str(gdi))
    try:
        lba, size, path = read_boot(disc)
        if len(data) != size:
            raise ValueError('executable size %d != disc file size %d; static size check must pass first' % (len(data), size))
        ip = disc.read(gdi_read.HD_START, 0x8000)
        boot_name = ip[0x60:0x70].decode('ascii').strip()
        if not ip.startswith(b'SEGA SEGAKATANA ') or boot_name.upper() != '1ST_READ.BIN':
            raise ValueError('unexpected IP.BIN signature/boot filename: ' + repr(boot_name))
        allowed = {r[4]: {} for r in rows}
        for offset in range(0, size, 2048):
            sector_lba = lba + offset // 2048
            hits = [t for t in disc.tracks if t['lba'] <= sector_lba < t['lba'] + t['count']]
            if len(hits) != 1:
                raise ValueError('executable extent is outside a unique data track')
            t = hits[0]
            allowed[Path(t['path']).name][sector_lba - t['lba']] = (
                16 if t['sector'] == 2352 else 0, data[offset:offset + 2048])
    finally:
        close_disc(disc)
    originals = [gdi] + [gdi.parent / r[4] for r in rows]
    before = {str(p): digest(p) for p in originals}
    out.mkdir(parents=True)
    for r in rows:
        shutil.copyfile(gdi.parent / r[4], out / r[4])
    target = out / gdi.name
    shutil.copyfile(gdi, target)
    fix_sector = patcher().fix_sector
    for row in rows:
        name, sector_size = row[4], int(row[3])
        if not allowed[name]:
            continue
        with open(out / name, 'r+b') as f:
            for index, (skip, chunk) in allowed[name].items():
                f.seek(index * sector_size)
                raw = bytearray(f.read(sector_size))
                if len(raw) != sector_size or (sector_size == 2352 and raw[15] != 1):
                    raise ValueError('expected complete Mode-1 sector')
                raw[skip:skip + len(chunk)] = chunk
                f.seek(index * sector_size)
                f.write(fix_sector(raw) if sector_size == 2352 else raw)
    audit = {}
    for row in rows:
        name = row[4]
        audit[name] = audit_track(gdi.parent / name, out / name, int(row[3]), allowed[name], fix_sector)
        if audit[name]['source_sha256'] != before[str(gdi.parent / name)]:
            raise ValueError('source track changed while making the copy')
    if digest(gdi) != before[str(gdi)] or digest(target) != before[str(gdi)]:
        raise ValueError('GDI descriptor changed')
    disc = gdi_read.Disc(str(target))
    try:
        if read_boot(disc) != (lba, size, path) or disc.read(lba, size) != data:
            raise ValueError('copied image executable read-back differs')
        if disc.read(gdi_read.HD_START, 0x8000) != ip:
            raise ValueError('IP.BIN changed')
    finally:
        close_disc(disc)
    report = {'source_gdi': str(gdi), 'output_gdi': str(target),
              'binary': str(binary), 'binary_sha256': hashlib.sha256(data).hexdigest(),
              'boot_file': path, 'boot_lba': lba, 'boot_size': size,
              'ip_bin_sha256': hashlib.sha256(ip).hexdigest(), 'ip_boot_name': boot_name,
              'source_gdi_sha256': before[str(gdi)], 'tracks': audit,
              'verified': 'Source hashes unchanged; only executable sectors/ECC may differ; read-back identical.',
              'runtime_boot_proven': False}
    (out / 'manifest.json').write_text(json.dumps(report, indent=2) + '\n')
    return report


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('gdi', type=Path)
    p.add_argument('binary', type=Path)
    p.add_argument('out', type=Path)
    args = p.parse_args()
    try:
        print(json.dumps(prepare(args.gdi, args.binary, args.out), indent=2))
    except (ValueError, OSError) as e:
        p.exit(1, 'ERROR: %s\n' % e)


if __name__ == '__main__':
    main()
