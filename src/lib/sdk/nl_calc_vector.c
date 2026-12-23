/* @unit 0c0e0970-0c0e0990 @fill NOP */
#pragma inline_asm(transform_zero_extended)
static void transform_zero_extended(const float *vector, float *result)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FLDI0 FR7
    FTRV XMTRX,FV4
    ADD #12,R5
    FMOV.S FR6,@-R5
    FMOV.S FR5,@-R5
    FMOV.S FR4,@-R5
    NOP
}
void nlCalcVector(const float *vector, float *result)
{
    transform_zero_extended(vector, result);
}
