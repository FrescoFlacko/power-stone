#!/usr/bin/env python3
"""Compare two flycast_verify.py runs of the same scenario, sample by sample.

compare_runs.py OUT_A/<name>.json OUT_B/<name>.json

Both runs log the same telemetry fields at the same V-blanks. The two image pointers (main, table)
are compared after taking off each run's own shift; every other field must be equal as logged.
Screenshots of the same name are compared pixel for pixel. A run that stops earlier is compared up
to its own end.

Two scenarios are for builds whose code differs, and so runs a frame earlier or later here and there:
  lockstep  the `L` lines: both fighters' position bits, health, states, the object lists and the random seed at the
            same game ticks of the same round must be equal, up to the end of the shorter run
  opening   the frames
With --shots both dump runs of consecutive frames, which must be the same pictures, at most MAX_SHIFT frames apart.

Exit status: 0 = identical, 1 = a difference, 2 = nothing to compare.
"""
import json
from pathlib import Path
import re
import sys

POINTERS = ('main', 'table')
MAX_SHIFT = 3


def load(path):
    path = Path(path)
    summary = json.loads(path.read_text())
    delta = int(summary['end']['delta'])
    samples = {}
    for line in path.with_suffix('.log').read_text().splitlines():
        if line[:2] in ('S ', 'C '):
            row = dict(kv.split('=', 1) for kv in line.split()[1:])
            if int(row['main'], 16) == 0:
                continue
            for key in POINTERS:
                row[key] = '%08X' % (int(row[key], 16) - delta)
            samples[int(row['vb'])] = row
    events = [e for e in summary['events'] if not re.search(r'IMAGE|shot', e)]
    shots = {}
    for shot in summary['screenshots'] or []:
        shots[shot['png'][3:]] = (path.parent/'screenshots'/shot['png']).read_bytes()
    return delta, samples, events, shots, int(summary['end']['vb'])


def lockstep(a, b):
    """(equal samples, compared samples, the first pair that differs or None) of two lockstep logs."""
    la, lb = ([line for line in Path(p).read_text(errors='replace').splitlines() if line.startswith('L ')]
              for p in (a, b))
    pairs = list(zip(la, lb))
    n = next((i for i, (x, y) in enumerate(pairs) if x != y), len(pairs))
    return n, len(pairs), None if n == len(pairs) else pairs[n]


def frame_runs(dir_a, dir_b):
    """{first frame: (shift, equal frames, compared frames)} of the consecutive frames both runs dumped."""
    runs = []
    for d in (dir_a, dir_b):
        frames = {}
        for png in sorted(Path(d).glob('*.png')):
            m = re.search(r'(?:opening|lockstep)_(\d+)_(\d+)$', png.stem)
            if m:
                frames[int(m[1]), int(m[2])] = png.read_bytes()
        runs.append(frames)
    a, b = runs
    groups, out = [], {}
    for key in sorted(set(a) & set(b)):
        if groups and groups[-1][-1] == (key[0], key[1] - 1):
            groups[-1].append(key)
        else:
            groups.append([key])
    for group in groups:
        best = (0, -1, 0)
        for shift in sorted(range(-MAX_SHIFT, MAX_SHIFT + 1), key=abs):
            pairs = [(k, (k[0], k[1] - shift)) for k in group if (k[0], k[1] - shift) in group]
            equal = sum(a[y] == b[x] for x, y in pairs)
            if pairs and equal * max(best[2], 1) > best[1] * len(pairs):
                best = (shift, equal, len(pairs))
        out['%d_%04d' % group[0]] = best
    return out


def compare_builds(scenario, path_a, path_b):
    status = 0
    if scenario == 'lockstep':
        equal, total, first = lockstep(path_a.with_suffix('.log'), path_b.with_suffix('.log'))
        print('lockstep: %d of %d samples identical' % (equal, total))
        if first:
            print('  first difference:\n  %s\n  %s' % first)
        status = 2 if not total else 0 if equal == total else 1
    groups = frame_runs(path_a.parent / 'screenshots', path_b.parent / 'screenshots')
    for name, (shift, equal, total) in groups.items():
        print('%s from frame %s: %d of %d frames pixel-identical, %+d frames apart' % (
            scenario, name, equal, total, shift))
    if not groups and scenario == 'opening':
        return 2
    return status or int(any(e != n for _s, e, n in groups.values()))


def main():
    if len(sys.argv) != 3:
        print(__doc__, file=sys.stderr)
        return 2
    paths = [Path(p) for p in sys.argv[1:]]
    scenarios = {json.loads(p.read_text())['scenario'] for p in paths}
    if scenarios in ({'lockstep'}, {'opening'}):
        return compare_builds(scenarios.pop(), *paths)
    (da, sa, ea, pa, end_a), (db, sb, eb, pb, end_b) = load(sys.argv[1]), load(sys.argv[2])
    last = min(end_a, end_b)
    keys_a, keys_b = ({vb for vb in s if vb < last} for s in (sa, sb))
    same = sum(1 for vb in keys_a & keys_b if sa[vb] == sb[vb])
    total = len(keys_a | keys_b)
    if not total:
        print('no samples to compare')
        return 2
    print('shift of each run: +0x%X, +0x%X; compared up to V-blank %d' % (da, db, last))
    print('telemetry samples: %d of %d identical in all %d fields' % (same, total, len(next(iter(sa.values())))))
    for vb in sorted(keys_a | keys_b):
        a, b = sa.get(vb), sb.get(vb)
        if a != b:
            fields = sorted(k for k in (a or b) if not a or not b or a[k] != b[k])
            print('  first difference at V-blank %d: %s' % (vb, ', '.join(
                '%s %s | %s' % (k, a and a[k], b and b[k]) for k in fields[:6])))
            break
    early = [[e for e in ev if int(re.search(r'vb=(\d+)', e)[1]) < last] for ev in (ea, eb)]
    print('events: %d and %d, %s' % (len(early[0]), len(early[1]), 'identical' if early[0] == early[1] else 'DIFFERENT'))
    common = sorted(set(pa) & set(pb))
    equal = [n for n in common if pa[n] == pb[n]]
    print('screenshots: %d of %d common ones pixel-identical%s' % (
        len(equal), len(common), '' if len(equal) == len(common) else '; different: ' + ', '.join(sorted(set(common)-set(equal)))))
    return 0 if same == total and early[0] == early[1] and len(equal) == len(common) else 1


if __name__ == '__main__':
    sys.exit(main())
