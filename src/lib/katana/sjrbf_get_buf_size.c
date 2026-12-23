/* @unit 0c108b4c-0c108b50 @fill 00 */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef float Float;
typedef struct _UUID {
    Uint32 Data1;
    Uint16 Data2;
    Uint16 Data3;
    Uint8 Data4[8];
} UUID;
typedef struct {
    char *data;
    Sint32 len;
} SJCK;
typedef struct {
    struct _sj_vtbl *vtbl;
} SJ_OBJ;
typedef SJ_OBJ *SJ;
typedef struct _sj_vtbl {
    void (*QueryInterface)();
    void (*AddRef)();
    void (*Release)();
    void (*Destroy)(SJ sj);
    UUID *(*GetUuid)(SJ sj);
    void (*Reset)(SJ sj);
    void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
    void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
    void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
    Sint32 (*GetNumData)(SJ sj, Sint32 id);
    Sint32 (*IsGetChunk)(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte);
    void (*EntryErrFunc)(SJ sj, void (*func)(void *obj, Sint32 ecode),
                         void *obj);
} SJ_IF;
typedef struct _adxamp_obj *ADXAMP;
extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
typedef unsigned long size_t;
extern void *memset(void *s, int c, size_t n);
typedef struct _adxamp_obj {
    Sint8 used;
    Sint8 stat;
    Sint8 maxnch;
    SJ sji[2];
    SJ sjo[2];
    Sint32 nsmpl[2];
    Sint32 nch;
    Sint32 sfreq;
    Float frmlen;
    Float frmprd;
    Sint32 nfrm;
} ADXAMP_OBJ;
typedef struct {
    Sint32 peak;
    Sint32 pos;
    Sint32 sfreq;
    Sint32 nsmpl;
} AMP_FRAME;
extern Sint32 adxamp_init_count;
extern ADXAMP_OBJ adxamp_objects[8];
typedef struct _adxamp_obj * sa2__adxamp_obj_p1;
void ADXAMP_Init(void);
void ADXAMP_Finish(void);
sa2__adxamp_obj_p1 ADXAMP_Create(long maxnch, SJ_OBJ * *sji, SJ_OBJ * *sjo);
void ADXAMP_Destroy(struct _adxamp_obj * amp);
long ADXAMP_GetStat(struct _adxamp_obj * amp);
void ADXAMP_Start(struct _adxamp_obj * amp);
void ADXAMP_Stop(struct _adxamp_obj * amp);
void adxamp_extract(struct _adxamp_obj * amp);
void sofdec_adxamp_exec_hndl(struct _adxamp_obj * amp);
void sofdec_adxamp_exec_server(void);
long sofdec_adxamp_get_extract_num_smpl(struct _adxamp_obj * amp);
void sofdec_adxamp_set_sfreq(struct _adxamp_obj * amp, long sfreq);
long SJRBF_GetBufSize(struct _adxamp_obj * amp);
void sofdec_adxamp_set_frm_len(struct _adxamp_obj * amp, float frmlen);
float sofdec_adxamp_get_frm_len(struct _adxamp_obj * amp);
void sofdec_adxamp_set_frm_prd(struct _adxamp_obj * amp, float frmprd);
float sofdec_adxamp_get_frm_prd(struct _adxamp_obj * amp);

long SJRBF_GetBufSize(struct _adxamp_obj * amp)
{
    return amp->sfreq;
}
