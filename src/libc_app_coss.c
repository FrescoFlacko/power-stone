/* @unit 0c0ef614-0c0ef634 @fill 00 */
extern const float k_fp_cos_coefficients[];

/* manual: Horner evaluation of the cosine polynomial in the squared argument. */
float app_coss(float x)
{
    const float *coefficient = k_fp_cos_coefficients;
    float square = x * x;
    int count;

    x = *coefficient++;
    count = 6;
    do
        x = x * square + *coefficient++;
    while (--count > 0);
    return x;
}
