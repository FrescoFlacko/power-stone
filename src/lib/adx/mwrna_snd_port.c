/* @unit 0c114aec-0c115234 @fill 00 @shc 5.0r10 -extra=a=400 -cpu=sh3 */
/* CRI middleware sound port (mwRna) over the stream driver. */
typedef struct {
    int used;
    char *data;
} ShdSlot;

typedef struct {
    char used;
    char play;
    short port;
    int maxnch;
    int nch;
    int active;
    ShdSlot *shd;
} RnaPort;

extern RnaPort g_mw_rna_snd_ports[8];
extern char g_mw_rna_snd_header_data[8][256];
extern ShdSlot g_mw_rna_snd_header_slots[8];
extern char k_mw_rna_octaves[];
extern char k_err_e1221_illigal_parameter_nch_in[];
extern char k_err_e1222_not_enough_instance[];
extern char k_err_e1223_nlsndstreamopen_return[];
extern char k_err_e1224_cannot_create_shdhn_in[];
extern char k_err_e1225_cannot_get_header[];

extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern void mwRnaErrCallFunc(char *);
extern short snd_stream_alloc(short);
extern void snd_stream_free(short);
extern void snd_stream_stop(short);
extern void snd_stream_header_init(char *);
extern void *snd_stream_get_header(void *, int *);
extern void snd_stream_upload_header(short, char *);
extern void snd_stream_start(short);
extern int snd_stream_get_freq(short);
extern int snd_stream_get_bits(short);
extern int snd_stream_get_play_pos(short);
extern int snd_stream_get_buffer(short, short, int *);
extern void snd_stream_header_set_volume(char *, short, short);
extern void snd_stream_cmd_volume(short, short, short);
extern void snd_stream_header_set_direct_level(char *, short);
extern void snd_stream_header_set_fx(char *, short, short);
extern void snd_stream_cmd_fx(short, short, short);
extern void snd_stream_header_set_pan(char *, short, short);
extern void snd_stream_cmd_pan(short, short, short);
extern void snd_stream_cmd_pitch_coarse(short, short);
extern void snd_stream_cmd_pitch_fine(short, short);
extern void snd_stream_header_set_channels(char *, short);
extern void snd_stream_cmd_filter(short, short, short);
extern void snd_stream_header_set_pitch(char *, short, short);
extern void snd_stream_header_set_format(char *, short);
extern int snd_stream_header_get_param(char *, int, int);

void mw_rna_snd_header_free(ShdSlot *slot);
int mw_rna_snd_set_volume(RnaPort *p, int vol);
int mw_rna_snd_set_freq(RnaPort *p, int freq);
int mw_rna_snd_set_bits(RnaPort *p, int bits);
int mw_rna_snd_get_header_param(RnaPort *p, int id, char val);

void mw_rna_snd_init(void)
{
    memset(g_mw_rna_snd_header_data, 0, sizeof(g_mw_rna_snd_header_data));
    memset(g_mw_rna_snd_header_slots, 0, sizeof(g_mw_rna_snd_header_slots));
    memset(g_mw_rna_snd_ports, 0, sizeof(g_mw_rna_snd_ports));
}

ShdSlot *mw_rna_snd_header_alloc(short port)
{
    int i;
    ShdSlot *slot;

    if (port < 0)
        return 0;
    slot = 0;
    for (i = 0; i < 8; i++) {
        if (g_mw_rna_snd_header_slots[i].used == 0) {
            slot = &g_mw_rna_snd_header_slots[i];
            slot->data = g_mw_rna_snd_header_data[i];
            slot->used = 1;
            break;
        }
    }
    return slot;
}

void mw_rna_snd_header_free(ShdSlot *slot)
{
    if (slot) {
        memset(slot->data, 0, 256);
        memset(slot, 0, sizeof(*slot));
        slot->used = 0;
    }
}

RnaPort *mw_rna_snd_port_find_free(void)
{
    int i;
    RnaPort *p;

    p = 0;
    for (i = 0; i < 8; i++) {
        if (g_mw_rna_snd_ports[(unsigned char)i].used == 0) {
            p = &g_mw_rna_snd_ports[(unsigned char)i];
            break;
        }
    }
    return p;
}

RnaPort *mw_rna_snd_create(int nch)
{
    RnaPort *p;

    if (nch < 1 || nch > 2) {
        mwRnaErrCallFunc(k_err_e1221_illigal_parameter_nch_in);
        return 0;
    }
    p = mw_rna_snd_port_find_free();
    if (p == 0) {
        mwRnaErrCallFunc(k_err_e1222_not_enough_instance);
        return 0;
    }
    p->port = snd_stream_alloc(nch);
    if (p->port < 0 || p->port > 7) {
        mwRnaErrCallFunc(k_err_e1223_nlsndstreamopen_return);
        return 0;
    }
    p->shd = mw_rna_snd_header_alloc(p->port);
    if (p->shd == 0) {
        mwRnaErrCallFunc(k_err_e1224_cannot_create_shdhn_in);
        snd_stream_free(p->port);
        return 0;
    }
    snd_stream_header_init(p->shd->data);
    mw_rna_snd_set_volume(p, 0);
    p->play = 0;
    p->active = 0;
    p->nch = nch;
    p->maxnch = nch;
    p->used = 1;
    return p;
}

int mw_rna_snd_destroy(RnaPort *p)
{
    if (p == 0)
        return 0x07000102;
    if (p->active)
        snd_stream_stop(p->port);
    snd_stream_free(p->port);
    mw_rna_snd_header_free(p->shd);
    p->maxnch = 0;
    p->nch = 0;
    memset(p, 0, sizeof(*p));
    p->used = 0;
    return 0;
}

void mw_rna_snd_set_header(RnaPort *p, void *data, int *size)
{
    void *h;

    if (data == 0) {
        p->play = 0;
    } else {
        h = snd_stream_get_header(data, size);
        if (h == 0)
            mwRnaErrCallFunc(k_err_e1225_cannot_get_header);
        memcpy(p->shd->data, h, *size);
        snd_stream_upload_header(p->port, p->shd->data);
        p->play = 1;
    }
}

int mw_rna_snd_start(RnaPort *p, int bits, int freq)
{
    int i;

    if (p->play == 0) {
        mw_rna_snd_set_freq(p, freq);
        mw_rna_snd_set_bits(p, bits);
        for (i = 0; i < 10000; i++)
            ;
    }
    snd_stream_upload_header(p->port, p->shd->data);
    snd_stream_start(p->port);
    p->active = 1;
    return 0;
}

int mw_rna_snd_stop(RnaPort *p)
{
    snd_stream_stop(p->port);
    p->active = 0;
    return 0;
}

int mw_rna_snd_stop_all(void)
{
    int i;
    RnaPort *p;

    for (i = 0; i < 8; i++) {
        p = &g_mw_rna_snd_ports[(unsigned char)i];
        if (p->used == 1)
            mw_rna_snd_stop(p);
    }
    return 0;
}

int mw_rna_snd_get_freq(RnaPort *p, int *out)
{
    *out = snd_stream_get_freq(p->port);
    return 0;
}

int mw_rna_snd_get_bits(RnaPort *p, int *out)
{
    *out = snd_stream_get_bits(p->port);
    return 0;
}

int mw_rna_snd_get_volume(RnaPort *p, int *out)
{
    *out = mw_rna_snd_get_header_param(p, 5, 0);
    return 0;
}

int mw_rna_snd_get_pan(RnaPort *p, char ch, int *out)
{
    *out = mw_rna_snd_get_header_param(p, 6, ch);
    return 0;
}

int mw_rna_snd_get_fx(RnaPort *p, int *a, int *b)
{
    *a = mw_rna_snd_get_header_param(p, 7, 0);
    *b = mw_rna_snd_get_header_param(p, 8, 0);
    return 0;
}

int mw_rna_snd_get_filter(RnaPort *p, int *a, int *b)
{
    *a = mw_rna_snd_get_header_param(p, 9, 0);
    *b = mw_rna_snd_get_header_param(p, 10, 0);
    return 0;
}

int mw_rna_snd_get_play_pos(RnaPort *p, char ch, int *out)
{
    *out = snd_stream_get_play_pos(p->port);
    return 0;
}

int mw_rna_snd_set_volume(RnaPort *p, int vol)
{
    int v;

    if (vol >= 255) {
        v = 0;
    } else if (vol <= 0) {
        v = 127;
    } else {
        v = 127 - vol * 20 / 10;
        if (v > 127)
            v = 127;
        else if (v < 0)
            v = 0;
    }
    if (p->active == 0) {
        snd_stream_header_set_volume(p->shd->data, 0, v);
        snd_stream_header_set_volume(p->shd->data, 1, v);
    } else {
        snd_stream_cmd_volume(p->port, 0, v);
        snd_stream_cmd_volume(p->port, 1, v);
    }
    return 0;
}

int mw_rna_snd_set_direct_level(RnaPort *p, char v)
{
    snd_stream_header_set_direct_level(p->shd->data, v);
    return 0;
}

int mw_rna_snd_set_fx(RnaPort *p, char ch, char v)
{
    if (p->active == 0)
        snd_stream_header_set_fx(p->shd->data, ch, v);
    else
        snd_stream_cmd_fx(p->port, ch, v);
    return 0;
}

int mw_rna_snd_set_pan(RnaPort *p, char ch, int pan)
{
    int v;

    if (pan < 0)
        v = -pan | 16;
    else
        v = pan;
    if (p->active == 0)
        snd_stream_header_set_pan(p->shd->data, ch, v);
    else
        snd_stream_cmd_pan(p->port, ch, v);
    return 0;
}

int mw_rna_snd_set_pitch(RnaPort *p, short a, short b)
{
    int x, y;

    if (a <= -100)
        x = -64;
    else if (a >= 100)
        x = 63;
    else
        x = a * 64 / 100;
    if (b <= -100)
        y = -64;
    else if (b >= 100)
        y = 63;
    else
        y = b * 64 / 100;
    snd_stream_cmd_pitch_coarse(p->port, x);
    snd_stream_cmd_pitch_fine(p->port, y);
    return 0;
}

int mw_rna_snd_set_num_chan(RnaPort *p, char nch)
{
    p->nch = nch;
    snd_stream_header_set_channels(p->shd->data, nch);
    return 0;
}

int mw_rna_snd_set_filter(RnaPort *p, short a, short b)
{
    if (a <= 0)
        a = 0;
    else if (a >= 127)
        a = 127;
    if (b <= 0)
        b = 0;
    else if (b >= 31)
        b = 31;
    snd_stream_cmd_filter(p->port, a, b);
    return 0;
}

int mw_rna_snd_set_start_pos_stub(void)
{
    return 0;
}

int mw_rna_snd_set_freq(RnaPort *p, int freq)
{
    int oct, base, fns;

    oct = k_mw_rna_octaves[44100 / (freq + 1)];
    base = 44100 >> oct;
    freq = (freq - base) * 1024;
    fns = freq / base;
    snd_stream_header_set_pitch(p->shd->data, -oct & 15, fns & 1023);
    return 0;
}

int mw_rna_snd_set_bits(RnaPort *p, int bits)
{
    snd_stream_header_set_format(p->shd->data, bits);
    return 0;
}

int mw_rna_snd_get_header_param(RnaPort *p, int id, char val)
{
    return snd_stream_header_get_param(p->shd->data, id, val);
}

int mw_rna_snd_header_get_param(char *p, int id, char val)
{
    return snd_stream_header_get_param(p, id, val);
}

int mw_rna_snd_return_zero(void)
{
    return 0;
}

int mw_rna_snd_copy_to_buffer(void *a, void *b, void *dst, void *src, unsigned int size)
{
    register unsigned int *d = dst;
    unsigned int *s = src;
    unsigned int *end = s + size / 4;

    while (s < end) {
        *d++ = *s++;
    }
    return 0;
}

int mw_rna_snd_get_copy_stat(void *a, void *b, int *out)
{
    *out = 1;
    return 0;
}

int mw_rna_snd_get_buffer(RnaPort *p, char ch, int *addr, int *size)
{
    int n;

    *addr = snd_stream_get_buffer(p->port, ch, &n);
    *size = n;
    return 0;
}
