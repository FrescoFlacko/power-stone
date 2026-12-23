/* @unit 0c0ef634-0c0ef658 @fill 00 */
extern const float k_fp_sin_coefficients[];

/* Horner evaluation of the sine polynomial in the squared argument. */
float app_sins(float x)
{
    const float *coefficient = k_fp_sin_coefficients;
    float polynomial;
    float square = x * x;
    register int count;
    polynomial = *coefficient++;
    count = 6;
    do {
        polynomial = square * polynomial + *coefficient++;
        if (--count <= 0) {
            square = polynomial;
            break;
        }
    } while (1);
    return x * square;
}
