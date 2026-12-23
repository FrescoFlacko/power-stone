"""tools/kodachi_build.py, the native backend of build.sh (USE_KODACHI=1), without Kodachi itself.

The flags must be build.sh's, every SHC release a unit asks for must have a Kodachi folder, the ELF and log
readers must behave, and build.sh must stay on wibo unless it is told otherwise.
"""
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import kodachi_build as K  # noqa: E402

BUILD_SH = (ROOT / 'build.sh').read_text()


def elf(segments, magic=b'\x7fELF\x01\x01'):
    header = bytearray(52)
    header[:6] = magic
    struct.pack_into('<I', header, 28, 52)
    struct.pack_into('<HH', header, 42, 32, len(segments))
    table, body, at = b'', b'', 52 + 32 * len(segments)
    for kind, address, data in segments:
        table += struct.pack('<8I', kind, at + len(body), address, address, len(data), len(data), 5, 4)
        body += data
    return bytes(header) + table + body


class SameAsBuildSh(unittest.TestCase):
    def value(self, name):
        return re.search(r'^  %s="([^"]*)"$' % name, BUILD_SH, re.M)[1]

    def test_flags(self):
        self.assertEqual(' '.join(K.C_FLAGS), self.value('C_FLAGS'))
        self.assertEqual(' '.join(K.ASM_FLAGS), self.value('ASM_FLAGS'))

    def test_every_release_a_unit_asks_for_is_mapped(self):
        tags = set()
        for path in (ROOT / 'src').rglob('*.c'):
            with path.open(encoding='latin-1') as f:
                tags.update(re.findall(r'@shc (\S+)', f.readline()))
        self.assertGreaterEqual(tags, {'5.0r10', '5.0r28', '5.1r01', '5.1r13'})
        for tag in tags:
            self.assertEqual(K.release_for(tag), tag[3:])

    def test_the_releases(self):
        self.assertEqual(K.release_for(None), 'r32')
        self.assertEqual(K.release_for('5.1r08'), 'r08')
        with self.assertRaises(K.BuildError):
            K.release_for('9.9r99')


class Switch(unittest.TestCase):
    """build.sh's first decision, run in an empty folder so nothing can be built."""

    def start(self, **env):
        with tempfile.TemporaryDirectory() as td:
            (Path(td) / 'build.sh').write_text(BUILD_SH)
            clean = {k: v for k, v in os.environ.items() if k not in ('SDK_PATH', 'USE_KODACHI', 'KODACHI_DIR')}
            r = subprocess.run(['bash', 'build.sh'], cwd=td, env={**clean, 'HOME': td, **env},
                               capture_output=True, text=True)
            return r.returncode, r.stdout + r.stderr

    def test_off_by_default(self):
        for env in ({}, {'USE_KODACHI': '0'}, {'USE_KODACHI': '0', 'KODACHI_DIR': '/nowhere'}, {'KODACHI_DIR': ''}):
            status, out = self.start(**env)
            self.assertEqual(status, 1)
            self.assertIn('no SDK_PATH', out, env)

    @unittest.skipUnless('USE_KODACHI' in BUILD_SH, 'this build.sh has no USE_KODACHI option')
    def test_on_when_asked(self):
        for env in ({'USE_KODACHI': '1', 'KODACHI_DIR': '/nowhere'}, {'KODACHI_DIR': '/nowhere'}):
            status, out = self.start(**env)
            self.assertEqual(status, 1)
            self.assertIn('no Kodachi build at /nowhere/build', out, env)


class Tools(unittest.TestCase):
    def test_elf_to_bin(self):
        two = elf([(1, 0x0C010000, b'abcd'), (1, 0x0C010008, b'ef'), (6, 0, b'zz')])
        self.assertEqual(K.elf_to_bin(two, 0x0C010000), b'abcd\0\0\0\0ef')
        with self.assertRaises(K.BuildError):
            K.elf_to_bin(two, 0x0C000000)
        with self.assertRaises(K.BuildError):
            K.elf_to_bin(elf([], b'\x7fELF\x02\x01'), 0)

    def test_diagnostics(self):
        for log in ('SH SERIES C Compiler\r\n*** Analyzing Source Program (f) ***\r\n', 'a.src 12 816 (W) something',
                    'a.c(13) : 1000 (W) Illegal pointer assignment'):
            self.assertIsNone(K.diagnostic(log), log)
        for log in ('(0) : 3320 (F) Command parameter buffer overflow', 'a.c(3) : 2225 (E) Undeclared name',
                    '** 105 UNDEFINED EXTERNAL SYMBOL(_f)'):
            self.assertIsNotNone(K.diagnostic(log), log)

    def test_unit_rows(self):
        """5.0r10 rejects -round=nearest, and -cpu=sh3 replaces the SH-4 options (as in build.sh)."""
        def flags(options):
            return K.Unit('u 0C010000 0C010010 - - 00 - ' + options, 'src/u.c').flags()
        self.assertEqual(flags(''), K.C_FLAGS)
        self.assertNotIn('-round=nearest', flags('@shc 5.0r10'))
        self.assertIn('-round=nearest', flags('@shc 5.1r13'))
        sh3 = flags('-cpu=sh3')
        self.assertIn('-cpu=sh3', sh3)
        self.assertFalse({'-cpu=sh4', '-fpu=single', '-division=cpu', '-round=nearest'} & set(sh3))

    def test_dos_separators(self):
        self.assertEqual(K.backslashed('build/kodachi/obj/a.s'), 'build\\kodachi\\obj\\a.s')


if __name__ == '__main__':
    unittest.main()
