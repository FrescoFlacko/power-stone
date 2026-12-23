/* @unit 0c0f4e2c-0c0f4fe0 @fill 00 -cpu=sh3 -extra=a=400 */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned long Uint32;
typedef long Sint32;

typedef struct _sj_obj *SJ;
typedef struct _sj_vtbl {
    void (*QueryInterface)();
    void (*AddRef)();
    void (*Release)();
    void (*Destroy)(SJ sj);
    void *(*GetUuid)(SJ sj);
    void (*Reset)(SJ sj);
    void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, void *ck);
    void (*UngetChunk)(SJ sj, Sint32 id, void *ck);
    void (*PutChunk)(SJ sj, Sint32 id, void *ck);
    Sint32 (*GetNumData)(SJ sj, Sint32 id);
    Sint32 (*IsGetChunk)(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte);
    void (*EntryErrFunc)(SJ sj, void (*func)(void *obj, Sint32 ecode), void *obj);
} SJ_IF;

typedef struct _sj_obj {
    SJ_IF *vtbl;
} SJ_OBJ;

typedef struct _adx_talk {
    Sint8 used;
    Sint8 stat;
    Sint8 pmode;
    Sint8 maxnch;
    void *sjd;
    void *stm;
    void *rna;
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
    Sint8 pad[2];
} ADX_TALK;

extern ADX_TALK g_adxt_objs[8];
extern Sint32 k_adxt_svr_flag, k_adxt_svr_sjd_flag, k_adxt_svr_rna_flag, k_adxt_svr_adxf_flag, k_adxt_svr_stm_flag, k_adxt_svr_hndl_flag;
#define S_FLAG      k_adxt_svr_flag
#define S_SJD_FLAG  k_adxt_svr_sjd_flag
#define S_RNA_FLAG  k_adxt_svr_rna_flag
#define S_ADXF_FLAG k_adxt_svr_adxf_flag
#define S_STM_FLAG  k_adxt_svr_stm_flag
#define S_HNDL_FLAG k_adxt_svr_hndl_flag

extern void ADXSJD_ExecServer(void);
extern void ADXRNA_ExecServer(void);
extern void ADXF_ExecServer(void);
extern void ADXSTM_ExecServer(void);
extern void ADXT_ExecHndl(ADX_TALK *adxt);
extern Sint32 mwRnaSetFx(void *rna, Sint32 a, Sint32 b);
extern Sint32 mwRnaGetFx(void *rna, Sint32 a, Sint32 b);
extern Sint32 mwRnaSetFilter(void *rna, Sint32 a, Sint32 b);
extern Sint32 mwRnaGetFilter(void *rna, Sint32 a, Sint32 b);
extern Sint32 mwRnaSetPitch(void *rna, Sint32 a, Sint32 b);
extern Sint32 mwRnaGetPitch(void *rna, Sint32 a, Sint32 b);
extern void ADXERR_EntryErrFunc(void (*func)(void *, char *), void *obj);

Sint32 ADXT_GetNumSctIbuf(ADX_TALK *adxt)
{
    if (adxt->sji != 0) {
        return (*(adxt->sji)->vtbl->GetNumData)(adxt->sji, 1) / 2048;
    }
}

Sint32 ADXT_IsIbufSafety(ADX_TALK *adxt)
{
    Sint32 nbyte;
    if (adxt->sji != 0) {
        nbyte = (*(adxt->sji)->vtbl->GetNumData)(adxt->sji, 1);
        if (nbyte >= adxt->minsct * 2048) {
            return 1;
        }
    }
    return 0;
}

void adxt_set_autorcvr(ADX_TALK *adxt, Sint32 rmode)
{
    adxt->autorcvr = rmode;
}

Sint32 adxt_is_completed(ADX_TALK *adxt)
{
    if (adxt->stat == 5) {
        return 1;
    }
    return 0;
}

void ADXT_ExecServer(void)
{
    Sint32 i;
    ADX_TALK *adxt;

    ADXSJD_ExecServer();
    S_SJD_FLAG = 0;
    ADXRNA_ExecServer();
    S_RNA_FLAG = 0;
    ADXF_ExecServer();
    S_ADXF_FLAG = 0;
    ADXSTM_ExecServer();
    S_STM_FLAG = 0;
    for (i = 0; i < 8; i++) {
        adxt = &g_adxt_objs[i];
        if (adxt->used == 1) {
            ADXT_ExecHndl(adxt);
        }
    }
    S_HNDL_FLAG = 0;
    S_FLAG = 0;
}

Sint32 ADXT_GetErrCode(ADX_TALK *adxt)
{
    return adxt->ercode;
}

void ADXT_ClearErrCode(ADX_TALK *adxt)
{
    adxt->ercode = 0;
}

Sint32 adxt_get_lpcnt(ADX_TALK *adxt)
{
    return adxt->lpcnt;
}

void ADXT_SetLpFlg(ADX_TALK *adxt, Sint32 flg)
{
    adxt->lpflg = flg;
}

SJ adxt_get_input_sj(ADX_TALK *adxt)
{
    return adxt->sji;
}

void adxt_set_wait_play_start(ADX_TALK *adxt, Sint32 flg)
{
    adxt->pstwait_flag = flg;
}

Sint32 adxt_is_ready_play_start(ADX_TALK *adxt)
{
    return adxt->pstready_flag;
}

Sint32 ADXT_SetFx(ADX_TALK *adxt, Sint32 a, Sint32 b)
{
    return mwRnaSetFx(adxt->rna, a, b);
}

Sint32 ADXT_GetFx(ADX_TALK *adxt, Sint32 a, Sint32 b)
{
    return mwRnaGetFx(adxt->rna, a, b);
}

Sint32 ADXT_SetFilter(ADX_TALK *adxt, Sint32 a, Sint32 b)
{
    return mwRnaSetFilter(adxt->rna, a, b);
}

Sint32 ADXT_GetFilter(ADX_TALK *adxt, Sint32 a, Sint32 b)
{
    return mwRnaGetFilter(adxt->rna, a, b);
}

Sint32 adxt_set_rna_pitch(ADX_TALK *adxt, Sint32 a, Sint32 b)
{
    return mwRnaSetPitch(adxt->rna, a, b);
}

Sint32 adxt_get_rna_pitch(ADX_TALK *adxt, Sint32 a, Sint32 b)
{
    return mwRnaGetPitch(adxt->rna, a, b);
}

void adxt_entry_err_func(void (*func)(void *, char *), void *obj)
{
    ADXERR_EntryErrFunc(func, obj);
}
