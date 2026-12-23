/* @unit 0c1068e4-0c106994 @fill 00 -cpu=sh3 */
typedef struct ADXSTM_OBJ {
    int used;
    int stat;
    void *file;
} ADXSTM_OBJ;
extern int gdFsTell(void *);
extern int gdFsGetStat(void *);
extern int gdFsLoadDir(void *, int *);

int ADXSTM_Tell(ADXSTM_OBJ *stm)
{
    ADXSTM_OBJ *obj = stm;
    if (obj->file != 0) {
        return gdFsTell(obj->file);
    }
    return 0;
}

void ADXSTM_GetGdfsStat(ADXSTM_OBJ *stream, int *status)
{
    ADXSTM_OBJ *f = stream;
    *status = gdFsGetStat(f->file);
}

int ADXSTM_GetFad(void *handle, int *fad)
{
    int info[3];
    int result = gdFsLoadDir(handle, info);
    *fad = info[0];
    return result;
}

int ADXSTM_GetFsizeSct(void *handle, int *sectors)
{
    int info[3];
    int result = gdFsLoadDir(handle, info);
    *sectors = (info[1] + 2047) / 2048;
    return result;
}

int ADXSTM_GetFsizeByte(void *handle, int *bytes)
{
    int info[3];
    int result = gdFsLoadDir(handle, info);
    *bytes = info[1];
    return result;
}
