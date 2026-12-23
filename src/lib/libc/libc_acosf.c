/* @unit 0c0eeda0-0c0eedf0 @fill 00 */
/* Cosine through in_coss, setting errno to EDOM-style codes for NaN (1101) or infinity (1100) results. */
extern float in_coss(float);
/* errno */
extern volatile int g_libc_errno;

float acosf(float value)
{
    float result = in_coss(value);
    if ((*(unsigned int *)&result & 0x7f800000) == 0x7f800000) {
        if (*(unsigned int *)&result & 0x7fffff)
            g_libc_errno = 1101;
        else
            g_libc_errno = 1100;
    }
    return result;
}
