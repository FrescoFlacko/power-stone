#!/usr/bin/env python3
"""List the files on a Dreamcast VMU image (128 KiB, 256 blocks of 512 bytes).

vmu_ls.py IMAGE.bin [...]

Prints the root block's format marker and free-block count, then one line per
directory entry: type (GAME/DATA), name, size in blocks, first block, creation
time and the VMS header's description strings.  JSON with --json.
"""
import json
import struct
import sys
from pathlib import Path

BLOCK = 512


def bcd(b):
    return (b >> 4) * 10 + (b & 15)


def listing(path):
    img = Path(path).read_bytes()
    if len(img) != 256 * BLOCK:
        raise ValueError('%s: %d bytes, expected 131072' % (path, len(img)))
    root = img[255 * BLOCK:256 * BLOCK]
    formatted = root[:16] == b'\x55' * 16
    fat_block, fat_size, dir_block, dir_size = struct.unpack_from('<HHHH', root, 0x46)
    user_blocks = struct.unpack_from('<H', root, 0x50)[0]
    fat = struct.unpack_from('<256H', img, fat_block * BLOCK)
    free = sum(1 for b in range(user_blocks) if fat[b] == 0xFFFC)
    files = []
    for blk in range(dir_block, dir_block - dir_size, -1):
        for off in range(0, BLOCK, 32):
            e = img[blk * BLOCK + off:blk * BLOCK + off + 32]
            if e[0] not in (0x33, 0xCC):
                continue
            first, = struct.unpack_from('<H', e, 2)
            size, header = struct.unpack_from('<HH', e, 0x18)
            t = e[0x10:0x18]
            stamp = '%02d%02d-%02d-%02d %02d:%02d:%02d' % tuple(bcd(x) for x in t[:7])
            hdr_block = first
            for _ in range(header):
                hdr_block = fat[hdr_block]
            h = img[hdr_block * BLOCK:hdr_block * BLOCK + 0x30] if hdr_block < 256 else b''
            files.append({'type': 'GAME' if e[0] == 0xCC else 'DATA',
                          'name': e[4:16].decode('ascii', 'replace').rstrip(),
                          'blocks': size, 'first_block': first, 'created': stamp,
                          'vms_description': h[:16].decode('shift_jis', 'replace').rstrip('\0 ').strip(),
                          'vms_long_description': h[16:48].decode('shift_jis', 'replace').rstrip('\0 ').strip()})
    return {'image': str(path), 'formatted': formatted, 'user_blocks': user_blocks, 'free_blocks': free,
            'files': files}


def main():
    args = [a for a in sys.argv[1:] if a != '--json']
    if not args:
        sys.exit(__doc__)
    results = [listing(a) for a in args]
    if '--json' in sys.argv:
        print(json.dumps(results, indent=2))
        return
    for r in results:
        print('%s: formatted=%s free=%d/%d files=%d' % (r['image'], r['formatted'], r['free_blocks'],
                                                       r['user_blocks'], len(r['files'])))
        for f in r['files']:
            print('  %-4s %-12s %3d blocks  first=%3d  %s  %s / %s' % (
                f['type'], f['name'], f['blocks'], f['first_block'], f['created'], f['vms_description'],
                f['vms_long_description']))


if __name__ == '__main__':
    main()
