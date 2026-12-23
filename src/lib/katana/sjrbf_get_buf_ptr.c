/* @unit 0c108b48-0c108b4c @fill 00 */
/* Adapted from the Sonic Adventure 2 SDK decompilation, middleware/sj_rbf.c. */
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
#define get_imask() _builtin_get_imask()
#define set_imask(n) _builtin_set_imask(n)
#define IMASK_ALL 15
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned long Uint32;
typedef int Bool;
#define FALSE 0
#define TRUE 1
#define NULL ((void *)0)
extern void *memset(void *buf, int val, unsigned int size);
extern void *memcpy(void *dst, const void *src, unsigned int size);

#define SJ_LIN_FREE 0
#define SJ_LIN_DATA 1

#define SJ_ERR_PRM (-3)

typedef struct _UUID {
    Uint32 Data1;
    Uint16 Data2;
    Uint16 Data3;
    Uint8 Data4[8];
} UUID;

typedef struct {
    char *data;
    int len;
} SJCK;

typedef struct {
    struct _sj_vtbl *vtbl;
} SJ_OBJ;
typedef SJ_OBJ *SJ;

typedef struct _sj_vtbl {
    void (*QueryInterface)();
    void (*AddRef)();
    void (*Release)();

    void (*Destroy)(SJ_OBJ *sj);

    UUID *(*GetUuid)(SJ_OBJ *sj);

    void (*Reset)(SJ_OBJ *sj);

    void (*GetChunk)(SJ_OBJ *sj, int id, int nbyte, SJCK *ck);

    void (*UngetChunk)(SJ_OBJ *sj, int id, SJCK *ck);

    void (*PutChunk)(SJ_OBJ *sj, int id, SJCK *ck);

    int (*GetNumData)(SJ_OBJ *sj, int id);

    int (*IsGetChunk)(SJ_OBJ *sj, int id, int nbyte, int *rbyte);

    void (*EntryErrFunc)(SJ_OBJ *sj, void (*func)(void *obj, int ecode),
                         void *obj);
} SJ_IF;

#define OBJ_MAX 64

#define MIN(a, b) (((a) < (b)) ? (a) : (b))

struct sjrbf {
    SJ_OBJ sj;
    Bool used;
    UUID *uuid;
    int ndata;
    int nfree;
    int free_pos;
    int data_pos;
    char *buf;
    int bsize;
    int xsize;

    void (*err_func)(void *obj, int ecode);
    void *err_obj;
};

extern const UUID sjrbf_uuid;

int SJRBF_Lock(void);
void SJRBF_Unlock(struct sjrbf *rbf, int mask);
void SJRBF_Error(void);
void SJRBF_Destroy(SJ_OBJ *sj);
UUID *SJRBF_GetUuid(SJ_OBJ *sj);
void SJRBF_EntryErrFunc(SJ_OBJ *sj, void (*func)(void *obj, int ecode),
                        void *obj);
void SJRBF_Reset(SJ_OBJ *sj);
int SJRBF_GetNumData(SJ_OBJ *sj, int id);
void SJRBF_GetChunk(SJ_OBJ *sj, int id, int nbyte, SJCK *ck);
void SJRBF_PutChunk(SJ_OBJ *sj, int id, SJCK *ck);
void SJRBF_UngetChunk(SJ_OBJ *sj, int id, SJCK *ck);
int SJRBF_IsGetChunk(SJ_OBJ *sj, int id, int nbyte, int *rbyte);

extern SJ_IF sjrbf_vtbl;

extern int sjrbf_init_cnt;
extern struct sjrbf sjrbf_obj[OBJ_MAX];

char *SJRBF_GetBufPtr(SJ_OBJ *sj)
{
    struct sjrbf *rbf = (struct sjrbf *)sj;

    return rbf->buf;
}
