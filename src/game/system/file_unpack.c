/* @unit 0c0612f4-0c061434 @fill 00 -extra=a=400 */
/* Unpacks the run-length packed files */
#include "game/globals.h"

typedef unsigned short VmuWord;
int res_unpack_rle_literal(VmuWord *);
int res_unpack_rle_repeat(VmuWord *);

/* Unpacks a run-length packed file */
int res_unpack_rle(VmuWord *source, VmuWord *dest, int words)
{
    VmuWord *packet = source + 1;
    int total;
    words--;
    if (*source != 0) {
        int consumed;
        VmuWord *next = packet;
        VmuWord *out = dest;
        total = consumed = 0;
        while (consumed < words) {
            int count;
            int i;
            switch (*next & 0xf000) {
            case 0:
                count = res_unpack_rle_literal(next);
                {
                    int step = count + 1;
                    next += step;
                    consumed += step;
                }
                total += count;
                for (i = 0; i < count; i++)
                    *out++ = vmu_lcd_unpack_buffer[i];
                break;
            case 0x1000:
                count = res_unpack_rle_repeat(next);
                next += 2;
                consumed += 2;
                total += count;
                for (i = 0; i < count; i++)
                    *out++ = vmu_lcd_unpack_buffer[i];
                break;
            default:
                return -1;
            }
        }
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U)
            *out = 0;
    } else {
        VmuWord *input = packet;
        VmuWord *out = dest;
        int i;
        for (i = 0; i < words; i++) {
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U)
                break;
            *out++ = *input++;
        }
        total = words;
    }
    return total;
}

/* Copies a literal run of the packed data */
int res_unpack_rle_literal(unsigned short *input)
{
    short count;
    unsigned short *source;
    unsigned short *output;
    register unsigned short header;
    int length;
    unsigned short i;
    source = input;
    header = *source++;
    *(short *)&count = header & 0xfff;
    length = (unsigned short)count;
    output = vmu_lcd_unpack_buffer;
    {
        for (i = 0; i < length; i++) {
            *output = *source++;
            output = output + 1;
        }
    }
    return length;
}


/* Expands a repeat run of the packed data */
int res_unpack_rle_repeat(unsigned short *input)
{
    short count;
    unsigned short *source;
    unsigned short *output;
    register unsigned short header;
    int length;
    unsigned short i;
    source = input;
    header = *source++;
    *(short *)&count = header & 0xfff;
    length = (unsigned short)count;
    output = vmu_lcd_unpack_buffer;
    {
        for (i = 0; i < length; i++) {
            *output = *source;
            output = output + 1;
        }
    }
    return length;
}
