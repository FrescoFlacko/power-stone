/* @unit 0c0e1b80-0c0e1bb0 @fill NOP */

/* Legacy asmsh has no FSCA mnemonic. F4FD is FSCA FPUL,DR4. */
#pragma inline_asm(rotate_matrix_x_columns)
static void rotate_matrix_x_columns(int angle)
{
    LDS R4,FPUL
    .DATA.W 62717
    FLDI0 FR0
    FLDI0 FR3
    FLDI0 FR7
    FMOV FR5,FR1
    FMOV FR4,FR2
    FMOV FR2,FR5
    FNEG FR5
    FMOV FR1,FR6
    FTRV XMTRX,FV0
    FLDI0 FR4
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR0,XD4
    FMOV DR2,XD6
    FMOV DR4,XD8
    FMOV DR6,XD10
    FSCHG
    NOP
}

void nlRotateAX(int angle)
{
    rotate_matrix_x_columns(angle);
}
