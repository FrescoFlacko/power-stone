/* @unit 0c115880-0c115a48 @fill 00 -cpu=sh3 -extra=a=400 */
/* CRI ADX: block size and loop points from the extended file header (big-endian). */
typedef unsigned char U8;
typedef unsigned short U16;
typedef unsigned int U32;

#define ADX_MARK 0x8000
#define SWAP16(x) ((U8)((x) >> 8) | (((x) << 8) & 0xff00))
#define SWAP32(x) ((U8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & middle_mask) | ((U32)(x) << 24))

typedef struct {
    U16 signature;
    short header_size;
    U8 reserved4[12];
    U16 block_size;
} AdxBlockHeader;

int ADX_DecodeInfoExADPCM2(const AdxBlockHeader *header, int size, U16 *block)
{
    int word;
    U16 mark;

    if (size < 18) {
        return -1;
    }
    mark = SWAP16(header->signature);
    if (mark != ADX_MARK) {
        return -2;
    }
    word = header->header_size;
    word = SWAP16(word);
    if (word < 14) {
        return -1;
    }
    *block = (U8)(header->block_size >> 8) | (short)((header->block_size << 8) & -256);
    return 0;
}

int ADX_DecodeInfoExLoop(const U8 *header, int size, int *version, short *loop,
                 short *count, U32 *start_sample, U32 *start_byte,
                 U32 *end_sample, U32 *end_byte)
{
    int half;
    int middle_mask;
    U16 mark;

    *loop = 0;
    half = 48;
    if (size < half) {
        return -1;
    }
    mark = (U8)((half = *(const U16 *)header) >> 8) | ((half << 8) & 0xff00);
    if (mark != ADX_MARK) {
        return -2;
    }
    half = (U8)((half = *(const short *)(header + 2)) >> 8) | ((half << 8) & 0xff00);
    if (half < 44) {
        return -1;
    }
    *version = (U8)((half = *(const short *)(header + 20)) >> 8) | ((half << 8) & 0xff00);
    *loop = (U8)((half = *(const short *)(header + 22)) >> 8) | ((half << 8) & 0xff00);
    if (*loop != 1) {
        return -2;
    }
    *count = (U8)((half = *(const short *)(header + 26)) >> 8) | ((half << 8) & 0xff00);
    middle_mask = 0x00ff0000;
    *start_sample = SWAP32(*(const int *)(header + 28));
    *start_byte = SWAP32(*(const int *)(header + 32));
    *end_sample = SWAP32(*(const int *)(header + 36));
    *end_byte = SWAP32(*(const int *)(header + 40));
    return 0;
}
