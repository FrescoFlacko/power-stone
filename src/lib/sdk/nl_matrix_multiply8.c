/* @unit 0c0e1600-0c0e1640 @fill NOP */
/* Transform the four packed columns through XMTRX into the back bank, then
   swap banks so the product becomes the current matrix. Preserve FR12-FR15. */
#pragma inline_asm(matrix_packed_bank_transform)
static void matrix_packed_bank_transform(const float *matrix)
{
    FMOV.S FR15,@-R15
    FMOV.S FR14,@-R15
    FMOV.S FR13,@-R15
    FMOV.S FR12,@-R15
    FSCHG
    FMOV @R4+,DR0
    FMOV @R4+,DR2
    FMOV @R4+,DR4
    FMOV @R4+,DR6
    FTRV XMTRX,FV0
    FMOV @R4+,DR8
    FMOV @R4+,DR10
    FTRV XMTRX,FV4
    FMOV @R4+,DR12
    FMOV @R4+,DR14
    FTRV XMTRX,FV8
    FTRV XMTRX,FV12
    FSCHG
    FRCHG
    FMOV.S @R15+,FR12
    FMOV.S @R15+,FR13
    FMOV.S @R15+,FR14
    FMOV.S @R15+,FR15
}
void nlMultiMatrix8(const float *matrix)
{
    matrix_packed_bank_transform(matrix);
}
