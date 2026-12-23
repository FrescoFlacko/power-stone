/* @unit 0c0ef86c-0c0ef904 @fill 00 */
int pow5(int, signed char *);
int lsfts(signed char *, int, int);
int memset(void *, int, int);
int memcpy(void *, const void *, int);
int pow10(int exponent, short *result_exponent, void *result)
{
    signed char bytes[8];
    register signed char *p;
    int skipped;
    int shift;
    int remaining;
    unsigned char mask;
    *result_exponent = exponent + 63;
    pow5(exponent, bytes);
    memset(result, 0, 8);
    skipped = 0;
    shift = 0;
    p = bytes;
    while (*p == 0) {
        p++;
        skipped++;
        *result_exponent -= 8;
    }
    mask = 0x80;
    while (((unsigned char)*p & mask) == 0) {
        mask >>= 1;
        shift++;
    }
    lsfts(p, remaining = 8 - skipped, shift);
    *result_exponent -= shift;
    return memcpy(result, p, remaining);
}
