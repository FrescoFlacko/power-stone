#!/usr/bin/env python3
"""Build a bootable +0x20-shifted Dreamcast 1ST_READ.BIN (entry fixed at 0x0C010000). Stdlib only.

    python3 tools/8-build/build_shifted_boot.py [--shift 0x20] [--out build/shift] [--gdi DISC.gdi --disc-out build/disc-shifted]

Keeps the entry stub (c_crt0.obj, 0x0C010000-0x0C010094, where IP.BIN jumps) at its address,
inserts a +shift byte NOP pad after it, and links every other object (all other functions, every data
table) and the whole BSS shifted by +shift bytes. The BSS has to move along: it starts at the image's
last byte, the stub clears it before ovMdlEntryTbl() walks the Lib Handle table at the image's tail, and
that walk ends only at the "Lib Handle End" marker in the last 16 bytes, so an image that grew into an
unmoved BSS would lose the marker. Every word is then checked against build/shift/shift1.bin: the only
allowed difference is a reference to the stub itself, which did not move.
"""
import argparse
import os
import shutil
import struct
import subprocess
import sys

_TOOLS_DIR = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
if _TOOLS_DIR not in sys.path:
    sys.path.insert(0, _TOOLS_DIR)
import toolpath  # noqa: E402,F401
import wibo  # noqa: E402

import shift_verify as SV  # noqa: E402

BOOT_OBJ = 'c_crt0.obj'
BOOT_END = 0x0C010094       # end of the entry stub's unit (src/, @unit 0c010000-0c010094)
FIXED_START = 0x0C857F00    # first address past the BSS that the image names and that stays (work RAM, word at 0x0C15A0DC)


def main(argv=None):
    ap = argparse.ArgumentParser(description='Build bootable shifted 1ST_READ.BIN')
    ap.add_argument('--shift', default='0x20', help='Positive multiple of 32 bytes (default 0x20; the moved BSS must end below 0x0C857F00)')
    ap.add_argument('--out', default='build/shift', help='Output dir (must have build/shift/obj from symbolize_asm_ptrs.py)')
    ap.add_argument('--gdi', default='', help='Optional source GDI to patch into --disc-out')
    ap.add_argument('--disc-out', default='build/disc-shifted', help='Output dir for patched GDI')
    args = ap.parse_args(argv)

    shift = int(args.shift, 0)
    if shift <= 0 or (shift % 32):
        sys.exit('[ERROR] --shift must be a positive multiple of 32 bytes')

    base = int(open('BASE').read().strip(), 16)
    orig = open('1ST_READ.BIN', 'rb').read()
    end = base + len(orig)
    rend = SV.moved_end(end)            # one past the BSS end
    bss_end = rend - 1
    if bss_end + shift > FIXED_START:
        sys.exit(f'[ERROR] shifted BSS end 0x{bss_end + shift:08x} overlaps 0x{FIXED_START:08x}')

    ov_dir = os.path.join(args.out, 'obj')
    if not os.path.isdir(ov_dir):
        sys.exit(f'[ERROR] {ov_dir} missing; run make shift first')

    tools = SV.find_sdk_tools()
    env = os.environ.copy()
    tools_bin = os.environ.get('DC_TOOLS_BIN', os.path.expanduser('~/dc-tools/bin'))
    if tools_bin not in env.get('PATH', '') and os.path.isdir(tools_bin):
        env['PATH'] = tools_bin + os.pathsep + env.get('PATH', '')

    # Assemble pad object of `shift` bytes of NOP (0x0009)
    pad_src = os.path.join(args.out, f'boot_pad_{shift:x}.src')
    pad_obj = os.path.join(args.out, f'boot_pad_{shift:x}.obj')
    pad_lines = ['          .SECTION    P, CODE, ALIGN=2'] + ["          .DATA.W     H'0009"] * (shift // 2) + ['          .END']
    open(pad_src, 'w').write('\n'.join(pad_lines) + '\n')
    if os.path.exists(pad_obj):
        os.remove(pad_obj)
    pad_src_w = pad_src.replace('/', '\\')
    pad_obj_w = pad_obj.replace('/', '\\')
    res = wibo.run_wibo(tools['asmsh'],
                        [pad_src_w, f'-object={pad_obj_w}', '-cpu=sh4', '-endian=little'],
                        env=env, timeout=30, allowed_warnings=(816, 817, 874, 875))
    if res.returncode != 0 or not os.path.isfile(pad_obj):
        sys.exit(f'[ERROR] asmsh failed on {pad_src}:\n{wibo.process_output(res)}')

    inputs, defines = SV.parse_link_sub('build/link.sub')
    # Apply build/shift/obj overlays
    new_inputs = []
    for inp in inputs:
        bn = os.path.basename(inp.replace('\\', '/'))
        cand = os.path.join(ov_dir, bn)
        new_inputs.append(cand.replace('/', '\\') if os.path.isfile(cand) else inp)

    if not new_inputs[0].endswith(BOOT_OBJ):
        sys.exit(f'[ERROR] unexpected first input: {new_inputs[0]} (expected {BOOT_OBJ})')
    defines.append((SV.RELOC_BSS, end))
    boot_inputs = [new_inputs[0], pad_obj.replace('/', '\\')] + new_inputs[1:]

    # Shift defines in the image after the stub and in the BSS by +shift; the stub and everything past the BSS stay
    boot_defs = []
    in_boot_defs = 0
    shifted_defs = 0
    for sym, addr in defines:
        if SV.in_image_region(addr, BOOT_END, rend):
            boot_defs.append((sym, addr + shift))
            shifted_defs += 1
        else:
            if SV.in_image_region(addr, base, BOOT_END):
                in_boot_defs += 1
            boot_defs.append((sym, addr))
    print(f'[boot-shift] pad=+0x{shift:x} at 0x{BOOT_END:08x}; defines: {shifted_defs} shifted, {in_boot_defs} in boot block')

    # Link at base (0x0C010000) with our pre-shifted defines (so pass shift=0 to link_at)
    tag = f'shifted_boot_{shift:x}'
    bin_data = SV.link_at(tools, args.out, tag, base, end, 0, boot_inputs, boot_defs, env)
    expected_len = len(orig) + shift
    if len(bin_data) != expected_len:
        sys.exit(f'[FAIL] unexpected shifted_boot length: {len(bin_data)} vs expected {expected_len}')

    # Every word of the image against the uniform shift (shift_verify.py's shiftN.bin), at the same original address
    s1, s2 = (os.path.join(args.out, n) for n in ('shift1.bin', 'shift2.bin'))
    uniform = {0x20: s1, 0x40: s2}.get(shift)
    if not uniform or not os.path.isfile(uniform):
        sys.exit(f'[ERROR] no uniform +0x{shift:x} link to check against; run make shift first')
    moved = open(uniform, 'rb').read()
    unpadded = bin_data[:BOOT_END - base] + bin_data[BOOT_END - base + shift:]
    pad = bin_data[BOOT_END - base:BOOT_END - base + shift]
    if len(unpadded) != len(moved) or pad != b'\x09\x00' * (shift // 2):
        sys.exit('[FAIL] the pad is not where it should be')
    stub_refs, stub_words = [], 0
    for off in range(0, len(moved) - 3, 4):
        wo, wm, wb = (struct.unpack_from('<I', x, off)[0] for x in (orig, moved, unpadded))
        if off < BOOT_END - base and wb != wo:
            stub_words += 1
            print(f'  stub 0x{base + off:08x}: 0x{wo:08x} -> 0x{wb:08x}')
        if wb == wm:
            continue
        if wb == wo and SV.in_image_region(wo, base, BOOT_END):
            stub_refs.append((base + off, wo))
        else:
            sys.exit(f'[FAIL] unexpected word at original address 0x{base + off:08x}: '
                     f'0x{wo:08x}, uniform shift 0x{wm:08x}, bootable 0x{wb:08x}')
    print(f'[boot-shift] entry stub: {stub_words} literal words re-pointed by +0x{shift:x}')
    print(f'[boot-shift] image vs {os.path.basename(uniform)}: identical except {len(stub_refs)} references to the unmoved stub')
    for a, v in stub_refs:
        print(f'  0x{a:08x} (now at 0x{a + shift:08x}) keeps 0x{v:08x}')

    out_bin = os.path.join(args.out, 'shifted_boot.bin')
    shutil.copyfile(os.path.join(args.out, f'{tag}.bin'), out_bin)
    print(f'[boot-shift] PASS: wrote {out_bin} ({len(bin_data):,} bytes; image end = BSS start 0x{base+len(bin_data):08x}, BSS end 0x{bss_end + shift:08x})')

    if args.gdi:
        if os.path.exists(args.disc_out):
            shutil.rmtree(args.disc_out)
        cmd = [sys.executable, 'tools/8-build/disc_patch.py', args.gdi, args.disc_out, f'1ST_READ.BIN={out_bin}']
        print('[boot-shift] patching disc:', ' '.join(cmd))
        r = subprocess.run(cmd)
        if r.returncode != 0:
            sys.exit(r.returncode)
        print(f'[boot-shift] DONE: bootable +0x{shift:x}-shifted disc ready at {args.disc_out}')


if __name__ == '__main__':
    main()
