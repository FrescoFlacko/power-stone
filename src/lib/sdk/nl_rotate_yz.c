/* @unit 0c0e1cd0-0c0e1d30 @fill NOP -align16 */
/* Rotate the Y/Z columns by an angle and update those columns in XMTRX.
 * Legacy asmsh has no FSCA mnemonic. F4FD is FSCA FPUL,DR4.
 */
#pragma inline_asm(rotate_yz_from_angle)
static void rotate_yz_from_angle(int angle)
{
    LDS R4,FPUL
    .DATA.W 62717
    FLDI0 FR0
    FLDI0 FR3
    FLDI0 FR7
    FMOV FR5,FR1
    FMOV FR4,FR5
    FMOV FR5,FR2
    FNEG FR2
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

void nl_matrix_rotate_yz_by_angle(int angle)
{
    rotate_yz_from_angle(angle);
}

/* The signed sine is already supplied in FR4 and cosine in FR5. */
#pragma inline_asm(rotate_yz_from_pair)
static void rotate_yz_from_pair(float sine, float cosine)
{
    FMOV FR5,FR1
    FMOV FR4,FR2
    FLDI0 FR0
    FLDI0 FR3
    FMOV FR5,FR6
    FMOV FR4,FR5
    FTRV XMTRX,FV0
    FLDI0 FR4
    FLDI0 FR7
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR0,XD4
    FMOV DR2,XD6
    FMOV DR4,XD8
    FMOV DR6,XD10
    FSCHG
}

void nl_matrix_rotate_yz_by_sincos(float sine, float cosine)
{
    rotate_yz_from_pair(sine, cosine);
}
