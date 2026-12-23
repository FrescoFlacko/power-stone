/* @unit 0c0f4fe0-0c0f5960 @fill 00 @shc 5.0r10 -extra=a=400 -fpu=mixed */
/* ADX file reads: a disc file, or a file of an AFS archive, by sectors into a
   stream joint. The structure follows the Sonic Adventure decompilation's
   adx_fs.c, checked against this ROM. */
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

typedef void *ADXSTM;
#define ADXSTM_STAT_STOP 1
#define ADXSTM_STAT_READ 2
#define ADXSTM_STAT_READEND 3
#define ADXSTM_STAT_ERROR 4
extern void *memset(void *dst, int value, unsigned int size);
extern void gdFsExecServer(void);
extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern SJ SJRBF_Create(char *buf, Sint32 bsize, Sint32 xsize);
extern void ADXSTM_ExecServer(void);
extern Sint32 ADXSTM_GetFad(const char *fname, Sint32 *fad);
extern Sint32 ADXSTM_GetFsizeSct(const char *fname, Sint32 *size);
extern Sint32 ADXSTM_GetFsizeByte(const char *fname, Sint32 *size);
extern ADXSTM ADXSTM_OpenRange(Sint32 fad, Sint32 nsct, SJ sj);
extern void ADXSTM_Close(ADXSTM stm);
extern Sint32 ADXSTM_Start(ADXSTM stm);
extern void ADXSTM_Stop(ADXSTM stm);
extern Sint32 ADXSTM_GetStat(ADXSTM stm);
extern Sint32 ADXSTM_GetCurOfst(ADXSTM stm, Sint32 *ofst);
#define SJ_Destroy(sj) (*(sj)->vtbl->Destroy)(sj)


#define ADXF_OBJ_MAX 16
#define ADXF_PART_MAX 256
#define ADXF_SCT_SIZE 2048

#define ADXF_RETRY_MAX 10000

#define ADXF_LOAD_RETRY 3

#define AFS_NFILE 1
#define AFS_FILES 2

#define ADXF_AFS_FILE_MAX 0x10000

#define ADXF_STAT_STOP ADXSTM_STAT_STOP
#define ADXF_STAT_READING ADXSTM_STAT_READ
#define ADXF_STAT_READEND ADXSTM_STAT_READEND
#define ADXF_STAT_ERROR ADXSTM_STAT_ERROR

#define ADXF_ERR_FATAL (-1)
#define ADXF_ERR_INTERNAL (-2)
#define ADXF_ERR_PRM (-3)
#define ADXF_ERR_AFS_FILE (-4)

#define ADXF_SEEK_SET 0
#define ADXF_SEEK_CUR 1
#define ADXF_SEEK_END 2

typedef struct adxf_obj {
    Sint8 used;
    Sint8 stat;
    ADXSTM stm; 
    SJ sj; 
    Sint32 fad; 
    Sint32 fsize_sct;
    Sint32 fsize_byte;
    Sint32 skpos; 
    Sint32 rdstpos; 
    Sint32 rqnsct; 
    Sint32 rdnsct; 
} ADXF_OBJ;
typedef ADXF_OBJ *ADXF;

typedef struct adxf_entry {
    Uint16 fno;
    Uint16 fsize; 
    Sint32 ofst; 
} ADXF_ENTRY;

typedef struct adxf_ptinfo {
    struct adxf_ptinfo *next; 
    Sint32 size; 
    Sint32 top; 
    Sint32 nfile;
    Uint16 nentry;
    Sint8 type;
    Sint8 rsv;
} ADXF_PTINFO;

#define ADXF_PT_LOADED 0
#define ADXF_PT_ADDED 1

extern ADXF_OBJ g_adxf_objs[ADXF_OBJ_MAX];
extern ADXF_PTINFO *g_adxf_partitions[ADXF_PART_MAX];
extern Sint32 g_adxf_load_pt_buf[0x820];
extern Sint32 g_adxf_add_pt_buf[0x820];
void ADXF_ExecServer(void);
Sint32 ADXF_GetFileRange(Sint32 ptid, Sint32 flid, Sint32 *fad, Sint32 *fnsct);

ADXF ADXF_Open(char *fname, void *atr);
void ADXF_Close(ADXF adxf);
Sint32 ADXF_ReadNw(ADXF adxf, Sint32 nsct, void *buf);
Sint32 ADXF_Stop(ADXF adxf);
Sint32 ADXF_GetNumReadSct(ADXF adxf);
Sint32 ADXF_GetStat(ADXF adxf);

void adxf_wait_1ms(void)
{
    Sint32 i;

    for (i = 0; i < 50000; i++) {
    }
}

void ADXF_Init(void)
{
    memset(g_adxf_objs, 0, sizeof(g_adxf_objs));
    memset((void *)g_adxf_partitions, 0, sizeof(g_adxf_partitions));
}

void ADXF_Finish(void)
{
    memset((void *)g_adxf_partitions, 0, sizeof(g_adxf_partitions));
    memset(g_adxf_objs, 0, sizeof(g_adxf_objs));
}

Sint32 adxf_ChkPrmPt(Sint32 ptid, void *ptinfo)
{
    if (ptid < 0 || ptid >= ADXF_PART_MAX || ptinfo == NULL) {
        return ADXF_ERR_PRM;
    }
    return 0;
}

Sint32 adxf_LoadData(ADXF adxf, Sint32 nsct, void *buf)
{
    Sint32 i;
    Sint32 n;

    for (i = 0; i < ADXF_RETRY_MAX; i++) {
        n = ADXF_ReadNw(adxf, nsct, buf);
        if (n > 0) {
            break;
        }
        gdFsExecServer();
        ADXSTM_ExecServer();
        ADXF_ExecServer();
        adxf_wait_1ms();
    }
    if (i == ADXF_RETRY_MAX) {
        return 0;
    }
    for (i = 0; i < ADXF_RETRY_MAX; i++) {
        gdFsExecServer();
        ADXSTM_ExecServer();
        ADXF_ExecServer();
        if (ADXF_GetStat(adxf) == ADXF_STAT_READEND) {
            break;
        }
        adxf_wait_1ms();
    }
    return ADXF_GetNumReadSct(adxf);
}

Sint32 ADXF_LoadPartition(Sint32 ptid, char *fname, void *ptinfo, Sint32 nmax)
{
    Sint32 ret;
    Sint32 fad;
    ADXF adxf;
    Sint32 atr;
    ADXF_PTINFO *pt;
    Uint16 *first;
    Uint16 *fsize;
    Sint32 *buf;
    Sint32 file;
    Sint32 retry;
    Sint32 i;

    ret = adxf_ChkPrmPt(ptid, ptinfo);
    if (ret < 0) {
        return ret;
    }
    if (ADXSTM_GetFad(fname, &fad) < 0) {
        return ADXF_ERR_FATAL;
    }
    if ((adxf = ADXF_Open(fname, &atr)) == NULL) {
        return ADXF_ERR_FATAL;
    }
    ret = ADXF_ERR_FATAL;
    pt = g_adxf_partitions[ptid] = ptinfo;
    pt->next = NULL;
    pt->top = fad;
    pt->type = ADXF_PT_LOADED;
    
    if (0U) {
        ret = nmax;
    }
    first = (Uint16 *)((char *)pt + sizeof *pt);
    fsize = first + 1;
    buf = (Sint32 *)(((Uint32)g_adxf_load_pt_buf + 32) & ~31);
    file = 0;
    pt->nfile = 0;
    for (retry = 0; retry < ADXF_LOAD_RETRY;) {
        if (adxf_LoadData(adxf, 1, buf) > 0) {
            if (pt->nfile == 0) {
                if (buf[AFS_NFILE] > ADXF_AFS_FILE_MAX) {
                    buf[AFS_NFILE] = ADXF_AFS_FILE_MAX;
                    ret = ADXF_ERR_AFS_FILE;
                    goto done;
                }
                pt->nfile = pt->nentry =
                    (nmax < buf[AFS_NFILE]) ? nmax : buf[AFS_NFILE];
                
                pt->size = (sizeof(ADXF_PTINFO) +
                            ((pt->nfile + 1) * sizeof(Uint16)) + 2) /
                           4 * 4;
                *first = buf[AFS_FILES] / ADXF_SCT_SIZE;
                i = AFS_FILES + 1;
            } else {
                i = 1;
            }
            
            for (; i < ADXF_SCT_SIZE / 4; i += 2) {
                fsize[file++] = (buf[i] + ADXF_SCT_SIZE - 1) / ADXF_SCT_SIZE;
                if (file >= pt->nfile) {
                    ret = 0;
                    goto done;
                }
            }
            retry = 0;
        } else {
            retry++;
        }
    }
done:
    ADXF_Close(adxf);
    return ret;
}

Sint32 ADXF_AddPartition(Sint32 ptid, char *fname, void *ptinfo, Sint32 nmax)
{
    ADXF_PTINFO *pt = ptinfo;
    Sint32 ret;
    Sint32 fad;
    ADXF adxf;
    Sint32 atr;
    void *table_start;
    ADXF_ENTRY *files;
    ADXF_ENTRY *entry;
    Sint32 *buf;
    Sint32 file;
    Sint32 nentry;
    Sint32 retry;
    Sint32 i;

    ret = adxf_ChkPrmPt(ptid, ptinfo);
    if (ret < 0) {
        return ret;
    }
    if (ADXSTM_GetFad(fname, &fad) < 0) {
        return ADXF_ERR_FATAL;
    }
    if ((adxf = ADXF_Open(fname, &atr)) == NULL) {
        return ADXF_ERR_FATAL;
    }
    pt->next = g_adxf_partitions[ptid];
    ret = ADXF_ERR_FATAL;
    g_adxf_partitions[ptid] = ptinfo;
    pt->top = fad;
    pt->type = ADXF_PT_ADDED;
    
    table_start = (char *)pt + sizeof *pt;
    buf = (Sint32 *)(((Uint32)g_adxf_add_pt_buf + 32) & ~31);
    nentry = file = 0;
    pt->nfile = 0;
    files = (ADXF_ENTRY *)table_start;
    for (retry = 0; retry < ADXF_LOAD_RETRY;) {
        if (adxf_LoadData(adxf, 1, buf) > 0) {
            i = 0;
            if (pt->nfile == 0) {
                if (buf[AFS_NFILE] > ADXF_AFS_FILE_MAX) {
                    buf[AFS_NFILE] = ADXF_AFS_FILE_MAX;
                    ret = ADXF_ERR_AFS_FILE;
                    goto done;
                }
                pt->nfile = (nmax < buf[AFS_NFILE]) ? nmax : buf[AFS_NFILE];
                i = AFS_FILES;
            }
            while (i < ADXF_SCT_SIZE / 4) {
                if (buf[i] == 0) {
                    i += 2;
                } else {
                    Sint32 sector_round;

                    entry = &files[nentry++];
                    entry->fno = file;
                    
                    sector_round = ADXF_SCT_SIZE - 1;
                    entry->ofst = (buf[i++] + sector_round) / ADXF_SCT_SIZE;
                    entry->fsize = (buf[i++] + sector_round) / ADXF_SCT_SIZE;
                }
                file++;
                if (file >= pt->nfile) {
                    ret = 0;
                    goto done;
                }
            }
            retry = 0;
        } else {
            retry++;
        }
    }
done:
    pt->nentry = nentry;
    pt->size = pt->next->size + (pt->nentry * sizeof(ADXF_ENTRY)) +
               sizeof(ADXF_PTINFO);
    ADXF_Close(adxf);
    return ret;
}

Sint32 ADXF_GetPtinfoSize(Sint32 ptid)
{
    ADXF_PTINFO *pt;

    pt = g_adxf_partitions[ptid];
    return pt->size;
}

ADXF adxf_AllocAdxFs(void)
{
    ADXF adxf;
    Sint32 i;

    adxf = NULL;
    for (i = 0; i < ADXF_OBJ_MAX; i++) {
        if (g_adxf_objs[i].used == 0) {
            adxf = &g_adxf_objs[i];
            break;
        }
    }
    return adxf;
}

ADXF adxf_CreateAdxFs(void)
{
    ADXF adxf;

    adxf = adxf_AllocAdxFs();
    if (adxf == NULL) {
        return NULL;
    }
    adxf->stat = ADXF_STAT_STOP;
    adxf->stm = NULL;
    adxf->rdstpos = 0;
    adxf->rqnsct = 0;
    adxf->rdnsct = 0;
    adxf->used = 1;
    return adxf;
}

Sint32 adxf_SetFileInfo(ADXF adxf, char *fname)
{
    Sint32 ret;
    Sint32 fad;
    Sint32 fsize_sct;
    Sint32 fsize_byte;

    ret = ADXSTM_GetFad(fname, &fad);
    if (ret < 0) {
        return ret;
    }
    ret = ADXSTM_GetFsizeSct(fname, &fsize_sct);
    if (ret < 0) {
        return ret;
    }
    ret = ADXSTM_GetFsizeByte(fname, &fsize_byte);
    if (ret < 0) {
        return ret;
    }
    adxf->fad = fad;
    adxf->fsize_sct = fsize_sct;
    adxf->fsize_byte = fsize_byte;
    return 0;
}

ADXF ADXF_Open(char *fname, void *atr)
{
    ADXF adxf;
    Sint32 ret;

    ADXCRS_Lock();
    adxf = adxf_CreateAdxFs();
    
    if (adxf != NULL) {
        ret = adxf_SetFileInfo(adxf, fname);
        if (ret < 0) {
            ADXF_Close(adxf);
            adxf = NULL;
        }
    } else {
    }
    ADXCRS_Unlock();
    return adxf;
}

Sint32 adxf_SetAfsFileInfo(ADXF adxf, Sint32 ptid, Sint32 flid)
{
    Sint32 ret;
    Sint32 ofst;
    Sint32 nsct;

    ret = ADXF_GetFileRange(ptid, flid, &ofst, &nsct);
    if (ret < 0) {
        return ADXF_ERR_PRM;
    }
    adxf->fad = ofst;
    adxf->fsize_sct = nsct;
    adxf->fsize_byte = (Sint32)((Uint32)nsct * ADXF_SCT_SIZE);
    return 0;
}

ADXF ADXF_OpenAfs(Sint32 ptid, Sint32 flid)
{
    ADXF adxf;
    Sint32 ret;

    ADXCRS_Lock();
    adxf = adxf_CreateAdxFs();
    
    if (adxf != NULL) {
        ret = adxf_SetAfsFileInfo(adxf, ptid, flid);
        if (ret < 0) {
            ADXF_Close(adxf);
            adxf = NULL;
        }
    } else {
    }
    ADXCRS_Unlock();
    return adxf;
}

void adxf_CloseSjStm(ADXF adxf)
{
    if (adxf->stm != NULL) {
        ADXSTM_Close(adxf->stm);
        adxf->stm = NULL;
    }
    if (adxf->sj != NULL) {
        SJ_Destroy(adxf->sj);
        adxf->sj = NULL;
    }
}

void ADXF_Close(ADXF adxf)
{
    if (adxf != NULL) {
        ADXCRS_Lock();
        if (adxf->stat == ADXF_STAT_READING) {
            ADXF_Stop(adxf);
        }
        memset(adxf, 0, sizeof(ADXF_OBJ));
        ADXCRS_Unlock();
    }
}

Sint32 ADXF_ReadSj(ADXF adxf, Sint32 nsct, SJ sj)
{
    ADXSTM stm;
    Sint32 rest;

    if (adxf == NULL) {
        return ADXF_ERR_PRM;
    }
    if (nsct < 0) {
        return ADXF_ERR_PRM;
    }
    if (sj == NULL) {
        return ADXF_ERR_PRM;
    }
    if (adxf->stat == ADXF_STAT_READING) {
        return 0;
    }
    if (adxf->stm != NULL) {
        return ADXF_ERR_FATAL;
    }
    ADXCRS_Lock();
    adxf->rdstpos = (Sint32)((Uint32)adxf->fad + (Uint32)adxf->skpos);
    
    adxf->rqnsct =
        (nsct <
         (rest = (Sint32)((Uint32)adxf->fsize_sct - (Uint32)adxf->skpos)))
            ? nsct
            : rest;
    adxf->rdnsct = 0;
    stm = ADXSTM_OpenRange(adxf->rdstpos, adxf->rqnsct, sj);
    if (stm == NULL) {
        nsct = ADXF_ERR_FATAL;
    } else {
        adxf->stm = stm;
        adxf->stat = ADXF_STAT_READING;
        ADXSTM_Start(adxf->stm);
        nsct = adxf->rqnsct;
    }
    ADXCRS_Unlock();
    return nsct;
}

Sint32 ADXF_ReadNw(ADXF adxf, Sint32 nsct, void *buf)
{
    SJ sj;
    Sint32 n;

    if (adxf == NULL) {
        return ADXF_ERR_PRM;
    }
    if (nsct < 0) {
        return ADXF_ERR_PRM;
    }
    if (buf == NULL) {
        return ADXF_ERR_PRM;
    }
    if (adxf->stat == ADXF_STAT_READING) {
        return 0;
    }
    if (adxf->sj != NULL) {
        return ADXF_ERR_FATAL;
    }
    sj = SJRBF_Create(buf, (Sint32)((Uint32)nsct * ADXF_SCT_SIZE), 0);
    if (sj == NULL) {
        return ADXF_ERR_INTERNAL;
    }
    ADXCRS_Lock();
    if ((n = ADXF_ReadSj(adxf, nsct, sj)) <= 0) {
        SJ_Destroy(sj);
    } else {
        adxf->sj = sj;
    }
    ADXCRS_Unlock();
    return n;
}

Sint32 ADXF_Stop(ADXF adxf)
{
    Sint32 ofst;

    if (adxf == NULL) {
        return ADXF_ERR_PRM;
    }
    if (adxf->stm == NULL) {
        return ADXF_ERR_FATAL;
    }
    
    if (adxf->stat == ADXF_STAT_STOP) {
    } else {
        ADXCRS_Lock();
        ADXSTM_Stop(adxf->stm);
        ADXSTM_GetCurOfst(adxf->stm, &ofst);
        adxf->rdnsct = ofst;
        adxf_CloseSjStm(adxf);
        adxf->stat = ADXF_STAT_STOP;
        ADXCRS_Unlock();
    }
    return adxf->skpos;
}

void adxf_ExecOne(ADXF adxf)
{
    Sint32 ofst;

    if (adxf->stat == ADXF_STAT_READING) {
        adxf->stat = ADXSTM_GetStat(adxf->stm);
        ADXSTM_GetCurOfst(adxf->stm, &ofst);
        adxf->rdnsct = ofst;
        if (adxf->stat == ADXF_STAT_READEND || adxf->stat == ADXF_STAT_ERROR) {
            adxf->skpos = (Sint32)((Uint32)adxf->skpos + (Uint32)adxf->rdnsct);
            adxf_CloseSjStm(adxf);
        }
    }
}

void ADXF_ExecServer(void)
{
    Sint32 i;

    ADXCRS_Lock();
    for (i = 0; i < ADXF_OBJ_MAX; i++) {
        if (g_adxf_objs[i].used == 1) {
            adxf_ExecOne(&g_adxf_objs[i]);
        }
    }
    ADXCRS_Unlock();
}

Sint32 ADXF_Seek(ADXF adxf, Sint32 pos, Sint32 type)
{
    if (adxf == NULL) {
        return ADXF_ERR_PRM;
    }
    if (type == ADXF_SEEK_SET) {
        adxf->skpos = pos;
    } else if (type == ADXF_SEEK_CUR) {
        adxf->skpos += pos;
    } else if (type == ADXF_SEEK_END) {
        adxf->skpos = adxf->fsize_sct + pos;
    }
    if (adxf->skpos < 0) {
        adxf->skpos = 0;
    } else if (adxf->skpos > adxf->fsize_sct) {
        adxf->skpos = adxf->fsize_sct;
    }
    return adxf->skpos;
}

Sint32 ADXF_Tell(ADXF adxf)
{
    if (adxf == NULL) {
        return ADXF_ERR_PRM;
    }
    return adxf->skpos;
}

Sint32 ADXF_GetFsizeSct(ADXF adxf)
{
    if (adxf == NULL) {
        return ADXF_ERR_PRM;
    }
    return adxf->fsize_sct;
}

Sint32 ADXF_GetFsizeByte(ADXF adxf)
{
    if (adxf == NULL) {
        return ADXF_ERR_PRM;
    }
    return adxf->fsize_byte;
}

Sint32 ADXF_GetNumReqSct(ADXF adxf, Sint32 *rdstpos)
{
    if (adxf == NULL) {
        *rdstpos = 0;
        return ADXF_ERR_PRM;
    }
    *rdstpos = adxf->rdstpos;
    return adxf->rqnsct;
}

Sint32 ADXF_GetNumReadSct(ADXF adxf)
{
    if (adxf == NULL) {
        return ADXF_ERR_PRM;
    }
    return adxf->rdnsct;
}

Sint32 ADXF_GetStat(ADXF adxf)
{
    if (adxf == NULL) {
        return ADXF_ERR_PRM;
    }
    return adxf->stat;
}

Sint32 adxf_ChkPrmGfr(Sint32 ptid, Sint32 flid)
{
    ADXF_PTINFO *pt;

    if (ptid >= ADXF_PART_MAX) {
        return ADXF_ERR_PRM;
    }
    pt = g_adxf_partitions[ptid];
    if (flid >= pt->nfile) {
        return ADXF_ERR_PRM;
    }
    return 0;
}

Sint32 ADXF_GetFileRange(Sint32 ptid, Sint32 flid, Sint32 *fad, Sint32 *fnsct)
{
    Sint32 ret;
    ADXF_PTINFO *pt;
    ADXF_ENTRY *base;
    ADXF_ENTRY *entry;
    Uint16 *tbl;
    Uint16 *fsize;
    Sint32 top;
    Sint32 i;

    ret = adxf_ChkPrmGfr(ptid, flid);
    if (ret < 0) {
        *fad = -1;
        *fnsct = -1;
        goto end;
    }
    for (pt = g_adxf_partitions[ptid]; pt->next != NULL; pt = pt->next) {
        base = (ADXF_ENTRY *)((char *)pt + sizeof *pt);
        for (i = 0; i < pt->nentry; i++) {
            entry = &base[i];
            if (entry->fno == flid) {
                *fad = pt->top + entry->ofst;
                *fnsct = entry->fsize;
                goto end;
            }
        }
    }
    tbl = (Uint16 *)((char *)pt + sizeof *pt);
    top = *tbl;
    fsize = tbl + 1;
    for (i = 0; i < flid; i++) {
        top += fsize[i];
    }
    *fad = top + pt->top;
    *fnsct = fsize[flid];
end:
    return ret;
}
