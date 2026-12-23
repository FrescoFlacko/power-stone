/* @unit 0c0ef7a0-0c0ef86c @fill 00 -macsave=1 */
extern void add(unsigned char *to, const unsigned char *from, int n);
extern void mvsto2b(unsigned char *bytes, const unsigned short *half);
typedef unsigned long size_t;
extern void *memcpy(void *s1, const void *s2, size_t n);
extern void *memset(void *s, int c, size_t n);
void mult(const unsigned char *a, const unsigned char *b,
           unsigned char *product);

void mult(const unsigned char *a, const unsigned char *b,
           unsigned char *product)
{
    short i;
    short j;
    unsigned short partial;
    unsigned char row[16];
    unsigned short term;
    memset(product, 0, 16);
    for (i = 7; i >= 0; --i) {
        if (b[i] != 0) {
            memset(row, 0, 16);
            for (j = 7; j >= 0; --j) {
                term = a[j] * b[i];
                partial = *(row + i + j + 1);
                partial += term;
                mvsto2b(row + i + j, &partial);
            }
            if (i == 7) {
                memcpy(product + i, row + i, 9);
            } else {
                add(product + i, row + i, 9);
            }
        }
    }
}
