/* @unit 0c0ef94c-0c0ef980 @fill 00 */
/* C runtime: store a halfword as two bytes, most significant first. Follows the
   Sonic Adventure decompilation's _mvsto2b.c. */
void mvsto2b(unsigned char *bytes, const unsigned short *half)
{
    int i;

    for (i = 0; i < 2; i++) {
        bytes[i] = *half >> ((1 - i) * 8);
    }
}
