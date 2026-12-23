/* @unit 0c0e1dc0-0c0e1df0 @fill NOP */

/* Transform the two basis vectors before replacing columns X and Z. */
#pragma inline_asm(transform_xz_basis)
static void transform_xz_basis(float sine, float cosine)
{
    FMOV FR5,FR0
    FMOV FR4,FR2
    FNEG FR4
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

void nl_matrix_rotate_xz_by_sincos(float sine, float cosine)
{
    transform_xz_basis(sine, cosine);
}
