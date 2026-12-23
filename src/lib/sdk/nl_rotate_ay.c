/* @unit 0c0e1d30-0c0e1d60 @fill NOP */

/* Legacy asmsh lacks FSCA, whose FPUL,DR4 encoding is F4FD. */
#pragma inline_asm(rotate_xz_from_angle)
static void rotate_xz_from_angle(int angle)
{
    LDS R4,FPUL
    .DATA.W 62717
    FLDI0 FR1
    FLDI0 FR3
    FLDI0 FR7
    FMOV FR5,FR0
    FMOV FR4,FR2
    FNEG FR2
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

void nlRotateAY(int angle)
{
    rotate_xz_from_angle(angle);
}
