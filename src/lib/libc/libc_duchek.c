/* @unit 0c0ef158-0c0ef19c @fill 00 -fpu=double */
/* _duchek (C runtime): classify a double: 0 finite, 1 NaN, 2 infinity. */
int _duchek(long double value)
{
    unsigned long *word = (unsigned long *)&value + 1;
    if ((*word & 0x7ff00000UL) != 0x7ff00000UL)
        return 0;
    if (*word & 0x000fffffUL)
        return 1;
    if (*--word)
        return 1;
    return 2;
}
