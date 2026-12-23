/* @unit 0c0e1e20-0c0e1e80 @fill NOP -align16 */

/* Rotate columns X and Y by the supplied sine and cosine. */
#pragma inline_asm(transform_xy_basis)
static void transform_xy_basis(float sine, float cosine)
{
    FMOV FR4,FR1
    FNEG FR4
    FMOV FR5,FR0
    FLDI0 FR2
    FLDI0 FR3
    FTRV XMTRX,FV0
    FLDI0 FR6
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

void nl_matrix_rotate_xy_by_sincos(float sine, float cosine)
{
    transform_xy_basis(sine, cosine);
}

#pragma inline_asm(rotate_z_by_angle)
static void rotate_z_by_angle(int angle)
{
    LDS R4,FPUL
    .DATA.W H'F4FD
    FLDI0 FR2
    FLDI0 FR3
    FLDI0 FR6
    FMOV FR5,FR0
    FMOV FR4,FR1
    FNEG FR1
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

void nl_matrix_rotate_xy_by_angle(int angle)
{
    rotate_z_by_angle(angle);
}
