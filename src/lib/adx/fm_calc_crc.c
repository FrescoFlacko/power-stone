/* @unit 0c11568c-0c1156c8 @fill EE */
/* fmcalccrc (shinobi fmcrc): CRC-16 of a byte buffer through the 256-entry table. */
/* fmcrc table */
extern unsigned short k_adx_crc16_table[];

int fmcalccrc(int size, const unsigned char *data)
{
    unsigned short crc = 0xffff;
    unsigned short *table = k_adx_crc16_table;

    while (--size >= 0) {
        crc = (crc << 8) ^ table[(crc >> 8) ^ *data++];
    }
    return ~crc & 0xffffUL;
}
