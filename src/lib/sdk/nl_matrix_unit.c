/* @unit 0c0e2160-0c0e21b0 @fill 00 -align16 */

/* Write the identity directly to the extension bank in register pairs. */
#pragma inline_asm(load_extension_identity)
static void load_extension_identity(void)
{
    FSCHG
    FLDI0 FR0
    FLDI0 FR1
    FLDI0 FR2
    FLDI1 FR3
    FMOV DR0,XD2
    FMOV DR0,XD6
    FMOV DR0,XD8
    FMOV DR0,XD12
    FLDI1 FR0
    FMOV DR0,XD0
    FMOV DR0,XD10
    FMOV DR2,XD4
    FMOV DR2,XD14
    FSCHG
    NOP
}

void nlUnitMatrix(void)
{
    load_extension_identity();
}

#pragma inline_asm(load_extension_identity_3x3)
static void load_extension_identity_3x3(void)
{
    FRCHG
    FLDI1 FR0
    FLDI0 FR1
    FLDI0 FR2
    FLDI0 FR4
    FLDI1 FR5
    FLDI0 FR6
    FLDI0 FR8
    FLDI0 FR9
    FLDI1 FR10
    FRCHG
    NOP
}

void nl_matrix_unit_3x3(void)
{
    load_extension_identity_3x3();
}
