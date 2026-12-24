/* @unit 0c0f46d0-0c0f4e2c @fill 00 @shc 5.0r10 -extra=a=400 -fpu=mixed */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned long Uint32;
typedef long Sint32;
typedef float Float;
#define TRUE 1
#define FALSE 0
#define NULL 0
typedef struct {
    char *data;
    Sint32 len;
} SJCK;
typedef struct _sj_obj {
    struct _sj_vtbl *vtbl;
} SJ_OBJ;
typedef SJ_OBJ *SJ;
typedef struct _sj_vtbl {
    void (*QueryInterface)();
    void (*AddRef)();
    void (*Release)();
    void (*Destroy)(SJ sj);
    void *(*GetUuid)(SJ sj);
    void (*Reset)(SJ sj);
    void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
    void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
    void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
    Sint32 (*GetNumData)(SJ sj, Sint32 id);
} SJ_IF;
typedef struct _adxstm_obj *ADXSTM;
typedef struct _adxsjd_obj *ADXSJD;
typedef struct _adxrna_obj *ADXRNA;
typedef struct _adx_talk {
    Sint8 used;
    Sint8 stat;
    Sint8 pmode;
    Sint8 maxnch;
    ADXSJD sjd;
    ADXSTM stm;
    ADXRNA rna;
    SJ sjf;
    SJ sji;
    SJ sjo[2];
    char *ibuf;
    Sint32 ibuflen;
    Sint32 ibufxlen;
    Sint16 *obuf;
    Sint32 obufsize;
    Sint32 obufdist;
    Sint32 svrfreq;
    Sint16 maxsct;
    Sint16 minsct;
    Sint16 outvol;
    Sint16 outpan[2];
    Sint32 maxdecsmpl;
    Sint32 lpcnt;
    Sint32 lp_skiplen;
    Sint32 trp;
    Sint32 wpos;
    Sint32 mofst;
    Sint16 ercode;
    Sint32 edecpos;
    Sint16 edeccnt;
    Sint16 eshrtcnt;
    Sint8 lpflg;
    Sint8 autorcvr;
    Sint8 fltmode;
    Sint8 execflag;
    Sint8 pstwait_flag;
    Sint8 pstready_flag;
} ADX_TALK;
typedef ADX_TALK *ADXT;
#define ADXT_WORK_ALIGN 32
#define ADXT_MAX_OBJ 8
#define ADXT_OBUF_SIZE 8192
#define ADXT_OBUF_DIST 8224
#define ADXT_IBUF_XLEN 36
#define ADXSTM_SCT_SIZE 2048
#define ADXT_DEF_SVRFREQ 60
#define ADXT_PAN_AUTO (-128)
#define ADXT_RMODE_STOP 1
#define PREP_RDSCT 25
#define ADXT_MAX_DATASIZE 0x40000000
#define SWAP32(w) \
    ((((w) >> 24) & 0xff) | (((w) >> 8) & 0xff00) | (((w) << 8) & 0xff0000) | ((w) << 24))
#define ACX_COUNT 1
#define ACX_OFST(no) (((no) + 1) * 2)

extern ADX_TALK g_adxt_objs[ADXT_MAX_OBJ];
extern char k_err_e8101202_can_t_open_d_d_adxt[], k_err_e8101203_can_t_open_s_adxt[],
    k_err_e8101204_can_t_open_s_adxt[], k_err_e8101205_can_t_open_s_adxt[],
    k_err_e8101207_can_t_create_sj_adxt_a[], k_err_e8101207_can_t_create_sj_adxt_b[],
    k_err_e8101208_parameter_error_adxt[];
extern void *memset(void *s, int c, unsigned int n);
extern SJ SJRBF_Create(char *buf, Sint32 bsize, Sint32 xsize);
extern ADXSJD ADXSJD_Create(SJ sji, Sint32 maxnch, SJ *sjo);
extern ADXRNA thunk_ADXRNA_Create(SJ *sjo, Sint32 maxnch);
extern void ADXRNA_Destroy(ADXRNA rna);
extern void ADXSJD_Destroy(ADXSJD sjd);
extern void ADXSTM_Close(ADXSTM stm);
extern void ADXSJD_SetInSj(ADXSJD sjd, SJ sj);
extern void ADXSJD_Start(ADXSJD sjd);
extern void ADXSJD_Stop(ADXSJD sjd);
extern Sint32 ADXSTM_SetBufSize(ADXSTM stm, Sint32 bufsize, Sint32 rdsize);
extern void ADXSTM_SetEos(ADXSTM stm, Sint32 eos);
extern Sint32 ADXSTM_Start(ADXSTM stm);
extern void ADXSTM_Stop(ADXSTM stm);
extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern Sint32 ADXF_GetFileRange(Sint32 patid, Sint32 fid, Sint32 *ofst, Sint32 *fnsct);
extern ADXSTM ADXSTM_OpenRange(Sint32 fad, Sint32 nsct, SJ sj);
extern void ADXERR_CallErrFunc(const char *, ...);
extern Sint32 ADXSTM_GetFad(char *fname, Sint32 *fad);
extern Sint32 ADXSTM_GetFsizeSct(char *fname, Sint32 *nsct);
extern SJ SJMEM_Create(void *data, Sint32 len);
extern void ADXRNA_SetTransSw(ADXRNA rna, Sint32 sw);
extern void ADXRNA_SetPlaySw(ADXRNA rna, Sint32 sw);
extern void ADXRNA_GetTime(ADXRNA rna, Sint32 *ncount, Sint32 *tscale);
extern Sint32 ADXSJD_GetTotalNumSmpl(ADXSJD sjd);
extern Sint32 ADXSJD_GetSfreq(ADXSJD sjd);
extern Sint32 ADXSJD_GetOutBps(ADXSJD sjd);
extern void ADXRNA_SetOutPan(ADXRNA rna, Sint32 ch, Sint32 pan);
extern void ADXRNA_SetOutVol(ADXRNA rna, Sint32 vol);

void ADXT_Destroy(ADXT adxt);
void ADXT_Stop(ADXT adxt);

ADXT ADXT_Create(Sint32 maxnch, void *work, Sint32 worksize)
{
    ADXT adxt;
    char *buf;
    Sint32 size;
    Sint32 i;

    buf = (char *)(((Uint32)work + ADXT_WORK_ALIGN - 1) & ~(ADXT_WORK_ALIGN - 1));
    size = worksize - (buf - (char *)work);
    for (i = 0; i < ADXT_MAX_OBJ; i++) {
        if (g_adxt_objs[i].used == FALSE) {
            break;
        }
    }
    if (i == ADXT_MAX_OBJ) {
        return NULL;
    }
    adxt = &g_adxt_objs[i];
    memset(adxt, 0, sizeof(ADX_TALK));
    adxt->maxnch = maxnch;
    adxt->ibuf = buf + (ADXT_OBUF_DIST * maxnch * sizeof(Sint16));
    adxt->ibuflen = (size - (ADXT_OBUF_DIST * maxnch * sizeof(Sint16)) - ADXT_IBUF_XLEN) /
                    ADXSTM_SCT_SIZE * ADXSTM_SCT_SIZE;
    adxt->ibufxlen = ADXT_IBUF_XLEN;
    adxt->obuf = (Sint16 *)buf;
    adxt->obufsize = ADXT_OBUF_SIZE;
    adxt->obufdist = ADXT_OBUF_DIST;
    adxt->sji = adxt->sjf = SJRBF_Create(adxt->ibuf, adxt->ibuflen, adxt->ibufxlen);
    if (adxt->sji == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }
    for (i = 0; i < maxnch; i++) {
        adxt->sjo[i] = SJRBF_Create((char *)(adxt->obuf + (adxt->obufdist * i)),
                                    adxt->obufsize * sizeof(Sint16),
                                    (adxt->obufdist - adxt->obufsize) * sizeof(Sint16));
        if (adxt->sjo[i] == NULL) {
            ADXT_Destroy(adxt);
            return NULL;
        }
    }
    if ((adxt->sjd = ADXSJD_Create(adxt->sji, maxnch, adxt->sjo)) == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }
    if ((adxt->rna = thunk_ADXRNA_Create(adxt->sjo, maxnch)) == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }
    adxt->svrfreq = ADXT_DEF_SVRFREQ;
    adxt->maxsct = adxt->ibuflen / ADXSTM_SCT_SIZE;
    adxt->minsct = adxt->maxsct * 0.85f;
    adxt->outvol = 0;
    for (i = 0; i < maxnch; i++) {
        adxt->outpan[i] = ADXT_PAN_AUTO;
    }
    adxt->lpflg = TRUE;
    adxt->trp = 0;
    adxt->wpos = 0;
    adxt->mofst = 0;
    adxt->ercode = 0;
    adxt->edecpos = 0;
    adxt->edeccnt = 0;
    adxt->eshrtcnt = 0;
    adxt->autorcvr = ADXT_RMODE_STOP;
    adxt->used = TRUE;
    return adxt;
}

void ADXT_Destroy(ADXT adxt)
{
    Sint32 i;

    if (adxt == NULL) {
        return;
    }
    ADXT_Stop(adxt);
    if (adxt->rna != NULL) {
        ADXRNA_Destroy(adxt->rna);
    }
    if (adxt->sjd != NULL) {
        ADXSJD_Destroy(adxt->sjd);
    }
    if (adxt->stm != NULL) {
        ADXSTM_Close(adxt->stm);
    }
    if (adxt->sjf != NULL) {
        adxt->sjf->vtbl->Destroy(adxt->sjf);
    }
    for (i = 0; i < adxt->maxnch; i++) {
        if (adxt->sjo[i] != NULL) {
            adxt->sjo[i]->vtbl->Destroy(adxt->sjo[i]);
        }
    }
    memset(adxt, 0, sizeof(ADX_TALK));
    adxt->used = FALSE;
}

void adxt_start_sj(ADXT adxt, SJ sj)
{
    ADXSJD_SetInSj(adxt->sjd, sj);
    adxt->sji = sj;
    ADXSJD_Start(adxt->sjd);
    adxt->stat = 1;
    adxt->lpcnt = 0;
    adxt->pstready_flag = FALSE;
}

void adxt_start_stm(ADXT adxt)
{
    ADXSTM_SetBufSize(adxt->stm, adxt->minsct * ADXSTM_SCT_SIZE, adxt->maxsct * ADXSTM_SCT_SIZE);
    ADXSTM_SetEos(adxt->stm, PREP_RDSCT);
    ADXSTM_Start(adxt->stm);
    adxt_start_sj(adxt, adxt->sjf);
    adxt->pmode = 0;
}

void ADXT_StartAfs(ADXT adxt, Sint32 patid, Sint32 fid)
{
    Sint32 ofst, fnsct;
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    ADXF_GetFileRange(patid, fid, &ofst, &fnsct);
    if ((adxt->stm = ADXSTM_OpenRange(ofst, fnsct, adxt->sjf)) == NULL) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc(k_err_e8101202_can_t_open_d_d_adxt, patid, fid);
    } else {
        adxt_start_stm(adxt);
    }
    ADXCRS_Unlock();
}

void ADXT_StartFname(ADXT adxt, char *fname)
{
    Sint32 fad;
    Sint32 fsize;
    Sint32 ret;

    ADXT_Stop(adxt);
    ADXCRS_Lock();
    ret = ADXSTM_GetFad(fname, &fad);
    if (ret < 0) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc(k_err_e8101203_can_t_open_s_adxt, fname);
        return;
    }
    ret = ADXSTM_GetFsizeSct(fname, &fsize);
    if (ret < 0) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc(k_err_e8101204_can_t_open_s_adxt, fname);
        return;
    }
    if ((adxt->stm = ADXSTM_OpenRange(fad, fsize, adxt->sjf)) == NULL) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc(k_err_e8101205_can_t_open_s_adxt, fname);
    } else {
        adxt_start_stm(adxt);
    }
    ADXCRS_Unlock();
}

void ADXT_StartMem(ADXT adxt, void *adxdat)
{
    SJ sj;
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    sj = SJMEM_Create(adxdat, ADXT_MAX_DATASIZE);
    if (sj == NULL) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc(k_err_e8101207_can_t_create_sj_adxt_a);
    } else {
        adxt_start_sj(adxt, sj);
        adxt->pmode = 2;
    }
    ADXCRS_Unlock();
}

void ADXT_StartSj(ADXT adxt, SJ sj)
{
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    ADXSJD_SetInSj(adxt->sjd, sj);
    adxt->sji = sj;
    ADXSJD_Start(adxt->sjd);
    adxt->stat = 1;
    adxt->pmode = 3;
    adxt->lpcnt = 0;
    ADXCRS_Unlock();
}

void ADXT_StartMemIdx(ADXT adxt, void *acx, Sint32 no)
{
    Sint32 *word = acx;
    char *top = acx;
    Sint32 ofst;
    char *adr;
    SJ sj;

    ADXT_Stop(adxt);
    if (no >= SWAP32(word[ACX_COUNT]) || no < 0) {
        return;
    }
    ADXCRS_Lock();
    ofst = SWAP32(word[ACX_OFST(no)]);
    adr = top + ofst;
    sj = SJMEM_Create(adr, ADXT_MAX_DATASIZE);
    if (sj == NULL) {
        ADXCRS_Unlock();
        ADXERR_CallErrFunc(k_err_e8101207_can_t_create_sj_adxt_b);
    } else {
        adxt_start_sj(adxt, sj);
        adxt->pmode = 2;
    }
    ADXCRS_Unlock();
}

void ADXT_Stop(ADXT adxt)
{
    Sint32 i;
    ADXCRS_Lock();
    ADXRNA_SetTransSw(adxt->rna, 0);
    ADXRNA_SetPlaySw(adxt->rna, 0);
    ADXSJD_Stop(adxt->sjd);
    if (adxt->stm != NULL) {
        ADXSTM_Stop(adxt->stm);
        ADXSTM_Close(adxt->stm);
        (*(adxt->sji)->vtbl->Reset)(adxt->sji);
        adxt->stm = NULL;
    }
    if (adxt->pmode == 2 && adxt->sji != NULL) {
        (*(adxt->sji)->vtbl->Destroy)(adxt->sji);
    }
    adxt->sji = NULL;
    for (i = 0; i < adxt->maxnch; i++) {
        (*(adxt->sjo[i])->vtbl->Reset)(adxt->sjo[i]);
    }
    adxt->stat = 0;
    ADXCRS_Unlock();
}

Sint32 ADXT_GetStat(ADXT adxt)
{
    return adxt->stat;
}

void ADXT_GetTime(ADXT adxt, Sint32 *ncount, Sint32 *tscale)
{
    if (adxt->stat == 3 || adxt->stat == 4) {
        ADXRNA_GetTime(adxt->rna, ncount, tscale);
    } else if (adxt->stat == 5) {
        *ncount = ADXSJD_GetTotalNumSmpl(adxt->sjd);
        *tscale = ADXSJD_GetSfreq(adxt->sjd);
        *ncount *= 16 / ADXSJD_GetOutBps(adxt->sjd);
    } else {
        *ncount = 0;
        *tscale = 1;
    }
}

Sint32 ADXT_GetNumSmpl(ADXT adxt)
{
    if (adxt->stat >= 2) {
        return ADXSJD_GetTotalNumSmpl(adxt->sjd);
    }
    return 0;
}

Sint32 ADXT_GetSfreq(ADXT adxt)
{
    if (adxt->stat >= 2) {
        return ADXSJD_GetSfreq(adxt->sjd);
    }
    return 0;
}

void ADXT_SetOutPan(ADXT adxt, Sint32 ch, Sint32 pan)
{
    adxt->outpan[ch] = pan;
    if (ch < adxt->maxnch) {
        ADXRNA_SetOutPan(adxt->rna, ch, pan);
    } else {
        ADXERR_CallErrFunc(k_err_e8101208_parameter_error_adxt);
    }
}

Sint32 ADXT_GetOutPan(ADXT adxt, Sint32 ch)
{
    return adxt->outpan[ch];
}

void ADXT_SetOutVol(ADXT adxt, Sint32 vol)
{
    adxt->outvol = vol;
    ADXRNA_SetOutVol(adxt->rna, vol);
}

Sint32 ADXT_GetOutVol(ADXT adxt)
{
    return adxt->outvol;
}

void ADXT_SetSvrFreq(ADXT adxt, Sint32 freq)
{
    adxt->svrfreq = freq;
}

void ADXT_SetReloadSct(ADXT adxt, Sint32 minsct)
{
    adxt->minsct = minsct;
}
