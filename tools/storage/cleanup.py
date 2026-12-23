#!/usr/bin/env python3
"""Cleanup of regenerable tests/ copies in completed runs. Dry-run by default.

  plan   (default) inventory + eligibility; writes a manifest, deletes nothing
         python3 tools/storage/cleanup.py plan --out PLAN.json [--owner-active NAME ...]
  apply  deletes ONLY the entries of a reviewed manifest, bound by its SHA-256:
         python3 tools/storage/cleanup.py apply --manifest PLAN.json \\
             --manifest-sha256 <sha256 printed by plan> --delete

Eligible: a full tests/ copy (equivalent.txt + >1000 files) under
<worktrees>/<known worktree>/state/**, at least two levels below state/, in a run
classified COMPLETED, whose exact content is regenerable (its git tree id equals
`<commit>:tests` of a commit in the repository, or its manifest is in the fixture
store), with no symlinks, special files or protected names inside. ACTIVE,
INCOMPLETE and UNKNOWN runs are never eligible; nothing is selected by age.

Apply trusts nothing in the manifest except the selection: for each entry it
re-derives the allowed roots, requires the path to be normalized, symlink-free
(resolve() == path, and every component opened O_NOFOLLOW) and inside a root,
re-checks the recorded (st_dev, st_ino), re-hashes the content (git tree + store
key must be unchanged and still regenerable), re-runs liveness (processes via
/proc, start-time-checked leases, /proc/locks) and takes the run's .run.lock
non-blocking while deleting through directory fds. Every decision is appended to
a hash-chained JSONL audit log.
"""
import argparse
from datetime import datetime, timezone
import hashlib
import json
import os
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from storage import inventory as inv, liveness, safedelete
from storage.proc import run_bounded
from storage.store import FixtureStore, default_root

AUDIT_LOG = Path(os.environ.get('DC_WORK', os.path.expanduser('~/dc-work')))/'storage-audit/cleanup-audit.jsonl'
PROTECTED_NAMES = ('.git', '1ST_READ.BIN', '.env')
# Receipts, results, status files, checkpoints and baselines are never inside an
# eligible tree: eligibility requires the tree to be byte-identical to a tracked
# `<commit>:tests` tree or a stored manifest, so any extra run file changes its
# identity and excludes it. (Tracked case files may be named e.g.
# tests/channel_status/*.json, so a name-word filter would be wrong here.)
MIN_DEPTH = 3  # state/<owner>/<task>/.../tests: never state/tests or state/<owner>/tests


class Refused(ValueError):
    pass


def allowed_roots(base):
    return [t/'state' for t in inv.worktrees(base)]


def check_path(path, roots, store_root):
    p = Path(path)
    if not p.is_absolute() or os.path.normpath(str(p)) != str(p) or '..' in p.parts:
        raise Refused('path not normalized/absolute: %r' % str(path))
    if p.name != 'tests':
        raise Refused('only directories named tests are deletable: '+str(p))
    if any(part in PROTECTED_NAMES or part == 'src' for part in p.parts):
        raise Refused('protected component in path: '+str(p))
    if Path(os.path.realpath(p)) != p:
        raise Refused('path contains a symlink or does not resolve to itself: '+str(p))
    store_root = Path(os.path.realpath(store_root))
    if p == store_root or p.is_relative_to(store_root):
        raise Refused('fixture store is protected: '+str(p))
    root = next((r for r in roots if p.is_relative_to(r)), None)
    if root is None:
        raise Refused('outside the allowed scratch roots: '+str(p))
    if len(p.relative_to(root).parts) < MIN_DEPTH:
        raise Refused('too shallow under %s: %s' % (root, p))
    return root


def scan_protected(path):
    """Refuse trees that hold anything other than plain case data."""
    for dirpath, dirs, files in os.walk(path):
        for n in dirs + files:
            full = os.path.join(dirpath, n)
            if os.path.islink(full):
                raise Refused('symlink inside: '+full)
            if n in PROTECTED_NAMES:
                raise Refused('protected name inside: '+full)
        for n in files:
            if not os.path.isfile(os.path.join(dirpath, n)):
                raise Refused('special file inside: '+os.path.join(dirpath, n))


def regenerable(row, repo, store):
    out = []
    if row.get('example_commit') and row.get('git_tree'):
        r = run_bounded(['git', 'rev-parse', '--verify', '--quiet', row['example_commit']+':tests'], 120, cwd=repo)
        if r.returncode == 0 and r.stdout.decode().strip() == row['git_tree']:
            out.append('git %s:tests (tree %s)' % (row['example_commit'], row['git_tree']))
    if row.get('store_key') and store.has_tree(row['store_key']):
        out.append('fixture-store %s' % row['store_key'])
    return out


def plan(base, owner_active, store=None, inventory_doc=None, jobs=12):
    store = store or FixtureStore()
    doc = inventory_doc or inv.inventory(base, owner_active, jobs, store)
    roots = allowed_roots(base)
    repo = inv.worktrees(base)[0]
    entries, excluded = [], {}

    def exclude(reason, row):
        e = excluded.setdefault(reason, dict(copies=0, allocated_bytes=0, examples=[]))
        e['copies'] += 1
        e['allocated_bytes'] += row['allocated_bytes']
        if len(e['examples']) < 5:
            e['examples'].append(row['path'])

    for row in doc['tests_copies']:
        if not row['full_copy']:
            exclude('not a full tests copy', row)
            continue
        if row['classification'] != 'COMPLETED':
            exclude('classification '+row['classification'], row)
            continue
        if row['symlinks'] or row['other'] or row['error']:
            exclude('symlinks/special files/read errors inside', row)
            continue
        try:
            check_path(row['path'], roots, store.root)
            scan_protected(row['path'])
        except Refused as exc:
            exclude('refused: '+str(exc).split(':')[0], row)
            continue
        how = regenerable(row, repo, store)
        if not how:
            exclude('content not regenerable (no matching git tree, not in fixture store)', row)
            continue
        entries.append(dict(path=row['path'], identity=row['identity'], run_dir=row['run_dir'],
                            worktree=row['worktree'], allocated_bytes=row['allocated_bytes'], files=row['files'],
                            git_tree=row['git_tree'], store_key=row['store_key'], regenerable_by=how,
                            example_commit=row['example_commit'], producer=row['producer']['kind'],
                            evidence=row['evidence']))
    by_class = {k: dict(copies=v['copies'], allocated_bytes=v['allocated_bytes'])
                for k, v in doc['summary']['by_class'].items()}
    return dict(schema=1, kind='storage-cleanup-plan', dry_run=True,
                generated_utc=datetime.now(timezone.utc).isoformat(), worktrees_root=str(base),
                allowed_roots=[str(r) for r in roots], owner_active=owner_active,
                inventory_summary=doc['summary'], inventory_by_class=by_class,
                eligible=dict(copies=len(entries), allocated_bytes=sum(e['allocated_bytes'] for e in entries),
                              files=sum(e['files'] for e in entries)),
                excluded=excluded, entries=entries)


class Audit:
    def __init__(self, path):
        self.path = Path(path)
        self.path.parent.mkdir(parents=True, exist_ok=True)
        prev = ''
        if self.path.exists():
            lines = self.path.read_bytes().splitlines()
            prev = hashlib.sha256(lines[-1]).hexdigest() if lines else ''
        self.prev = prev

    def write(self, **record):
        record = dict(time_utc=datetime.now(timezone.utc).isoformat(), pid=os.getpid(), prev_sha256=self.prev, **record)
        line = json.dumps(record, sort_keys=True).encode()
        fd = os.open(self.path, os.O_WRONLY | os.O_APPEND | os.O_CREAT | os.O_NOFOLLOW, 0o644)
        try:
            os.write(fd, line+b'\n')
            os.fsync(fd)
        finally:
            os.close(fd)
        self.prev = hashlib.sha256(line).hexdigest()


def apply(manifest_path, expected_sha256, base, audit_path=AUDIT_LOG, store=None, owner_active=None):
    store = store or FixtureStore()
    data = Path(manifest_path).read_bytes()
    actual = hashlib.sha256(data).hexdigest()
    if actual != expected_sha256:
        raise Refused('manifest sha256 %s does not match the reviewed %s' % (actual, expected_sha256))
    doc = json.loads(data)
    if doc.get('kind') != 'storage-cleanup-plan' or doc.get('schema') != 1:
        raise Refused('not a cleanup plan')
    audit = Audit(audit_path)
    roots = allowed_roots(base)  # re-derived; the manifest's roots are informational only
    trees = inv.worktrees(base)
    repo = trees[0]
    owners = dict(owner_active or {}, **doc.get('owner_active', {}))
    audit.write(event='apply-start', manifest=str(manifest_path), manifest_sha256=actual, entries=len(doc['entries']))
    done = []
    for entry in doc['entries']:
        path = entry.get('path')
        lock_fd = None
        try:
            root = check_path(path, roots, store.root)
            p = Path(path)
            ident = safedelete.identity(p)
            if list(ident) != list(entry['identity']):
                raise Refused('identity changed since plan (%s -> %s)' % (entry['identity'], list(ident)))
            run_dir = Path(entry['run_dir'])
            if not (p.is_relative_to(run_dir) and run_dir.is_relative_to(root)):
                raise Refused('run_dir does not contain the path inside the root')
            worktree = next(t for t in trees if p.is_relative_to(t))
            ctx = inv.build_context(trees, owners)
            cls, ev = inv.classify(run_dir, worktree, worktree/'state', ctx)
            if cls != 'COMPLETED':
                raise Refused('run is now %s: %s' % (cls, json.dumps(ev)[:400]))
            try:
                lock_fd = liveness.try_lock(run_dir)
            except BlockingIOError:
                raise Refused('run lock is held: '+str(run_dir)) from None
            scan_protected(p)
            m = inv.measure(p)
            if (m['git_tree'], m['store_key']) != (entry['git_tree'], entry['store_key']) or m['symlinks'] or m['other']:
                raise Refused('content changed since plan')
            if not regenerable(dict(entry, git_tree=m['git_tree']), repo, store):
                raise Refused('content no longer regenerable')
            counts = safedelete.remove_dir(p, ident)
            audit.write(event='deleted', path=path, identity=list(ident), run_dir=str(run_dir),
                        git_tree=m['git_tree'], store_key=m['store_key'], regenerable_by=entry['regenerable_by'], **counts)
            done.append(dict(path=path, **counts))
        except (Refused, safedelete.UnsafePath, OSError, StopIteration) as exc:
            audit.write(event='refused', path=path, reason=str(exc)[:1000])
        finally:
            if lock_fd is not None:
                os.close(lock_fd)
    audit.write(event='apply-end', deleted=len(done), freed_bytes=sum(d['freed_bytes'] for d in done))
    return done


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest='cmd')
    pl = sub.add_parser('plan')
    pl.add_argument('--out', type=Path, required=True)
    pl.add_argument('--inventory', type=Path, help='reuse an inventory.py JSON instead of rescanning')
    pl.add_argument('--owner-active', action='append', default=[], metavar='NAME[=REASON]')
    ap = sub.add_parser('apply')
    ap.add_argument('--manifest', type=Path, required=True)
    ap.add_argument('--manifest-sha256', required=True)
    ap.add_argument('--delete', action='store_true', help='required: actually delete')
    ap.add_argument('--audit-log', type=Path, default=AUDIT_LOG)
    for x in (pl, ap):
        x.add_argument('--worktrees', type=Path, default=inv.WORKTREES)
        x.add_argument('--store', type=Path, default=None)
    a = p.parse_args()
    store = FixtureStore(a.store) if a.store else FixtureStore(default_root())
    if a.cmd == 'apply':
        if not a.delete:
            p.error('apply deletes; pass --delete to confirm (use plan for a dry run)')
        done = apply(a.manifest, a.manifest_sha256, a.worktrees, a.audit_log, store)
        print(json.dumps(dict(deleted=len(done), freed_bytes=sum(d['freed_bytes'] for d in done)), indent=1))
        return
    if a.cmd is None:
        p.error('choose plan (dry run) or apply')
    owners = dict((x.split('=', 1) + ['declared on command line'])[:2] for x in a.owner_active)
    doc = plan(a.worktrees, owners, store, json.loads(a.inventory.read_text()) if a.inventory else None)
    tmp = a.out.with_name(a.out.name+'.tmp')
    tmp.write_text(json.dumps(doc, indent=1)+'\n')
    os.replace(tmp, a.out)
    print(json.dumps(dict(eligible=doc['eligible'], excluded={k: {x: v[x] for x in ('copies', 'allocated_bytes')}
                                                              for k, v in doc['excluded'].items()},
                          manifest=str(a.out), manifest_sha256=hashlib.sha256(a.out.read_bytes()).hexdigest()), indent=1))


if __name__ == '__main__':
    main()
