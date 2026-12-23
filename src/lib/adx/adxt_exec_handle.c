/* @unit 0c106994-0c1070a0 @fill 00 -cpu=sh3 -extra=a=400 */
/* The ADX talk server's work on one stream: a step for each state, the loop
   callbacks, and the error check.
   The structure follows the Sonic Adventure decompilation's adx_tsvr.c, checked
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

typedef void *ADXSJD;
typedef void *ADXSTM;
typedef void *ADXRNA;
#define ADXSJD_STAT_DECODE 2
#define ADXSJD_STAT_DECEND 3
#define ADXB_FORMAT_SPSD 2
#define ADXSTM_STAT_ERROR 4
#define ADXT_STAT_DECINFO 1
#define ADXT_STAT_PREP 2
#define ADXT_STAT_PLAYING 3
#define ADXT_STAT_DECEND 4
#define ADXT_STAT_PLAYEND 5
#define ADXT_PMODE_MEM 2
#define ADXT_ERR_OK 0
#define ADXT_ERR_SHRTBUF (-1)
#define ADXT_ERR_SNDBLK (-2)
#define ADXT_RMODE_NOACT 0
#define ADXT_RMODE_STOP 1
#define ADXT_RMODE_REPLAY 2
#define ADXT_PAN_LEFT (-15)
#define ADXT_PAN_CENTER 0
#define ADXT_PAN_RIGHT 15
#define ADXT_PAN_AUTO (-128)
#define ADXT_CH_L 0
#define ADXT_CH_R 1
#define ADXT_MIN_BUFDATA 64
#define ADXT_EWAIT_NOTPLY 5

typedef struct {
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
    Sint32 pad_20[6];
    Sint32 svrfreq;
    Sint16 pad_3c[2];
    Sint16 outvol;
    Sint16 outpan[2];
    Sint32 maxdecsmpl;
    Sint32 lpcnt;
    Sint32 lp_skiplen;
    Sint32 pad_54[3];
    Sint16 ercode;
    Sint32 edecpos;
    Sint16 edeccnt;
    Sint16 eshrtcnt;
    Sint8 pad_6c;
    Sint8 autorcvr;
    Sint8 pad_6e[2];
    Sint8 pstwait_flag;
    Sint8 pstready_flag;
} ADXT_OBJ;
typedef ADXT_OBJ *ADXT;

extern const char k_err_e8101201_not_enough_data_adxt[];
extern void ADXERR_CallErrFunc(const char *format, ...);
extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern void ADXSJD_Stop(ADXSJD sjd);
extern void ADXSJD_EntryTrapFunc(ADXSJD sjd, void (*func)(void *obj), void *obj);
extern char *ADXSJD_GetSpsdInfo(ADXSJD sjd);
extern Sint32 ADXSTM_Seek(ADXSTM stm, Sint32 sct);
extern Sint32 ADXSTM_Start(ADXSTM stm);
extern void ADXSTM_Stop(ADXSTM stm);
extern Sint32 ADXSTM_GetStat(ADXSTM stm);
extern void ADXSTM_SetEos(ADXSTM stm, Sint32 sct);
extern void ADXSTM_EntryEosFunc(ADXSTM stm, void (*func)(void *obj), void *obj);
extern void ADXT_Stop(ADXT adxt);
extern void adxt_start_sj(ADXT adxt, SJ sji);
extern void ADXRNA_SetOutPan(ADXRNA rna, Sint32 ch, Sint32 pan);
extern Sint32 ADXRNA_SetStmHdInfo(ADXRNA rna, char *info);
extern Sint32 ADXRNA_GetNumData(ADXRNA rna);
extern Sint32 ADXRNA_GetNumRoom(ADXRNA rna);
extern Sint32 ADXSJD_GetStat(ADXSJD sjd);
extern Sint32 ADXSJD_GetSfreq(ADXSJD sjd);
extern Sint32 ADXSJD_GetNumLoop(ADXSJD sjd);
extern Sint32 ADXSJD_GetBlkSmpl(ADXSJD sjd);
extern Sint32 ADXSJD_GetNumChan(ADXSJD sjd);
extern Sint32 ADXSJD_GetTotalNumSmpl(ADXSJD sjd);
extern Sint32 ADXSJD_GetOutBps(ADXSJD sjd);
extern Sint32 ADXSJD_GetFormat(ADXSJD sjd);
extern Sint32 ADXSJD_GetLpStartPos(ADXSJD sjd);
extern Sint32 ADXSJD_GetLpStartOfst(ADXSJD sjd);
extern Sint32 ADXSJD_GetLpEndPos(ADXSJD sjd);
extern Sint32 ADXSJD_GetLpEndOfst(ADXSJD sjd);
extern Sint32 ADXSJD_GetDecNumSmpl(ADXSJD sjd);
extern void ADXSJD_SetTrapCnt(ADXSJD sjd, Sint32 value);
extern void ADXSJD_SetTrapNumSmpl(ADXSJD sjd, Sint32 value);
extern void ADXSJD_SetTrapDtLen(ADXSJD sjd, Sint32 value);
extern void ADXSJD_SetDecPos(ADXSJD sjd, Sint32 value);
extern void ADXSJD_SetMaxDecSmpl(ADXSJD sjd, Sint32 value);
extern void ADXRNA_SetTransSw(ADXRNA rna, Sint32 value);
extern void ADXRNA_SetPlaySw(ADXRNA rna, Sint32 value);
extern void ADXRNA_SetBitPerSmpl(ADXRNA rna, Sint32 value);
extern void ADXRNA_SetSfreq(ADXRNA rna, Sint32 value);
extern void ADXRNA_SetNumChan(ADXRNA rna, Sint32 value);
extern void ADXRNA_SetTotalNumSmpl(ADXRNA rna, Sint32 value);
extern void ADXRNA_SetOutVol(ADXRNA rna, Sint32 value);


#define ADXT_SCT_SIZE 2048

#define ADXT_NO_EOS 0x7fffffff

void adxt_trap_entry(void *obj)
{
    ADXT adxt = (ADXT)obj;
    ADXSJD sjd = adxt->sjd;
    SJ sji = adxt->sji;
    Sint32 lpspos;
    Sint32 lpsofst;
    Sint32 lpepos;
    SJCK ck;

    lpspos = ADXSJD_GetLpStartPos(sjd);
    lpsofst = ADXSJD_GetLpStartOfst(sjd);
    lpepos = ADXSJD_GetLpEndPos(sjd);
    ADXSJD_GetLpEndOfst(sjd);
    sji->vtbl->GetChunk(sji, SJ_LIN_DATA, adxt->lp_skiplen, &ck);
    if (ck.len < adxt->lp_skiplen) {
        ADXERR_CallErrFunc(k_err_e8101201_not_enough_data_adxt);
    }
    sji->vtbl->PutChunk(sji, SJ_LIN_FREE, &ck);
    ADXSJD_SetTrapCnt(sjd, 0);
    ADXSJD_SetTrapNumSmpl(sjd, lpepos - lpspos);
    ADXSJD_SetTrapDtLen(sjd, lpsofst);
    ADXSJD_SetDecPos(sjd, lpspos);
    if (adxt->pmode == ADXT_PMODE_MEM) {
        sji->vtbl->Reset(sji);
        sji->vtbl->GetChunk(sji, SJ_LIN_DATA, lpsofst, &ck);
        sji->vtbl->PutChunk(sji, SJ_LIN_FREE, &ck);
    }
    adxt->lpcnt++;
}

void adxt_eos_entry(void *obj)
{
    ADXT adxt = (ADXT)obj;
    ADXSTM stm = adxt->stm;
    ADXSJD sjd = adxt->sjd;
    Sint32 lpsofst;

    lpsofst = ADXSJD_GetLpStartOfst(sjd);
    ADXSTM_Seek(stm, lpsofst / ADXT_SCT_SIZE);
}

void adxt_set_outpan(ADXT adxt)
{
    Sint32 nch = ADXSJD_GetNumChan(adxt->sjd);

    if (nch == 1) {
        if (adxt->outpan[ADXT_CH_L] == ADXT_PAN_AUTO) {
            ADXRNA_SetOutPan(adxt->rna, ADXT_CH_L, ADXT_PAN_CENTER);
        } else {
            ADXRNA_SetOutPan(adxt->rna, ADXT_CH_L, adxt->outpan[ADXT_CH_L]);
        }
    } else {
        if (adxt->outpan[ADXT_CH_L] == ADXT_PAN_AUTO) {
            ADXRNA_SetOutPan(adxt->rna, ADXT_CH_L, ADXT_PAN_LEFT);
        } else {
            ADXRNA_SetOutPan(adxt->rna, ADXT_CH_L, adxt->outpan[ADXT_CH_L]);
        }
        if (adxt->outpan[ADXT_CH_R] == ADXT_PAN_AUTO) {
            ADXRNA_SetOutPan(adxt->rna, ADXT_CH_R, ADXT_PAN_RIGHT);
        } else {
            ADXRNA_SetOutPan(adxt->rna, ADXT_CH_R, adxt->outpan[ADXT_CH_R]);
        }
    }
}

void adxt_stat_decinfo(ADXT adxt)
{
    ADXSJD sjd = adxt->sjd;
    
    Sint32 sctsize = ADXT_SCT_SIZE;
    Sint32 stat;
    Sint32 sfreq;
    Sint32 nloop;
    Sint32 blksmpl;
    Sint32 lpeofst;
    Sint32 nch;
    Sint32 total;
    
    Sint32 eossct;
    Sint32 bps;
    Sint32 loopend;

    stat = ADXSJD_GetStat(sjd);
    if (stat != ADXSJD_STAT_DECODE) {
        return;
    }
    sfreq = ADXSJD_GetSfreq(sjd);
    nloop = ADXSJD_GetNumLoop(sjd);
    if (nloop > 0) {
        adxt->maxdecsmpl = sfreq / adxt->svrfreq * 3;
    } else {
        adxt->maxdecsmpl = sfreq / adxt->svrfreq * 3 / 2;
    }
    blksmpl = ADXSJD_GetBlkSmpl(sjd) * 2;
    adxt->maxdecsmpl = (adxt->maxdecsmpl + blksmpl) / blksmpl * blksmpl;
    ADXSJD_SetMaxDecSmpl(sjd, adxt->maxdecsmpl);
    if (nloop > 0) {
        if (adxt->pmode == ADXT_PMODE_MEM) {
            adxt->lp_skiplen = 0;
        } else {
            lpeofst = ADXSJD_GetLpEndOfst(sjd);
            
            adxt->lp_skiplen = sctsize - (lpeofst % sctsize);
            adxt->lp_skiplen %= sctsize;
            eossct = (lpeofst + sctsize - 1) / sctsize;
            ADXSTM_SetEos(adxt->stm, eossct);
            ADXSTM_EntryEosFunc(adxt->stm, adxt_eos_entry, adxt);
        }
        loopend = ADXSJD_GetLpEndPos(sjd);
        ADXSJD_SetTrapNumSmpl(sjd, loopend);
        ADXSJD_SetTrapDtLen(sjd, 0);
        ADXSJD_SetTrapCnt(sjd, 0);
        ADXSJD_EntryTrapFunc(sjd, adxt_trap_entry, adxt);
    } else {
        if (adxt->stm != NULL) {
            ADXSTM_SetEos(adxt->stm, ADXT_NO_EOS);
        }
    }
    sfreq = ADXSJD_GetSfreq(sjd);
    nch = ADXSJD_GetNumChan(sjd);
    total = ADXSJD_GetTotalNumSmpl(sjd);
    bps = ADXSJD_GetOutBps(sjd);
    ADXRNA_SetBitPerSmpl(adxt->rna, bps);
    ADXRNA_SetSfreq(adxt->rna, sfreq);
    ADXRNA_SetNumChan(adxt->rna, nch);
    ADXRNA_SetTotalNumSmpl(adxt->rna, total);
    ADXRNA_SetOutVol(adxt->rna, adxt->outvol);
    adxt_set_outpan(adxt);
    if (ADXSJD_GetFormat(sjd) == ADXB_FORMAT_SPSD) {
        ADXRNA_SetStmHdInfo(adxt->rna, ADXSJD_GetSpsdInfo(sjd));
    }
    ADXRNA_SetTransSw(adxt->rna, 1);
    adxt->stat = ADXT_STAT_PREP;
}

void adxt_stat_prep(ADXT adxt)
{
    ADXSJD sjd = adxt->sjd;
    ADXRNA rna = adxt->rna;
    Sint32 ndata;
    Sint32 nroom;

    ndata = ADXRNA_GetNumData(rna);
    nroom = ADXRNA_GetNumRoom(rna);
    
    if (ndata >= adxt->maxdecsmpl || nroom <= ADXSJD_GetBlkSmpl(sjd)) {
        if (adxt->pstwait_flag == 0) {
            ADXRNA_SetPlaySw(rna, 1);
            adxt->stat = ADXT_STAT_PLAYING;
        }
        adxt->pstready_flag = 1;
    }
}

void adxt_stat_playing(ADXT adxt)
{
    Sint32 i;
    Sint32 nch;

    if (ADXSJD_GetStat(adxt->sjd) == ADXSJD_STAT_DECEND) {
        nch = ADXSJD_GetNumChan(adxt->sjd);
        for (i = 0; i < nch; i++) {
            if (adxt->sjo[i]->vtbl->GetNumData(adxt->sjo[i], SJ_LIN_DATA) > 0) {
                break;
            }
        }
        if (i == nch) {
            ADXRNA_SetTransSw(adxt->rna, 0);
            adxt->stat = ADXT_STAT_DECEND;
        }
    }
}

void adxt_stat_decend(ADXT adxt)
{
    if (ADXRNA_GetNumData(adxt->rna) <= 0) {
        ADXRNA_SetPlaySw(adxt->rna, 0);
        adxt->stat = ADXT_STAT_PLAYEND;
    }
}

void adxt_stat_playend(ADXT adxt)
{
}

void adxt_RcvrReplay(ADXT adxt)
{
    Sint32 i;

    ADXCRS_Lock();
    ADXRNA_SetTransSw(adxt->rna, 0);
    ADXRNA_SetPlaySw(adxt->rna, 0);
    ADXSJD_Stop(adxt->sjd);
    if (adxt->stm != NULL) {
        ADXSTM_Stop(adxt->stm);
        adxt->sji->vtbl->Reset(adxt->sji);
    }
    for (i = 0; i < adxt->maxnch; i++) {
        adxt->sjo[i]->vtbl->Reset(adxt->sjo[i]);
    }
    if (adxt->stm != NULL) {
        ADXSTM_Seek(adxt->stm, 0);
        ADXSTM_Start(adxt->stm);
    }
    adxt_start_sj(adxt, adxt->sji);
    ADXCRS_Unlock();
}

void ADXT_ExecErrChk(ADXT adxt)
{
    
    Sint32 stat = adxt->stat;
    Sint32 pos;
    Sint32 ndata;

    if (stat == ADXT_STAT_PLAYING) {
        pos = ADXSJD_GetDecNumSmpl(adxt->sjd);
        if (adxt->edecpos == pos) {
            adxt->edeccnt++;
            if (adxt->edeccnt > adxt->svrfreq) {
                adxt->ercode = ADXT_ERR_SNDBLK;
            }
        } else {
            adxt->edeccnt = 0;
        }
        adxt->edecpos = pos;
        if (adxt->ercode != ADXT_ERR_OK) {
            
            if (adxt->autorcvr == ADXT_RMODE_STOP ||
                adxt->autorcvr == ADXT_RMODE_REPLAY) {
                ADXT_Stop(adxt);
            }
            if (adxt->autorcvr != ADXT_RMODE_NOACT) {
                adxt->ercode = ADXT_ERR_OK;
                adxt->eshrtcnt = 0;
            }
        }
    } else {
        adxt->edeccnt = 0;
    }
    
    if (stat >= ADXT_STAT_DECINFO && stat <= ADXT_STAT_PLAYING) {
        if (adxt->sji != NULL) {
            ndata = adxt->sji->vtbl->GetNumData(adxt->sji, SJ_LIN_DATA);
        } else {
            
            ndata = adxt->stat * 0;
        }
        if (ndata < ADXT_MIN_BUFDATA) {
            adxt->eshrtcnt++;
            if (stat == ADXT_STAT_PLAYING) {
                if (adxt->eshrtcnt > adxt->svrfreq) {
                    adxt->ercode = ADXT_ERR_SHRTBUF;
                }
            } else {
                if (adxt->eshrtcnt > adxt->svrfreq * ADXT_EWAIT_NOTPLY) {
                    adxt->ercode = ADXT_ERR_SHRTBUF;
                }
            }
            if (adxt->ercode != ADXT_ERR_OK) {
                if (adxt->autorcvr == ADXT_RMODE_STOP) {
                    ADXT_Stop(adxt);
                } else if (adxt->autorcvr == ADXT_RMODE_REPLAY) {
                    adxt_RcvrReplay(adxt);
                }
                if (adxt->autorcvr != ADXT_RMODE_NOACT) {
                    adxt->ercode = ADXT_ERR_OK;
                    adxt->eshrtcnt = 0;
                }
            }
        } else {
            adxt->eshrtcnt = 0;
        }
    } else {
        adxt->eshrtcnt = 0;
    }
    
    if (adxt->stm != NULL) {
        if (ADXSTM_GetStat(adxt->stm) == ADXSTM_STAT_ERROR) {
            if (adxt->autorcvr == ADXT_RMODE_STOP) {
                ADXT_Stop(adxt);
            } else if (adxt->autorcvr == ADXT_RMODE_REPLAY) {
                adxt_RcvrReplay(adxt);
            }
            if (adxt->autorcvr != ADXT_RMODE_NOACT) {
                adxt->ercode = ADXT_ERR_OK;
                adxt->eshrtcnt = 0;
            }
        }
    }
}

void ADXT_ExecHndl(ADXT adxt)
{
    if (adxt->stat == ADXT_STAT_PLAYING) {
        adxt_stat_playing(adxt);
    } else if (adxt->stat == ADXT_STAT_DECINFO) {
        adxt_stat_decinfo(adxt);
    } else if (adxt->stat == ADXT_STAT_PREP) {
        adxt_stat_prep(adxt);
    } else if (adxt->stat == ADXT_STAT_DECEND) {
        adxt_stat_decend(adxt);
    } else if (adxt->stat == ADXT_STAT_PLAYEND) {
        adxt_stat_playend(adxt);
    }
    ADXT_ExecErrChk(adxt);
}
