/* @unit 0c0e1df0-0c0e1e20 @fill NOP */

/* Legacy asmsh lacks FSCA, whose FPUL,DR4 encoding is F4FD. */
#pragma inline_asm(rotate_xy_from_angle)
static void rotate_xy_from_angle(int angle)
{
    LDS R4,FPUL
    .DATA.W 62717
    FLDI0 FR2
    FLDI0 FR3
    FLDI0 FR6
    FMOV FR5,FR0
    FMOV FR4,FR1
    FNEG FR4
    FTRV XMTRX,FV0
    FLDI0 FR7
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR0,XD0
    FMOV DR2,XD2
    FMOV DR4,XD4
    FMOV DR6,XD6
    FSCHG
    NOP
}

void nlRotateAZ(int angle)
{
    rotate_xy_from_angle(angle);
}
