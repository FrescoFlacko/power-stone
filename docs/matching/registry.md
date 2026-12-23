<!-- matching-registry:start -->
| Scope | Matching C functions / can-be-C | Matching C function bytes / can-be-C |
|---|---:|---:|
| all | 1,133 / 5,593 (20.26%) | 88,494 / 989,856 (8.94%) |
| game | 297 / 3,915 (7.59%) | 19,384 / 792,206 (2.45%) |
| SDK | 836 / 1,678 (49.82%) | 69,110 / 197,650 (34.97%) |

| Exclusive provenance | Functions | Original function bytes |
|---|---:|---:|
| matching_C | 1,133 | 88,494 |
| unverified_C_unit | 2 | 28 |
| excluded_source | 0 | 0 |
| retained_asm_C_reference | 4,395 | 898,904 |
| retained_asm_no_C | 63 | 2,430 |
| retained_no_C_form | 30 | 6,700 |

Only C units with source-bound byte witnesses count. Equivalent C is reference evidence. Mixed C/asm MATCH is not full-C coverage. Original function sizes include literal pools. Pipeline bytes outside listed function ranges receive no function-byte credit; this is not an instruction-only byte count.

RELOCATION UNPROVEN: make shift has not been run on Power Stone 1 yet.
<!-- matching-registry:end -->
