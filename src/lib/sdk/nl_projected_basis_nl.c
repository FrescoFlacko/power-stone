/* @unit 0c0e34d0-0c0e3510 @fill NOP */

/* Fill each alternate-bank row as {w, x, y, -w}. The two helpers share
   the live R4 cursor and the alternate bank until the second restores it. */
#pragma inline_asm(load_skew_bank_first_rows)
static void load_skew_bank_first_rows(const float (*source)[4])
{
    FRCHG
    FMOV.S @R4+,FR1
    FMOV.S @R4,FR2
    ADD #8,R4
    FMOV.S @R4,FR3
    FMOV.S @R4+,FR0
    FNEG FR3
    FMOV.S @R4+,FR5
    FMOV.S @R4,FR6
    ADD #8,R4
    FMOV.S @R4,FR7
    FMOV.S @R4+,FR4
    FNEG FR7
    FMOV.S @R4+,FR9
}

#pragma inline_asm(load_skew_bank_last_rows)
static void load_skew_bank_last_rows(void)
{
    FMOV.S @R4,FR10
    ADD #8,R4
    FMOV.S @R4,FR11
    FMOV.S @R4+,FR8
    FNEG FR11
    FMOV.S @R4+,FR13
    FMOV.S @R4,FR14
    ADD #8,R4
    FMOV.S @R4,FR15
    FMOV.S @R4+,FR12
    FNEG FR15
    FRCHG
}

void matrix_load_projected_basis_rows_nl(float (*source)[4])
{
    load_skew_bank_first_rows(source);
    load_skew_bank_last_rows();
}
