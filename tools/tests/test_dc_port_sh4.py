"""The Dreamcast port's own code as SH-4 instructions, run in tools/sh4sim.py.

  glue    dc/dc_sh4zam_glue.c + SH4ZAM: XMTRX load, FTRV and store agree with the row-vector product the game means
  logic   dc/port/dc_port_logic.c as gcc compiles it into the image: combos, 16:9 arithmetic, frame meter text
          (the host runs the same file in tools/tests/host/test_dc_port_logic.c)

Skips without sh-elf-gcc and SH4ZAM (TOOLCHAIN.md).
"""
import random
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/tests'))
import sh4sim  # noqa: E402
from test_dc_gcc_port import GAME_CFLAGS, GCC, HAVE_TC, SH4ZAM, tool  # noqa: E402

CODE, DATA, RETURN = 0x0C010000, 0x0C100000, 0x0C0F0000
TRIGGERS, RIGHT, UP = 0x0300, 0x0080, 0x0010
SHZ_CFLAGS = ['-m4-single-only', '-ml', '-O2', '-std=gnu11', '-ffreestanding', '-fno-strict-aliasing',
              '-ffunction-sections', '-fdata-sections', '-DSHZ_BACKEND=SHZ_SH4',
              '-DSHZ_TLS_MODEL=SHZ_TLS_DISABLED', '-Idc/include', f'-I{SH4ZAM}/include']


def f32(*values):
    return struct.pack('<%df' % len(values), *values)


@unittest.skipUnless(HAVE_TC and (SH4ZAM / 'include/sh4zam/shz_sh4zam.h').is_file(), 'no sh-elf-gcc or SH4ZAM')
class PortCode(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.td = tempfile.TemporaryDirectory()
        td = Path(cls.td.name)

        def sh(*args):
            subprocess.run([str(a) for a in args], cwd=ROOT, check=True, capture_output=True)
        sh(GCC, *SHZ_CFLAGS, '-c', 'dc/dc_sh4zam_glue.c', '-o', td / 'glue.o')
        flags = [f for f in GAME_CFLAGS if f != '-w']
        sh(GCC, '-m4-single-only', *flags, '-Wall', '-Wextra', '-Werror', '-c', 'dc/port/dc_port_logic.c',
           '-o', td / 'logic.o')
        libgcc = subprocess.run([str(GCC), '-m4-single-only', '-print-libgcc-file-name'], capture_output=True,
                                text=True, check=True).stdout.strip()
        # -r would keep relocations: link at the image's base, nothing discarded
        sh(tool('ld'), '-EL', '-Ttext', hex(CODE), '-e', '0', td / 'glue.o', td / 'logic.o', libgcc, '-o', td / 'a.elf')
        sh(tool('objcopy'), '-O', 'binary', td / 'a.elf', td / 'a.bin')
        cls.image = (td / 'a.bin').read_bytes()
        names = subprocess.run([tool('nm'), str(td / 'a.elf')], capture_output=True, text=True, check=True).stdout
        cls.address = {p[2]: int(p[0], 16) for p in (l.split() for l in names.splitlines()) if len(p) == 3}

    @classmethod
    def tearDownClass(cls):
        cls.td.cleanup()

    def setUp(self):
        self.mem = sh4sim.Memory()
        self.mem.load(CODE, self.image)
        self.mem.load(DATA, bytes(4096))
        self.cpu = sh4sim.CPU(self.mem)

    def call(self, name, *integers, floats=()):
        cpu = self.cpu
        for i, v in enumerate(integers):
            cpu.r[4 + i] = v & 0xFFFFFFFF
        for i, v in enumerate(floats):
            cpu.setf(4 + i, v)
        cpu.r[15] = sh4sim.STACK_TOP - 0x100
        cpu.pc, cpu.pr = self.address['_' + name], RETURN
        for _ in range(20000):
            if cpu.pc == RETURN:
                return cpu.r[0]
            cpu.step()
        self.fail(f'{name} did not return')

    def floats(self, address, n):
        return list(struct.unpack('<%df' % n, b''.join(
            struct.pack('<I', self.mem.read(address + 4 * i, 4) & 0xFFFFFFFF) for i in range(n))))

    def text(self, address):
        out = b''
        while self.mem.read(address + len(out), 1) & 0xFF:
            out += bytes([self.mem.read(address + len(out), 1) & 0xFF])
        return out.decode()

    def test_glue_is_the_row_vector_product(self):
        rng = random.Random(2)
        for _ in range(20):
            m = [[rng.randint(-64, 64) / 4 for _ in range(4)] for _ in range(4)]    # exact in single precision
            v = [rng.randint(-64, 64) / 4 for _ in range(4)]
            self.mem.load(DATA, f32(*[x for row in m for x in row]) + f32(*v))
            self.call('dc_shz_ld_ext', DATA)
            self.call('dc_shz_ftrv', DATA + 64, DATA + 80)
            want = [sum(v[r] * m[r][c] for r in range(4)) for c in range(4)]
            self.assertEqual(self.floats(DATA + 80, 4), want)
            self.call('dc_shz_ftrv', DATA + 64, DATA + 64)      # in place
            self.assertEqual(self.floats(DATA + 64, 4), want)
            self.call('dc_shz_st_ext', DATA + 0x100)
            self.assertEqual(self.floats(DATA + 0x100, 16), [x for row in m for x in row])

    def test_widescreen_arithmetic(self):
        def value(name, x, wide):
            self.call(name, wide, floats=(x,))
            return self.cpu.f(0)
        for x in (0.0, 17.5, 320.0, 639.0):
            for name in ('dc_port_squeeze_x', 'dc_port_unsqueeze_x', 'dc_port_unsqueeze_width', 'dc_port_aspect'):
                self.assertEqual(value(name, x, 0), x)
            self.assertEqual(value('dc_port_squeeze_x', x, 1), 320 + (x - 320) * 0.75)
        self.assertAlmostEqual(value('dc_port_aspect', 4 / 3, 1), 16 / 9, places=6)

    def test_combos_and_meter_text(self):
        options, timing, counts, lines = DATA, DATA + 0x40, DATA + 0x80, DATA + 0x100
        state = lambda: (self.mem.read(options + 4, 1) & 0xFF, self.mem.read(options + 5, 1) & 0xFF)  # noqa: E731
        for pad, hidden, want in ((0, 0, (0, 0)), (TRIGGERS, 0, (0, 0)), (TRIGGERS | RIGHT, RIGHT, (1, 0)),
                                  (TRIGGERS | RIGHT, RIGHT, (1, 0)), (TRIGGERS, 0, (1, 0)),
                                  (TRIGGERS | UP, UP, (1, 1)), (TRIGGERS, 0, (1, 1)), (TRIGGERS | UP, UP, (1, 2))):
            self.assertEqual(self.call('dc_port_options_update', options, pad), hidden)
            self.assertEqual(state(), want)
        for _ in range(16):
            self.call('dc_port_timing_add', timing, 16683, 8449)
        self.assertEqual(self.call('dc_port_timing_fps_tenths', timing), 599)
        self.mem.load(counts, struct.pack('<3i', 2, 13, 27))
        self.mem.load(sh4sim.STACK_TOP - 0x100, struct.pack('<I', counts))     # the fifth argument
        self.assertEqual(self.call('dc_port_meter_text', lines, 2, 1, timing), 2)
        self.assertEqual(self.text(lines), ' 59.9 FPS  16.7 MS  CPU   8.4 MS')
        self.assertEqual(self.text(lines + 48), 'FIGHTERS 2  OBJECTS 13  FX 27  16:9')


if __name__ == '__main__':
    unittest.main()
