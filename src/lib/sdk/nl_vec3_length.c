/* @unit 0c0e2340-0c0e2370 @fill 00 -align16 */
#pragma inline_asm(vector_length_inner)
static float vector_length_inner(float *v) {
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FLDI0 FR3
    FIPR FV0,FV0
    FMOV FR3,FR0
    FSQRT FR0
    NOP
}
float math_vec3_length_fpu(float *v) { return vector_length_inner(v); }

#pragma inline_asm(vector_length_squared_inner)
static float vector_length_squared_inner(float *v)
{
    FMOV.S @R4+,FR0
    FMOV.S @R4+,FR1
    FMOV.S @R4+,FR2
    FLDI0 FR3
    FIPR FV0,FV0
    FMOV FR3,FR0
}

float math_vec3_length_sq(float *v)
{
    return vector_length_squared_inner(v);
}
