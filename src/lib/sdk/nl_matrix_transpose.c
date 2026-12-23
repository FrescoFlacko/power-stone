/* @unit 0c0e20e0-0c0e2110 @fill NOP */

/* Swap the six off-diagonal pairs in the alternate bank through FPUL. */
#pragma inline_asm(transpose_matrix_bank)
static void transpose_matrix_bank(void)
{
    FRCHG
    FLDS FR1,FPUL
    FMOV FR4,FR1
    FSTS FPUL,FR4
    FLDS FR2,FPUL
    FMOV FR8,FR2
    FSTS FPUL,FR8
    FLDS FR3,FPUL
    FMOV FR12,FR3
    FSTS FPUL,FR12
    FLDS FR6,FPUL
    FMOV FR9,FR6
    FSTS FPUL,FR9
    FLDS FR7,FPUL
    FMOV FR13,FR7
    FSTS FPUL,FR13
    FLDS FR11,FPUL
    FMOV FR14,FR11
    FSTS FPUL,FR14
    FRCHG
}

void nlTransposeMatrix(void)
{
    transpose_matrix_bank();
}
