#!/usr/bin/env python3
"""Disabled SDK vendor-object accounting design, not a provenance verifier.

The canonical Matching registry is never changed. An explicit preview builds a
separate, exclusive category partition for an owner to review. Candidate names
are proposals, NOT proof of library origin or of an actual vendor-object link.
No production entry point enables this, reads sdk-identical.txt, or credits C.
An evidence importer and owner approval are still required before activation.
"""
from collections import Counter
from copy import deepcopy
import hashlib
import json


CATEGORY = 'SDK_library_vendor_object'
LABEL = 'SDK library code linked from vendor objects'
STATUS = 'DESIGN PREVIEW; vendor-object provenance UNVERIFIED'
RETAINED = {'retained_asm_C_reference', 'retained_asm_no_C', 'retained_no_C_form'}


def fingerprint(registry):
    return hashlib.sha256(json.dumps(registry, sort_keys=True).encode()).hexdigest()


def preview(registry, candidates=(), *, enabled=False):
    """Return no result by default, even if candidates are supplied.

    Candidates identify whole original function records by name/address/size.
    Only retained SDK functions without a C unit can enter the proposed bucket.
    The partition is nested in a sidecar; canonical functions, witnesses, scope
    numerators, denominators, gate status and Equivalent counts remain intact.
    """
    if not enabled:
        return None
    rows = deepcopy(registry['functions'])
    by_name = {r[2]: r for r in rows}
    if len(by_name) != len(rows):
        raise ValueError('duplicate registry function name')
    seen = set()
    for candidate in candidates:
        name = candidate['name']
        if name in seen:
            raise ValueError('duplicate SDK library candidate: '+name)
        seen.add(name)
        row = by_name.get(name)
        if row is None:
            raise ValueError('unknown SDK library candidate: '+name)
        if (candidate['address'], candidate['original_function_bytes']) != tuple(row[:2]):
            raise ValueError('candidate boundary differs: '+name)
        if row[4] != 'SDK' or row[3] not in RETAINED or row[6] is not None:
            raise ValueError('candidate must be retained SDK code without a C unit: '+name)
        row[3] = CATEGORY
    counts = Counter(r[3] for r in rows)
    sizes = Counter()
    for row in rows:
        sizes[row[3]] += row[1]
    categories = {key: dict(functions=counts[key], original_function_bytes=sizes[key])
                  for key in sorted(set(registry['categories']) | {CATEGORY})}
    return dict(schema=1, status=STATUS, category=CATEGORY, label=LABEL,
                registry_sha256=fingerprint(registry), functions=rows,
                categories=categories, matching_C_credit=0,
                qualification='Proposed partition only; no linked-library, byte-match or runtime certification.')


def metrics(registry, design):
    """Separate preview counters; never emit matching_c_* or gate fields."""
    if design is None:
        return {}
    if design.get('registry_sha256') != fingerprint(registry):
        raise ValueError('SDK library preview belongs to another registry')
    # Recompute from the unmodified registry rather than trusting edited counts.
    proposed = [dict(name=r[2], address=r[0], original_function_bytes=r[1])
                for r in design['functions'] if r[3] == CATEGORY]
    if design != preview(registry, proposed, enabled=True):
        raise ValueError('SDK library preview differs from its candidate partition')
    count = design['categories'][CATEGORY]
    return dict(sdk_library_preview_status=STATUS,
                sdk_library_preview_functions=str(count['functions']),
                sdk_library_preview_bytes=str(count['original_function_bytes']))


def main(argv=None):
    import argparse
    from pathlib import Path
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--registry', type=Path, required=True)
    parser.add_argument('--candidates', type=Path,
                        help='JSON list of name/address/original_function_bytes proposals')
    parser.add_argument('--preview-sdk-library', action='store_true',
                        help='preview a proposed partition; does not certify or enable SDK linking')
    args = parser.parse_args(argv)
    registry = json.loads(args.registry.read_text())
    candidates = (json.loads(args.candidates.read_text())
                  if args.preview_sdk_library and args.candidates else [])
    design = preview(registry, candidates, enabled=args.preview_sdk_library)
    print(json.dumps(dict(enabled=args.preview_sdk_library, preview=design,
                          metrics=metrics(registry, design)), indent=2))


if __name__ == '__main__':
    main()
