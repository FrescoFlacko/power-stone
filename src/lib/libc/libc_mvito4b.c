/* @unit 0c0ef34c-0c0ef36c @fill 00 */
/* Store a word as four big-endian bytes. */
void mvito4b(unsigned char *bytes, const unsigned long *word)
{
    int i;
    for (i = 0; i < 4; i++)
        bytes[i] = *word >> (24 - i * 8);
}
