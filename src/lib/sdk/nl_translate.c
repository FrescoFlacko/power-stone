/* @unit 0c0e2110-0c0e2120 @fill 00 */
#pragma inline_asm(set_matrix_translation)
static void set_matrix_translation(float x, float y, float z) {
    FLDI1 FR7
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR4,XD12
    FMOV DR6,XD14
    FSCHG
}
void nlTranslate(float x, float y, float z) { set_matrix_translation(x, y, z); }
