#!/usr/bin/env python3
"""Runtime preparation self-tests; all fixtures live under state/w2/. Stdlib only."""
from pathlib import Path
import struct
import sys
import tempfile
import unittest

sys.dont_write_bytecode = True
HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
import inventory
import prepare_image as image
import static_check as static


def record(name, lba, size, directory=False):
    n = 33 + len(name) + (1 - len(name) % 2)
    rec = bytearray(n)
    rec[0] = n
    struct.pack_into('<I', rec, 2, lba)
    struct.pack_into('>I', rec, 6, lba)
    struct.pack_into('<I', rec, 10, size)
    struct.pack_into('>I', rec, 14, size)
    rec[25] = 2 if directory else 0
    struct.pack_into('<H', rec, 28, 1)
    struct.pack_into('>H', rec, 30, 1)
    rec[32] = len(name)
    rec[33:33 + len(name)] = name
    return rec


def fixture(folder, sector_size=2352):
    folder.mkdir()
    sectors = [bytearray(2048) for _ in range(40)]
    sectors[0][:16] = b'SEGA SEGAKATANA '
    sectors[0][0x60:0x70] = b'1ST_READ.BIN    '
    sectors[16][0:7] = b'\1CD001\1'
    sectors[16][156:190] = record(b'\0', 45020, 2048, True)
    directory = (record(b'\0', 45020, 2048, True) + record(b'\1', 45020, 2048, True) +
                 record(b'1ST_READ.BIN;1', 45024, 2065) + record(b'OTHER.DAT;1', 45028, 2048))
    sectors[20][:len(directory)] = directory
    sectors[24][:] = b'A' * 2048
    sectors[25][:] = b'B' * 17 + b'Z' * (2048 - 17)
    sectors[28][:] = b'X' * 2048
    fix_sector = image.patcher().fix_sector
    with (folder / 'track with spaces.bin').open('wb') as f:
        for data in sectors:
            if sector_size == 2352:
                raw = bytearray(2352)
                raw[0:12] = b'\0' + b'\xff' * 10 + b'\0'
                raw[15] = 1
                raw[16:2064] = data
                f.write(fix_sector(raw))
            else:
                f.write(data)
    gdi = folder / 'test disc.gdi'
    gdi.write_text('1\n3 45000 4 %d "track with spaces.bin" 0\n' % sector_size)
    return gdi


def elf(payload, entry=0x0c010000):
    ident = b'\x7fELF\x01\x01\x01' + bytes(9)
    header = struct.pack('<HHIIIIIHHHHHH', 2, 42, 1, entry, 52, 0, 0, 52, 32, 1, 0, 0, 0)
    program = struct.pack('<IIIIIIII', 1, 84, 0x0c010000, 0, len(payload), len(payload), 7, 2)
    return ident + header + program + payload


class RuntimeTests(unittest.TestCase):
    def setUp(self):
        scratch = ROOT / 'state/w2/cbrun1-selftests'
        scratch.mkdir(parents=True, exist_ok=True)
        self.temp = tempfile.TemporaryDirectory(dir=scratch)
        self.addCleanup(self.temp.cleanup)
        self.folder = Path(self.temp.name)

    def test_inventory_is_filename_only(self):
        (self.folder / 'flycast').write_text('this is not executed')
        (self.folder / 'dc_boot.bin').write_bytes(b'bios')
        result = inventory.inventory([str(self.folder)], 10)
        self.assertFalse(result['timed_out'])
        self.assertEqual(len(result['matches']), 2)

    def test_image_roundtrip_raw_and_cooked(self):
        for sector_size in (2352, 2048):
            with self.subTest(sector_size=sector_size):
                gdi = fixture(self.folder / ('source%d' % sector_size), sector_size)
                payload = b'C' * 2048 + b'D' * 17
                binary = self.folder / 'candidate.bin'
                binary.write_bytes(payload)
                hashes = {p.name: image.digest(p) for p in gdi.parent.iterdir()}
                out = self.folder / ('copy%d' % sector_size)
                result = image.prepare(gdi, binary, out)
                self.assertEqual(result['tracks']['track with spaces.bin']['changed_sectors'], 2)
                self.assertEqual(hashes, {p.name: image.digest(p) for p in gdi.parent.iterdir()})
                self.assertFalse(result['runtime_boot_proven'])
                # Tail of final sector, IP.BIN, other file and directory must survive.
                disc = image.gdi_read.Disc(str(out / gdi.name))
                try:
                    self.assertEqual(disc.read(45024, len(payload)), payload)
                    self.assertEqual(disc.sector(45025)[17:], b'Z' * (2048 - 17))
                    self.assertEqual(disc.sector(45028), b'X' * 2048)
                finally:
                    image.close_disc(disc)

    def test_image_original_identity(self):
        gdi = fixture(self.folder / 'source')
        binary = self.folder / 'original.bin'
        binary.write_bytes(b'A' * 2048 + b'B' * 17)
        result = image.prepare(gdi, binary, self.folder / 'copy')
        self.assertEqual(result['tracks']['track with spaces.bin']['changed_sectors'], 0)

    def test_image_guards(self):
        gdi = fixture(self.folder / 'source')
        binary = self.folder / 'candidate.bin'
        binary.write_bytes(b'A' * 2048 + b'B' * 17)
        for out in (gdi.parent, gdi.parent / 'nested', Path('~/games/new-copy')):
            with self.subTest(out=out), self.assertRaises(ValueError):
                image.prepare(gdi, binary, out)
        binary.write_bytes(b'wrong size')
        with self.assertRaisesRegex(ValueError, 'size'):
            image.prepare(gdi, binary, self.folder / 'copy')
        self.assertFalse((self.folder / 'copy').exists())
        gdi.write_text('1\n3 45000 4 2352 "track with spaces.bin" 10\n')
        with self.assertRaisesRegex(ValueError, 'offset'):
            image.track_rows(gdi)

    def test_audit_rejects_unexpected_changes_and_bad_ecc(self):
        source, target = self.folder / 'source.bin', self.folder / 'copy.bin'
        raw = bytearray(2352)
        raw[15] = 1
        raw = image.patcher().fix_sector(raw)
        source.write_bytes(raw)
        bad = bytearray(raw)
        bad[16] = 1
        target.write_bytes(bad)
        with self.assertRaisesRegex(ValueError, 'unexpected changed sector'):
            image.audit_track(source, target, 2352, {}, image.patcher().fix_sector)
        with self.assertRaisesRegex(ValueError, 'ECC'):
            image.audit_track(source, target, 2352, {0: (16, b'\1')}, image.patcher().fix_sector)

    def test_static_identity_size_entry_and_regions(self):
        base = 0x0c010000
        a = bytes(256)
        self.assertFalse(static.check(a, a, base, {})['errors'])
        self.assertTrue(static.check(a, a[:-1], base, {})['errors'])
        regions = {'game': (base + 64, base + 128), 'fill': (base + 32, base + 48)}
        b = bytearray(a)
        b[64] = 1
        b[32] = 2
        self.assertFalse(static.check(a, b, base, regions)['errors'])
        self.assertTrue(static.check(a, b, base, {})['errors'])
        b[128] = 1
        self.assertTrue(static.check(a, b, base, regions)['errors'])
        b[0] = 1
        self.assertIn('entry instructions changed', static.check(a, b, base, regions)['errors'])

    def test_pointer_alias_mapping_and_stale_pointer(self):
        base = 0x0c010000
        regions = {'game': (base + 64, base + 128)}
        moves = {base + 64: base + 80}
        entries = {base + 64}
        for alias in (0, 0x80000000, 0xa0000000):
            a = bytearray(256)
            struct.pack_into('<I', a, 160, alias | (base + 64))
            b = bytearray(a)
            struct.pack_into('<I', b, 160, alias | (base + 80))
            result = static.check(a, b, base, regions, moves, entries)
            self.assertFalse(result['errors'])
            self.assertEqual(len(result['pointer_changes']), 1)
            self.assertTrue(static.check(a, a, base, regions, moves, entries)['errors'])
            self.assertTrue(static.check(a, b, base, regions)['errors'])
            b[163] ^= 0x80
            self.assertTrue(static.check(a, b, base, regions, moves, entries)['errors'])
        with self.assertRaisesRegex(ValueError, 'known game function'):
            static.check(a, a, base, regions, moves, set())

    def test_layout_validation(self):
        layout = self.folder / 'layout.txt'
        for text in ('fill 0c010020 0c010030\n', 'game 0c010020 0c010100\nspare 0c500000\n',
                     'game 0c010080 0c010110\n', 'game 0c010020 0c010050\nfill 0c010040 0c010060\n'):
            layout.write_text(text)
            with self.subTest(text=text), self.assertRaises(ValueError):
                static.read_layout(layout, 0x0c010000, 256)
        layout.write_text('game 0c010040 0c010080 # code\nfill 0c010020 0c010030\n')
        self.assertEqual(len(static.read_layout(layout, 0x0c010000, 256)), 2)

    def test_elf_load_and_entry(self):
        payload = bytes(256)
        path = self.folder / 'test.elf'
        path.write_bytes(elf(payload))
        result = static.elf_metadata(path, payload, 0x0c010000)
        self.assertEqual(result['entry'], '0c010000')
        self.assertEqual(result['sections'], [])
        with self.assertRaisesRegex(ValueError, 'LOAD bytes'):
            static.elf_metadata(path, bytes(255) + b'\1', 0x0c010000)
        path.write_bytes(elf(payload, 0x0c020000))
        with self.assertRaisesRegex(ValueError, 'entry'):
            static.elf_metadata(path, payload, 0x0c010000)
        path.write_bytes(b'not ELF')
        with self.assertRaises(ValueError):
            static.elf_metadata(path)


if __name__ == '__main__':
    unittest.main(verbosity=2)
