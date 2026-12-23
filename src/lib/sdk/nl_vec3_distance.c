/* @unit 0c0e2240-0c0e2260 @fill 00 */

/* Form the difference in FV0, with W zero for the inner product. */
#pragma inline_asm(distance_using_fv0)
static float distance_using_fv0(const float *left, const float *right)
{
    FMOV.S @R4+,FR0
    FMOV.S @R5+,FR4
    FMOV.S @R4+,FR1
    FMOV.S @R5+,FR5
    FSUB FR4,FR0
    FMOV.S @R4,FR2
    FMOV.S @R5,FR6
    FSUB FR5,FR1
    FLDI0 FR3
    FSUB FR6,FR2
    FIPR FV0,FV0
    FMOV FR3,FR0
    FSQRT FR0
    NOP
}

float math_vec3_distance(const float *left, const float *right)
{
    return distance_using_fv0(left, right);
}
