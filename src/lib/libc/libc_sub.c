/* @unit 0c0eebe8-0c0eec64 @fill 00 */
int sub(int mode, unsigned char *to, const unsigned char *from, int n);

int sub(int mode, unsigned char *to, const unsigned char *from, int n)
{
    int difference;
    int zero = 1;
    int borrow = 0;
    for (--n; n >= 0; --n) {
        difference = (int)to[n] - (int)from[n] - borrow;
        borrow = difference < 0 ? (difference = difference + 256, 1) : 0;
        if (difference != 0) {
            zero = 0;
        }
        to[n] = (unsigned char)difference;
    }
    if (borrow == 1 && mode == 0) {
        return -1;
    }
    if (zero == 1) {
        return 0;
    }
    return 1;
}
