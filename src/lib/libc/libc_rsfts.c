/* @unit 0c0eeb90-0c0eebe8 @fill 00 */
/* @unit 0c1a3524-0c1a357a @fill 00 */
int rsfts(unsigned char *value, int size, short shift)
{
    short remaining = (short)(8 - shift);
    if (remaining != 0) {
        int mask;
        unsigned int carry;
        int i;
        mask = 255;
        mask >>= remaining;
        carry = 0;
        i = carry;
        if (i < size)
            do {
                unsigned char next = (signed char)*value & mask;
                ++i;
                *value >>= shift;
                *value |= carry;
                carry = (unsigned int)next << remaining;
                ++value;
            } while (i < size);
        if ((unsigned char)carry)
            return 1;
        return 0;
    }
}
