"""The relocation claim for Power Stone 1, worded once for every tool that prints or renders it. Stdlib only.

What is proven: the matching link moved as a whole, code, data and BSS (`make shift`, docs/shift-relocatability.md), and
the +0x20 disc runs in Flycast (docs/runtime-verification.md). What is not: a non-uniform relink of the SHC objects,
where functions move relative to each other. This is static text; no tool measures it.
"""

STATUS = 'SHIFT ONLY'
DETAIL = ('uniform shift of the matching link, BSS included, proven (make shift: +0x20 and +0x40, 0 bad deltas; '
          'the +0x20 disc runs in Flycast); a non-uniform relink of the SHC objects (functions moving '
          'relative to each other) UNPROVEN')
SENTENCE = 'RELOCATION %s: %s.' % (STATUS, DETAIL)
MARKDOWN = '**%s**' % SENTENCE
