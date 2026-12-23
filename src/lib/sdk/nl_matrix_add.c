/* @unit 0c0e0880-0c0e0910 @fill NOP -align16 */

/* The two pieces share the live R4 cursor and alternate FPU bank.
   No C or calls can intervene while the alternate bank is selected. */
#pragma inline_asm(add_matrix_begin)
static void add_matrix_begin(const float (*increment)[4])
{
    FRCHG
    FLDS FR15,FPUL
    FMOV.S @R4+,FR15
    FADD FR15,FR0
    FMOV.S @R4+,FR15
    FADD FR15,FR1
    FMOV.S @R4+,FR15
    FADD FR15,FR2
    FMOV.S @R4+,FR15
    FADD FR15,FR3
    FMOV.S @R4+,FR15
    FADD FR15,FR4
    FMOV.S @R4+,FR15
    FADD FR15,FR5
    FMOV.S @R4+,FR15
    FADD FR15,FR6
    FMOV.S @R4+,FR15
    FADD FR15,FR7
}

#pragma inline_asm(add_matrix_finish)
static void add_matrix_finish(void)
{
    FMOV.S @R4+,FR15
    FADD FR15,FR8
    FMOV.S @R4+,FR15
    FADD FR15,FR9
    FMOV.S @R4+,FR15
    FADD FR15,FR10
    FMOV.S @R4+,FR15
    FADD FR15,FR11
    FMOV.S @R4+,FR15
    FADD FR15,FR12
    FMOV.S @R4+,FR15
    FADD FR15,FR13
    FMOV.S @R4+,FR15
    FADD FR15,FR14
    FSTS FPUL,FR15
    FLDS FR0,FPUL
    FMOV.S @R4+,FR0
    FADD FR0,FR15
    FSTS FPUL,FR0
    FRCHG
}

void nl_matrix_add(const float (*increment)[4])
{
    add_matrix_begin(increment);
    add_matrix_finish();
}

#pragma inline_asm(transform_unit_w)
static void transform_unit_w(const float *point, float *result)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FLDI1 FR7
    FTRV XMTRX,FV4
    ADD #16,R5
    FMOV.S FR7,@-R5
    FMOV.S FR6,@-R5
    FMOV.S FR5,@-R5
    FMOV.S FR4,@-R5
}

void nlCalcPoint44(const float *point, float *result)
{
    transform_unit_w(point, result);
}

#pragma inline_asm(transform_loaded_w)
static void transform_loaded_w(const float *point, float *result)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FMOV.S @R4+,FR7
    FTRV XMTRX,FV4
    ADD #16,R5
    FMOV.S FR7,@-R5
    FMOV.S FR6,@-R5
    FMOV.S FR5,@-R5
    FMOV.S FR4,@-R5
}

void nl_calc_point_w(const float *point, float *result)
{
    transform_loaded_w(point, result);
}
