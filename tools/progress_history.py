#!/usr/bin/env python3
"""Record the decomp's progress and render its history as an SVG and README table.

    python3 tools/progress_history.py              # record changed totals, render
    python3 tools/progress_history.py --no-append  # render existing history only
    python3 tools/progress_history.py --backfill-readme  # recover missing daily reports

Uses progress.py for Equivalent reference totals and the current Matching registry
for C-generated coverage. Registry witnesses refresh through unit/full/replay
gates when the inventory changes. Historical marker counts are retained as
legacy CSV columns; absent registry measurements remain blank. runtime_status comes
from tools/runtime_status.py (SHA-256-bound to docs/runtime-verification.json) for the
new snapshot only; recorded rows keep the value they were written with.
"""
import argparse
import contextlib
import csv
from datetime import datetime, timezone
from html import escape
import io
import json
import os
from pathlib import Path
import os
import re
import shutil
import runpy
import subprocess
import sys


ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT/'tools'))
import relocation_claim  # noqa: E402  the relocation claim, worded once
LEGACY_FIELDS = (
    'date', 'commit', 'total_functions', 'c_functions', 'equivalent_functions',
    'matching_functions', 'named_functions', 'equivalent_pct', 'matching_pct',
    'named_pct', 'bytes_pct', 'test_coverage_pct',
)
# Legacy matching_* were marker counts. Keep them, but never graph them as proof.
REGISTRY_BUCKETS = (
    'matching_c_game', 'matching_c_sdk', 'retained_game_asm_c_reference',
    'retained_sdk_asm_c_reference', 'no_c_form', 'retained_asm_no_c',
    'unverified_c_unit', 'excluded_source',
)
NEW_FIELDS = (
    'original_function_bytes', 'c_function_bytes', 'equivalent_bytes',
    'matching_c_functions', 'matching_c_bytes', 'matching_c_functions_pct',
    'matching_c_bytes_pct', 'registry_sha256', 'runtime_status',
    'game_functions', 'game_bytes', 'sdk_functions', 'sdk_bytes',
    'matching_unit_gate', 'matching_full_gate', 'matching_replay_gate',
) + tuple(prefix + suffix for prefix in REGISTRY_BUCKETS for suffix in ('_functions', '_bytes'))
FIELDS = LEGACY_FIELDS + NEW_FIELDS
SERIES = (
    ('equivalent_pct', 'Equivalent functions', 'equivalent'),
    ('bytes_pct', 'Equivalent bytes', 'equivalent-bytes'),
    ('matching_c_functions_pct', 'Matching C functions', 'matching'),
    ('matching_c_bytes_pct', 'Matching C bytes', 'matching-bytes'),
    ('named_pct', 'Named functions', 'named'),
)
TABLE_START = '<!-- progress-table:start -->'
TABLE_END = '<!-- progress-table:end -->'


def percent(done, total):
    return '%.2f' % (100.0 * done / total if total else 0.0)



def prune_progress_work(work, keep_dirs=None):
    """Remove per-unit compiled scratch folders once gates.json is recorded, and cap history dirs."""
    work = Path(work)
    for label in ('unit', 'full', 'replay'):
        folder = work / label
        if not folder.is_dir():
            continue
        for child in folder.iterdir():
            if child.is_dir():
                shutil.rmtree(child, ignore_errors=True)
    if keep_dirs is None:
        raw = os.environ.get('DC_PROGRESS_KEEP', '3').strip()
        keep_dirs = int(raw) if raw.isdigit() else 3
    if keep_dirs > 0 and work.parent.is_dir():
        siblings = [p for p in work.parent.iterdir() if p.is_dir() and p.resolve() != work.resolve()]
        siblings.sort(key=lambda p: p.stat().st_mtime, reverse=True)
        for stale in siblings[max(0, keep_dirs - 1):]:
            shutil.rmtree(stale, ignore_errors=True)


def local_sdk_folder(root=ROOT):
    """The folder holding this machine's asmsh.exe, found the way matching.gates.SDK finds it, or None."""
    sdk = os.environ.get('SDK_PATH')
    env_file = Path(root)/'.env'
    if not sdk and env_file.is_file():
        m = re.search(r'^SDK_PATH=["\']?([^"\'\n]+)', env_file.read_text(), re.M)
        sdk = m[1] if m else None
    if not sdk or not Path(sdk).is_dir():
        return None
    return next((p.parent for p in Path(sdk).rglob('*') if p.name.lower() == 'asmsh.exe'), None)


def localize_toolchain(toolchain, folder):
    """The frozen toolchain record with its tool paths moved to this machine's SDK folder.

    baseline.json records where the SDK was on the machine that froze it. Identity is the file
    name, size and SHA-256, never the folder: a tool moves only when this machine's copy has
    exactly that size and hash, so a different SDK still fails the gates' toolchain check.
    """
    if folder is None:
        return toolchain
    from matching.core import identity

    def moved(record):
        local = Path(folder)/Path(record['path']).name
        if not local.is_file():
            return record
        found = identity(local)
        if (found['size'], found['sha256']) != (record['size'], record['sha256']):
            return record
        return dict(record, path=found['path'])
    out = json.loads(json.dumps(toolchain))
    out['tools'] = {name: moved(record) for name, record in out.get('tools', {}).items()}
    if 'compiler_components' in out:
        out['compiler_components'] = [moved(record) for record in out['compiler_components']]
    return out


def localize_unit_compilers(manifest):
    """Point frozen unit witnesses' @shc compiler records at this machine's DC_SDK_ROOT.

    Same rule as localize_toolchain: only the path may differ. The release tag, version string and
    the SHA-256 pins of the driver and its phases must equal the record units.py pins for that tag.
    """
    if str(ROOT/'tools/1-2-baseline') not in sys.path:
        sys.path.insert(0, str(ROOT/'tools/1-2-baseline'))
    from units import compiler_identity
    for witness in manifest.get('unit_witnesses', {}).values():
        record = witness.get('compiler')
        if not record:
            continue
        try:
            pinned = compiler_identity(record['tag'])
        except ValueError:
            continue
        if {k: v for k, v in record.items() if k != 'path'} == {k: v for k, v in pinned.items() if k != 'path'}:
            witness['compiler'] = dict(record, path=pinned['path'])


def current_registry(root=ROOT):
    """Refresh stale frozen witnesses with unit/full/replay gates in task scratch.

    Nothing in docs/matching is rewritten. Markers or a mixed-image build alone
    can never supply the missing unit witnesses. Unit failure aborts measurement;
    full/replay failures remain explicit and make the CLI return failure after rendering.
    """
    from matching import registry, validate
    from matching.core import digest, identity
    root = Path(root).resolve()
    baseline = json.loads((root/'docs/matching/baseline.json').read_text())
    units, order = registry.read_units(root)
    inputs = [identity(root/name) for name in (
        '1ST_READ.BIN', 'BASE', 'build.sh', 'Makefile', 'functions.txt', 'symbols.txt',
        'objects.txt', 'sdk.txt', 'tests/equivalent.txt', 'tools/1-2-baseline/units.py',
        'tools/1-2-baseline/fill.py', 'tools/matching/core.py',
        'tools/matching/gates.py', 'tools/matching/registry.py', 'tools/matching/validate.py')]
    inputs += [identity(root/name) for name in (
        'tools/matching/approved.py', 'docs/matching/approved-inputs.json',
        'tools/hooks/pre-commit', 'tools/buildcache.py', 'tools/srcpaths.py') if (root/name).is_file()]
    if (root/'tools/processes.py').is_file():
        inputs.append(identity(root/'tools/processes.py'))
    toolchain = localize_toolchain(baseline.get('toolchain', {}), local_sdk_folder(root))
    compiler_inputs = toolchain.get('compiler_components', [])
    if any(not registry.same_hash(Path(item['path']), item) for item in compiler_inputs):
        raise ValueError('compiler/toolchain differs from frozen baseline')
    sources = [u['source'] for u in units]
    headers = [dep for u in units for dep in registry.dependencies(root, u)]
    key = digest(json.dumps([inputs, units, headers, baseline], sort_keys=True).encode())
    work = root/'state/w3/progress'/key[:12]
    candidate_path, receipt_path = work/'witness.json', work/'receipt.json'
    if receipt_path.exists() and candidate_path.exists():
        receipt = json.loads(receipt_path.read_text())
        if (receipt.get('key') == key and receipt.get('witness_sha256') == digest(candidate_path.read_bytes())
                and all(registry.same_hash(Path(item['path']), item) for item in receipt['reports'])):
            result = registry.generate(root, json.loads(candidate_path.read_text()))
            if not result['input_issues'] and all(u['status'] == 'matching_C' for u in result['units']):
                result['gate_status'] = receipt['gate_status']
                (work/'registry.json').write_text(json.dumps(result, separators=(',', ':'))+'\n')
                return result
    work.mkdir(parents=True, exist_ok=True)

    def run(argv, label, required=True):
        print('Matching evidence: '+label, file=sys.stderr, flush=True)
        with (work/(label+'.log')).open('w') as log:
            proc = subprocess.run(argv, cwd=root, stdout=log, stderr=subprocess.STDOUT, timeout=1800)
        if proc.returncode and required:
            raise ValueError('Matching evidence failed: %s (see %s)' % (label, work/(label+'.log')))
        return proc.returncode

    if not os.environ.get('DC_LOCAL') and shutil.which('wibo'):
        os.environ['DC_LOCAL'] = '1'
    run(['bash', 'build.sh'], 'build')
    if 'MATCH: ' not in (work/'build.log').read_text():
        raise ValueError('build.sh did not print MATCH')
    # The existing validator audits allowed inventory additions and preserves
    # the original image, toolchain and all immutable recipe constraints.
    candidate, adaptations = validate.candidate_manifest(root, baseline, units, order)
    candidate['toolchain'] = toolchain
    localize_unit_compilers(candidate)
    candidate['source_inputs'] = [identity(root/x['path']) for x in sources+headers]
    (work/'adaptations.json').write_text(json.dumps(adaptations, indent=2)+'\n')
    candidate_path.write_text(json.dumps(candidate, separators=(',', ':'))+'\n')
    reports, gate_status = [], {}
    for label, extra in (
            ('unit', [x for u in units for x in ('--unit', u['name'])]+['--freeze']),
            ('full', ['--freeze']), ('replay', [])):
        folder = work/label
        exit_code = run([sys.executable, str(root/'tools/matching/gates.py'), '--baseline', str(candidate_path),
             '--work', str(folder), *extra], label, required=label == 'unit')
        report = json.loads((folder/'gates.json').read_text())
        if label == 'unit' and report['status'] != 'PASS':
            raise ValueError('Matching '+label+' gate did not PASS')
        gate_status[label] = 'PASS' if exit_code == 0 and report['status'] == 'PASS' else 'FAIL'
        reports.append(identity(folder/'gates.json'))
    # Refuse to attach evidence to a tree edited while the gates were running.
    after_units, after_order = registry.read_units(root)
    after_inputs = [identity(Path(item['path'])) for item in inputs]
    after_headers = [dep for u in after_units for dep in registry.dependencies(root, u)]
    after_baseline = json.loads((root/'docs/matching/baseline.json').read_text())
    after_key = digest(json.dumps([after_inputs, after_units, after_headers, after_baseline], sort_keys=True).encode())
    if after_key != key or after_order != order:
        raise ValueError('Matching inputs changed during gates; rerun progress')
    result = registry.generate(root, json.loads(candidate_path.read_text()))
    if result['input_issues'] or any(u['status'] != 'matching_C' for u in result['units']):
        raise ValueError('fresh Matching witnesses do not cover the current units')
    result['gate_status'] = gate_status
    (work/'registry.json').write_text(json.dumps(result, separators=(',', ':'))+'\n')
    receipt_path.write_text(json.dumps(dict(key=key, witness_sha256=digest(candidate_path.read_bytes()),
                                      reports=reports, gate_status=gate_status), indent=2)+'\n')
    prune_progress_work(work)
    return result


def registry_metrics(result):
    """Exclusive, current-inventory categories with can-be-C denominators (excluding retained_no_C_form)."""
    from matching.core import digest
    scopes = result['scopes']
    counts = scopes['all']['matching_C']
    all_c_fns = scopes['all']['total']['functions'] - scopes['all']['no_C_form']['functions']
    all_c_bytes = scopes['all']['total']['original_function_bytes'] - scopes['all']['no_C_form']['original_function_bytes']
    out = dict(original_function_bytes=str(result['denominators']['original_function_bytes']),
               matching_c_functions=str(counts['functions']),
               matching_c_bytes=str(counts['original_function_bytes']),
               matching_c_functions_pct=percent(counts['functions'], all_c_fns),
               matching_c_bytes_pct=percent(counts['original_function_bytes'], all_c_bytes),
               registry_sha256=digest(json.dumps(result, sort_keys=True).encode()), runtime_status='untested')
    for stage in ('unit', 'full', 'replay'):
        out['matching_'+stage+'_gate'] = result.get('gate_status', {}).get(stage, 'UNMEASURED')
    for scope, prefix in (('game', 'game'), ('SDK', 'sdk')):
        out[prefix+'_functions'] = str(scopes[scope]['total']['functions'] - scopes[scope]['no_C_form']['functions'])
        out[prefix+'_bytes'] = str(scopes[scope]['total']['original_function_bytes'] - scopes[scope]['no_C_form']['original_function_bytes'])
    buckets = {prefix: [] for prefix in REGISTRY_BUCKETS}
    for row in result['functions']:
        provenance, scope = row[3], row[4].lower()
        prefix = ('matching_c_'+scope if provenance == 'matching_C' else
                  'retained_'+scope+'_asm_c_reference' if provenance == 'retained_asm_C_reference' else
                  {'retained_no_C_form': 'no_c_form', 'retained_asm_no_C': 'retained_asm_no_c',
                   'unverified_C_unit': 'unverified_c_unit', 'excluded_source': 'excluded_source'}[provenance])
        buckets[prefix].append(row)
    for prefix, rows in buckets.items():
        out[prefix+'_functions'] = str(len(rows))
        out[prefix+'_bytes'] = str(sum(row[1] for row in rows))
    return out


def snapshot():
    output = io.StringIO()
    # Capture the same measurement for the badge, marked report and history.
    with contextlib.redirect_stdout(output):
        state = runpy.run_path(str(ROOT / 'tools/progress.py'))
    print(output.getvalue(), end='')
    game, doable = state['g'], state['doable']
    commit = measured_commit()
    row = dict(zip(LEGACY_FIELDS, (
        datetime.now(timezone.utc).date().isoformat(), commit,
        str(game[0]), str(doable), str(game[7]), str(game[3]), str(game[4]),
        percent(game[7], doable), percent(game[3], doable),
        percent(game[4], game[0]), percent(game[8], state['doable_bytes']),
        '%.2f' % state['wavg'],
    )))
    row.update(c_function_bytes=str(state['doable_bytes']), equivalent_bytes=str(game[8]))
    row.update(registry_metrics(state['matching_registry']))
    row.update(runtime_fields())
    update_report_block(ROOT/'README.md', output.getvalue())
    if 'globals_measure' in state:
        update_globals_row(ROOT/'README.md', state['globals_measure'])
    return row


def runtime_fields(root=None):
    """The current snapshot's runtime_status: verified only while the built binaries
    still hash to docs/runtime-verification.json (tools/runtime_status.py)."""
    import runtime_status
    return dict(runtime_status=runtime_status.resolve(root or ROOT)['status'])


def runtime_label(row, root=None):
    import runtime_status
    status = row.get('runtime_status') or 'untested'
    return runtime_status.label(status, runtime_status.load_record(root or ROOT) if status == 'verified' else None)


def measured_commit():
    # An immutable export has no .git of its own. Never inherit its parent's HEAD.
    stamp = ROOT/'state/w3/progress-export.json'
    if stamp.exists():
        metadata = json.loads(stamp.read_text())
        return metadata['revision']
    try:
        return subprocess.run(['git', 'rev-parse', 'HEAD'], cwd=ROOT,
                              capture_output=True, text=True, check=True).stdout.strip()
    except (OSError, subprocess.CalledProcessError):
        return 'uncommitted'


def update_globals_row(path, measure):
    """README.md's "Named globals" highlight row, from tools/globalnames.py (the figure progress.py prints)."""
    import globalnames
    text = path.read_text()
    new = globalnames.update_readme_text(text, measure)
    if new != text:
        path.write_text(new)


def update_report_block(path, output):
    text = path.read_text()
    start, end = '<!-- progress -->', '<!-- /progress -->'
    if text.count(start) != 1 or text.count(end) != 1 or text.index(end) < text.index(start):
        raise ValueError('README.md needs one ordered pair of progress markers')
    lo, hi = text.index(start)+len(start), text.index(end)
    output = '\n'.join(line.rstrip() for line in output.splitlines())
    path.write_text(text[:lo]+'\n```\n'+output.rstrip()+'\n```\n'+text[hi:])


def read_history(path):
    if not path.exists():
        return []
    with path.open(newline='', encoding='utf-8') as stream:
        reader = csv.DictReader(stream)
        if reader.fieldnames not in (list(LEGACY_FIELDS), list(FIELDS)):
            raise ValueError('%s: unexpected CSV header' % path)
        rows = [{key: row.get(key, '') for key in FIELDS} for row in reader]
    for row in rows:
        datetime.strptime(row['date'], '%Y-%m-%d')
        if not row['commit']:
            raise ValueError('%s: missing commit' % path)
        for key in FIELDS[2:]:
            if key in ('registry_sha256', 'runtime_status') or key.endswith('_gate') or row[key] == '':
                continue
            if key.endswith('_pct'):
                if not 0 <= float(row[key]) <= 100:
                    raise ValueError('%s: %s must be between 0 and 100' % (path, key))
            elif int(row[key]) < 0:
                raise ValueError('%s: negative %s' % (path, key))
    return rows


def append_snapshot(path, rows, row):
    if rows and rows[-1]['commit'] == row['commit'] and all(
            (rows[-1].get(key, '') == row.get(key, '') if key in ('registry_sha256', 'runtime_status') or key.endswith('_gate')
             or not rows[-1].get(key, '') or not row.get(key, '')
             else float(rows[-1][key]) == float(row[key])) for key in FIELDS[2:] if key != 'registry_sha256'):
        return False
    rows.append(row)
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open('w', newline='', encoding='utf-8') as stream:
        writer = csv.DictWriter(stream, fieldnames=FIELDS, lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)
    return True


def daily_snapshots(rows):
    """Keep the last recorded observation per UTC date, in calendar order."""
    by_date = {row['date']: row for row in rows}
    return [by_date[date] for date in sorted(by_date)]


def report_snapshot(report, date, commit):
    """Recover measured counts from a saved registry-backed progress report.

    These are historical observations, not newly executed gates. Do not invent a
    registry hash or promote old unit-marker counts to registry measurements.
    """
    def find(pattern):
        match = re.search(pattern, report, re.M)
        if not match:
            raise ValueError('incomplete registry-backed progress report: '+pattern)
        return match.groups()

    row = {key: '' for key in FIELDS}
    row.update(date=date, commit=commit, runtime_status='untested')
    left, doable = map(int, find(r'^FUNCTIONS LEFT[^\n]*?\)\s+(\d+)\s+of the (\d+)'))
    bytes_left, c_bytes = map(int, find(r'^BYTES LEFT[^\n]*?\)\s+(\d+)\s+of (\d+)'))
    unnamed, total = map(int, find(r'^\s+unnamed\s+(\d+)[^\n]*of (\d+)\)'))
    row.update(total_functions=str(total), c_functions=str(doable),
               equivalent_functions=str(doable-left), c_function_bytes=str(c_bytes),
               equivalent_bytes=str(c_bytes-bytes_left), named_functions=str(total-unnamed),
               equivalent_pct=percent(doable-left, doable), bytes_pct=percent(c_bytes-bytes_left, c_bytes),
               named_pct=percent(total-unnamed, total))
    row['test_coverage_pct'] = find(r'^TOTAL TEST COVERAGE\s+([\d.]+)%')[0]
    for prefix, label in (
            ('retained_game_asm_c_reference', 'Retained game asm with C reference'),
            ('retained_sdk_asm_c_reference', 'Retained SDK asm with C reference'),
            ('no_c_form', 'Retained no-C-form'), ('retained_asm_no_c', 'Retained asm without C'),
            ('unverified_c_unit', 'Unverified C unit'), ('excluded_source', 'Excluded source')):
        row[prefix+'_functions'], row[prefix+'_bytes'] = find(
            r'^\s+'+label+r'\s+(\d+)\s+(\d+) original function bytes')
    no_c_functions, no_c_bytes = int(row['no_c_form_functions']), int(row['no_c_form_bytes'])
    for scope, prefix in (('all', 'matching_c'), ('game', 'matching_c_game'), ('SDK', 'matching_c_sdk')):
        f, total_f, b, total_b = find(r'^\s+C-generated Matching '+scope+r'\s+[\d.]+%\s+(\d+) / (\d+) functions; (\d+) / (\d+) bytes')
        row[prefix+'_functions'], row[prefix+'_bytes'] = f, b
        if scope == 'all':
            # Reports before a1d688547 print all-function denominators; later ones
            # print can-be-C denominators (all functions minus Retained no-C-form).
            if int(total_f) == total:
                all_bytes = int(total_b)
            elif int(total_f) == total - no_c_functions:
                all_bytes = int(total_b) + no_c_bytes
            else:
                raise ValueError('progress report function denominators disagree')
            # Percentages as the saved report measured them, with its own denominators.
            row.update(original_function_bytes=str(all_bytes), matching_functions=f,
                       matching_pct=percent(int(f), doable),
                       matching_c_functions_pct=percent(int(f), int(total_f)),
                       matching_c_bytes_pct=percent(int(b), int(total_b)))
        else:
            row[scope.lower()+'_functions'], row[scope.lower()+'_bytes'] = total_f, total_b
    gates = find(r'^MATCHING UNIT / FULL / REPLAY\s+(PASS|FAIL|UNMEASURED) / (PASS|FAIL|UNMEASURED) / (PASS|FAIL|UNMEASURED)')
    row.update(('matching_'+stage+'_gate', value) for stage, value in zip(('unit', 'full', 'replay'), gates))
    return row


def backfill_reports(rows):
    """Recover missing dates from the latest README on HEAD's first-parent path."""
    log = subprocess.run(['git', 'log', '--first-parent', '--format=%H %ct', '--', 'README.md'],
                         cwd=ROOT, capture_output=True, text=True, check=True).stdout
    latest = {}
    for line in log.splitlines():
        commit, timestamp = line.split()
        date = datetime.fromtimestamp(int(timestamp), timezone.utc).date().isoformat()
        latest.setdefault(date, commit)
    present = {row['date'] for row in rows}
    for date, commit in sorted(latest.items()):
        if date in present:
            continue
        readme = subprocess.run(['git', 'show', commit+':README.md'], cwd=ROOT,
                                capture_output=True, text=True, check=True).stdout
        if 'C-generated Matching all' not in readme:
            continue
        rows.append(report_snapshot(readme, date, commit))
        print('Recovered daily report: %s %s' % (date, commit[:12]))
    rows.sort(key=lambda row: row['date'])


def render_chart(rows):
    """Show the last observation per UTC day on an actual calendar axis."""
    rows = daily_snapshots(rows)
    latest = rows[-1]
    left, right, top, bottom = 52, 548, 130, 328
    days = [datetime.strptime(row['date'], '%Y-%m-%d').date().toordinal() for row in rows]

    def x(index):
        return left + (right - left) * (days[index] - days[0]) / (days[-1] - days[0]) if days[-1] > days[0] else right

    def y(value):
        return bottom - (bottom - top) * float(value) / 100

    title = 'Power Stone (USA) decompilation progress'
    subtitle = 'Latest: %s UTC · commit %s' % (latest['date'], latest['commit'][:12])
    untested = (latest.get('runtime_status') or 'untested') == 'untested'
    runtime_note = 'Runtime untested.' if untested else 'Runtime: %s.' % runtime_label(latest)
    description = '; '.join('%s: %s' % (name, latest.get(key, '')+'%' if latest.get(key, '') else 'unmeasured') for key, name, _ in SERIES)
    svg = [
        '<svg xmlns="http://www.w3.org/2000/svg" width="860" height="400" '
        'viewBox="0 0 860 400" role="img" aria-labelledby="chart-title chart-desc">',
        '<title id="chart-title">%s</title>' % escape(title),
        '<desc id="chart-desc">%s. %s. Last recorded snapshot per UTC day; calendar-spaced dates. '
        'All series use the same 0–100 percent scale. Matching C and Equivalent use can-be-C denominators (Matching excludes byte-pinned Retained no-C-form; original function bytes include literal pools). Historical registry blanks are unmeasured. %s</desc>'
        % (escape(subtitle), escape(description), escape(runtime_note)),
        '<style>\n'
        '  svg { --bg: #fcfcfb; --text: #0b0b0b; --secondary: #52514e; --grid: #e8e7e3;\n'
        '        --equivalent: #2a78d6; --matching: #eb6834; --named: #1baf7a; }\n'
        '  @media (prefers-color-scheme: dark) {\n'
        '    svg { --bg: #1a1a19; --text: #f0efec; --secondary: #c3c2b7; --grid: #383835;\n'
        '          --equivalent: #3987e5; --matching: #d95926; --named: #199e70; }\n'
        '  }\n'
        '  text { fill: var(--text); font-family: sans-serif; font-size: 12px; }\n'
        '  .secondary { fill: var(--secondary); }\n'
        '  .grid { stroke: var(--grid); stroke-width: 1; }\n'
        '  .series { fill: none; stroke-width: 2; stroke-linejoin: round; stroke-linecap: round; }\n'
        '  .equivalent { stroke: var(--equivalent); }\n'
        '  .matching { stroke: var(--matching); }\n'
        '  .named { stroke: var(--named); }\n'
        '  .equivalent-bytes { stroke: var(--equivalent); stroke-dasharray: 5 4; }\n'
        '  .matching-bytes { stroke: #9671d4; stroke-dasharray: 5 4; }\n'
        '  .point { stroke: var(--bg); stroke-width: 2; }\n'
        '  .point.equivalent { fill: var(--equivalent); }\n'
        '  .point.matching { fill: var(--matching); }\n'
        '  .point.named { fill: var(--named); }\n'
        '  .point.equivalent-bytes { fill: var(--equivalent); }\n'
        '  .point.matching-bytes { fill: #9671d4; }\n'
        '  .leader { fill: none; stroke: var(--secondary); stroke-width: 1; opacity: .45; }\n'
        '</style>',
        '<rect width="860" height="400" rx="8" fill="var(--bg)"/>',
        '<text x="24" y="29" style="font-size: 20px; font-weight: 600">%s</text>' % title,
        '<text class="secondary" x="24" y="50">%s</text>' % escape(subtitle),
    ]
    for index, (_, name, color) in enumerate(SERIES):
        lx = 24 + (index % 3) * 265
        ly = 77 + (index // 3) * 22
        svg.append('<path class="series %s" d="M %d %d h 20"/>' % (color, lx, ly))
        svg.append('<text x="%d" y="%d">%s</text>' % (lx + 28, ly + 4, name))
    for value in (0, 25, 50, 75, 100):
        py = y(value)
        svg.append('<path class="grid" d="M %d %.2f H %d"/>' % (left, py, right))
        svg.append('<text class="secondary" x="42" y="%.2f" text-anchor="end">%d%%</text>'
                   % (py + 4, value))
    ticks = sorted({round(i * (len(rows) - 1) / 4) for i in range(5)})
    for index in ticks:
        svg.append('<text class="secondary" x="%.2f" y="351" text-anchor="middle">%s</text>'
                   % (x(index), escape(rows[index]['date'])))
    svg.append('<text class="secondary" x="300" y="372" text-anchor="middle">Daily progress (UTC dates)</text>')

    # Separate end labels even when two or three series have identical values.
    labels = sorted((y(latest[key]), key, name, color) for key, name, color in SERIES if latest.get(key, '') != '')
    positions = []
    for py, *_ in labels:
        positions.append(max(top + 8, py, positions[-1] + 24 if positions else top + 8))
    if positions:
        positions[-1] = min(positions[-1], bottom - 6)
    for index in range(len(positions) - 2, -1, -1):
        positions[index] = min(positions[index], positions[index + 1] - 24)
    for key, name, color in SERIES:
        # Blanks are unknown evidence, not zero or an interpolated proof.
        segments, segment = [], []
        for i, row in enumerate(rows):
            if row.get(key, '') == '':
                if segment:
                    segments.append(segment)
                    segment = []
            else:
                segment.append('%.2f,%.2f' % (x(i), y(row[key])))
        if segment:
            segments.append(segment)
        for segment in segments:
            svg.append('<polyline class="series %s" points="%s"/>' % (color, ' '.join(segment)))
        if latest.get(key, '') != '':
            svg.append('<circle class="point %s" cx="%.2f" cy="%.2f" r="4.5"/>'
                       % (color, x(len(rows) - 1), y(latest[key])))
    for (py, key, name, color), ly in zip(labels, positions):
        svg.append('<path class="leader" d="M %d %.2f L %d %.2f"/>'
                   % (right + 8, py, right + 20, ly))
        svg.append('<path class="series %s" d="M %d %.2f h 14"/>' % (color, right + 24, ly))
        svg.append('<text x="%d" y="%.2f">%s %s%%</text>'
                   % (right + 44, ly + 4, name, latest[key]))
    gate_note = '; '.join('%s %s' % (stage, latest.get('matching_'+stage+'_gate') or 'unmeasured') for stage in ('unit', 'full', 'replay'))
    if untested:
        svg.append('<text class="secondary" x="24" y="393">Matching gates: %s. Historical blanks unmeasured. Runtime untested.</text>' % escape(gate_note))
    else:
        svg.append('<text class="secondary" x="24" y="393">Matching gates: %s. Historical blanks unmeasured.</text>' % escape(gate_note))
        svg.append('<text class="secondary" x="836" y="372" text-anchor="end">%s</text>' % escape(runtime_note))
    svg.append('</svg>\n')
    return '\n'.join(svg)


def progress_table(row, *, sdk_library_design=None, sdk_library_registry=None):
    # Explicit, non-persistent design preview only. snapshot()/main() never pass
    # this option; vendor objects receive no C-generated Matching credit.
    from sdk_library_accounting import metrics as sdk_library_metrics
    sdk_preview = sdk_library_metrics(sdk_library_registry, sdk_library_design)
    def ratio(prefix, total_functions='total_functions', total_bytes='original_function_bytes'):
        f, b = row[prefix+'_functions'], row[prefix+'_bytes']
        return '%s / %s functions (%s%%); %s / %s bytes (%s%%)' % (
            f, row[total_functions], percent(int(f), int(row[total_functions])),
            b, row[total_bytes], percent(int(b), int(row[total_bytes])))
    equivalent_bytes = ('%s / %s bytes (%s%%)' % (row['equivalent_bytes'], row['c_function_bytes'], row['bytes_pct'])
                        if row.get('equivalent_bytes') else '%s%% of can-be-C bytes' % row['bytes_pct'])
    table = [
        '| Metric | Latest |', '|---|---:|',
        '| Date (UTC) | %s |' % row['date'],
        '| Measured commit | `%s` |' % row['commit'],
        '| Total functions / original function bytes | %s / %s |' % (row['total_functions'], row.get('original_function_bytes') or 'unmeasured'),
        '| Functions that can be C | %s |' % row['c_functions'],
        '| Equivalent C reference | %s / %s functions (%s%%); %s |' % (
            row['equivalent_functions'], row['c_functions'], row['equivalent_pct'], equivalent_bytes),
    ]
    if row.get('matching_c_functions'):
        all_c_f = int(row['total_functions']) - int(row.get('no_c_form_functions') or 0)
        all_c_b = int(row['original_function_bytes']) - int(row.get('no_c_form_bytes') or 0)
        mf, mb = int(row['matching_c_functions']), int(row['matching_c_bytes'])
        table.append('| C-generated Matching (all, can-be-C) | %s / %s functions (%s%%); %s / %s bytes (%s%%) |' % (
            mf, all_c_f, percent(mf, all_c_f), mb, all_c_b, percent(mb, all_c_b)))
        for prefix, label, denominator in (
                ('matching_c_game', 'C-generated Matching (game, can-be-C)', 'game'),
                ('matching_c_sdk', 'C-generated Matching (SDK, can-be-C)', 'sdk'),
                ('retained_game_asm_c_reference', 'Retained game asm with C reference', 'game'),
                ('retained_sdk_asm_c_reference', 'Retained SDK asm with C reference', 'sdk')):
            table.append('| %s | %s |' % (label, ratio(prefix, denominator+'_functions', denominator+'_bytes')))
        for prefix, label in (
                ('no_c_form', 'Retained no-C-form (excluded from can-be-C)'), ('retained_asm_no_c', 'Retained asm without C reference'),
                ('unverified_c_unit', 'Unverified C units'), ('excluded_source', 'Excluded source')):
            table.append('| %s | %s |' % (label, ratio(prefix)))
    else:
        table.append('| C-generated Matching | unmeasured (historical unit-marker counts are not byte proof) |')
    if sdk_preview:
        table.append('| SDK library code linked from vendor objects (proposed) | '
                     '%s functions; %s original function bytes; %s; zero Matching-C credit |' % (
                         sdk_preview['sdk_library_preview_functions'],
                         sdk_preview['sdk_library_preview_bytes'],
                         sdk_preview['sdk_library_preview_status']))
    table += [
        '| Named functions | %s / %s (%s%%) |' % (row['named_functions'], row['total_functions'], row['named_pct']),
        '| Total test coverage | %s%% |' % row['test_coverage_pct'],
        '| Matching unit / full / replay gates | %s / %s / %s |' % tuple(row.get('matching_'+stage+'_gate') or 'UNMEASURED' for stage in ('unit', 'full', 'replay')),
        '| Runtime / playability | %s |' % runtime_cell(row),
        '', 'Matching C is the byte-match baseline. Only source-bound unit witnesses count; '
        'retained assembly and Equivalent reference C receive no Matching-C credit. '
        'Matching percentages use can-be-C totals (excluding byte-pinned Retained no-C-form assembly; original function bytes include literal pools); '
        'Equivalent percentages use can-be-C totals. A mixed C/asm MATCH does not establish C-generated coverage or playability.',
        '', 'Runtime status is bound by SHA-256 to `docs/runtime-verification.json`: it reads VERIFIED only while '
        '`build/out.bin` (and `build/shift/shifted_boot.bin`, when built) hash to the recorded run. That run covers the '
        'matching image and its +0x20 relocation in an emulator, not real hardware.',
        '', relocation_claim.SENTENCE+' Evidence: [docs/shift-relocatability.md](docs/shift-relocatability.md).',
    ]
    return '\n'.join(table)


def runtime_cell(row):
    label = runtime_label(row)
    if (row.get('runtime_status') or 'untested') != 'verified':
        return label
    import runtime_status
    record = runtime_status.load_record(ROOT) or {}
    return ('%s: `build/out.bin` `%s…` and `build/shift/shifted_boot.bin` `%s…` (commit `%s`), %s, %s; '
            'see [%s](%s). Not run: real hardware' % (
                label, record.get('image_sha256', '')[:12], record.get('shifted_boot_sha256', '')[:12],
                record.get('commit', '')[:9], record.get('emulator', ''), record.get('date', ''),
                record.get('evidence', ''), record.get('evidence', '')))


def daily_table(rows):
    table = ['### Daily progress', '',
             '| Date (UTC) | Equivalent functions | Matching C functions | Matching C bytes | Source commit |',
             '|---|---:|---:|---:|---|']
    for row in daily_snapshots(rows):
        functions = ('%s (%s%%)' % (row['matching_c_functions'], row['matching_c_functions_pct'])
                     if row.get('matching_c_functions') else 'unmeasured')
        size = ('%s (%s%%)' % (row['matching_c_bytes'], row['matching_c_bytes_pct'])
                if row.get('matching_c_bytes') else 'unmeasured')
        table.append('| %s | %s (%s%%) | %s | %s | `%s` |' % (
            row['date'], row['equivalent_functions'], row['equivalent_pct'], functions, size, row['commit'][:12]))
    table += ['', 'One row per recorded UTC day, using its last snapshot. Missing dates have no recorded snapshot. '
              'Backfilled rows reproduce the registry totals and gate results saved in that commit’s README; '
              'they do not claim that historical gates were rerun. Earlier marker-only counts remain unmeasured.']
    return '\n'.join(table)


def update_readme(path, row, rows=None):
    readme = path.read_text(encoding='utf-8')
    if readme.count(TABLE_START) != 1 or readme.count(TABLE_END) != 1:
        raise ValueError('README.md needs one pair of progress-table markers')
    start = readme.index(TABLE_START) + len(TABLE_START)
    end = readme.index(TABLE_END)
    if end < start:
        raise ValueError('README.md progress-table markers are out of order')
    content = progress_table(row)
    if rows is not None:
        content += '\n\n'+daily_table(rows)
    path.write_text(readme[:start] + '\n\n' + content + '\n\n' + readme[end:], encoding='utf-8')


def refresh_attempted_units(root=ROOT):
    """Keep docs/matching/attempted-units.{json,csv,md} in sync whenever results.json or registry changes."""
    script = root / 'tools/matching/reconcile_attempts.py'
    if not script.is_file():
        return False
    should_run = False
    try:
        staged = subprocess.check_output(
            ['git', 'diff', '--cached', '--name-only'], cwd=root, text=True
        ).splitlines()
    except (OSError, subprocess.CalledProcessError):
        staged = []
    triggers = ('docs/matching/registry.json', 'tools/matching/reconcile_attempts.py')
    for rel in staged:
        if rel in triggers or (rel.startswith('notes/') and rel.endswith('/results.json')):
            should_run = True
            break
    if not should_run:
        return False
    reconcile = runpy.run_path(str(script))
    if not reconcile['final_report_paths'](root):
        print('No structured final reports (notes/*/results.json): kept docs/matching/attempted-units.{json,csv,md}')
        return False
    subprocess.run([sys.executable, str(script), '--root', str(root)], cwd=root, check=True)
    if os.environ.get('GIT_INDEX_FILE'):
        subprocess.run(
            ['git', 'add', 'docs/matching/attempted-units.json',
             'docs/matching/attempted-units.csv', 'docs/matching/attempted-units.md'],
            cwd=root, check=False
        )
    print('Refreshed docs/matching/attempted-units.{json,csv,md} from results.json/registry')
    return True


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--no-append', action='store_true', help='render existing history without collecting progress')
    parser.add_argument('--backfill-readme', action='store_true', help='recover missing daily registry reports from Git history')
    args = parser.parse_args()
    os.chdir(ROOT)                              # progress.py reads paths relative to the repo
    history = ROOT / 'progress/history.csv'
    rows = read_history(history)
    if args.backfill_readme:
        backfill_reports(rows)
        # Persist recovered observations even with --no-append.
        with history.open('w', newline='', encoding='utf-8') as stream:
            writer = csv.DictWriter(stream, fieldnames=FIELDS, lineterminator='\n')
            writer.writeheader()
            writer.writerows(rows)
    if not args.no_append:
        added = append_snapshot(history, rows, snapshot())
        print('History: %s' % ('appended snapshot' if added else 'unchanged (same commit and numbers)'))
    if not rows:
        parser.error('no progress history; run without --no-append to record the first snapshot')
    chart = ROOT / 'badges/progress-chart.svg'
    chart.parent.mkdir(parents=True, exist_ok=True)
    chart.write_text(render_chart(rows), encoding='utf-8')
    update_readme(ROOT / 'README.md', rows[-1], rows)
    print('Rendered badges/progress-chart.svg and README.md table (%d snapshots)' % len(rows))
    print(progress_table(rows[-1]))
    if not args.no_append:
        refresh_attempted_units(ROOT)
    if not args.no_append and any(rows[-1]['matching_'+stage+'_gate'] != 'PASS' for stage in ('unit', 'full', 'replay')):
        raise SystemExit('Matching gates failed; artifacts record measured unit coverage and the failure, not full acceptance.')


if __name__ == '__main__':
    main()
