#!/usr/bin/env python3
"""Runtime status for the progress report, bound to the SHA-256 of the image that was run.

    python3 tools/runtime_status.py      # print the resolved status as JSON

docs/runtime-verification.json records one verified emulator run: status, label, commit,
date, emulator, evidence, image_sha256 (build/out.bin), shifted_boot_sha256
(build/shift/shifted_boot.bin) and scenarios. The record counts only while the binaries
built now still hash to it, so a later code change never inherits an old runtime result:

  no record                                   untested  UNTESTED
  build/out.bin missing                       unbuilt   UNTESTED (build/out.bin not built)
  build/out.bin, or a present shifted_boot.bin,
  differs from its recorded SHA-256           stale     UNTESTED (stale ...)
  both present ones match                     verified  the record's label

1ST_READ.BIN alone never verifies anything: only the image this tree built is compared.
The record covers the matching image and its +0x20 relocation in an emulator, not real
hardware.
"""
import hashlib
import json
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parent.parent
RECORD = 'docs/runtime-verification.json'
IMAGE = 'build/out.bin'
SHIFTED = 'build/shift/shifted_boot.bin'
FIELDS = ('status', 'label', 'commit', 'date', 'emulator', 'evidence',
          'image_sha256', 'shifted_boot_sha256', 'scenarios')
LABELS = {
    'untested': 'UNTESTED',
    'unbuilt': 'UNTESTED (build/out.bin not built)',
    'stale': 'UNTESTED (stale — rebuilt binary differs from verified SHA-256)',
}
BADGES = {'untested': 'untested', 'unbuilt': 'untested (not built)', 'stale': 'untested (stale)'}


def load_record(root=ROOT):
    """The checked-in record, or None. A record that is present but malformed is an error."""
    path = Path(root)/RECORD
    if not path.is_file():
        return None
    record = json.loads(path.read_text(encoding='utf-8'))
    missing = [key for key in FIELDS if key not in record]
    if missing:
        raise ValueError('%s: missing %s' % (RECORD, ', '.join(missing)))
    if not str(record['status']).startswith('verified'):
        raise ValueError('%s: status must name a verified run, not %r' % (RECORD, record['status']))
    for key in ('image_sha256', 'shifted_boot_sha256'):
        if not re.fullmatch(r'[0-9a-f]{64}', str(record[key])):
            raise ValueError('%s: %s is not a SHA-256' % (RECORD, key))
    if not str(record['label']).startswith('VERIFIED'):
        raise ValueError('%s: label must start with VERIFIED' % RECORD)
    return record


def sha256(path):
    digest = hashlib.sha256()
    with open(path, 'rb') as stream:
        for block in iter(lambda: stream.read(1 << 20), b''):
            digest.update(block)
    return digest.hexdigest()


def resolve(root=ROOT):
    """{'status', 'label', 'badge', 'reason', 'record'} for the binaries built in this tree."""
    root = Path(root)
    record = load_record(root)
    if record is None:
        status, reason = 'untested', 'no %s' % RECORD
    elif not (root/IMAGE).is_file():
        status, reason = 'unbuilt', '%s missing; 1ST_READ.BIN alone is not the tested build' % IMAGE
    elif sha256(root/IMAGE) != record['image_sha256']:
        status, reason = 'stale', '%s differs from the verified image_sha256' % IMAGE
    elif (root/SHIFTED).is_file() and sha256(root/SHIFTED) != record['shifted_boot_sha256']:
        status, reason = 'stale', '%s differs from the verified shifted_boot_sha256' % SHIFTED
    else:
        status, reason = 'verified', '%s matches the run recorded in %s' % (IMAGE, record['evidence'])
    return dict(status=status, label=label(status, record), badge=badge(status), reason=reason, record=record)


def label(status, record=None):
    """Display text for a history row's runtime_status (blank or unknown values read as untested)."""
    if status == 'verified':
        return record['label'] if record else 'VERIFIED'
    return LABELS.get(status, 'UNTESTED')


def badge(status):
    return 'verified (shift +0x20)' if status == 'verified' else BADGES.get(status, 'untested')


def main():
    result = resolve()
    print(json.dumps({key: value for key, value in result.items() if key != 'record'}, indent=2))
    return 0


if __name__ == '__main__':
    sys.exit(main())
