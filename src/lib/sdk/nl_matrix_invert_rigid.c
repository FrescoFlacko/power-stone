/* @unit 0c0e1a70-0c0e1b40 @fill 00 -align16 */
/* In-place inverse of the current rigid transform, and the row negations of
   XMTRX used for mirrored views. The matrix stays in the extension bank. */

/* The two halves share the switched bank and FPUL. */
#pragma inline_asm(invert_rigid_begin)
static void invert_rigid_begin(void)
{
    FRCHG
    FLDI0 FR3
    FSUB FR11,FR11
    FLDI0 FR7
    FLDI1 FR15
    FLDS FR1,FPUL
    FIPR FV12,FV0
    FMOV FR4,FR1
    FIPR FV12,FV4
    FSTS FPUL,FR4
    FIPR FV12,FV8
    FLDI0 FR12
    FSUB FR14,FR14
    FSUB FR3,FR12
    FLDI0 FR13
    FSUB FR7,FR13
}

#pragma inline_asm(invert_rigid_finish)
static void invert_rigid_finish(void)
{
    FLDS FR2,FPUL
    FSUB FR11,FR14
    FMOV FR8,FR2
    FSUB FR3,FR3
    FSTS FPUL,FR8
    FSUB FR7,FR7
    FLDS FR6,FPUL
    FSUB FR11,FR11
    FMOV FR9,FR6
    FSTS FPUL,FR9
    FRCHG
    NOP
}

void nl_matrix_invert_rigid(void)
{
    invert_rigid_begin();
    invert_rigid_finish();
}

#pragma inline_asm(negate_y_z_columns)
static void negate_y_z_columns(void)
{
    FRCHG
    FNEG FR4
    FNEG FR5
    FNEG FR6
    FNEG FR7
    FNEG FR8
    FNEG FR9
    FNEG FR10
    FNEG FR11
    FRCHG
}

void nl_matrix_rotate_x_180(void)
{
    negate_y_z_columns();
}

#pragma inline_asm(negate_z_columns)
static void negate_z_columns(void)
{
    FRCHG
    FNEG FR8
    FNEG FR9
    FNEG FR10
    FNEG FR11
    FRCHG
}

void nl_matrix_mirror_z(void)
{
    negate_z_columns();
}

#pragma inline_asm(negate_x_z_columns)
static void negate_x_z_columns(void)
{
    FRCHG
    FNEG FR0
    FNEG FR1
    FNEG FR2
    FNEG FR3
    FNEG FR8
    FNEG FR9
    FNEG FR10
    FNEG FR11
    FRCHG
}

void nl_matrix_rotate_y_180(void)
{
    negate_x_z_columns();
}

#pragma inline_asm(negate_x_columns)
static void negate_x_columns(void)
{
    FRCHG
    FNEG FR0
    FNEG FR1
    FNEG FR2
    FNEG FR3
    FRCHG
}

void nl_matrix_mirror_x(void)
{
    negate_x_columns();
}

#pragma inline_asm(negate_x_y_columns)
static void negate_x_y_columns(void)
{
    FRCHG
    FNEG FR0
    FNEG FR1
    FNEG FR2
    FNEG FR3
    FNEG FR4
    FNEG FR5
    FNEG FR6
    FNEG FR7
    FRCHG
}

void nl_matrix_rotate_z_180(void)
{
    negate_x_y_columns();
}

#pragma inline_asm(negate_y_columns)
static void negate_y_columns(void)
{
    FRCHG
    FNEG FR4
    FNEG FR5
    FNEG FR6
    FNEG FR7
    FRCHG
}

void nl_matrix_mirror_y(void)
{
    negate_y_columns();
}
