/* @unit 0c0e1bb0-0c0e1be0 @fill NOP */
/* Transform two rotation columns and write their double-register pairs to XMTRX. */
#pragma inline_asm(matrix_yz_pair_bank_transform)
static void matrix_yz_pair_bank_transform(float sine, float cosine)
{
    FMOV FR5,FR1
    FMOV FR4,FR2
    FLDI0 FR0
    FLDI0 FR3
    FMOV FR5,FR6
    FMOV FR4,FR5
    FNEG FR5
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
    NOP
}
void nlRotateXSC(float sine, float cosine)
{
    matrix_yz_pair_bank_transform(sine, cosine);
}
