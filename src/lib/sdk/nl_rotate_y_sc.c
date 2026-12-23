/* @unit 0c0e1d60-0c0e1dc0 @fill NOP -align16 */
/* Transform two rotation columns and write their double-register pairs to XMTRX. */
#pragma inline_asm(matrix_xz_pair_bank_transform)
static void matrix_xz_pair_bank_transform(float sine, float cosine)
{
    FMOV FR5,FR0
    FMOV FR4,FR2
    FNEG FR2
    FMOV FR0,FR6
    FLDI0 FR1
    FLDI0 FR3
    FTRV XMTRX,FV0
    FLDI0 FR5
    FLDI0 FR7
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR0,XD0
    FMOV DR2,XD2
    FMOV DR4,XD8
    FMOV DR6,XD10
    FSCHG
}
void nlRotateYSC(float sine, float cosine)
{
    matrix_xz_pair_bank_transform(sine, cosine);
}

#pragma inline_asm(rotate_y_by_angle)
static void rotate_y_by_angle(int angle)
{
    LDS R4,FPUL
    .DATA.W H'F4FD
    FLDI0 FR1
    FLDI0 FR3
    FLDI0 FR7
    FMOV FR5,FR0
    FMOV FR4,FR2
    FNEG FR4
    FMOV FR0,FR6
    FTRV XMTRX,FV0
    FLDI0 FR5
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR0,XD0
    FMOV DR2,XD2
    FMOV DR4,XD8
    FMOV DR6,XD10
    FSCHG
}

void nl_matrix_rotate_xz_by_angle(int angle)
{
    rotate_y_by_angle(angle);
}
