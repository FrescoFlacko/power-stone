/* @unit 0c1156c8-0c115880 @fill 00 @shc 5.0r10 -extra=a=400 -fpu=mixed */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned long Uint32;
typedef long Sint32;
typedef float Float;
extern float _builtin_sqrtf(float);
extern float acosf(float);
#define sqrt(x) _builtin_sqrtf(x)
#define cos(x) acosf(x)


#define ADX_MARK 0x8000
#define ADX_DTOFS_BASE 4

#define ADX_HDR_INFO_LEN 16

#define ADX_HDR_COF_LEN 18
#define ADX_HDR_LOOP_LEN 48

typedef struct {
    Uint16 mark;
    Sint16 dtofs;
    Sint8 enc;
    Sint8 blklen;
    Sint8 bps;
    Sint8 nch;
    Sint32 sfreq;
    Sint32 total;
    Uint16 cof;
    Sint8 ver;
    Sint8 rev;
    Sint16 ins_nsmpl;
    Sint16 nloop;
    Sint16 reserved;
    Sint16 type;
    Sint32 start_pos;
    Sint32 start_ofst;
    Sint32 end_pos;
    Sint32 end_ofst;
} ADX_HDR;
#define HDR(hdr) ((const ADX_HDR *)(hdr))

#define ADX_SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))
#define ADX_SWAP32(x)                                                          \
    ((Uint8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & 0xff0000) |    \
     ((x) << 24))

void ADX_GetCoefficient(Sint32 cutoff, Sint32 sfreq, Sint16 *k0, Sint16 *k1)
{
    Float a;
    Float b;
    Float c;

    a = sqrt(2.0F) - cos(6.283185307F * cutoff / sfreq);
    b = sqrt(2.0F) - 1.0F;
    c = (a - sqrt((a + b) * (a - b))) / b;
    *k0 = (Sint16)(c * 8192.0F);
    *k1 = (Sint16)(-(c * c * 4096.0F));
}

Sint32 ADX_DecodeInfo(const Sint8 *hdr, Sint32 hdrsize, Sint16 *dtofs,
                      Sint8 *enc, Sint8 *bps, Sint8 *blklen, Sint8 *nch,
                      Sint32 *sfreq, Sint32 *total, Sint32 *blksmpl)
{

    const Sint8 *data = hdr;
    Uint16 mark;
    Sint32 pos;

    if (hdrsize < ADX_HDR_INFO_LEN) {
        return -1;
    }
    mark = ADX_SWAP16(HDR(hdr)->mark);
    if (mark != ADX_MARK) {
        return -2;
    }
    *dtofs = ADX_SWAP16(HDR(data)->dtofs) + ADX_DTOFS_BASE;
    pos = ADX_DTOFS_BASE;
    *enc = data[pos++];
    *blklen = data[pos++];
    *bps = data[pos++];
    *nch = data[pos++];
    *sfreq = ADX_SWAP32(*(const Sint32 *)(data + pos));
    pos += 4;
    *total = ADX_SWAP32(*(const Sint32 *)(data + pos));
    *blksmpl = (*blklen - 2) * 8 / *bps;
    return 0;
}

