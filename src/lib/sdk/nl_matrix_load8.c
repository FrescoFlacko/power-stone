/* @unit 0c0e12b0-0c0e12e0 @fill NOP */

extern struct MatrixStack {
    short depth, capacity;
    float *base, *next;
} nl_matrix_stacks;

/* Select the packed stack matrix when no explicit source is supplied. */
#pragma inline_asm(load_packed_matrix_bank)
static void load_packed_matrix_bank(const float *source)
{
    .IMPORT _nl_matrix_stacks
    TST R4,R4
    BF L901
    MOV.L L902,R4
    MOV.L @(8,R4),R4
L901:  BRA L903
    NOP
L902:  .DATA.L _nl_matrix_stacks
L903:
    FSCHG
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR3
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR7
    FMOV.S @R4+,FR9
    FMOV.S @R4+,FR11
    FMOV.S @R4+,FR13
    FMOV.S @R4+,FR15
    FSCHG
}

void nlLoadMatrix8(float *source)
{
    load_packed_matrix_bank(source);
}
