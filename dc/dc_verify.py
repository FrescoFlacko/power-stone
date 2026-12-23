#!/usr/bin/env python3
"""make dc-verify: boot the Dreamcast GCC port (build/dc/disc) in Flycast 2.7 and check it.

    FLYCAST_EXE=/path/to/flycast python3 dc/dc_verify.py [--retail "your disc.gdi"] [--runs battle,port] [--jobs N]

Each run is one scenario of tools/9-runtime/flycast_verify.py, a script that presses buttons and reads the game's memory:
  battle    title, menus, character and stage select, then --combat seconds of a match
  menus     the options, save/load and collections screens
  attract   no input: the opening and the demo loop
  port      16:9 and the frame meter, switched with L+R+D-pad in the menu and in combat (PORTS.md)

--retail (GDI=... with make) names your own disc, which is only read. Two more scenarios then run on both discs:
  opening   runs of consecutive frames of the opening: pixel-identical pictures
  lockstep  a match from a fixed random seed that nobody plays: both fighters' position bits, health, states, the
            object lists and the random numbers equal at every sampled tick, and pixel-identical pictures

Reports go to build/dc/verify/, screenshots to build/dc/verify_screenshots/ (gitignored). A Windows flycast.exe run
from WSL needs its files on a Windows drive: discs, copies of the Flycast folder (one per parallel run) and output are
staged in --stage (default: $DC_VERIFY_STAGE or C:\\Users\\<you>\\ps1-dc-port-verify), then the output is copied back.
Exit status: 0 when every check passes, 1 when one fails, 2 for bad input.
"""
import argparse
import json
import os
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
HARNESS = ROOT / 'tools/9-runtime/flycast_verify.py'
COMPARE = ROOT / 'tools/9-runtime/compare_runs.py'
ALONE = ('battle', 'menus', 'attract', 'port')      # judged by their own checks
AGAINST_RETAIL = ('opening', 'lockstep')            # run on both discs and compared
OPTIONS = {'attract': ['--max', '240']}


def copy_tree(src, dst):
    """Copy files only (no permission bits or times: a Windows drive under WSL refuses to set them)."""
    dst.mkdir(parents=True, exist_ok=True)
    for f in Path(src).iterdir():
        if f.is_dir():
            copy_tree(f, dst / f.name)
        else:
            shutil.copyfile(f, dst / f.name)


def replace_tree(src, dst):
    if dst.exists():
        shutil.rmtree(dst)
    copy_tree(src, dst)


def default_stage():
    if os.environ.get('DC_VERIFY_STAGE'):
        return Path(os.environ['DC_VERIFY_STAGE'])
    users = Path('/mnt/c/Users')
    if users.is_dir():
        user = os.environ.get('WINUSER') or next((p.name for p in users.iterdir()
                                                 if p.name not in ('Default', 'Public', 'All Users', 'Default User')
                                                 and (p / 'AppData').is_dir()), None)
        if user:
            return users / user / 'ps1-dc-port-verify'
    return None


def plan(runs, retail):
    """[(run name, scenario, on the retail disc?)] in the order they are started."""
    out = []
    for scenario in runs:
        if scenario in AGAINST_RETAIL:
            out += [(f'{scenario}_retail', scenario, True), (f'{scenario}_port', scenario, False)] if retail else []
        else:
            out.append((scenario, scenario, False))
    return out


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--flycast', default=os.environ.get('FLYCAST_EXE'), help='Flycast 2.7 executable ($FLYCAST_EXE)')
    ap.add_argument('--gdi', type=Path, help='disc to test (default: the one in build/dc/disc)')
    ap.add_argument('--retail', type=Path, help='your own disc, to compare with')
    ap.add_argument('--runs', default=','.join(ALONE + AGAINST_RETAIL), help='comma-separated scenarios (default: all)')
    ap.add_argument('--combat', type=int, default=60, help='seconds of combat in battle and lockstep')
    ap.add_argument('--jobs', type=int, help='Flycasts at a time (default: 4 with a Windows flycast.exe, else 1)')
    ap.add_argument('--timeout', type=int, default=900, help='wall-clock seconds for one run')
    ap.add_argument('--out', type=Path, default=ROOT / 'build/dc/verify')
    ap.add_argument('--screens', type=Path, default=ROOT / 'build/dc/verify_screenshots')
    ap.add_argument('--stage', type=Path, help='folder on a Windows drive, for a flycast.exe')
    args = ap.parse_args(argv)
    if not args.flycast or not Path(args.flycast).is_file():
        ap.error('Flycast 2.7 not found: pass --flycast or set FLYCAST_EXE')
    gdi = args.gdi or next(iter(sorted((ROOT / 'build/dc/disc').glob('*.gdi'))), None)
    if gdi is None or not gdi.is_file():
        ap.error('no disc: make dc-disc GDI="your disc.gdi" first')
    if args.retail and not args.retail.is_file():
        ap.error(f'{args.retail} is not a file')
    runs = [r.strip() for r in args.runs.split(',') if r.strip()]
    if set(runs) - {*ALONE, *AGAINST_RETAIL}:
        ap.error('unknown run: ' + ', '.join(sorted(set(runs) - {*ALONE, *AGAINST_RETAIL})))
    todo = plan(runs, args.retail)
    if not todo:
        ap.error('opening and lockstep compare with your own disc: name it with --retail')
    flycast = Path(args.flycast).resolve()
    windows = flycast.suffix.lower() == '.exe'
    jobs = args.jobs or (4 if windows else 1)       # one Flycast folder per run; a native Flycast has one per user
    discs = {False: gdi.resolve(), True: args.retail and args.retail.resolve()}
    outputs = args.out
    if windows:
        stage = args.stage or default_stage()
        if stage is None:
            ap.error('a Windows flycast.exe needs --stage on a Windows drive (/mnt/c/...)')
        for retail, folder in ((False, 'disc'), (True, 'retail')):
            if discs[retail] and any(r == retail for _n, _s, r in todo):
                sizes = [sorted((f.name, f.stat().st_size) for f in d.iterdir()) if d.is_dir() else None
                         for d in (discs[retail].parent, stage / folder)]
                if not (retail and sizes[0] == sizes[1]):       # your own disc never changes: copied once
                    replace_tree(discs[retail].parent, stage / folder)
                discs[retail] = stage / folder / discs[retail].name
        outputs = stage / 'runs'
    for folder in {outputs, args.out, args.screens}:
        if folder.exists():
            shutil.rmtree(folder)
        folder.mkdir(parents=True)

    def one(item):
        name, scenario, retail = item
        exe = flycast
        if windows:
            replace_tree(flycast.parent, stage / 'flycast' / name)
            exe = stage / 'flycast' / name / flycast.name
        cmd = [sys.executable, str(HARNESS), '--flycast', str(exe), '--gdi', str(discs[retail]),
               '--out', str(outputs / name), '--name', scenario, '--scenario', scenario, '--combat', str(args.combat),
               '--timeout', str(args.timeout), '--shots', *OPTIONS.get(scenario, [])]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if outputs != args.out and (outputs / name).is_dir():
            replace_tree(outputs / name, args.out / name)
        summary = args.out / name / f'{scenario}.json'
        checks = json.loads(summary.read_text())['checks'] if summary.is_file() else {}
        bad = [k for k, v in checks.items() if not v]
        for png in sorted((args.out / name / 'screenshots').glob('*.png')):
            shutil.copyfile(png, args.screens / f'{name}_{png.name}')
        print(f"dc-verify {name}: {'PASS' if r.returncode == 0 else 'FAIL'}, {len(checks)} checks"
              + (f" (failed: {', '.join(bad)})" if bad else '')
              + ('' if checks else '\n' + (r.stdout + r.stderr)[-1500:]), flush=True)
        return name, {'exit': r.returncode, 'checks': checks}

    with ThreadPoolExecutor(jobs) as pool:
        results = dict(pool.map(one, todo))
    for scenario in AGAINST_RETAIL:
        pair = [args.out / f'{scenario}_{disc}' / f'{scenario}.json' for disc in ('retail', 'port')]
        if all(p.is_file() for p in pair):
            r = subprocess.run([sys.executable, str(COMPARE), *map(str, pair)], capture_output=True, text=True)
            results[f'{scenario}_compared'] = {'exit': r.returncode, 'output': r.stdout.splitlines()}
            print(f"dc-verify {scenario}, port against retail: {'PASS' if r.returncode == 0 else 'FAIL'}\n  "
                  + (r.stdout + r.stderr).strip().replace('\n', '\n  '))
    ok = all(r['exit'] == 0 for r in results.values())
    if not args.retail and set(runs) & set(AGAINST_RETAIL):
        print('dc-verify: no --retail disc (GDI=... with make): opening and lockstep were left out')
    (args.out / 'dc_verify.json').write_text(json.dumps({'passed': ok, 'runs': results}, indent=1) + '\n')
    print(f"dc-verify: {'PASS' if ok else 'FAIL'}; report {args.out}/dc_verify.json, screenshots {args.screens}/")
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
