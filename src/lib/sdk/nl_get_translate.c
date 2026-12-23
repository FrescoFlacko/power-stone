/* @unit 0c0e0ce0-0c0e0cf0 @fill 00 */
#pragma inline_asm(store_matrix_translation)
static void store_matrix_translation(float *output) {
    ADD #12,R4
    FRCHG
    FMOV.S FR14,@-R4
    FMOV.S FR13,@-R4
    FMOV.S FR12,@-R4
    FRCHG
}
void nlGetTranslate(float *output) { store_matrix_translation(output); }
