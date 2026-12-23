/* @unit 0c0e0910-0c0e0930 @fill NOP */

/* Keep the point in FV4 through the transform and all three stores. */
#pragma inline_asm(transform_point_in_fv4)
static void transform_point_in_fv4(const float *point, float *result)
{
    FMOV.S @R4+,FR4
    FMOV.S @R4+,FR5
    FMOV.S @R4+,FR6
    FLDI1 FR7
    FTRV XMTRX,FV4
    ADD #12,R5
    FMOV.S FR6,@-R5
    FMOV.S FR5,@-R5
    FMOV.S FR4,@-R5
    NOP
}

void nlCalcPoint(const float *point, float *result)
{
    transform_point_in_fv4(point, result);
}
