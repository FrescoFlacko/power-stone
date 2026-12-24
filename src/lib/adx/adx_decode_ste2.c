/* @unit 0c115d7c-0c115fb8 @fill 00 @shc 5.0r10 -extra=a=400 -cpu=sh3 */
/* ADX stereo decoder, in integer arithmetic. The structure follows the Sonic
   Adventure decompilation's adx_dcd2.c, checked against this ROM. */
typedef signed char Sint8;
typedef short Sint16;
typedef int Sint32;

/* a block is a big-endian scale, then 32 4-bit codes, high code first */
#define BLOCK_CODES 32
#define SCALE_END 0x8000
#define SCALE_MASK 0x1fff
#define SAMPLE_MAX 32767
#define SAMPLE_MIN (-32768)

extern const int k_adx_adpcm_steps[16]; /* each 4-bit code as a signed step */

Sint32 ADX_DecodeSte2(Sint8 *ibuf, Sint32 nblk, Sint16 *obufl, Sint16 *delayl, Sint16 *obufr,
                      Sint16 *delayr, Sint16 k0, Sint16 k1)
{
    Sint8 *in = ibuf;
    int newer_l = delayl[0];
    int older_l = delayl[1];
    int newer_r = delayr[0];
    int older_r = delayr[1];
    int blk;
    int before_left;
    int before_right;
    int i;
    int j;
    int code;
    int x;
    int step;
    int gain_l;
    int gain_r;
    Sint16 scale;

    for (blk = 0, before_right = 1, before_left = 0; blk < nblk / 2;
         blk++, before_right += 2, before_left += 2) {
        scale = (Sint16)(((*(Sint16 *)in >> 8) & 0xff) | ((*(Sint16 *)in << 8) & ~0xff));
        if (scale & SCALE_END) {
            return before_left;
        }
        gain_l = (scale & SCALE_MASK) + 1;
        in += 2;
        for (i = 0; i < BLOCK_CODES; i += 2) {
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                delayl[0] = 0;
            }
            x = (code = *in++) >> 4;
            x = (gain_l * x) + (((k0 * newer_l) + (k1 * older_l)) >> 12);
            if (x > SAMPLE_MAX) {
                *obufl = SAMPLE_MAX;
            } else if (x < SAMPLE_MIN) {
                *obufl = SAMPLE_MIN;
            } else {
                *obufl = x;
            }
            older_l = newer_l;
            newer_l = *obufl++;
            step = k_adx_adpcm_steps[code & 15];
            x = (((k0 * newer_l) + (k1 * older_l)) >> 12) + (gain_l * step);
            if (x > SAMPLE_MAX) {
                *obufl = SAMPLE_MAX;
            } else if (x < SAMPLE_MIN) {
                *obufl = SAMPLE_MIN;
            } else {
                *obufl = x;
            }
            older_l = newer_l;
            newer_l = *obufl;
            obufl++;
        }
        scale = (Sint16)(((*(Sint16 *)in >> 8) & 0xff) | ((*(Sint16 *)in << 8) & ~0xff));
        if (scale & SCALE_END) {
            return before_right;
        }
        gain_r = (scale & SCALE_MASK) + 1;
        in += 2;
        for (j = 0; j < BLOCK_CODES; j += 2) {
            code = x = *in++;
            x >>= 4;
            x = (gain_r * x) + (((k0 * newer_r) + (k1 * older_r)) >> 12);
            if (x > SAMPLE_MAX) {
                *obufr = SAMPLE_MAX;
            } else if (x < SAMPLE_MIN) {
                *obufr = SAMPLE_MIN;
            } else {
                *obufr = x;
            }
            older_r = newer_r;
            newer_r = *obufr++;
            step = k_adx_adpcm_steps[code & 15];
            x = (((k0 * newer_r) + (k1 * older_r)) >> 12) + (gain_r * step);
            if (x > SAMPLE_MAX) {
                *obufr = SAMPLE_MAX;
            } else if (x < SAMPLE_MIN) {
                *obufr = SAMPLE_MIN;
            } else {
                *obufr = x;
            }
            older_r = newer_r;
            newer_r = *obufr++;
        }
    }
    delayl[0] = newer_l;
    delayl[1] = older_l;
    delayr[0] = newer_r;
    delayr[1] = older_r;
    return nblk;
}
