/* @unit 0c0612f4-0c061434 @fill 00 -extra=a=400 */
#include "game/globals.h"

typedef unsigned short VmuWord;
int res_unpack_rle_literal(VmuWord *);
int res_unpack_rle_repeat(VmuWord *);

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
        if (0U)
            *out = 0;
    } else {
        VmuWord *in = packet;
        VmuWord *out = dest;
        int i;
        for (i = 0; i < words; i++) {
            if (0U)
                break;
            *out++ = *in++;
        }
        total = words;
    }
    return total;
}

int res_unpack_rle_literal(unsigned short *input)
{
    short count;
    unsigned short *src;
    unsigned short *output;
    register unsigned short hdr;
    int n;
    unsigned short i;
    src = input;
    hdr = *src++;
    *(short *)&count = hdr & 0xfff;
    n = (unsigned short)count;
    output = vmu_lcd_unpack_buffer;
    {
        for (i = 0; i < n; i++) {
            *output = *src++;
            output = output + 1;
        }
    }
    return n;
}


int res_unpack_rle_repeat(unsigned short *input)
{
    short count;
    unsigned short *src;
    unsigned short *output;
    register unsigned short hdr;
    int n;
    unsigned short i;
    src = input;
    hdr = *src++;
    *(short *)&count = hdr & 0xfff;
    n = (unsigned short)count;
    output = vmu_lcd_unpack_buffer;
    {
        for (i = 0; i < n; i++) {
            *output = *src;
            output = output + 1;
        }
    }
    return n;
}
