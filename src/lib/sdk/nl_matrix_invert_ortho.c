/* @unit 0c0e0a80-0c0e0ae0 @fill NOP */
#pragma inline_asm(matrix_invert_bank_part1)
static void matrix_invert_bank_part1(void)
{
    FRCHG
    FIPR FV12,FV0
    FIPR FV12,FV4
    FIPR FV12,FV8
    FMOV FR3,FR12
    FSUB FR3,FR3
    FMOV FR7,FR13
    FSUB FR7,FR7
    FMOV FR11,FR14
    FSUB FR11,FR11
    FIPR FV0,FV0
    FNEG FR12
    FIPR FV4,FV4
    FNEG FR13
    FIPR FV8,FV8
    FNEG FR14
    .DATA.W 62333
    .DATA.W 63357
    .DATA.W 64381
    FMUL FR3,FR1
}

#pragma inline_asm(matrix_invert_bank_part2)
static void matrix_invert_bank_part2(void)
{
    FMUL FR7,FR4
    FMUL FR3,FR2
    FLDS FR1,FPUL
    FMUL FR11,FR8
    FMOV FR4,FR1
    FMUL FR7,FR6
    FSTS FPUL,FR4
    FMUL FR11,FR9
    FLDS FR2,FPUL
    FMUL FR3,FR0
    FMOV FR8,FR2
    FMUL FR7,FR5
    FSTS FPUL,FR8
    FMUL FR11,FR10
    FLDS FR6,FPUL
    FMUL FR3,FR12
    FMOV FR9,FR6
    FMUL FR7,FR13
    FSTS FPUL,FR9
    FMUL FR11,FR14
    FLDI0 FR3
    FSUB FR7,FR7
    FLDI0 FR11
    FRCHG
}

void nl_matrix_invert_orthonormal(void)
{
    matrix_invert_bank_part1();
    matrix_invert_bank_part2();
}
