#!/usr/bin/env python3
"""Read-only inventory of tests/ copies and run directories under worktrees/*/state.

For every directory named tests (other than tools/tests) and every run directory
(one holding validation.json, workflow-receipt.json or a tree/ snapshot) it
records path, allocated bytes (unique inodes, like du), file count, the content
identity of the tests tree (git tree id, compared against `<commit>:tests` of
every ref in the repository, and the fixture-store manifest key), the owning
worktree, the producer callsite, and a classification with its evidence:

  ACTIVE      a live process has its cwd/root/exe/fd/map under the run directory
              or (conservatively) its cwd inside the owning worktree; a lock file
              in the run directory is held (/proc/locks); a run lease is alive
              (pid + start time); or the worktree is declared owner-active
  COMPLETED   a recorded verdict: validation.json with a terminal status,
              workflow-receipt.json, a result/receipt/summary/gates/status file in
              the run or task directory, or codex-tasks/<w>-<task>.status with exit=
  INCOMPLETE  a recognised harness layout (validate.py run) without its verdict
  UNKNOWN     anything else; preserved and reported, never guessed

Nothing is written except the output file.

  python3 tools/storage/inventory.py --out INVENTORY.json [--owner-active NAME ...]
"""
import argparse
from concurrent.futures import ProcessPoolExecutor
from datetime import datetime, timezone
import hashlib
import json
import os
from pathlib import Path
import re
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from storage import liveness
from storage.proc import run_bounded
from storage.store import FixtureStore, manifest_key

DC_WORK = Path(os.environ.get('DC_WORK', os.path.expanduser('~/dc-work')))
WORKTREES = DC_WORK/'worktrees'
CODEX_TASKS = DC_WORK/'codex-tasks'
TERMINAL = ('PASS', 'FAIL', 'NO NEW UNITS')
VERDICT_NAME = re.compile(r'^(result|receipt|summary|gates|status|final|report)([-_.].*)?\.json$|.*-result\.json$|.*receipt.*\.json$')
CREATION_WORDS = ('mkdir', 'copytree', 'copy2', "'archive'", 'git archive', 'cp -', 'rsync', 'tar -x', 'extractall',
                  'snapshot_commit', 'snapshot_tree', 'checkout-index')
# Copy-producing callsites in this branch (file:line resolved at run time).
CALLSITES = {
    'validate.snapshot_tree': ('tools/matching/validate.py', 'def snapshot_tree('),
    'validate.snapshot_commit': ('tools/matching/validate.py', 'def snapshot_commit('),
    'watch->validate': ('tools/matching/watch.py', 'result = validate('),
    'validate CLI->validate': ('tools/matching/validate.py', 'result = validate(a.source'),
}


def callsite(name, root=Path(__file__).resolve().parents[2]):
    path, needle = CALLSITES[name]
    for i, line in enumerate((root/path).read_text().splitlines(), 1):
        if needle in line:
            return '%s:%d' % (path, i)
    return path


def worktrees(base=WORKTREES):
    return sorted(p for p in base.iterdir() if (p/'.git').exists() and (p/'state').is_dir())


def walk_state(state):
    """(tests dirs, run dirs) under state; never descends into tests copies or symlinks."""
    tests, runs = [], []
    stack = [state]
    while stack:
        d = stack.pop()
        try:
            entries = list(os.scandir(d))
        except OSError:
            continue
        names = {e.name for e in entries}
        if names & {'validation.json', 'workflow-receipt.json'} or ('tree' in names and Path(d, 'tree').is_dir()):
            runs.append(Path(d))
        for e in entries:
            if not e.is_dir(follow_symlinks=False):
                continue
            if e.name == 'tests' and Path(d).name != 'tools':
                tests.append(Path(e.path))
            elif e.name not in ('.git', '__pycache__', 'node_modules'):
                stack.append(e.path)
    return tests, runs


def git_blob(data):
    return hashlib.sha1(b'blob %d\0' % len(data) + data).hexdigest()


def measure(path):
    """Content identity and allocation of one tests tree (runs in a worker process)."""
    path = Path(path)
    seen, alloc, files, symlinks, other = set(), 0, 0, 0, 0
    entries = []

    def tree(d):
        nonlocal alloc, files, symlinks, other
        rows = []
        for e in sorted(os.scandir(d), key=lambda e: e.name):
            st = e.stat(follow_symlinks=False)
            if (st.st_dev, st.st_ino) not in seen:
                seen.add((st.st_dev, st.st_ino))
                alloc += st.st_blocks * 512
            rel = str(Path(e.path).relative_to(path))
            if e.is_symlink():
                symlinks += 1
                target = os.readlink(e.path).encode()
                rows.append((b'120000', e.name.encode(), git_blob(target), e.name))
            elif e.is_dir(follow_symlinks=False):
                sub = tree(e.path)
                if sub:
                    rows.append((b'40000', e.name.encode(), sub, e.name + '/'))
            elif e.is_file(follow_symlinks=False):
                files += 1
                data = Path(e.path).read_bytes()
                rows.append((b'100755' if st.st_mode & 0o111 else b'100644', e.name.encode(), git_blob(data), e.name))
                entries.append((rel, st.st_mode & 0o777, len(data), hashlib.sha256(data).hexdigest()))
            else:
                other += 1
        if not rows:
            return None
        rows.sort(key=lambda r: r[3].encode())
        body = b''.join(m + b' ' + n + b'\0' + bytes.fromhex(h) for m, n, h, _ in rows)
        return hashlib.sha1(b'tree %d\0' % len(body) + body).hexdigest()

    st = os.stat(path, follow_symlinks=False)
    seen.add((st.st_dev, st.st_ino))
    alloc += st.st_blocks * 512
    try:
        git_tree = tree(path)
        key = manifest_key(entries) if entries else None
        error = None
    except OSError as exc:
        git_tree = key = None
        error = str(exc)
    return dict(path=str(path), allocated_bytes=alloc, files=files, symlinks=symlinks, other=other,
                git_tree=git_tree, store_key=key, identity=[st.st_dev, st.st_ino], error=error,
                has_equivalent=(path/'equivalent.txt').is_file())


def known_tests_trees(repo):
    """{git tree id of tests/: [commits...]} over every commit reachable from any ref."""
    r = run_bounded(['git', 'rev-list', '--all'], 300, cwd=repo)
    if r.returncode:
        return {}, {}, 0  # not a repository: nothing is regenerable from git
    commits = r.stdout.decode().split()
    query = ''.join(c+':tests\n' for c in commits).encode()
    out = run_bounded(['git', 'cat-file', '--batch-check=%(objectname) %(objecttype)'], 300, cwd=repo,
                      input=query, check=True).stdout.decode().splitlines()
    trees = {}
    for commit, line in zip(commits, out):
        parts = line.split()
        if len(parts) == 2 and parts[1] == 'tree':
            trees.setdefault(parts[0], []).append(commit)
    refs = run_bounded(['git', 'for-each-ref', '--format=%(objectname) %(refname:short)'], 300, cwd=repo,
                       check=True).stdout.decode().splitlines()
    names = {}
    for line in refs:
        sha, name = line.split(' ', 1)
        names.setdefault(sha, []).append(name)
    return trees, names, len(commits)


def task_of(state, run_dir):
    rel = run_dir.relative_to(state).parts
    return (rel[0], rel[1]) if len(rel) >= 2 else (rel[0] if rel else None, None)


def codex_status(owner, task, tree_name):
    hits = []
    for who in dict.fromkeys(filter(None, [owner, tree_name])):
        p = CODEX_TASKS/('%s-%s.status' % (who, task))
        if p.is_file():
            hits.append(dict(file=str(p), content=p.read_text().strip()[:200]))
    return hits


def verdict_files(d):
    out = []
    try:
        for e in os.scandir(d):
            if e.is_file(follow_symlinks=False) and (VERDICT_NAME.match(e.name) or e.name.endswith('.status')):
                out.append(e.path)
    except OSError:
        pass
    return sorted(out)


def classify(run_dir, worktree, state, ctx):
    ev = []
    run_s = str(run_dir)
    live = [r for r in ctx['refs'] if r[4] == run_s or r[4].startswith(run_s+'/')]
    if live:
        pids = sorted({(r[0], r[1]) for r in live})
        ev.append(dict(kind='live_process_under_run', processes=[dict(pid=p, start_time=s) for p, s in pids][:10],
                       via=sorted({r[3] for r in live})))
    if worktree.name in ctx['owner_active']:
        ev.append(dict(kind='owner_active_worktree', worktree=worktree.name, source=ctx['owner_active'][worktree.name]))
    cwd_live = ctx['worktree_cwd'].get(worktree.name)
    if cwd_live:
        ev.append(dict(kind='live_process_cwd_in_worktree', processes=cwd_live[:10]))
    for lock in list(run_dir.glob('*.lock')) + list(run_dir.glob('.run.lock')):
        try:
            if liveness.file_lock_key(lock) in ctx['locks']:
                ev.append(dict(kind='held_lock', file=str(lock)))
        except OSError:
            pass
    lease, record = liveness.lease_state(run_dir)
    if lease != 'none':
        ev.append(dict(kind='lease', state=lease, record=record))
    if any(e['kind'] in ('live_process_under_run', 'owner_active_worktree', 'live_process_cwd_in_worktree',
                         'held_lock') or (e['kind'] == 'lease' and e['state'] == 'alive') for e in ev):
        return 'ACTIVE', ev
    validation = run_dir/'validation.json'
    if validation.is_file():
        try:
            doc = json.loads(validation.read_text())
            if isinstance(doc, list):  # older validators wrote one row per checked worker
                states = [x.get('status') if isinstance(x, dict) else None for x in doc]
                status = states[0] if states and len(set(states)) == 1 else ('mixed:%s' % states if states else None)
                if states and all(x in TERMINAL for x in states):
                    status = 'FAIL' if 'FAIL' in states else states[0]
            else:
                status = doc.get('status')
        except (OSError, ValueError):
            status = None
        ev.append(dict(kind='validation.json', file=str(validation), status=status))
        if status in TERMINAL:
            return 'COMPLETED', ev
        return 'INCOMPLETE', ev
    if (run_dir/'workflow-receipt.json').is_file():
        ev.append(dict(kind='workflow-receipt.json', file=str(run_dir/'workflow-receipt.json')))
        return 'COMPLETED', ev
    if (run_dir/'tree').is_dir() and ((run_dir/'split.log').exists() or (run_dir/'build.log').exists()):
        ev.append(dict(kind='validate_layout_without_verdict'))
        return 'INCOMPLETE', ev
    owner, task = task_of(state, run_dir)
    files = verdict_files(run_dir)
    task_dir = state/owner/task if owner and task else None
    if task_dir and task_dir != run_dir:
        files += verdict_files(task_dir)
    status = codex_status(owner, task, worktree.name) if task else []
    if files:
        ev.append(dict(kind='verdict_files', files=files[:10]))
    if status:
        ev.append(dict(kind='codex_task_status', status=status))
    if (files or any('exit=' in s['content'] for s in status)):
        return 'COMPLETED', ev
    ev.append(dict(kind='no_verdict_evidence'))
    return 'UNKNOWN', ev


def producer(run_dir, snapshot_root, worktree, ctx):
    v = run_dir/'validation.json'
    if v.is_file():
        try:
            doc = json.loads(v.read_text())
            mode = doc.get('snapshot_mode') if isinstance(doc, dict) else None
        except (OSError, ValueError):
            mode = None
        fn = 'validate.snapshot_commit' if mode == 'committed' else 'validate.snapshot_tree'
        via = 'watch->validate' if '/watch/' in str(run_dir) else 'validate CLI->validate'
        return dict(kind=fn, callsite=callsite(fn), caller=callsite(via), evidence='validation.json snapshot_mode=%s' % mode)
    s = str(snapshot_root)
    if '/watch/' in s and snapshot_root.name == 'tree':
        return dict(kind='validate.snapshot_tree', callsite=callsite('validate.snapshot_tree'),
                    caller=callsite('watch->validate'), evidence='watch.py work layout <work>/<worker>/rN/tree; no validation.json')
    if 'experiment_loop/export_checks' in s:
        return dict(kind='experiment_loop.export_check', callsite='tools/experiment_loop/export_check.py:11 (validate.snapshot_commit)',
                    evidence='experiment-loop-tools source')
    if 'experiment_loop/controller' in s or '/workflow/' in s or 'corpus_v2/runs' in s:
        return dict(kind='experiment_loop.pipeline.prepare', callsite='tools/experiment_loop/pipeline.py:24-33 (shutil.copytree/copy2)',
                    evidence='experiment-loop-tools source')
    rel = str(snapshot_root.relative_to(worktree))
    hit = ctx['log_hits'].get(rel)
    if hit and hit['creating']:
        return dict(kind='ad-hoc worker command', callsite=hit['where'], evidence=hit['text'],
                    attribution=hit['attribution'], own_log=hit['own_log'])
    if hit:
        return dict(kind='UNKNOWN', callsite=None, mentioned_at=hit['where'], evidence=hit['text'],
                    attribution='mentioned in logs, no creating command found')
    return dict(kind='UNKNOWN', callsite=None, evidence='no creating command found in codex-tasks logs for '+rel)


def search_logs(rels, base=None):
    """First creating command line in codex-tasks/*.log|*.md mentioning each relative path."""
    base = base or CODEX_TASKS
    if not rels or not base.is_dir():
        return {}
    pats = sorted(set(rels))
    r = run_bounded(['grep', '-rnF', '--include=*.log', '--include=*.md', '-f', '/dev/stdin', str(base)], 900,
                    input='\n'.join(pats).encode())
    best = {}
    for raw in r.stdout.decode(errors='replace').splitlines():
        try:
            where, line, text = raw.split(':', 2)
        except ValueError:
            continue
        for p in pats:
            if p in text:
                parts = Path(p).parts  # state/<owner>/<task>/...
                own = len(parts) > 2 and Path(where).name.startswith('%s-%s' % (parts[1], parts[2]))
                creating = any(w in text for w in CREATION_WORDS)
                # rank: creating command > in the owning task's own log > earliest line
                rank = (not creating, not own, int(line))
                cand = dict(where='%s:%s' % (where, line), text=text.strip()[:240], creating=creating,
                            own_log=own, rank=rank, attribution='heuristic: first creating mention in codex-tasks logs')
                cur = best.get(p)
                if cur is None or rank < cur['rank']:
                    best[p] = cand
    for v in best.values():
        v.pop('rank')
    return best


def build_context(trees, owner_active):
    roots = [str(t) for t in trees]
    refs, unreadable = liveness.process_references(roots)
    cwd = {}
    for pid, st, cmd, via, path in refs:
        if via == 'cwd':
            for t in trees:
                if path == str(t) or path.startswith(str(t)+'/'):
                    cwd.setdefault(t.name, []).append(dict(pid=pid, start_time=st, cwd=path, cmd=cmd[:120]))
    for k in cwd:
        cwd[k] = list({(d['pid']): d for d in cwd[k]}.values())
    return dict(refs=refs, unreadable_pids=len(unreadable), worktree_cwd=cwd,
                locks=liveness.locked_inodes(), owner_active=owner_active)


def inventory(base=WORKTREES, owner_active=None, jobs=12, store=None):
    store = store or FixtureStore()
    trees = worktrees(base)
    ctx = build_context(trees, owner_active or {})
    known, ref_names, ncommits = known_tests_trees(trees[0])
    found = []
    for t in trees:
        tests, runs = walk_state(t/'state')
        found.append((t, tests, runs))
    adhoc = [str(p.parent.relative_to(t)) for t, tests, runs in found for p in tests]
    ctx['log_hits'] = search_logs(adhoc)
    all_tests = [p for _, tests, _ in found for p in tests]
    with ProcessPoolExecutor(jobs) as pool:
        measured = dict(zip(map(str, all_tests), pool.map(measure, map(str, all_tests), chunksize=4)))
    copies, run_rows, seen_runs = [], [], {}
    for t, tests, runs in found:
        state = t/'state'
        for p in tests:
            m = measured[str(p)]
            snapshot_root = p.parent
            run_dir = snapshot_root.parent if snapshot_root.parent != state and len(
                snapshot_root.relative_to(state).parts) > 2 else snapshot_root
            cls, ev = seen_runs.get(run_dir) or classify(run_dir, t, state, ctx)
            seen_runs[run_dir] = (cls, ev)
            commits = known.get(m['git_tree'], [])
            full = m['has_equivalent'] and m['files'] > 1000
            copies.append(dict(m, worktree=t.name, snapshot_root=str(snapshot_root), run_dir=str(run_dir),
                               full_copy=full, classification=cls, evidence=ev,
                               matches_git_commits=len(commits), example_commit=commits[0] if commits else None,
                               example_ref=next((ref_names[c][0] for c in commits if c in ref_names), None),
                               in_fixture_store=bool(m['store_key']) and store.has_tree(m['store_key']),
                               producer=producer(run_dir, snapshot_root, t, ctx)))
        for r in runs:
            if r not in seen_runs:
                seen_runs[r] = classify(r, t, state, ctx)
    for r, (cls, ev) in sorted(seen_runs.items()):
        run_rows.append(dict(path=str(r), classification=cls, evidence=ev))
    summary = dict(by_class={}, by_producer={})
    for c in copies:
        for key, name in (('by_class', c['classification']), ('by_producer', c['producer']['kind'])):
            row = summary[key].setdefault(name, dict(copies=0, full_copies=0, allocated_bytes=0, files=0))
            row['copies'] += 1
            row['full_copies'] += c['full_copy']
            row['allocated_bytes'] += c['allocated_bytes']
            row['files'] += c['files']
    summary['total'] = dict(copies=len(copies), full_copies=sum(c['full_copy'] for c in copies),
                            allocated_bytes=sum(c['allocated_bytes'] for c in copies),
                            distinct_store_keys=len({c['store_key'] for c in copies if c['full_copy']}),
                            regenerable_from_git=sum(1 for c in copies if c['matches_git_commits']))
    summary['runs_by_class'] = {}
    for r in run_rows:
        summary['runs_by_class'][r['classification']] = summary['runs_by_class'].get(r['classification'], 0) + 1
    return dict(schema=1, generated_utc=datetime.now(timezone.utc).isoformat(), worktrees_root=str(base),
                worktrees=[t.name for t in trees], commits_scanned=ncommits,
                unreadable_process_count=ctx['unreadable_pids'], owner_active=owner_active or {},
                callsites={k: callsite(k) for k in CALLSITES}, summary=summary, tests_copies=copies, run_dirs=run_rows)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--out', type=Path, required=True)
    p.add_argument('--worktrees', type=Path, default=WORKTREES)
    p.add_argument('--owner-active', action='append', default=[], metavar='NAME[=REASON]',
                   help='treat every run in this worktree as ACTIVE (another owner is writing it)')
    p.add_argument('--jobs', type=int, default=12)
    a = p.parse_args()
    owners = dict((x.split('=', 1) + ['declared on command line'])[:2] for x in a.owner_active)
    doc = inventory(a.worktrees, owners, a.jobs)
    tmp = a.out.with_name(a.out.name+'.tmp')
    tmp.write_text(json.dumps(doc, indent=1)+'\n')
    os.replace(tmp, a.out)
    print(json.dumps(doc['summary'], indent=1))


if __name__ == '__main__':
    main()
