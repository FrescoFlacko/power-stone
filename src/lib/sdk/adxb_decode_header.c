/* @unit 0c113e3c-0c114320 @fill 00 -cpu=sh3 -extra=a=400 */
typedef struct {
    short state;
    short format;
    int reserved4;
    int predictor;
    signed char header_type;
    signed char bits;
    signed char channels;
    signed char block_size;
    int field16;
    int rate;
    int samples;
    short coefficient;
    short reserved30;
    int loop_enabled;
    union {
        int start;
        struct {
            short low;
            short high;
        } halves;
    } loop;
    int loop_field40;
    int loop_field44;
    int loop_field48;
    int loop_field52;
    int reserved56;
    int field60;
    int field64;
    int field68;
    short field72;
    short field74;
    unsigned char work[12];
    int active_channels;
    int active_block_size;
    int active16;
    int active60;
    int active64;
    int active68;
    int reserved112[3];
    short active72;
    short active74;
    void *write_data;
    int reserved132[5];
    int field152;
    int offset;
    int reserved160[2];
    int type;
} AdxBufferHeader;

extern unsigned int *k_adx_wav_magic_ptr;
extern char k_txt_spsd[];

extern void *memset(void *, int, unsigned int);
extern int umemcmp(const void *, const void *, int);
extern int snd_stream_get_header(void *, int *);
extern int snd_stream_header_get_param(int, int, int);
extern int ADX_DecodeInfo(char *, int, short *, signed char *, signed char *, signed char *,
                          signed char *, int *, int *, int *);
extern int ADX_DecodeInfoExADPCM2(char *, int, short *);
extern void ADXPD_SetCoef(int, int, int);
extern int ADX_DecodeInfoExLoop(char *, int, int *, int *, short *, int *, int *, int *, int *);

int ADX_DecodeInfoWav(char *header, unsigned int size, short *offset, signed char *encoding,
                      signed char *bits, signed char *block, signed char *channels, int *rate,
                      int *samples, int *scale)
{
    int i;
    char *fmt;
    unsigned int *p;
    unsigned int bytes;

    fmt = header + 20;
    p = (unsigned int *)header;
    for (i = 0; i < (int)(size >> 2); i++) {
        if (p[i] == *k_adx_wav_magic_ptr) {
            break;
        }
    }
    if (i == (int)(size >> 2)) {
        return -1;
    }
    bytes = *(unsigned int *)((char *)p + ((i + 1) << 2));
    *offset = (i + 2) * 4;
    *encoding = -1;
    *rate = *(int *)(fmt + 4);
    *channels = *(short *)(fmt + 2);
    *bits = *(short *)(fmt + 14);
    *block = *(short *)(fmt + 12);
    *samples = (int)bytes / *block;
    *scale = 1;
    if (*bits == 4) {
        *block = *channels * 2;
        *scale = 4;
        *samples = (bytes >> 1) / (unsigned int)(int)*channels;
    }
    return 0;
}

int ADXB_DecodeHeaderWav(AdxBufferHeader *adxb, char *ibuf, int ibuflen)
{
    short hdrsize;
    int status;

    adxb->format = 1;
    status = ADX_DecodeInfoWav(ibuf, ibuflen, &hdrsize, &adxb->header_type, &adxb->bits,
                               &adxb->block_size, &adxb->channels, &adxb->rate, &adxb->samples,
                               &adxb->field16);
    if (status < 0) {
        return 0;
    }
    adxb->coefficient = 0;
    adxb->field74 = 0;
    adxb->field72 = 0;
    adxb->loop.halves.high = 0;
    adxb->loop.halves.low = 0;
    adxb->loop_field52 = 0;
    adxb->loop_field48 = 0;
    adxb->loop_field44 = 0;
    adxb->loop_field40 = 0;
    adxb->loop_enabled = 0;
    adxb->active_channels = adxb->channels;
    adxb->active_block_size = adxb->block_size;
    adxb->active16 = adxb->field16;
    adxb->active60 = adxb->field60;
    adxb->active64 = adxb->field64;
    adxb->active68 = adxb->field68;
    *(short *)((char *)adxb + 124) = adxb->field72;
    adxb->active74 = adxb->field74;
    adxb->write_data = adxb->work;
    adxb->offset = 0;
    adxb->field152 = 0;
    adxb->type = 1;
    memset(adxb->work, 0, 4);
    return hdrsize;
}

int ADX_DecodeInfoSpsd(void *ibuf, int ibuflen, short *offset, signed char *encoding,
                       signed char *bits, signed char *block, signed char *channels, int *rate,
                       int *samples, int *scale)
{
    int hdrsize;
    int h;

    h = snd_stream_get_header(ibuf, &hdrsize);
    *offset = hdrsize;
    *channels = snd_stream_header_get_param(h, 4, 0);
    *rate = snd_stream_header_get_param(h, 0, 0);
    *bits = snd_stream_header_get_param(h, 1, 0);
    switch (*bits) {
    case 16:
        *block = *channels * 2;
        *scale = 1;
        *samples = snd_stream_header_get_param(h, 2, 0);
        break;
    case 8:
        *block = *channels;
        *scale = 1;
        *samples = snd_stream_header_get_param(h, 2, 0);
        break;
    case 4:
        *block = *channels;
        *scale = 2;
        *samples = snd_stream_header_get_param(h, 2, 0);
        break;
    }
    *block = 2;
    *scale = 1;
    *samples = snd_stream_header_get_param(h, 3, 0) / 2;
    *encoding = -1;
    return 0;
}

int ADXB_DecodeHeaderSpsd(AdxBufferHeader *adxb, void *ibuf, int ibuflen)
{
    short hdrsize;
    int status;

    adxb->format = 1;
    status = ADX_DecodeInfoSpsd(ibuf, ibuflen, &hdrsize, &adxb->header_type, &adxb->bits,
                                &adxb->block_size, &adxb->channels, &adxb->rate, &adxb->samples,
                                &adxb->field16);
    if (status < 0) {
        return 0;
    }
    adxb->coefficient = 0;
    adxb->field74 = 0;
    adxb->field72 = 0;
    adxb->loop.halves.high = 0;
    adxb->loop.halves.low = 0;
    adxb->loop_field52 = 0;
    adxb->loop_field48 = 0;
    adxb->loop_field44 = 0;
    adxb->loop_field40 = 0;
    adxb->loop_enabled = 0;
    adxb->active_channels = adxb->channels;
    adxb->active_block_size = adxb->block_size;
    adxb->active16 = adxb->field16;
    adxb->active60 = adxb->field60;
    adxb->active64 = adxb->field64;
    adxb->active68 = adxb->field68;
    *(short *)((char *)adxb + 124) = adxb->field72;
    adxb->active74 = adxb->field74;
    adxb->write_data = adxb->work;
    adxb->offset = 0;
    adxb->field152 = 0;
    adxb->type = 2;
    memset(adxb->work, 0, 4);
    return hdrsize;
}

int ADXB_DecodeHeaderAdx(AdxBufferHeader *adxb, char *ibuf, int ibuflen)
{
    short hdrsize;
    int status;

    adxb->format = 1;
    status =
        ADX_DecodeInfo(ibuf, ibuflen, &hdrsize, &adxb->header_type, &adxb->bits, &adxb->block_size,
                       &adxb->channels, &adxb->rate, &adxb->samples, &adxb->field16);
    if (status < 0) {
        return 0;
    }
    status = ADX_DecodeInfoExADPCM2(ibuf, ibuflen, &adxb->coefficient);
    if (status < 0) {
        return 0;
    }
    ADXPD_SetCoef(adxb->predictor, adxb->rate, adxb->coefficient);
    ADX_DecodeInfoExLoop(ibuf, ibuflen, &adxb->loop_enabled, &adxb->loop.start,
                         &adxb->loop.halves.high, &adxb->loop_field40, &adxb->loop_field44,
                         &adxb->loop_field48, &adxb->loop_field52);
    adxb->active_channels = adxb->channels;
    adxb->active_block_size = adxb->block_size;
    adxb->active16 = adxb->field16;
    adxb->active60 = adxb->field60;
    adxb->active64 = adxb->field64;
    adxb->active68 = adxb->field68;
    *(short *)((char *)adxb + 124) = adxb->field72;
    adxb->active74 = adxb->field74;
    adxb->write_data = adxb->work;
    adxb->offset = 0;
    adxb->type = 0;
    memset(adxb->work, 0, 4);
    return hdrsize;
}

int ADXB_DecodeHeader(AdxBufferHeader *adxb, register void *ibuf, register int ibuflen)
{
    int tag = *(unsigned short *)ibuf;
    tag = (unsigned char)(tag >> 8) | ((tag << 8) & 0xff00);
    if ((unsigned short)tag == 0x8000) {
        return ADXB_DecodeHeaderAdx(adxb, (char *)ibuf, ibuflen);
    } else if (umemcmp(ibuf, k_txt_spsd, 4) == 0) {
        return ADXB_DecodeHeaderSpsd(adxb, ibuf, ibuflen);
    } else {
        return ADXB_DecodeHeaderWav(adxb, (char *)ibuf, ibuflen);
    }
}
