#!/usr/bin/env python3
"""make check: every test that needs no disc, no Katana SDK and no cross compiler. TESTING.md has the overview.

    python3 tools/check.py [-j N] [--list] [--strict] [NAME ...]

  host     C17 programs in tools/tests/host/: the Dreamcast port's options, 16:9 arithmetic and frame meter, the
           game's own projection, culling and sprite code at 4:3 and 16:9, the SH4ZAM glue. Needs a C compiler (CC, cc).
  python   the unit tests in tools/tests/test_*.py, one process per file: the C translator and the linker of the
           Dreamcast port, its source corrections, the Kodachi build script, the hooks in src/.
  scripts  every shell script parses (bash -n), every Python file compiles.
  units    every C unit's @unit line reads back, no two units overlap, and its functions are in functions.txt.

Everything runs in a temporary copy of the files git tracks (and new ones it doesn't ignore; not tests/), with the paths of
SDKs and toolchains hidden. So the result is the same on a fresh clone and in a checkout that has a disc, an SDK and
builds in it, and no test can write into the checkout.

NOT_HERE names the test files this command leaves out, each with the reason; everything else in tools/tests/ runs,
so a new test file is picked up without a change here. Tests may skip parts that need a disc or a toolchain; the
last lines count them. --strict (used by CI) also fails when a file is left out only because a Python package is
missing. NAME runs just the checks whose name contains it.

With a disc and sh-elf-gcc set up, run the whole suite: python3 -m unittest discover -s tools/tests -p 'test_*.py'
Exit status: 0 when everything that ran passed, 1 otherwise.
"""
import argparse
import concurrent.futures
import os
from pathlib import Path
import re
import shutil
import site
import subprocess
import sys
import tempfile
import time

ROOT = Path(__file__).resolve().parents[1]
TREE = ROOT             # main() points it at the temporary copy; every check runs there
ENV = {}
HIDDEN = ('SDK_PATH', 'DC_SDK_ROOT', 'DC_LOCAL', 'SH_ELF', 'SH4ZAM', 'USE_KODACHI', 'KODACHI_DIR', 'FLYCAST_EXE')
HOST = 'tools/tests/host/'
TIMEOUT = 60

WARN = ['-std=c17', '-O1', '-Wall', '-Wextra', '-Werror', '-D_GNU_SOURCE', '-Idc/port', '-I' + HOST,
        '-I' + HOST + 'include']
# Decompiled game code: C89 with SHC's freedoms, compiled with the port's hooks on. A unit has far more in it than a
# test calls: the linker drops the rest, and what only that needs.
GAME = ['-std=gnu89', '-O1', '-w', '-fno-builtin', '-fno-strict-aliasing', '-ffunction-sections', '-fdata-sections',
        '-DPS1_DC_PORT', '-Idc/port', '-Iinclude', '-Isrc']
GAME_LINK = ['-Wl,-dead_strip'] if sys.platform == 'darwin' else ['-Wl,--gc-sections']
SPRITES = 0x0C028030    # the unit with the projected sprites
HOST_TESTS = {      # test program: ([sources held to -Wall -Wextra -Werror], [game sources: a path or a unit's address])
    'test_dc_port_logic': (['dc/port/dc_port_logic.c'], []),
    'test_dc_port_view': (['dc/port/dc_port_logic.c'],
                          ['dc/port/dc_port.c', 0x0C0E2590, 0x0C0DCE80, SPRITES, HOST + 'game_retail_sprites.c']),
    'test_dc_sh4zam_glue': (['dc/dc_sh4zam_glue.c'], []),
}

PYCPARSER = 'needs pycparser (python3 -m pip install pycparser)'
NOT_HERE = {}           # test file: the reason `make check` leaves it out
UNIT = re.compile(r'/\* @unit ([0-9a-f]{8})-([0-9a-f]{8})\b')


def files():
    """Tracked and new files; everything outside build/ when this is not a git checkout."""
    r = subprocess.run(['git', 'ls-files', '-z', '--cached', '--others', '--exclude-standard'], cwd=ROOT,
                       capture_output=True)
    if r.returncode == 0:
        return [f for f in r.stdout.decode().split('\0') if f and (ROOT / f).is_file()]
    skip = {'build', 'state', 'asm', '.git', '1ST_READ.BIN', 'objects.txt', '.env'}
    return sorted(str(p.relative_to(ROOT)) for p in ROOT.rglob('*')
                  if p.is_file() and p.relative_to(ROOT).parts[0] not in skip)


def wanted(name):
    """tests/ holds the 300 MB of recorded cases for the equivalence check, which needs the executable."""
    return not name.startswith('tests/')


def units(names):
    """{start address: (end, path)} from the @unit line that opens every C unit of the matching build."""
    out = {}
    for f in names:
        if f.startswith('src/') and f.endswith('.c'):
            m = UNIT.search((ROOT / f).read_text(encoding='latin-1')[:400])
            if m:
                out.setdefault(int(m[1], 16), []).append((int(m[2], 16), f))
    return out


def copy_tree(names, tree):
    for folder in {os.path.dirname(f) for f in names}:
        (tree / folder).mkdir(parents=True, exist_ok=True)
    for f in names:
        shutil.copy2(ROOT / f, tree / f)
    # The headers' size checks assume 4-byte pointers, so they fail on a 64-bit host. The matching build and
    # `make dc-check` make them.
    types = tree / 'include/ps1_types.h'
    if types.is_file():
        types.write_text(re.sub(r'^(#define GAME_CHECK\(name, cond\)).*', r'\1 extern int name', types.read_text(),
                                flags=re.M))


def environment(home):
    """This environment without the SDK and toolchain settings; ~ is an empty folder, installed packages stay."""
    env = {k: v for k, v in os.environ.items() if k not in HIDDEN}
    env.update(HOME=str(home), PYTHONUSERBASE=site.getuserbase(), PYTHONDONTWRITEBYTECODE='1',
               PYTHONPATH=str(TREE / 'tools/tests'))
    return env


def run(args):
    return subprocess.run([str(a) for a in args], cwd=TREE, env=ENV, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                          text=True, errors='replace', timeout=TIMEOUT)


def host_test(name, sources_at, cc, work):
    """Compile one C test program and run it. Returns (passed, output, note)."""
    strict, game = HOST_TESTS[name]
    game = [g if isinstance(g, str) else sources_at[g][0][1] for g in game]
    sprites = [f'-DGAME_SPRITES="{TREE / sources_at[SPRITES][0][1]}"'] if game else []
    folder = Path(work) / name
    folder.mkdir()
    objects = []
    for flags, sources in ((GAME + sprites, game), (WARN, [HOST + name + '.c', *strict])):
        for source in sources:
            objects.append(folder / (Path(source).stem + '.o'))
            r = run([cc, *flags, '-c', source, '-o', objects[-1]])
            if r.returncode:
                return False, r.stdout, ''
    r = run([cc, *objects, *(GAME_LINK if game else []), '-lm', '-o', folder / name])
    if r.returncode == 0:
        r = run([folder / name])
    last = r.stdout.strip().splitlines()[-1:] or ['']
    return r.returncode == 0, r.stdout, last[0].partition(': ')[2]


def python_test(name):
    r = run([sys.executable, '-m', 'unittest', f'tools/tests/{name}.py'])
    ran = re.search(r'^Ran (\d+) test', r.stdout, re.M)
    skipped = re.search(r'skipped=(\d+)', r.stdout)
    if r.returncode and "No module named 'pycparser'" in r.stdout:
        return None, '', PYCPARSER
    if r.returncode == 0 and not ran:
        return False, r.stdout + '\nno tests ran', ''
    return r.returncode == 0, r.stdout, \
        f"{ran[1] if ran else 0} tests" + (f', {skipped[1]} skipped' if skipped else '')


def scripts_parse(names):
    bad, shell, python = [], [f for f in names if f.endswith('.sh')], [f for f in names if f.endswith('.py')]
    for f in shell:
        r = run(['bash', '-n', f])
        if r.returncode:
            bad.append(r.stdout)
    for f in python:
        try:
            compile((TREE / f).read_bytes(), f, 'exec', dont_inherit=True)
        except SyntaxError as exc:
            bad.append(f'{f}:{exc.lineno}: {exc.msg}')
    return not bad, '\n'.join(bad), f'{len(shell)} shell, {len(python)} Python files'


def units_read_back(sources_at):
    """The matching build's map: @unit spans in address order without overlap, starting at listed functions."""
    listed = {int(p[1], 16) for p in (l.split() for l in (TREE / 'functions.txt').read_text().splitlines())
              if len(p) >= 4 and p[0] == 'F'}
    bad, last, last_path = [], 0, ''
    for start in sorted(sources_at):
        for end, path in sources_at[start]:
            if end <= start or start < last:
                bad.append(f'{path}: {start:08x}-{end:08x} overlaps {last_path}')
            if start not in listed:
                bad.append(f'{path}: no function at {start:08x} in functions.txt')
            last, last_path = max(last, end), path
    if len(sources_at) < 800:
        bad.append(f'only {len(sources_at)} C units found')
    return not bad, '\n'.join(bad), f'{len(sources_at)} C units'


def plan(names, tree_files):
    """[(name, function, args)], [(test file, reason it is left out)]."""
    checks, left_out, sources_at = [], [], units(tree_files)
    for name in sorted(HOST_TESTS):
        checks.append(('host/' + name, host_test, (name, sources_at)))
    files = sorted(p.stem for p in (ROOT / 'tools/tests').glob('test_*.py'))
    for name in files:
        if name in NOT_HERE:
            left_out.append((name, NOT_HERE[name]))
        else:
            checks.append(('python/' + name, python_test, (name,)))
    stale = set(NOT_HERE) - set(files)
    if stale:
        raise SystemExit(f'[ERROR] NOT_HERE names missing test files: {", ".join(sorted(stale))}')
    checks += [('scripts', scripts_parse, (tree_files,)), ('units', units_read_back, (sources_at,))]
    if names:
        checks = [c for c in checks if any(n in c[0] for n in names)]
    return checks, left_out


def main(argv=None):
    global TREE, ENV
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('names', nargs='*', metavar='NAME', help='run only checks whose name contains NAME')
    ap.add_argument('-j', '--jobs', type=int, default=os.cpu_count() or 2)
    ap.add_argument('--list', action='store_true', help='print what would run and what is left out')
    ap.add_argument('--strict', action='store_true', help='fail when a Python package is missing')
    args = ap.parse_args(argv)
    started = time.time()
    names = [f for f in files() if wanted(f)]
    checks, left_out = plan(args.names, names)
    if args.list:
        for name, _, _ in checks:
            print(name)
        for name, reason in left_out:
            print(f'not here: {name} ({reason})')
        return 0
    if not checks:
        raise SystemExit('[ERROR] no check has that name')
    cc = os.environ.get('CC') or shutil.which('cc') or shutil.which('gcc') or shutil.which('clang')
    if cc is None and any(c[1] is host_test for c in checks):
        raise SystemExit('[ERROR] no C compiler: install gcc or clang, or set CC')
    failed, missing = [], []
    with tempfile.TemporaryDirectory(prefix='ps1-check-') as work, \
            concurrent.futures.ThreadPoolExecutor(max(1, args.jobs)) as pool:
        TREE, home = Path(work) / 'tree', Path(work) / 'home'
        home.mkdir()
        copy_tree(names, TREE)
        ENV = environment(home)
        # A repository of its own: some tests ask git for HEAD and for the build scripts in it.
        for args_ in (['init', '-q'], ['add', '--', *(f for f in names if '/' not in f)],
                      ['-c', 'user.name=check', '-c', 'user.email=check@localhost', 'commit', '-q', '-m', 'make check']):
            subprocess.run(['git', *args_], cwd=TREE, env=ENV, check=True)

        def one(check):
            name, function, params = check
            t = time.time()
            try:
                ok, output, note = function(*params, cc, work) if function is host_test else function(*params)
            except subprocess.TimeoutExpired:
                ok, output, note = False, f'no result after {TIMEOUT} s', ''
            return name, ok, output, note, time.time() - t
        for name, ok, output, note, seconds in pool.map(one, checks):
            if ok is None:
                missing.append((name, note))
                continue
            print(f"{'ok  ' if ok else 'FAIL'}  {name:<52} {seconds:5.1f} s  {note}", flush=True)
            if not ok:
                failed.append(name)
                print('\n'.join('      ' + line for line in output.strip().splitlines()[-40:]), flush=True)
    reasons = {}
    for name, reason in missing + ([] if args.names else left_out):
        reasons.setdefault(reason, []).append(name)
    for reason, left in sorted(reasons.items()):
        print(f'not run: {len(left)} test file(s): {reason}')
    if args.strict and missing:
        failed.append('a Python package is missing (--strict)')
    print(f"make check: {'FAIL: ' + ', '.join(failed) if failed else 'PASS'} "
          f'({len(checks) - len(missing)} checks, {time.time() - started:.1f} s)')
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
