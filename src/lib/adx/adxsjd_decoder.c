/* @unit 0c105d18-0c1063e4 @fill 00 @shc 5.0r10 -extra=a=400 -cpu=sh3 */
/* ADX stream decoders, each from an input joint into a joint for each channel.
   The structure follows the Sonic Adventure decompilation's adx_sjd.c, checked
   against this ROM. */
typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef int Sint32;
typedef unsigned int Uint32;
#ifndef NULL
#define NULL 0
#endif

/* a chunk of a stream joint, and the joint with its function table */
typedef struct {
    char *data;
    Sint32 len;
} SJCK;
typedef struct {
    struct SjVtbl *vtbl;
} SJ_OBJ;
typedef SJ_OBJ *SJ;
typedef struct SjVtbl {
    void (*iunknown[3])();
    void (*Destroy)(SJ sj);
    void *(*GetUuid)(SJ sj);
    void (*Reset)(SJ sj);
    void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
    void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
    void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
    Sint32 (*GetNumData)(SJ sj, Sint32 id);
} SjVtbl;
#define SJ_LIN_FREE 0
#define SJ_LIN_DATA 1
struct Sjd;

#define ADXB_FORMAT_ADX 0
#define ADXB_FORMAT_SPSD 2
#define ADXB_STAT_STOP 0
#define ADXB_STAT_END 3
#define ADXSJD_STAT_STOP 0
#define ADXSJD_STAT_DECINFO 1
#define ADXSJD_STAT_DECODE 2
#define ADXSJD_STAT_DECEND 3
typedef struct adxb_obj *ADXB;
typedef Sint16 *(*ADXB_GETWR)(void *obj, Sint32 *wpos, Sint32 *nroom, Sint32 *nleft);
extern void *memset(void *dst, int value, unsigned int size);
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void SJ_SplitChunk(SJCK *ck, Sint32 nbyte, SJCK *ck1, SJCK *ck2);
extern char *SJRBF_GetBufPtr(SJ sj);
extern Sint32 SJRBF_GetBufSize(SJ sj);
extern Sint32 SJRBF_GetXtrSize(SJ sj);
extern void ADXB_Init(void);
extern ADXB ADXB_Create(Sint32 maxnch, Sint16 *buf, Sint32 size, Sint32 dist);
extern void ADXB_Destroy(ADXB adxb);
extern Sint32 ADXB_DecodeHeader(ADXB adxb, Sint8 *hdr, Sint32 size);
extern void ADXB_EntryGetWrFunc(ADXB adxb, ADXB_GETWR func, void *obj);
extern Sint16 *ADXB_GetPcmBuf(ADXB adxb);
extern void ADXB_EntryData(ADXB adxb, Sint8 *ibuf, Sint32 ibuflen);
extern void ADXB_Start(ADXB adxb);
extern void ADXB_Stop(ADXB adxb);
extern void ADXB_Reset(ADXB adxb);
extern void ADXB_ExecHndl(ADXB adxb);
extern Sint32 ADXB_GetFormat(ADXB adxb);
extern Sint32 ADXB_GetSfreq(ADXB adxb);
extern Sint32 ADXB_GetNumChan(ADXB adxb);
extern Sint32 ADXB_GetOutBps(ADXB adxb);
extern Sint32 ADXB_GetBlkSmpl(ADXB adxb);
extern Sint32 ADXB_GetBlkLen(ADXB adxb);
extern Sint32 ADXB_GetTotalNumSmpl(ADXB adxb);
extern Sint32 ADXB_GetCof(ADXB adxb);
extern Sint32 ADXB_GetLpInsNsmpl(ADXB adxb);
extern Sint32 ADXB_GetNumLoop(ADXB adxb);
extern Sint32 ADXB_GetLpStartPos(ADXB adxb);
extern Sint32 ADXB_GetStat(ADXB adxb);
extern Sint32 ADXB_GetDecDtLen(ADXB adxb);
extern Sint32 ADXB_GetDecNumSmpl(ADXB adxb);
Sint32 ADXSJD_GetBlkSmpl(struct Sjd *sjd);
Sint32 ADXSJD_GetTotalNumSmpl(struct Sjd *sjd);
#define ADXSJD_MAX_OBJ 8
#define ADXSJD_MAX_NCH 2

#define ADXSJD_MAX_HDLEN 0x1000

#define ADXSJD_MIN_HDLEN 16

#define ADXSJD_SPSD_LEN 64

#define ADXSJD_MAX_OUTLEN 0x4000

#define ADXSJD_END_MARK 0x8001

#define ADXSJD_NO_LIMIT 0x7fffffff

#define ADXSJD_NO_TRAP_LP 0x1fffffff

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define ADX_SWAP16(x) ((((x) >> 8) & 0xff) | (((x) << 8) & 0xff00))

typedef struct Sjd {
    Sint8 used;
    Sint8 stat;
    Sint8 maxnch;
    struct adxb_obj *adxb;
    SJ sji;
    SJ sjo[ADXSJD_MAX_NCH];
    SJCK ick; 
    SJCK ock[ADXSJD_MAX_NCH]; 
    Sint32 decnsmpl; 
    Sint32 decdtlen; 
    Sint32 decpos; 
    Sint32 maxdecsmpl; 
    
    Sint32 trapnsmpl;
    Sint32 trapcnt;
    Sint32 trapdtlen;
    void (*trapfunc)(void *obj);
    void *trapobj;
    char spsd[ADXSJD_SPSD_LEN]; 
} ADXSJD_OBJ;

typedef ADXSJD_OBJ *ADXSJD;

extern ADXSJD_OBJ g_adxsjd_objs[ADXSJD_MAX_OBJ];

Sint16 *adxsjd_get_wr(void *obj, Sint32 *wpos, Sint32 *nroom, Sint32 *nleft);

void ADXSJD_Init(void)
{
    ADXB_Init();
    memset(g_adxsjd_objs, 0, sizeof(g_adxsjd_objs));
}

void ADXSJD_Finish(void)
{
    memset(g_adxsjd_objs, 0, sizeof(g_adxsjd_objs));
}

void adxsjd_clear(ADXSJD sjd)
{
    sjd->decnsmpl = 0;
    sjd->decdtlen = 0;
    sjd->decpos = 0;
    sjd->maxdecsmpl = ADXSJD_NO_LIMIT;
    sjd->trapnsmpl = -1;
    sjd->trapcnt = 0;
    sjd->trapdtlen = 0;
}

ADXSJD ADXSJD_Create(SJ sji, Sint32 maxnch, SJ *sjo)
{
    ADXSJD sjd;
    SJ sj;
    Sint32 i;
    Sint16 *buf;
    Sint32 bsize;
    
    Sint32 dist;

    sj = sjo[0];
    for (i = 0; i < ADXSJD_MAX_OBJ; i++) {
        if (g_adxsjd_objs[i].used == 0) {
            break;
        }
    }
    if (i == ADXSJD_MAX_OBJ) {
        return NULL;
    }
    sjd = &g_adxsjd_objs[i];
    buf = (Sint16 *)SJRBF_GetBufPtr(sj);
    bsize = SJRBF_GetBufSize(sj) / sizeof(Sint16);
    dist = bsize + (SJRBF_GetXtrSize(sj) / sizeof(Sint16));
    sjd->adxb = ADXB_Create(maxnch, buf, bsize, dist);
    
    ADXB_EntryGetWrFunc(sjd->adxb, adxsjd_get_wr, sjd);
    if (sjd->adxb == NULL) {
        return NULL;
    }
    sjd->sji = sji;
    sjd->maxnch = maxnch;
    for (i = 0; i < maxnch; i++) {
        sjd->sjo[i] = sjo[i];
    }
    sjd->stat = ADXSJD_STAT_STOP;
    adxsjd_clear(sjd);
    sjd->trapfunc = NULL;
    sjd->trapobj = NULL;
    sjd->used = 1;
    return sjd;
}

void ADXSJD_Destroy(ADXSJD sjd)
{
    if (sjd != NULL) {
        if (sjd->adxb != NULL) {
            ADXB_Destroy(sjd->adxb);
        }

        memset(sjd, 0, sizeof(ADXSJD));
    }
}

Sint32 ADXSJD_GetStat(ADXSJD sjd)
{
    return sjd->stat;
}

void ADXSJD_SetInSj(ADXSJD sjd, SJ sji)
{
    sjd->sji = sji;
}

void ADXSJD_SetOutSj(ADXSJD sjd, Sint32 ch, SJ sjo)
{
    sjd->sjo[ch] = sjo;
}

void ADXSJD_SetMaxDecSmpl(ADXSJD sjd, Sint32 nsmpl)
{
    sjd->maxdecsmpl = nsmpl;
}

void ADXSJD_Start(ADXSJD sjd)
{
    adxsjd_clear(sjd);
    sjd->stat = ADXSJD_STAT_DECINFO;
}

void ADXSJD_Stop(ADXSJD sjd)
{
    ADXB_Stop(sjd->adxb);
    sjd->stat = ADXSJD_STAT_STOP;
}

void adxsjd_decode_prep(ADXSJD sjd)
{
    ADXB adxb;
    SJ sji;
    SJCK ck1;
    SJCK ck2;
    Sint32 hdlen;

    adxb = sjd->adxb;
    sji = sjd->sji;
    sji->vtbl->GetChunk(sji, SJ_LIN_DATA, ADXSJD_MAX_HDLEN, &ck1);
    if (ck1.len < ADXSJD_MIN_HDLEN) {
        sji->vtbl->UngetChunk(sji, SJ_LIN_DATA, &ck1);
        return;
    }
    hdlen = ADXB_DecodeHeader(adxb, (Sint8 *)ck1.data, ck1.len);
    if (hdlen == 0 || hdlen > ck1.len) {
        sji->vtbl->UngetChunk(sji, SJ_LIN_DATA, &ck1);
        return;
    }
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_SPSD) {
        memcpy(sjd->spsd, ck1.data, MIN(ck1.len, ADXSJD_SPSD_LEN));
    }
    SJ_SplitChunk(&ck1, hdlen, &ck1, &ck2);
    sji->vtbl->PutChunk(sji, SJ_LIN_FREE, &ck1);
    sji->vtbl->UngetChunk(sji, SJ_LIN_DATA, &ck2);
    sjd->stat = ADXSJD_STAT_DECODE;
}

Sint16 *adxsjd_get_wr(void *obj, Sint32 *wpos, Sint32 *nroom, Sint32 *nleft)
{
    ADXSJD sjd = obj;
    SJ sjo;
    char *buf;
    Sint32 i;
    Sint32 n;

    sjo = sjd->sjo[0];
    for (i = 0; i < ADXB_GetNumChan(sjd->adxb); i++) {
        sjd->sjo[i]->vtbl->GetChunk(sjd->sjo[i], SJ_LIN_FREE, ADXSJD_MAX_OUTLEN,
                                    &sjd->ock[i]);
    }
    buf = SJRBF_GetBufPtr(sjo);
    *wpos = (Uint32)(sjd->ock[0].data - buf) / sizeof(Sint16);
    n = sjd->ock[0].len / sizeof(Sint16);
    *nroom = MIN(n, sjd->maxdecsmpl);
    if (sjd->trapnsmpl >= 0) {
        *nleft = sjd->trapnsmpl - sjd->trapcnt;
    } else {
        *nleft = ADXSJD_NO_TRAP_LP;
    }
    return ADXB_GetPcmBuf(sjd->adxb);
}

void adxsjd_decexec_start(ADXSJD sjd)
{
    ADXB adxb;
    SJ sji;
    Sint32 nsmpl;
    Sint32 n;
    Uint16 mark;

    adxb = sjd->adxb;
    sji = sjd->sji;
    sji->vtbl->GetChunk(sji, SJ_LIN_DATA, ADXSJD_NO_LIMIT, &sjd->ick);
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_ADX) {
        if (sjd->ick.len >= 2) {
            mark = ADX_SWAP16(*(Sint16 *)sjd->ick.data);
            if (mark == ADXSJD_END_MARK) {
                sjd->stat = ADXSJD_STAT_DECEND;
                sji->vtbl->UngetChunk(sji, SJ_LIN_DATA, &sjd->ick);
                return;
            }
        }
    }
    if (sjd->decpos >= ADXSJD_GetTotalNumSmpl(sjd)) {
        sjd->stat = ADXSJD_STAT_DECEND;
        sji->vtbl->UngetChunk(sji, SJ_LIN_DATA, &sjd->ick);
        return;
    }
    nsmpl = ADXSJD_GetBlkSmpl(sjd);
    n = sjd->sjo[0]->vtbl->GetNumData(sjd->sjo[0], SJ_LIN_FREE) /
        sizeof(Sint16);
    if (n < nsmpl) {
        sji->vtbl->UngetChunk(sji, SJ_LIN_DATA, &sjd->ick);
        return;
    }
    ADXB_EntryData(adxb, (Sint8 *)sjd->ick.data, sjd->ick.len);
    ADXB_Start(adxb);
}

void adxsjd_decexec_end(ADXSJD sjd)
{
    ADXB adxb;
    SJ sji;
    SJCK ck1;
    SJCK ck2;
    Sint32 total;
    Sint32 dtlen;
    Sint32 decn;
    Sint32 nsmpl;
    Sint32 i;

    adxb = sjd->adxb;
    sji = sjd->sji;
    total = ADXB_GetTotalNumSmpl(adxb);
    dtlen = ADXB_GetDecDtLen(adxb);
    decn = ADXB_GetDecNumSmpl(adxb);
    nsmpl = MIN(decn, total - sjd->decpos);
    SJ_SplitChunk(&sjd->ick, dtlen, &ck1, &ck2);
    sji->vtbl->PutChunk(sji, SJ_LIN_FREE, &ck1);
    sji->vtbl->UngetChunk(sji, SJ_LIN_DATA, &ck2);
    for (i = 0; i < ADXB_GetNumChan(sjd->adxb); i++) {
        SJ_SplitChunk(&sjd->ock[i], nsmpl * sizeof(Sint16), &ck1, &ck2);
        sjd->sjo[i]->vtbl->PutChunk(sjd->sjo[i], SJ_LIN_DATA, &ck1);
        sjd->sjo[i]->vtbl->UngetChunk(sjd->sjo[i], SJ_LIN_FREE, &ck2);
    }
    sjd->decnsmpl += nsmpl;
    sjd->decdtlen += dtlen;
    sjd->decpos += nsmpl;
    sjd->trapcnt += nsmpl;
    sjd->trapdtlen += dtlen;
    
    if (sjd->trapnsmpl >= 0) {
        if (sjd->trapcnt >= sjd->trapnsmpl && sjd->trapfunc != NULL) {
            sjd->trapfunc(sjd->trapobj);
        }
    }
    ADXB_Reset(adxb);
}

void adxsjd_decode_exec(ADXSJD sjd)
{
    ADXB adxb;

    adxb = sjd->adxb;
    if (ADXB_GetStat(adxb) == ADXB_STAT_STOP) {
        adxsjd_decexec_start(sjd);
    }
    ADXB_ExecHndl(adxb);
    if (ADXB_GetStat(adxb) == ADXB_STAT_END) {
        adxsjd_decexec_end(sjd);
    }
}

void ADXSJD_ExecHndl(ADXSJD sjd)
{
    if (sjd->stat == ADXSJD_STAT_DECINFO) {
        adxsjd_decode_prep(sjd);
    } else if (sjd->stat == ADXSJD_STAT_DECODE) {
        adxsjd_decode_exec(sjd);
    }
}

void ADXSJD_ExecServer(void)
{
    Sint32 i;

    for (i = 0; i < ADXSJD_MAX_OBJ; i++) {
        if (g_adxsjd_objs[i].used == 1) {
            ADXSJD_ExecHndl(&g_adxsjd_objs[i]);
        }
    }
}

Sint32 ADXSJD_GetDecDtLen(ADXSJD sjd)
{
    return sjd->decdtlen;
}

Sint32 ADXSJD_GetDecNumSmpl(ADXSJD sjd)
{
    return sjd->decnsmpl;
}

void ADXSJD_SetDecPos(ADXSJD sjd, Sint32 pos)
{
    sjd->decpos = pos;
}

Sint32 ADXSJD_GetDecPos(ADXSJD sjd)
{
    return sjd->decpos;
}

void ADXSJD_EntryTrapFunc(ADXSJD sjd, void (*func)(void *obj), void *obj)
{
    sjd->trapfunc = func;
    sjd->trapobj = obj;
}

void ADXSJD_SetTrapNumSmpl(ADXSJD sjd, Sint32 nsmpl)
{
    sjd->trapnsmpl = nsmpl;
}

Sint32 ADXSJD_GetTrapNumSmpl(ADXSJD sjd)
{
    return sjd->trapnsmpl;
}

void ADXSJD_SetTrapCnt(ADXSJD sjd, Sint32 cnt)
{
    sjd->trapcnt = cnt;
}

Sint32 ADXSJD_GetTrapCnt(ADXSJD sjd)
{
    return sjd->trapcnt;
}

void ADXSJD_SetTrapDtLen(ADXSJD sjd, Sint32 len)
{
    sjd->trapdtlen = len;
}

Sint32 ADXSJD_GetTrapDtLen(ADXSJD sjd)
{
    return sjd->trapdtlen;
}

Sint32 ADXSJD_GetFormat(ADXSJD sjd)
{
    return ADXB_GetFormat(sjd->adxb);
}

Sint32 ADXSJD_GetSfreq(ADXSJD sjd)
{
    return ADXB_GetSfreq(sjd->adxb);
}

Sint32 ADXSJD_GetNumChan(ADXSJD sjd)
{
    return ADXB_GetNumChan(sjd->adxb);
}

Sint32 ADXSJD_GetOutBps(ADXSJD sjd)
{
    return ADXB_GetOutBps(sjd->adxb);
}

Sint32 ADXSJD_GetBlkSmpl(ADXSJD sjd)
{
    return ADXB_GetBlkSmpl(sjd->adxb);
}

Sint32 ADXSJD_GetBlkLen(ADXSJD sjd)
{
    return ADXB_GetBlkLen(sjd->adxb);
}

Sint32 ADXSJD_GetTotalNumSmpl(ADXSJD sjd)
{
    return ADXB_GetTotalNumSmpl(sjd->adxb);
}

Sint32 ADXSJD_GetCof(ADXSJD sjd)
{
    return ADXB_GetCof(sjd->adxb);
}

Sint32 ADXSJD_GetNumLoop(ADXSJD sjd)
{
    return ADXB_GetNumLoop(sjd->adxb);
}

Sint32 ADXSJD_GetLpInsNsmpl(ADXSJD sjd)
{
    return ADXB_GetLpInsNsmpl(sjd->adxb);
}

Sint32 ADXSJD_GetLpStartPos(ADXSJD sjd)
{
    return ADXB_GetLpStartPos(sjd->adxb);
}

