/* @unit 0c0efdc0-0c0f0260 @fill 00:00:0900 @poolalign 32 @shc 5.0r28 -extra=a=c00 -speed */
typedef struct {
    char *lib;
    int ref;
} OvEntry;

typedef struct {
    int num;
    int unk4;
    OvEntry ent[1];
} OvLibTbl;

#define ov_lib_tbl (*(OvLibTbl **)0x8c00fff0)
#define ov_lib_max (*(int *)0x8c00fff4)

extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
extern int umemcmp(void *a, void *b, int n);
extern unsigned char k_ov_lib_handle_start_mark[16];
extern unsigned char k_ov_lib_handle_end_mark[16];
void ovInit(OvLibTbl *tbl, int max);

void ov_interrupt_lock(int *mask)
{
    *mask = _builtin_get_imask();
    _builtin_set_imask(15);
}

void ov_interrupt_unlock(int *mask)
{
    _builtin_set_imask(*mask);
}

OvLibTbl *ovGetLibTbl(int *max)
{
    OvLibTbl *tbl;
    tbl = ov_lib_tbl;
    if (tbl == 0) {
        ovInit((OvLibTbl *)0x8c00fc00, 120);
    }
    tbl = ov_lib_tbl;
    *max = ov_lib_max;
    return tbl;
}

int ovSearchLib(char *lib)
{
    int max;
    OvLibTbl *tbl;
    int i;
    tbl = ovGetLibTbl(&max);
    for (i = 0; i < tbl->num; i++) {
        if (lib == tbl->ent[i].lib) {
            return i;
        }
    }
    return -3;
}

int ovSearchLibByUuid(void *uuid)
{
    int max;
    OvLibTbl *tbl;
    int i;
    char *lib;
    tbl = ovGetLibTbl(&max);
    for (i = 0; i < tbl->num; i++) {
        lib = tbl->ent[i].lib;
        if (umemcmp(uuid, lib + 16, 16) == 0) {
            return i;
        }
    }
    return -2;
}

void ovInit(OvLibTbl *tbl, int max)
{
    ov_lib_tbl = tbl;
    ov_lib_max = max;
}

void ovFinish(void)
{
}

char *ovLibOpen(void *uuid)
{
    int mask;
    int max;
    OvLibTbl *tbl;
    int i;
    char *lib;
    OvEntry *ent;
    ov_interrupt_lock(&mask);
    tbl = ovGetLibTbl(&max);
    i = ovSearchLibByUuid(uuid);
    if (i >= 0) {
        lib = (ent = &tbl->ent[i])->lib;
        ent->ref++;
    } else {
        lib = 0;
    }
    ov_interrupt_unlock(&mask);
    return lib;
}

void ovLibClose(void *uuid)
{
    int mask;
    int max;
    OvLibTbl *tbl;
    int i;
    int r;
    ov_interrupt_lock(&mask);
    tbl = ovGetLibTbl(&max);
    i = ovSearchLibByUuid(uuid);
    if (i >= 0) {
        tbl->ent[i].ref--;
        r = 0;
    } else {
        r = -2;
    }
    ov_interrupt_unlock(&mask);
}

int ovLibEntryTbl(char *lib)
{
    int mask;
    int max;
    OvLibTbl *tbl;
    register int i;
    ov_interrupt_lock(&mask);
    tbl = ovGetLibTbl(&max);
    i = ovSearchLibByUuid(lib + 16);
    if (i < 0) {
        i = tbl->num;
        tbl->ent[i].lib = lib;
        tbl->ent[i].ref = 0;
        tbl->num++;
    }
    ov_interrupt_unlock(&mask);
    return 0;
}

int ovLibDeleteTbl(char *lib)
{
    int mask;
    int max;
    OvLibTbl *tbl;
    int i;
    int index;
    int result;
    ov_interrupt_lock(&mask);
    tbl = ovGetLibTbl(&max);
    index = ovSearchLib(lib);
    if (index >= 0) {
        tbl->num--;
        for (i = index; i < tbl->num; i++) {
            tbl->ent[i].lib = tbl->ent[(unsigned)(i + 1)].lib;
            tbl->ent[i].ref = tbl->ent[(unsigned)(i + 1)].ref;
        }
        tbl->ent[i].lib = 0;
        tbl->ent[i].ref = 0;
        result = 0;
    } else {
        result = -2;
    }
    ov_interrupt_unlock(&mask);
    return result;
}

int ov_lib_get_header_word(int a4)
{
    return *(int *)(a4 + 0x0);
}

typedef struct {
    char pad[4];
    signed char first, second;
} Header;
void ov_lib_get_version_bytes(Header *p, signed char *first, signed char *second)
{
    *first = p->first;
    *second = p->second;
}

int ov_lib_get_uuid_ptr(int a4)
{
    return a4 + 0x10;
}

typedef struct {
    char header[16];
    unsigned char uuid[16];
} OvLibInfo;

typedef struct {
    OvLibInfo info;
    OvLibInfo ent[1];
} OvLibList;

int ovMdlEntryTbl(OvLibList *list)
{
    unsigned char *start = k_ov_lib_handle_start_mark;
    unsigned char *end = k_ov_lib_handle_end_mark;
    int i;
    OvLibInfo *ent;
    if (umemcmp(list->ent[0].uuid, start, 16) != 0) {
        return -1;
    }
    for (i = 1;; i++) {
        ent = &list->ent[i];
        if (umemcmp(ent->uuid, end, 16) == 0) {
            break;
        }
        ovLibEntryTbl((char *)ent);
    }
    return 0;
}

int ovMdlDeleteTbl(OvLibList *list)
{
    unsigned char *start = k_ov_lib_handle_start_mark;
    unsigned char *end = k_ov_lib_handle_end_mark;
    int i;
    OvLibInfo *ent;
    if (umemcmp(list->ent[0].uuid, start, 16) != 0) {
        return -1;
    }
    for (i = 1;; i++) {
        ent = &list->ent[i];
        if (umemcmp(ent->uuid, end, 16) == 0) {
            break;
        }
        ovLibDeleteTbl((char *)ent);
    }
    return 0;
}

void ov_jump_p2_uncached(void (*func)(void))
{
    ((void (*)(void))((unsigned int)func | 0xa0000000))();
}
