/* @unit 0c0ee738-0c0ee838 @fill 00 */
extern int _divws(void);
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void power(int power, short *exponent, unsigned char *mantissa);
extern void _div64(short *exponent, unsigned char *mantissa, short other_exponent,
                   unsigned char *other);
extern void mult64(short *exponent, unsigned char *mantissa, short other_exponent,
                   const unsigned char *other);
extern void setsbit(unsigned char *value, int size, int bit);
extern int rsfts(unsigned char *value, int size, short shift);
extern int rnd(unsigned char *value, int bits);

/* Hitachi runtime: scale a mantissa by 10**power and align it to a 64-bit integer mantissa. */
void calcnpw(short input_exponent, unsigned char *input, int npw, unsigned char *output)
{
    short exponent;
    short shift, bytes, i;
    short bits_per_byte;
    unsigned char mantissa[9];

    bits_per_byte = 8;
    if (npw > 0) {
        power(npw, &exponent, mantissa);
        _div64(&exponent, mantissa, input_exponent, input);
    } else {
        power(-npw, &exponent, mantissa);
        mult64(&exponent, mantissa, input_exponent, input);
    }
    shift = 63 - exponent;
    bytes = shift / bits_per_byte;
    setsbit(mantissa, 9, 66 - shift);
    for (i = 8; i >= bytes; i--)
        mantissa[i] = mantissa[i - bytes];
    for (; i >= 0; i--)
        mantissa[i] = 0;
    rsfts(mantissa, 9, shift - bytes * 8);
    exponent = 63;
    rnd(mantissa, 64);
    memcpy(output, mantissa, 8);
}
