/* @unit 0c0ef19c-0c0ef28c @fill 00 */
#define FLOAT_SIGN 0x80000000
#define FLOAT_EXPONENT 0x7f800000
enum {
    CLASS_NAN = 1,
    CLASS_INFINITE = 2,
    CLASS_ZERO = 4,
    CLASS_NEGATIVE = 8
};
extern const float k_fp_nan;
extern const float k_fp_quarter_pi;
extern const float k_fp_minus_quarter_pi;
extern float in_fmods(float x, float y, unsigned int *quotient);
extern float app_coss(float x);
extern float app_sins(float x);

#pragma inline(classify)
static int classify(float x)
{
    int kind = 0;
    union {
        float value;
        int bits;
    } word;

    word.value = x;
    if (word.bits < 0) {
        kind = CLASS_NEGATIVE;
    }
    if (x == 0.0F) {
        kind |= CLASS_ZERO;
    } else if ((word.bits & ~FLOAT_SIGN) == FLOAT_EXPONENT) {
        kind |= CLASS_INFINITE;
    } else if (x != x) {
        kind |= CLASS_NAN;
    }
    return kind;
}

float in_coss(float x)
{
    float result;
    unsigned int octant;
    int kind = classify(x);

    if (kind & (CLASS_NAN | CLASS_INFINITE)) {
        return k_fp_nan;
    }
    if (kind & CLASS_NEGATIVE) {
        x = -x;
    }
    x = in_fmods(x, k_fp_quarter_pi, &octant);
    octant &= 7;
    if (octant & 1) {
        x = k_fp_minus_quarter_pi + x;
    }
    switch (octant) {
    case 0:
    case 7:
        result = app_coss(x);
        break;
    case 1:
    case 2:
        x = app_sins(x);
        result = -x;
        break;
    case 3:
    case 4:
        result = x = app_coss(x);
        result = -result;
        break;
    case 5:
    case 6:
        result = app_sins(x);
        break;
    }
    return result;
}
