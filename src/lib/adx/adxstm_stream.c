/* @unit 0c10641c-0c1068e4 @shc 5.0r10 -extra=a=400 -cpu=sh3 */
typedef signed char Sint8;
#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)
#define SJ_LIN_FREE 0
#define SJ_LIN_DATA 1
typedef struct {
    char *data;
    int len;
} SJCK;
typedef struct {
    struct _sj_vtbl *vtbl;
} SJ_OBJ;
typedef struct _sj_vtbl {
    void (*QueryInterface)();
    void (*AddRef)();
    void (*Release)();
    void (*Destroy)(SJ_OBJ * sj);
    void *(*GetUuid)(SJ_OBJ * sj);
    void (*Reset)(SJ_OBJ * sj);
    void (*GetChunk)(SJ_OBJ * sj, int id, int nbyte, SJCK *ck);
    void (*UngetChunk)(SJ_OBJ * sj, int id, SJCK *ck);
    void (*PutChunk)(SJ_OBJ * sj, int id, SJCK *ck);
    int (*GetNumData)(SJ_OBJ * sj, int id);
} SJ_IF;
#define SJ_Reset(sj) (*(sj)->vtbl->Reset)(sj)
#define SJ_GetChunk(sj, id, nbyte, ck) (*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)
#define SJ_UngetChunk(sj, id, ck) (*(sj)->vtbl->UngetChunk)(sj, id, ck)
#define SJ_PutChunk(sj, id, ck) (*(sj)->vtbl->PutChunk)(sj, id, ck)
#define SJ_GetNumData(sj, id) (*(sj)->vtbl->GetNumData)(sj, id)
void SJ_SplitChunk(SJCK *ck, int nbyte, SJCK *ck1, SJCK *ck2);
#define ADXSTM_OBJ_MAX 32
#define ADXSTM_FNAME_MAX 32
#define ADXSTM_SCT_SIZE 2048
#define ADXSTM_SCT_COUNT(bytes) (((bytes) + 2047) / 2048)
typedef struct gdfs_file GdfsFile;
typedef struct _adxstm_obj {
    Sint8 used;
    Sint8 stat;
    Sint8 reading;
    Sint8 reserved;
    SJ_OBJ * sj;
    GdfsFile *file;
    int stsct;
    int ofst;
    int fsize;
    int rdsize;
    int bufsize;
    int rdsct;
    SJCK ck;
    int maxsct;
    int eossct;
    int rdbyte;
    void (*eosfunc)(void *obj);
    void *eosobj;
    char fname[ADXSTM_FNAME_MAX + 4];
} ADXSTM_OBJ;
extern ADXSTM_OBJ g_adxstm_objs[ADXSTM_OBJ_MAX];
extern char k_err_e8101210_can_t_open_s_adxstm[];
extern char k_err_e8101211_can_t_getfilesize[];
extern char k_err_e8101212_can_t_open_fad_d_nsct[];
extern char k_txt_openrange[];
extern char k_err_e8101213_can_t_open_s_adxstm[];
extern char k_err_e8101214_gdfs_error_adxstmf[];
extern GdfsFile *gdFsLoadDirFast(char *, void *);
extern GdfsFile *gdFsOpenRange(int, int);
extern int gdFsGetFileSize(GdfsFile *, int *);
extern void gdFsClose(GdfsFile *);
extern int gdFsTell(GdfsFile *);
extern int gdFsSeek(GdfsFile *, int, int);
extern void gdFsStopRd(GdfsFile *);
extern int gdFsGetStat(GdfsFile *);
extern int gdFsReqRd32(GdfsFile *, int, void *);
extern void *memset(void *, int, unsigned int);
extern char *strncpy(char *, const char *, unsigned int);
extern void ADXERR_CallErrFunc(const char *, ...);
void ADXSTM_Stop(ADXSTM_OBJ *);

int ADXSTM_Init(void)
{
    memset(g_adxstm_objs, 0, sizeof(g_adxstm_objs));
    return 1;
}
void adxstm_noop_hook(void) {}
void ADXSTM_Finish(void) {}
ADXSTM_OBJ * ADXSTMF_Create(GdfsFile *file, int ofst, int fsize, SJ_OBJ * sj)
{
    ADXSTM_OBJ * stm;
    int i;
    for (i = 0; i < ADXSTM_OBJ_MAX; i++) {
        if (g_adxstm_objs[i].used == FALSE) {
            break;
        }
    }
    if (i == ADXSTM_OBJ_MAX) {
        return NULL;
    }
    stm = &g_adxstm_objs[i];
    stm->stat = 1;
    stm->reading = 0;
    stm->sj = sj;
    stm->file = file;
    stm->stsct = 0;
    stm->ofst = ofst;
    stm->fsize = fsize;
    stm->maxsct = 32;
    stm->eossct = ADXSTM_SCT_COUNT(stm->fsize);
    stm->used = TRUE;
    stm->bufsize = stm->rdsize = SJ_GetNumData(sj, SJ_LIN_FREE);
    return stm;
}

void ADXSTMF_Destroy(ADXSTM_OBJ * stm)
{
    memset(stm, 0, sizeof(ADXSTM_OBJ));
}
ADXSTM_OBJ * ADXSTM_OpenFname(char *fname, SJ_OBJ * sj)
{
    GdfsFile *file;
    int fsize;
    ADXSTM_OBJ * stm;
    if ((file = gdFsLoadDirFast(fname, NULL)) == NULL) {
        ADXERR_CallErrFunc(k_err_e8101210_can_t_open_s_adxstm, fname);
        return NULL;
    }
    if (gdFsGetFileSize(file, &fsize) == 0) {
        ADXERR_CallErrFunc(k_err_e8101211_can_t_getfilesize);
        gdFsClose(file);
        return NULL;
    }
    stm = ADXSTMF_Create(file, 0, fsize, sj);
    strncpy(stm->fname, fname, ADXSTM_FNAME_MAX);
    return stm;
}
ADXSTM_OBJ * ADXSTM_OpenRange(int fad, int nsct, SJ_OBJ * sj)
{
    GdfsFile *file;
    ADXSTM_OBJ * stm;
    if ((file = gdFsOpenRange(fad, nsct)) == NULL) {
        ADXERR_CallErrFunc(k_err_e8101212_can_t_open_fad_d_nsct, fad, nsct);
        return NULL;
    }
    stm = ADXSTMF_Create(file, 0, nsct * ADXSTM_SCT_SIZE, sj);
    strncpy(stm->fname, k_txt_openrange, ADXSTM_FNAME_MAX);
    return stm;
}
ADXSTM_OBJ * ADXSTM_OpenFileRange(char *fname, int ofst, int nsct, SJ_OBJ * sj)
{
    GdfsFile *file;
    ADXSTM_OBJ * stm;
    if ((file = gdFsLoadDirFast(fname, NULL)) == NULL) {
        ADXERR_CallErrFunc(k_err_e8101213_can_t_open_s_adxstm, fname);
        return NULL;
    }
    stm = ADXSTMF_Create(file, 0, nsct * ADXSTM_SCT_SIZE, sj);
    strncpy(stm->fname, fname, ADXSTM_FNAME_MAX);
    return stm;
}
void ADXSTM_Close(ADXSTM_OBJ * stm)
{
    ADXSTM_OBJ *obj = stm;
    if (obj != NULL) {
        ADXSTM_Stop(stm);
        if (obj->file != NULL) {
            gdFsClose(obj->file);
        }
        ADXSTMF_Destroy(obj);
    }
}
int ADXSTM_Start(ADXSTM_OBJ * stm)
{
    stm->stat = 2;
    stm->rdbyte = 0;
    stm->stsct = gdFsTell(stm->file);
    return 1;
}
void ADXSTM_Stop(ADXSTM_OBJ * stm)
{
    if (stm->reading == TRUE && stm->file != NULL) {
        gdFsStopRd(stm->file);
        stm->reading = FALSE;
    }
    stm->stat = 1;
    SJ_Reset(stm->sj);
}

int ADXSTM_Seek(ADXSTM_OBJ * stm, int sct)
{
    ADXSTM_OBJ *obj = stm;
    gdFsSeek(obj->file, sct, 0);
    return gdFsTell(obj->file);
}
void ADXSTM_EntryEosFunc(ADXSTM_OBJ * stm, void (*func)(void *obj), void *obj)
{
    stm->eosfunc = func;
    stm->eosobj = obj;
}
void ADXSTM_SetEos(ADXSTM_OBJ * stm, int eossct)
{
    if (eossct >= 0) {
        stm->eossct = eossct;
    } else {
        stm->eossct = ADXSTM_SCT_COUNT(stm->fsize);
    }
}
void adxstmf_stat_exec(ADXSTM_OBJ * stm)
{
    SJ_OBJ * sj;
    int stat;
    int nbyte;
    SJCK read;
    SJCK left;
    int pos;
    int end;
    int ndata;
    int nsct;
    int eos;
    int rest;
    int req;
    sj = stm->sj;
    if (stm->reading == TRUE) {
        if ((stat = gdFsGetStat(stm->file)) == 1) {
            nbyte = stm->rdsct * ADXSTM_SCT_SIZE;
            SJ_SplitChunk(&stm->ck, nbyte, &read, &left);
            SJ_PutChunk(sj, SJ_LIN_DATA, &read);
            SJ_UngetChunk(sj, SJ_LIN_FREE, &left);
            if (gdFsTell(stm->file) == stm->eossct && stm->eosfunc != NULL) {
                stm->eosfunc(stm->eosobj);
            }
            stm->rdbyte += nbyte;
            stm->reading = FALSE, pos = gdFsTell(stm->file);
            end = ADXSTM_SCT_COUNT(stm->fsize);
            if (pos >= end) {
                stm->stat = 3;
            }
        } else if (stat == 5) {
            ADXERR_CallErrFunc(k_err_e8101214_gdfs_error_adxstmf);
            stm->stat = 4;
            stm->reading = FALSE;
        }
    }
    if (stm->reading == FALSE) {
        ndata = SJ_GetNumData(sj, SJ_LIN_DATA);
        if (ndata < stm->bufsize) {
            SJ_GetChunk(sj, SJ_LIN_FREE, stm->rdsize, &stm->ck);
            nsct = stm->ck.len / ADXSTM_SCT_SIZE;
            eos = stm->eossct;
            pos = gdFsTell(stm->file);
            rest = eos;
            rest -= pos;
            req = stm->maxsct;
            if (nsct < rest) {
                rest = nsct;
            }
            if (rest < req) {
                req = rest;
            }
            if (req == 0) goto unget;
            stm->rdsct = gdFsReqRd32(stm->file, req, stm->ck.data);
            if (stm->rdsct <= 0) {
            unget:
                SJ_UngetChunk(sj, SJ_LIN_FREE, &stm->ck);
            } else {
                stm->reading = TRUE;
            }
        }
    }
}
void ADXSTMF_ExecHndl(ADXSTM_OBJ * stm)
{
    if (stm->stat == 2) {
        adxstmf_stat_exec(stm);
    }
}
void ADXSTM_ExecServer(void)
{
    int i;
    ADXSTM_OBJ * stm;
    for (i = 0; i < ADXSTM_OBJ_MAX; i++) {
        stm = &g_adxstm_objs[i];
        if (stm->used == TRUE) {
            ADXSTMF_ExecHndl(stm);
        }
    }
}
int ADXSTM_GetStat(ADXSTM_OBJ * stm)
{
    return stm->stat;
}
int ADXSTM_GetCurOfst(ADXSTM_OBJ * stm, int *ofst)
{
    int *out = ofst;
    ADXSTM_OBJ * obj = stm;
    *out = gdFsTell(obj->file) - obj->stsct;
    return 1;
}
int ADXSTM_GetBufSize(ADXSTM_OBJ * stm, int *bufsize, int *rdsize)
{
    *bufsize = stm->bufsize;
    *rdsize = stm->rdsize;
    return 1;
}
SJ_OBJ * ADXSTM_GetSj(ADXSTM_OBJ * stm)
{
    return stm->sj;
}
int ADXSTM_SetBufSize(ADXSTM_OBJ * stm, int bufsize, int rdsize)
{
    stm->bufsize = bufsize;
    stm->rdsize = rdsize;
    return 1;
}
int ADXSTM_SetReqRdSize(ADXSTM_OBJ * stm, int nsct)
{
    stm->maxsct = nsct;
    return 1;
}
void adxstm_noop_hook_b(void)
{
}
