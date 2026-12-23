/* @unit 0c0e2220-0c0e2240 @fill NOP */
#pragma inline_asm(dot_zero_extended)
static float dot_zero_extended(const float *left, const float *right)
{
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FLDI0 FR3
    FMOV.S @R5+,FR4
    FMOV.S @R5+,FR5
    FMOV.S @R5+,FR6
    FLDI0 FR7
    FIPR FV0,FV4
    FMOV.S FR7,FR0
}
float math_vec3_dot(const float *left, const float *right)
{
    return dot_zero_extended(left, right);
}
