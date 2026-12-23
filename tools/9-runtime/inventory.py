#!/usr/bin/env python3
"""Read-only filename inventory. Does not install or launch discovered emulators.

Run from the repo: python3 tools/9-runtime/inventory.py > state/w2/inventory.json
Pass --root PATH repeatedly to replace the default search roots. No archive search.
"""
import argparse
import datetime
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import time

EMULATORS = ('flycast', 'flycast-dojo', 'redream', 'lxdream', 'demul', 'reicast',
             'retroarch', 'nullDC', 'dreamcast', 'washdc', 'makaron')
COMMANDS = EMULATORS + ('Xvfb', 'xvfb-run', 'xauth', 'gdb', 'gdb-multiarch',
                        'chdman', 'genisoimage', 'mkisofs', 'xorriso', 'wine',
                        'wine64', 'powershell.exe', 'cmd.exe', 'python3')
DEFAULT_ROOTS = ('/usr/bin', '/usr/lib', '/usr/share', '/usr/local', '/opt', '/snap', '/srv', os.path.expanduser('~'),
                 '/mnt/c/Program Files', '/mnt/c/Program Files (x86)',
                 '/mnt/c/ProgramData', '/mnt/c/Users', '/mnt/c/Work',
                 '/mnt/d/Program Files', '/mnt/d/SteamLibrary')
# Filename search only. These large source/cache trees are not installation locations.
SKIP = {'.git', 'node_modules', '__pycache__', '.cache', '.npm', '.rustup',
        '.cargo', '.venv', 'venv', 'Windows Kits', 'WindowsApps', 'WinSxS',
        'Temporary Internet Files', 'INetCache', 'Cache', 'Code Cache',
        'GPUCache', 'Service Worker', 'dc-work', 'npm-cache', '_cacache',
        'pip', 'uv', 'ms-playwright'}
PATTERN = re.compile(r'^(?:(?:flycast|redream|lxdream|demul|reicast|retroarch|nulldc|'
                     r'washdc|makaron)(?:[._ -].*)?|dc_boot(?:\..*)?|dc_flash(?:\..*)?|'
                     r'dreamcast.*|bootrom\.bin|flashrom\.bin)$', re.I)


def inventory(roots, seconds):
    deadline = time.monotonic() + seconds
    result = {'timestamp_utc': datetime.datetime.now(datetime.timezone.utc).isoformat(),
              'path_commands': {n: shutil.which(n) for n in COMMANDS},
              'roots': list(roots), 'pruned_directory_names': sorted(SKIP),
              'archives_inspected': False, 'matches': [], 'errors': [],
              'completed_roots': [], 'timed_out': False, 'directories_scanned': 0,
              'headless': 'Emulator support requires a runnable emulator; Xvfb alone is not one.'}
    def error(e):
        result['errors'].append(str(e))
    for root in roots:
        if not Path(root).exists():
            result['errors'].append('missing search root: ' + root)
            continue
        for folder, dirs, files in os.walk(root, onerror=error, followlinks=False):
            result['directories_scanned'] += 1
            if time.monotonic() > deadline:
                result['timed_out'] = True
                result['stopped_at'] = folder
                return result
            for name in dirs + files:
                if PATTERN.fullmatch(name) or name.lower().endswith(('.gdi', '.cdi', '.chd')):
                    p = Path(folder) / name
                    result['matches'].append({'path': str(p), 'directory': p.is_dir(),
                                              'size': p.stat().st_size if p.is_file() else None,
                                              'version': 'not probed (filename inventory)',
                                              'headless': 'not probed'})
            dirs[:] = sorted(d for d in dirs if d not in SKIP and
                             not (Path(folder) / d).is_symlink())
        result['completed_roots'].append(root)
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', action='append')
    p.add_argument('--seconds', type=int, default=300)
    args = p.parse_args()
    if args.seconds <= 0:
        p.error('--seconds must be positive')
    result = inventory(args.root or DEFAULT_ROOTS, args.seconds)
    # Package metadata is available without launching a GUI or writing config files.
    try:
        probe = subprocess.run(['dpkg-query', '-W', '-f=${Package} ${Version}\n',
                                'xvfb', 'xauth', 'python3', 'retroarch', 'flycast'],
                               capture_output=True, text=True, timeout=10)
        result['package_versions'] = probe.stdout.splitlines()
    except (OSError, subprocess.TimeoutExpired) as e:
        result['package_versions_error'] = str(e)
    print(json.dumps(result, indent=2))
    return 2 if result['timed_out'] else 0


if __name__ == '__main__':
    raise SystemExit(main())
