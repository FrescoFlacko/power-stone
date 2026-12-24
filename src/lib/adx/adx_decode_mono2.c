/* @unit 0c115c70-0c115d7c @fill 00 -cpu=sh3 -extra=a=400 */
typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef int Sint32;

extern const Sint32 k_adx_adpcm_steps[16];

int ADX_DecodeMono2(unsigned char *ibuf, int nblk, short *obuf, short *dly, short k0, short k1)
{
    Sint32 blk, j, s1, s2, d, scale, code, x, p;
    Sint16 hdr;
    Sint8 *in;
    in = (Sint8 *)ibuf;
    s1 = dly[0];
    s2 = dly[1];
    for (blk = 0; blk < nblk; blk++) {
        hdr = (((*(Sint16 *)in) >> 8) & 0xff) | (((*(Sint16 *)in) << 8) & 0xff00);
        if (hdr & 0x8000)
            return blk;
        in += 2;
        scale = (hdr & 0x1fff) + 1;
        for (j = 0; j < 32; j += 2) {
            d = code = *in++;
            d >>= 4;
            x = scale * d + ((k0 * s1 + k1 * s2) >> 12);
            if (x > 32767)
                *obuf = 32767;
            else if (x < -32768)
                *obuf = -32768;
            else
                *obuf = x;
            s2 = s1;
            s1 = *obuf++;
            p = code & 15;
            d = k_adx_adpcm_steps[p];
            x = ((k0 * s1 + k1 * s2) >> 12) + scale * d;
            if (x > 32767)
                *obuf = 32767;
            else if (x < -32768)
                *obuf = -32768;
            else
                *obuf = x;
            s2 = s1;
            s1 = *obuf++;
        }
    }
    dly[0] = s1;
    dly[1] = s2;
    return nblk;
}
