/* @unit 0c1070a0-0c108474 @fill 00 @shc 5.0r10 -extra=a=400 -fpu=mixed */
/* CRI middleware audio renderer (mwRna 1.04): copies each channel's samples
   from a stream joint to its ring in sound memory. The structure follows the
   Sonic Adventure decompilation's mw_rna.c, checked against this ROM. */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned long Uint32;
typedef long Sint32;

extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
#define get_imask() _builtin_get_imask()
#define set_imask(n) _builtin_set_imask(n)
#define IMASK_ALL 15

#define SJ_LIN_FREE 0
#define SJ_LIN_DATA 1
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
#define SJ_UNGETCHUNK(sj, id, ck) (*(sj)->vtbl->UngetChunk)(sj, id, ck)
#define SJ_PUTCHUNK(sj, id, ck) (*(sj)->vtbl->PutChunk)(sj, id, ck)

#define MWRNA_MAX_OBJ 8
#define MWRNA_MAX_NCH 2
#define MWRNA_ZERO_NWORD 0x200
#define MWRNA_SND_SFREQ 44100
#define MWRNA_DEF_STARTSMPL 0x2000
#define MWRNA_NO_AUTOPLAY 0x7fffffff
#define MWRNA_FLUSH_MIN 32
#define MWRNA_WAIT_MAX 100000
/* the bits of stat */
#define MWRNA_SW_TRANS 1
#define MWRNA_SW_PLAY 2
#define MWRNA_SW_AUTO 4
#define SDE_MEMBLK_STAT_TRANSFER_FINISHED 1
typedef Sint32 SDE_MEMBLK_STAT;
typedef struct MwSnd MwSnd;

/* lengths, counts and ring positions are in samples of one channel */
typedef struct mwrna_obj {
    Uint8 used;
    Uint8 stat;
    Uint8 maxnch;
    Uint8 nch;
    Uint8 ovrflw;
    Uint8 copying;
    Uint8 flush;
    Uint8 pause;
    Sint32 bps;
    Sint32 sfreq;
    SJ sj[MWRNA_MAX_NCH];
    SJCK ck[MWRNA_MAX_NCH];
    Sint32 bufptr[MWRNA_MAX_NCH];
    Sint32 bufsize;
    Sint32 wrpos;
    Sint32 rdpos;
    Sint32 ndata;
    MwSnd *snd;
    Sint32 trnsnsmpl;
    Sint32 playndata;
    Sint32 startsmpl;
    Sint32 nplay;
    Sint32 flshpos;
    Sint32 nflsh;
    Sint32 flshnsmpl;
    Sint32 outvol;
    Sint32 outpan[MWRNA_MAX_NCH];
    Sint32 fxch;
    Sint32 fxlev;
    Sint32 semi;
    Sint32 fine;
    Sint32 coff;
    Sint32 q;
    Sint32 ntotal;
    Sint32 swsave;
} MWRNA_OBJ;
typedef MWRNA_OBJ *MWRNA;

extern MWRNA_OBJ g_mwrna_objs[MWRNA_MAX_OBJ];
extern Sint32 g_mwrna_zero_data[MWRNA_ZERO_NWORD];
extern Sint32 g_mwrna_work[MWRNA_ZERO_NWORD];

/* error messages */
extern char k_err_e1201_mwrnacreate_illigal[];
extern char k_err_e1202_mwrnacreate_illigal[];
extern char k_err_e1203_mwrnacreate_not_enough[];
extern char k_err_e1204_mwrnacreate_cannot_open[];
extern char k_mwrna_err_bad_handle[];
extern char k_err_e1206_mwrnadestroy_cannot[];
extern char k_err_e1207_mwsndtrns_return_error[];
extern char k_err_e1208_mwsndgetmblkstat_return[];
extern char k_err_e1210_mwsndstop_return_error[];
extern char k_err_e1211_mwsndflushcmd_return[];
extern char k_err_e1212_mwsndplay_return_error[];
extern char k_err_e1213_mwsndgetplaypos_return[];

extern void *memset(void *dst, int value, unsigned int size);
extern void mwRnaErrCallFunc(char *message);
extern void mwRnaErrEntryFunc(void (*func)(void *, char *), void *obj);
extern void mw_rna_snd_init(void);
extern MwSnd *mw_rna_snd_create(int nch);
extern int mw_rna_snd_destroy(MwSnd *snd);
extern int mw_rna_snd_start(MwSnd *snd, int bps, int sfreq);
extern int mw_rna_snd_stop(MwSnd *snd);
extern int mw_rna_snd_get_play_pos(MwSnd *snd, Sint8 ch, int *pos);
extern int mw_rna_snd_set_start_pos_stub(MwSnd *snd, Sint32 sw);
extern int mw_rna_snd_copy_to_buffer(MwSnd *snd, Sint8 ch, int dst, void *src, int size);
extern int mw_rna_snd_get_copy_stat(MwSnd *snd, Sint8 ch, SDE_MEMBLK_STAT *stat);
extern int mw_rna_snd_get_buffer(MwSnd *snd, Sint8 ch, Sint32 *ptr, Sint32 *size);
extern void thunk_SJ_SplitChunk(SJCK *ck, Sint32 nbyte, SJCK *ck1, SJCK *ck2);
extern char k_err_e1214_mwsndsetusech_return[];
extern char k_err_e1215_mwsndsetvol_return[];
extern char k_err_e1216_mwsndsetpan_return[];
extern char k_err_e1217_mwsndsetfx_return_error[];
extern char k_err_e1218_mwsndsetpitch_return[];
extern void mw_rna_snd_set_header(MwSnd *snd, char *header, long *count);
extern void mw_rna_snd_get_freq(MwSnd *snd, long *rate);
extern void mw_rna_snd_get_bits(MwSnd *snd, long *bits);
extern void mw_rna_snd_get_volume(MwSnd *snd, long *volume);
extern void mw_rna_snd_get_pan(MwSnd *snd, Sint8 channel, long *pan);
extern void mw_rna_snd_get_fx(MwSnd *snd, long *channel, long *level);
extern void mw_rna_snd_get_filter(MwSnd *snd, long *cutoff, long *resonance);
extern long mw_rna_snd_set_volume(MwSnd *snd, long volume);
extern long mw_rna_snd_set_fx(MwSnd *snd, Sint8 channel, Sint8 level);
extern long mw_rna_snd_set_pan(MwSnd *snd, Sint8 channel, long pan);
extern long mw_rna_snd_set_pitch(MwSnd *snd, short semitones, short cents);
extern long mw_rna_snd_set_num_chan(MwSnd *snd, Sint8 channels);
extern void mw_rna_snd_set_filter(MwSnd *snd, short cutoff, short resonance);
extern void mw_rna_snd_header_get_param(void *a, void *b, Sint8 c);
long mwRnaGetNumRoom(MWRNA_OBJ *rna);
void mwRnaSetNumChan(MWRNA_OBJ *rna, long channels);
void mwRnaSetStartSmpl(MWRNA_OBJ *rna, long samples);
void mwRnaSetBitPerSmpl(MWRNA_OBJ *rna, long bits);
void mwRnaSetSfreq(MWRNA_OBJ *rna, long rate);
void mwRnaSetOutVol(MWRNA_OBJ *rna, long volume);
void mwRnaSetOutPan(MWRNA_OBJ *rna, long channel, long pan);
void mwRnaSetFx(MWRNA_OBJ *rna, long channel, long level);
void mwRnaSetPitch(MWRNA_OBJ *rna, long semitones, long cents);
long mwRnaGetBitPerSmpl(MWRNA_OBJ *rna);
long mwRnaGetSfreq(MWRNA_OBJ *rna);
long mwRnaGetOutVol(MWRNA_OBJ *rna);
long mwRnaGetOutPan(MWRNA_OBJ *rna, long channel);
void mwRnaGetFx(MWRNA_OBJ *rna, long *channel, long *level);
void mwRnaGetPitch(MWRNA_OBJ *rna, long *semitones, long *cents);
long mwRnaIsOverflow(MWRNA_OBJ *rna);
void mw_rna_clear_overflow(MWRNA_OBJ *rna);
void mwRnaSetFilter(MWRNA_OBJ *rna, long cutoff, long resonance);
void mwRnaGetFilter(MWRNA_OBJ *rna, long *cutoff, long *resonance);
void mwRnaSetStmHdInfo(MWRNA_OBJ *rna, char *header, long *count);
void mw_rna_get_snd_header_param(void *a, void *b, long c);
#define BAD_HANDLE k_mwrna_err_bad_handle
#define PAN_MAX 15
#define MIN_VOLUME (-999)
#define MIN_LEVEL (-42)


void mwRnaLockCs(Sint32 *imask);
void mwRnaUnlockCs(const Sint32 *imask);
void mw_rna_noop_hook(void);
void mwRnaInit(void);
void mwRnaFinish(void);
void mwlRnaSetInitMember(MWRNA_OBJ *rna);
MWRNA_OBJ *mwlRnaAllocObj(void);
MWRNA mwRnaCreate(SJ *sj, Sint32 nch);
void mwRnaDestroy(MWRNA rna);
void mwRnaStart(MWRNA rna);
Sint32 mwlRnaTransfer(MWRNA_OBJ *rna, Sint32 ch, void *src, Sint32 dst, Sint32 size);
void mw_rna_stop_noop_hook(MWRNA_OBJ *rna);
void mwRnaStop(MWRNA rna);
void mw_rna_request_flush(MWRNA rna);
void mwRnaPause(MWRNA rna);
void mwRnaContinue(MWRNA rna);
Sint32 mwRnaIsPause(MWRNA rna);
Sint32 mwlRnaIsCopyEnd(MWRNA_OBJ *rna);
void mwlRnaAddWrPos(MWRNA_OBJ *rna);
void mwlRnaAddFlushPos(MWRNA_OBJ *rna);
void mwRnaSetTransSw(MWRNA rna, Sint32 sw);
void mwRnaSetPlaySw(MWRNA rna, Sint32 sw);
void mwlRnaAddRdPos(MWRNA_OBJ *rna);
void mwlRnaStartCopy(MWRNA_OBJ *rna);
void mwlRnaStartFlushCopy(MWRNA_OBJ *rna);
void mwlRnaExecSvrHndl(MWRNA_OBJ *rna);
void mwRnaExecServer(void);
void mwRnaGetTime(MWRNA rna, Sint32 *ncount, Sint32 *tscale);
Sint32 mwRnaGetStat(MWRNA rna);
Sint32 mwRnaGetTransSw(MWRNA rna);
Sint32 mwRnaGetPlaySw(MWRNA rna);
Sint32 mwRnaGetAutoSw(MWRNA rna);
Sint32 mwRnaGetNumData(MWRNA rna);

void mwRnaLockCs(Sint32 *imask)
{
    *imask = get_imask();
    set_imask(IMASK_ALL);
}

void mwRnaUnlockCs(const Sint32 *imask)
{
    set_imask(*imask);
}

void mw_rna_noop_hook(void)
{
}

void mwRnaInit(void)
{
    Sint32 i;
    Sint32 *p;

    memset(g_mwrna_objs, 0, sizeof(g_mwrna_objs));
    memset(g_mwrna_zero_data, 0, sizeof(g_mwrna_zero_data));
    p = g_mwrna_work;

    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0) {
        *p = 0x80808080;
    }

    for (i = 0; i < MWRNA_ZERO_NWORD; i = i + 1) {
        *p++ = 0x80808080;
    }
    mw_rna_snd_init();
    mw_rna_noop_hook();
    mwRnaErrEntryFunc(0, 0);
}

void mwRnaFinish(void)
{
    Sint32 i;
    Sint32 *p;

    for (i = 0; i < MWRNA_MAX_OBJ; i++) {
        if (g_mwrna_objs[i].used == 1) {
            mwRnaStop(&g_mwrna_objs[i]);
        }
    }
    for (i = 0; i < MWRNA_MAX_OBJ; i++) {
        if (g_mwrna_objs[i].used == 1) {
            mwRnaDestroy(&g_mwrna_objs[i]);
        }
    }
    memset(g_mwrna_objs, 0, sizeof(g_mwrna_objs));
    memset(g_mwrna_zero_data, 0, sizeof(g_mwrna_zero_data));
    p = g_mwrna_work;

    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0) {
        *p = 0x80808080;
    }

    for (i = 0; i < MWRNA_ZERO_NWORD; i = i + 1) {
        *p++ = 0x80808080;
    }
}

void mwlRnaSetInitMember(MWRNA_OBJ *rna)
{
    rna->stat = 0;
    rna->ovrflw = 0;
    rna->copying = 0;
    rna->flush = 0;
    rna->ndata = 0;
    rna->wrpos = 0;
    rna->rdpos = 0;
    rna->sfreq = MWRNA_SND_SFREQ;
    rna->bps = 16;
    rna->playndata = MWRNA_DEF_STARTSMPL;
    rna->startsmpl = MWRNA_DEF_STARTSMPL;
    rna->nplay = 0;
    rna->outvol = 0;
    rna->fxch = 0;
    rna->fxlev = 0;
    rna->semi = 0;
    rna->fine = 0;
    rna->coff = 0;
    rna->q = 0;
    rna->pause = 0;
    rna->swsave = 0;
}

MWRNA_OBJ *mwlRnaAllocObj(void)
{
    MWRNA_OBJ *rna;
    Sint32 i;

    rna = 0;
    for (i = 0; i < MWRNA_MAX_OBJ; i++) {
        if (g_mwrna_objs[i].used == 0) {
            rna = &g_mwrna_objs[i];
            break;
        }
    }
    return rna;
}

MWRNA mwRnaCreate(SJ *sj, Sint32 nch)
{
    MWRNA_OBJ *rna;
    SJ *p;
    Sint32 ptr;
    Sint32 size;
    Sint32 imask;
    Sint32 i;

    if (nch < 1 || nch > MWRNA_MAX_NCH) {
        mwRnaErrCallFunc(k_err_e1201_mwrnacreate_illigal);
        return 0;
    }
    if (sj == 0) {
        mwRnaErrCallFunc(k_err_e1202_mwrnacreate_illigal);
        return 0;
    }

    p = sj;
    for (i = 0; i < nch; i++) {
        if (sj[i] == 0) {
            mwRnaErrCallFunc(k_err_e1202_mwrnacreate_illigal);
            return 0;
        }
    }
    mwRnaLockCs(&imask);
    rna = mwlRnaAllocObj();
    if (rna == 0) {
        mwRnaErrCallFunc(k_err_e1203_mwrnacreate_not_enough);
    } else {
        rna->nch = nch;
        rna->maxnch = nch;
        for (i = 0; i < nch; i++) {
            rna->sj[i] = sj[i];
        }
        rna->snd = mw_rna_snd_create(nch);
        if (rna->snd == 0) {
            mwRnaErrCallFunc(k_err_e1204_mwrnacreate_cannot_open);
            rna = 0;
        } else {
            mwlRnaSetInitMember(rna);
            mwRnaSetNumChan(rna, rna->nch);
            for (i = 0; i < nch; i++) {
                mw_rna_snd_get_buffer(rna->snd, i, &ptr, &size);
                rna->bufptr[i] = ptr;
            }
            rna->bufsize = size / rna->bps * 8;
            rna->used = 1;
        }
    }
    mwRnaUnlockCs(&imask);
    return rna;
}

void mwRnaDestroy(MWRNA rna)
{
    Sint32 imask;
    Sint32 i;
    Sint32 err;

    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return;
    }
    mwRnaLockCs(&imask);
    if (rna->stat != 0) {
        mwRnaStop(rna);
    }
    rna->used = 0;
    for (i = 0; i < rna->maxnch; i++) {
        rna->sj[i] = 0;
    }
    err = mw_rna_snd_destroy(rna->snd);
    if (err != 0) {
        mwRnaErrCallFunc(k_err_e1206_mwrnadestroy_cannot);
    }
    memset(rna, 0, sizeof(*rna));
    mwRnaUnlockCs(&imask);
}

void mwRnaStart(MWRNA rna)
{
    Sint32 imask;

    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return;
    }
    mwRnaLockCs(&imask);
    if (rna->stat != 0) {
        mwRnaStop(rna);
    }
    rna->stat = MWRNA_SW_AUTO;
    rna->playndata = rna->startsmpl;
    mwRnaSetTransSw(rna, 1);
    mwRnaUnlockCs(&imask);
}

Sint32 mwlRnaTransfer(MWRNA_OBJ *rna, Sint32 ch, void *src, Sint32 dst, Sint32 size)
{
    Sint32 err;

    if (size <= 0) {
        return 0;
    }
    err = mw_rna_snd_copy_to_buffer(rna->snd, ch, dst, src, size);
    if (err != 0) {
        mwRnaErrCallFunc(k_err_e1207_mwsndtrns_return_error);
    }
    return size;
}

void mw_rna_stop_noop_hook(MWRNA_OBJ *rna)
{
}

void mwRnaStop(MWRNA rna)
{
    Sint32 imask;

    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return;
    }
    if (rna->stat != 0) {
        mwRnaLockCs(&imask);
        mwRnaSetPlaySw(rna, 0);
        mwRnaSetTransSw(rna, 0);
        mw_rna_stop_noop_hook(rna);
        rna->pause = 0;
        rna->stat = 0;
        mwRnaUnlockCs(&imask);
    }
}

void mw_rna_request_flush(MWRNA rna)
{
    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return;
    }
    if (rna->flush != 1) {
        rna->flush = 1;
    }
}

void mwRnaPause(MWRNA rna)
{
    Sint32 imask;

    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return;
    }
    mwRnaLockCs(&imask);
    if (rna->pause == 0) {
        rna->swsave = mwRnaGetTransSw(rna) | mwRnaGetPlaySw(rna);
        mwRnaSetPlaySw(rna, 0);
        mwRnaSetTransSw(rna, 0);
        rna->pause = 1;
    }
    mwRnaUnlockCs(&imask);
}

void mwRnaContinue(MWRNA rna)
{
    Sint32 ncount;
    Sint32 imask;
    Sint32 tscale;
    Sint32 ndata;

    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return;
    }
    mwRnaLockCs(&imask);
    if (rna->pause == 1) {

        if (rna->swsave != 2 && rna->swsave != 0) {
            mwRnaGetTime(rna, &ncount, &tscale);
            ndata = mwRnaGetNumData(rna);
            mwRnaSetTransSw(rna, 1);
            rna->ntotal = ncount + ndata;
            mwRnaExecServer();
            mwRnaSetPlaySw(rna, 1);
            if (rna->stat == (MWRNA_SW_AUTO | MWRNA_SW_TRANS)) {
                rna->playndata = MWRNA_NO_AUTOPLAY;
            }
        }
        rna->pause = 0;
    }
    mwRnaUnlockCs(&imask);
}

Sint32 mwRnaIsPause(MWRNA rna)
{
    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return 0;
    }
    return rna->pause;
}

Sint32 mwlRnaIsCopyEnd(MWRNA_OBJ *rna)
{
    SDE_MEMBLK_STAT stat;
    Sint32 done[MWRNA_MAX_NCH];
    Sint32 ret;
    Sint32 err;
    Sint32 i;

    if (rna->trnsnsmpl <= 0) {
        return 1;
    }
    ret = 1;
    done[0] = done[1] = 1;
    for (i = 0; i < rna->nch; i++) {
        err = mw_rna_snd_get_copy_stat(rna->snd, i, &stat);
        if (err != 0) {
            ret = 0;
            mwRnaErrCallFunc(k_err_e1208_mwsndgetmblkstat_return);
            break;
        }
        if (stat != SDE_MEMBLK_STAT_TRANSFER_FINISHED) {
            done[i] = 0;
        }
    }
    if (done[0] == 0 || done[1] == 0) {
        ret = 0;
    }
    return ret;
}

void mwlRnaAddWrPos(MWRNA_OBJ *rna)
{
    SJCK ck;
    SJCK ck1;
    SJCK ck2;
    Sint32 i;
    char *src;
    Sint32 dst;

    for (i = 0; i < rna->nch; i++) {
        ck.data = rna->ck[i].data;
        ck.len = rna->ck[i].len;
        thunk_SJ_SplitChunk(&ck, rna->trnsnsmpl * rna->bps / 8, &ck1, &ck2);
        SJ_PUTCHUNK(rna->sj[i], SJ_LIN_FREE, &ck1);
        SJ_UNGETCHUNK(rna->sj[i], SJ_LIN_DATA, &ck2);
    }

    if (rna->wrpos == 0 && rna->sfreq != MWRNA_SND_SFREQ) {
        for (i = 0; i < rna->nch; i++) {
            src = rna->ck[i].data;
            dst = rna->bufptr[i] + (rna->bufsize * rna->bps / 8);

            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0) {
                mw_rna_noop_hook();
            }
            mwlRnaTransfer(rna, i, src, dst, 4);
        }
    }
    rna->wrpos = (rna->wrpos + rna->trnsnsmpl) % rna->bufsize;
    rna->ndata += rna->trnsnsmpl;
    rna->ntotal += rna->trnsnsmpl;
}

void mwlRnaAddFlushPos(MWRNA_OBJ *rna)
{
    Sint32 *zero;
    Sint32 i;
    Sint32 dst;


    if (rna->flshpos == 0 && rna->sfreq != MWRNA_SND_SFREQ) {
        if (rna->bps == 4) {
            zero = g_mwrna_work;
        } else {
            zero = g_mwrna_zero_data;
        }
        for (i = 0; i < rna->nch; i++) {
            dst = rna->bufptr[i] + (rna->bufsize * rna->bps / 8);

            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0) {
                mw_rna_noop_hook();
            }
            mwlRnaTransfer(rna, i, zero, dst, 4);
        }
    }
    rna->flshpos = (rna->flshpos + rna->flshnsmpl) % rna->bufsize;
    rna->nflsh += rna->flshnsmpl;
}

void mwRnaSetTransSw(MWRNA rna, Sint32 sw)
{
    Sint32 imask;
    Sint32 i;

    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return;
    }
    mwRnaLockCs(&imask);
    if (sw == 0) {
        if (mwRnaGetTransSw(rna) != 0) {
            if (rna->copying == 1) {
                for (i = 0; i < MWRNA_WAIT_MAX; i++) {
                    if (mwlRnaIsCopyEnd(rna) == 1) {
                        mwlRnaAddWrPos(rna);
                        rna->copying = 0;
                        break;
                    }
                }
            }
            rna->flshpos = rna->wrpos;
            rna->nflsh = 0;
            rna->stat &= MWRNA_SW_PLAY | MWRNA_SW_AUTO;
        }
    } else if (sw == 1) {
        if (mwRnaGetTransSw(rna) != 1) {
            if (rna->copying == 1) {
                for (i = 0; i < MWRNA_WAIT_MAX; i++) {
                    if (mwlRnaIsCopyEnd(rna) == 1) {
                        mwlRnaAddFlushPos(rna);
                        rna->copying = 0;
                        break;
                    }
                }
            }
            rna->wrpos = 0;
            rna->rdpos = 0;
            rna->ndata = 0;
            rna->copying = 0;
            rna->flush = 0;
            rna->nplay = 0;
            rna->ovrflw = 0;
            rna->stat |= MWRNA_SW_TRANS;
            rna->ntotal = 0;
        }
    }
    mwRnaUnlockCs(&imask);
}

void mwRnaSetPlaySw(MWRNA rna, Sint32 sw)
{
    Sint32 imask;
    Sint32 err;
    char *msg;

    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return;
    }
    err = 0;
    mwRnaLockCs(&imask);
    if (sw == 0) {
        if (mwRnaGetPlaySw(rna) != 0) {
            err = mw_rna_snd_stop(rna->snd);
            if (err != 0) {
                msg = k_err_e1210_mwsndstop_return_error;
            } else {
                err = mw_rna_snd_set_start_pos_stub(rna->snd, 0);
                if (err != 0) {
                    msg = k_err_e1211_mwsndflushcmd_return;
                } else {
                    rna->stat &= MWRNA_SW_TRANS | MWRNA_SW_AUTO;
                }
            }
        }
    } else if (sw == 1) {
        if (mwRnaGetPlaySw(rna) != 1) {
            err = mw_rna_snd_start(rna->snd, rna->bps, rna->sfreq);
            if (err != 0) {
                msg = k_err_e1212_mwsndplay_return_error;
            } else {
                err = mw_rna_snd_set_start_pos_stub(rna->snd, 1);
                if (err != 0) {
                    msg = k_err_e1211_mwsndflushcmd_return;
                } else {
                    rna->stat |= MWRNA_SW_PLAY;
                }
            }
        }
    }
    mwRnaUnlockCs(&imask);
    if (err != 0) {
        mwRnaErrCallFunc(msg);
    }
}

void mwlRnaAddRdPos(MWRNA_OBJ *rna)
{
    int pos;
    Sint32 old;
    Sint32 n;
    Sint32 rest;
    Sint32 err;

    old = rna->rdpos;
    err = mw_rna_snd_get_play_pos(rna->snd, 0, &pos);
    if (err != 0) {
        mwRnaErrCallFunc(k_err_e1213_mwsndgetplaypos_return);
    }
    rna->rdpos = (pos >> 4) << 4;
    n = rna->rdpos - old;
    if (n < 0) {
        n += rna->bufsize;
    }
    rest = rna->ndata - n;
    if (rest < 0) {
        rest = 0;
        n = rna->wrpos - old;
        rna->ovrflw = 1;
    }
    if (mwRnaIsOverflow(rna) == 1 && mwRnaGetTransSw(rna) == 1) {
        rna->wrpos = rna->rdpos;
        rna->ovrflw = 0;
    }
    rna->ndata = rest;
    rna->nplay += n;
}

void mwlRnaStartCopy(MWRNA_OBJ *rna)
{
    Sint32 room;
    Sint32 n;
    Sint32 rest;
    Sint32 nbyte;
    Sint32 size;
    Sint32 bps;
    Sint32 i;
    SJ sj;
    char *src;
    Sint32 dst;

    room = ((rna->bufsize - rna->ndata) >> 4) << 4;
    for (i = 0; i < rna->nch; i++) {
        sj = rna->sj[i];
        sj->vtbl->GetChunk(sj, SJ_LIN_DATA, room * rna->bps / 8, &rna->ck[i]);
    }
    bps = rna->bps;
    if ((n = rna->ck[0].len / bps * 8) >= room) {
        n = room;
    }
    rest = rna->bufsize - rna->wrpos;
    n = (n >= rest) ? rest : n;
    n = (n >> 4) << 4;

    nbyte = n * bps / (0.0F ? 0 : 8);
    for (i = 0; i < rna->nch; i++) {
        src = rna->ck[i].data;
        dst = rna->bufptr[i] + (rna->wrpos * rna->bps / 8);
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0) {
            mwlRnaTransfer(rna, i, src, dst, nbyte);
        }
        size = mwlRnaTransfer(rna, i, src, dst, nbyte);
    }
    rna->trnsnsmpl = size / rna->bps * 8;
}

void mwlRnaStartFlushCopy(MWRNA_OBJ *rna)
{
    Sint32 bps;
    Sint32 room;
    Sint32 unit;
    Sint32 rest;
    Sint32 n;
    Sint32 lim;
    Sint32 nbyte;
    Sint32 size;
    Sint32 *zero;
    Sint32 i;
    Sint32 dst;

    room = rna->bufsize - rna->ndata - rna->nflsh;
    bps = rna->bps;
    unit = 32 / bps * 8;
    room = room / unit * unit;
    if (room < (rest = rna->bufsize - rna->flshpos)) {
        n = room;
    } else {
        n = rest;

        goto clamp;
    }
clamp:
    lim = (Sint32)sizeof(g_mwrna_zero_data) / bps * 8;
    if (n >= lim) {
        n = lim;
    } else {
    }
    n = n / unit * unit;

    nbyte = n * bps / (0.0F ? 0 : 8);
    if (bps == 4) {
        zero = g_mwrna_work;
    } else {
        zero = g_mwrna_zero_data;
    }
    for (i = 0; i < rna->nch; i++) {
        dst = rna->bufptr[i] + (rna->flshpos * rna->bps / 8);

        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0) {
            mwRnaSetPlaySw(rna, rna->pause);
        }
        size = mwlRnaTransfer(rna, i, zero, dst, nbyte);
    }
    rna->flshnsmpl = size / rna->bps * 8;
}

void mwlRnaExecSvrHndl(MWRNA_OBJ *rna)
{
    if (mwRnaGetTransSw(rna) == 1 && rna->copying == 1 && mwlRnaIsCopyEnd(rna) == 1) {
        mwlRnaAddWrPos(rna);
        rna->copying = 0;
    }
    if (rna->flush == 1) {
        if (rna->sj[0]->vtbl->GetNumData(rna->sj[0], SJ_LIN_DATA) < MWRNA_FLUSH_MIN) {
            mwRnaSetTransSw(rna, 0);
            rna->flush = 0;
        }
    }
    if (mwRnaGetPlaySw(rna) == 1) {
        mwlRnaAddRdPos(rna);
        if (mwRnaGetTransSw(rna) == 0 && rna->nflsh < rna->bufsize) {
            if (rna->copying == 1 && mwlRnaIsCopyEnd(rna) == 1) {
                mwlRnaAddFlushPos(rna);
                rna->copying = 0;
            }
            if (rna->copying == 0) {
                mwlRnaStartFlushCopy(rna);
                rna->copying = 1;
            }
        }
    }
    if (mwRnaGetTransSw(rna) == 1 && rna->copying == 0) {
        mwlRnaStartCopy(rna);
        rna->copying = 1;
    }
    if (rna->stat == (MWRNA_SW_AUTO | MWRNA_SW_TRANS) && rna->ndata >= rna->playndata &&
        rna->pause == 0) {
        mwRnaSetPlaySw(rna, 1);
        rna->playndata = MWRNA_NO_AUTOPLAY;
    }
    if (rna->stat == (MWRNA_SW_AUTO | MWRNA_SW_PLAY) && rna->ndata == 0) {
        mwRnaSetPlaySw(rna, 0);
        mw_rna_stop_noop_hook(rna);
    }
}

void mwRnaExecServer(void)
{
    Sint32 imask;
    Uint32 i;

    mwRnaLockCs(&imask);
    for (i = 0; i < MWRNA_MAX_OBJ; i++) {
        if (g_mwrna_objs[i].used == 1) {
            mwlRnaExecSvrHndl(&g_mwrna_objs[i]);
        }
    }
    mwRnaUnlockCs(&imask);
}

void mwRnaGetTime(MWRNA rna, Sint32 *ncount, Sint32 *tscale)
{
    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return;
    }
    *ncount = rna->ntotal - rna->ndata;
    *tscale = mwRnaGetSfreq(rna);
}

Sint32 mwRnaGetStat(MWRNA rna)
{
    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return -1;
    }
    return rna->stat;
}

Sint32 mwRnaGetTransSw(MWRNA rna)
{
    Sint32 sw;

    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return -1;
    }
    sw = rna->stat & MWRNA_SW_TRANS;
    return sw;
}

Sint32 mwRnaGetPlaySw(MWRNA rna)
{
    Sint32 sw;

    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return -1;
    }
    sw = rna->stat & MWRNA_SW_PLAY;
    sw >>= 1;
    return sw;
}

Sint32 mwRnaGetAutoSw(MWRNA rna)
{
    Sint32 sw;

    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return -1;
    }
    sw = rna->stat & MWRNA_SW_AUTO;
    sw >>= 2;
    return sw;
}

Sint32 mwRnaGetNumData(MWRNA rna)
{
    if (rna == 0) {
        mwRnaErrCallFunc(k_mwrna_err_bad_handle);
        return -1;
    }
    return rna->ndata;
}

/* mwRnaGetNumRoom */
long mwRnaGetNumRoom(MWRNA_OBJ *rna)
{
    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return -1;
    }
    return rna->bufsize - rna->ndata;
}

/* mwRnaSetNumChan */
void mwRnaSetNumChan(MWRNA_OBJ *rna, long channels)
{
    long err;

    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return;
    }
    rna->nch = channels;
    err = mw_rna_snd_set_num_chan(rna->snd, channels);
    if (err != 0) {
        mwRnaErrCallFunc(k_err_e1214_mwsndsetusech_return);
    }
    if (channels == 1) {
        rna->outpan[0] = 0;
        rna->outpan[1] = 0;
    } else {
        rna->outpan[0] = -PAN_MAX;
        rna->outpan[1] = PAN_MAX;
    }
    mwRnaSetOutPan(rna, 0, rna->outpan[0]);
    mwRnaSetOutPan(rna, 1, rna->outpan[1]);
}

/* mwRnaSetStartSmpl */
void mwRnaSetStartSmpl(MWRNA_OBJ *rna, long samples)
{
    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return;
    }
    rna->startsmpl = samples;
}

/* mwRnaSetBitPerSmpl */
void mwRnaSetBitPerSmpl(MWRNA_OBJ *rna, long bits)
{
    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return;
    }
    rna->bufsize = rna->bufsize * rna->bps / 8;
    rna->bps = bits;
    rna->bufsize = rna->bufsize / bits * 8;
}

/* mwRnaSetSfreq */
void mwRnaSetSfreq(MWRNA_OBJ *rna, long rate)
{
    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return;
    }
    rna->sfreq = rate;
}

/* mwRnaSetOutVol */
void mwRnaSetOutVol(MWRNA_OBJ *rna, long volume)
{
    long level;
    long err;

    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return;
    }
    if (volume >= 0) {
        rna->outvol = 0;
        level = rna->outvol;
    } else if (volume <= MIN_VOLUME) {
        rna->outvol = MIN_VOLUME;
        level = 255;
    } else {
        rna->outvol = volume;
        level = (volume * 255 - 128) / MIN_VOLUME;
    }
    err = mw_rna_snd_set_volume(rna->snd, level);
    if (err != 0) {
        mwRnaErrCallFunc(k_err_e1215_mwsndsetvol_return);
    }
}

/* mwRnaSetOutPan */
void mwRnaSetOutPan(MWRNA_OBJ *rna, long channel, long pan)
{
    long err;

    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return;
    }
    if (pan < -PAN_MAX) {
        pan = -PAN_MAX;
    } else if (pan > PAN_MAX) {
        pan = PAN_MAX;
    }
    rna->outpan[channel] = pan;
    err = mw_rna_snd_set_pan(rna->snd, channel, pan);
    if (err != 0) {
        mwRnaErrCallFunc(k_err_e1216_mwsndsetpan_return);
    }
}

/* mwRnaSetFx */
void mwRnaSetFx(MWRNA_OBJ *rna, long channel, long level)
{
    long send;
    long err;

    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return;
    }
    if (level < MIN_LEVEL) {
        send = 0;
    } else if (level >= 0) {
        send = 15;
    } else {
        send = level / 3 + 15;
    }
    if (channel >= 0 && channel <= 16) {
        rna->fxch = channel;
        rna->fxlev = level;
        err = mw_rna_snd_set_fx(rna->snd, channel, send);
        if (err != 0) {
            mwRnaErrCallFunc(k_err_e1217_mwsndsetfx_return_error);
        }
    }
}

/* mwRnaSetPitch */
void mwRnaSetPitch(MWRNA_OBJ *rna, long semitones, long cents)
{
    long err;

    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return;
    }
    rna->semi = semitones;
    rna->fine = cents;
    err = mw_rna_snd_set_pitch(rna->snd, semitones, cents);
    if (err != 0) {
        mwRnaErrCallFunc(k_err_e1218_mwsndsetpitch_return);
    }
}

/* mwRnaGetBitPerSmpl */
long mwRnaGetBitPerSmpl(MWRNA_OBJ *rna)
{
    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return -1;
    }
    return rna->bps;
}

/* mwRnaGetSfreq */
long mwRnaGetSfreq(MWRNA_OBJ *rna)
{
    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return -1;
    }
    return rna->sfreq;
}

/* mwRnaGetOutVol */
long mwRnaGetOutVol(MWRNA_OBJ *rna)
{
    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return -1;
    }
    return rna->outvol;
}

/* mwRnaGetOutPan */
long mwRnaGetOutPan(MWRNA_OBJ *rna, long channel)
{
    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return -1;
    }
    return rna->outpan[channel];
}

/* mwRnaGetFx */
void mwRnaGetFx(MWRNA_OBJ *rna, long *channel, long *level)
{
    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        *channel = -1;
        *level = -1;
        return;
    }
    *channel = rna->fxch;
    *level = rna->fxlev;
}

/* mwRnaGetPitch */
void mwRnaGetPitch(MWRNA_OBJ *rna, long *semitones, long *cents)
{
    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        *semitones = -1;
        *cents = -1;
        return;
    }
    *semitones = rna->semi;
    *cents = rna->fine;
}

/* mwRnaEntryErrFunc */
void mwRnaEntryErrFunc(void (*func)(void *, char *), void *obj)
{
    mwRnaErrEntryFunc(func, obj);
}

/* reads the overflow flag */
long mwRnaIsOverflow(MWRNA_OBJ *rna)
{
    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return -1;
    }
    return rna->ovrflw;
}

/* clears the overflow flag */
void mw_rna_clear_overflow(MWRNA_OBJ *rna)
{
    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return;
    }
    rna->ovrflw = 0;
}

/* mwRnaSetFilter */
void mwRnaSetFilter(MWRNA_OBJ *rna, long cutoff, long resonance)
{
    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return;
    }
    rna->coff = cutoff;
    rna->q = resonance;
    mw_rna_snd_set_filter(rna->snd, cutoff, resonance);
}

/* mwRnaGetFilter */
void mwRnaGetFilter(MWRNA_OBJ *rna, long *cutoff, long *resonance)
{
    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return;
    }
    *cutoff = rna->coff;
    *resonance = rna->q;
}

/* mwRnaSetStmHdInfo */
void mwRnaSetStmHdInfo(MWRNA_OBJ *rna, char *header, long *count)
{
    long pan[2];
    long rate;
    long volume;
    long effect_level;
    long effect_channel;
    long resonance;
    long cutoff;
    long bits;

    if (rna == 0) {
        mwRnaErrCallFunc(BAD_HANDLE);
        return;
    }
    mw_rna_snd_set_header(rna->snd, header, count);
    mw_rna_snd_get_bits(rna->snd, &bits);
    if (bits != 0) {
        mw_rna_snd_get_freq(rna->snd, &rate);
        mw_rna_snd_get_volume(rna->snd, &volume);
        mw_rna_snd_get_pan(rna->snd, 0, &pan[0]);
        mw_rna_snd_get_pan(rna->snd, 1, &pan[1]);
        mw_rna_snd_get_fx(rna->snd, &effect_channel, &effect_level);
        mw_rna_snd_get_filter(rna->snd, &cutoff, &resonance);
        mwRnaSetBitPerSmpl(rna, bits);
        mwRnaSetSfreq(rna, rate);
        mwRnaSetOutVol(rna, volume);
        mwRnaSetOutPan(rna, 0, pan[0]);
        mwRnaSetOutPan(rna, 1, pan[1]);
        mwRnaSetFx(rna, effect_channel, effect_level);
        mwRnaSetFilter(rna, cutoff, resonance);
    }
}

void mw_rna_get_snd_header_param(void *a, void *b, long c)
{
    mw_rna_snd_header_get_param(a, b, c);
    return;
}
