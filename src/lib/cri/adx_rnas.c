/* @unit 0c105c04-0c105d18 -cpu=sh3 */
extern void mwRnaInit();
extern void mwRnaFinish();
extern void mwRnaCreate();
extern int mwRnaStop();
extern int mwRnaDestroy();
extern void mwRnaStart();
extern void mwRnaSetTransSw();
extern void mwRnaSetPlaySw();
extern void mwRnaGetTime();
extern void mwRnaGetNumData();
extern void mwRnaGetStat();
extern void mwRnaExecServer();
extern void mwRnaSetStartSmpl();
extern void mwRnaSetNumChan();
extern void mwRnaSetSfreq();
extern void mwRnaSetOutVol();
extern void mwRnaSetOutPan();
extern void mwRnaSetBitPerSmpl();
extern void mwRnaGetSfreq();
extern void mwRnaGetOutPan();
extern void mwRnaGetBitPerSmpl();
extern void mwRnaSetStmHdInfo();
void ADXRNA_Init(void)
{
    mwRnaInit();
}
void ADXRNA_Finish(void)
{
    mwRnaFinish();
}
void thunk_ADXRNA_Create(void)
{
    mwRnaCreate();
}
int ADXRNA_Destroy(void *r)
{
    mwRnaStop(r);
    return mwRnaDestroy(r);
}
void ADXRNA_Start(void)
{
    mwRnaStart();
}
void ADXRNA_Stop(void *r)
{
    mwRnaStop(r);
}
void ADXRNA_SetTransSw(void)
{
    mwRnaSetTransSw();
}
void ADXRNA_SetPlaySw(void)
{
    mwRnaSetPlaySw();
}
void ADXRNA_GetTime(void)
{
    mwRnaGetTime();
}
void ADXRNA_GetNumData(void)
{
    mwRnaGetNumData();
}
int ADXRNA_GetNumRoom(void)
{
    return 0;
}
void ADXRNA_GetStat(void)
{
    mwRnaGetStat();
}
void ADXRNA_ExecServer(void)
{
    mwRnaExecServer();
}
void ADXRNA_SetStartSmpl(void)
{
    mwRnaSetStartSmpl();
}
void ADXRNA_SetNumChan(void)
{
    mwRnaSetNumChan();
}
void ADXRNA_SetSfreq(void)
{
    mwRnaSetSfreq();
}
void ADXRNA_SetOutVol(void)
{
    mwRnaSetOutVol();
}
void ADXRNA_SetOutPan(void)
{
    mwRnaSetOutPan();
}
void ADXRNA_SetBitPerSmpl(void)
{
    mwRnaSetBitPerSmpl();
}
void ADXRNA_GetSfreq(void)
{
    mwRnaGetSfreq();
}
void ADXRNA_GetOutVol(void)
{
    mwRnaGetOutPan();
}
void ADXRNA_GetOutPan(void)
{
    mwRnaGetOutPan();
}
void ADXRNA_GetBitPerSmpl(void)
{
    mwRnaGetBitPerSmpl();
}
void ADXRNA_ClearBuf(void)
{
}
void ADXRNA_SetPcmType(void)
{
}
void ADXRNA_SetTotalNumSmpl(void)
{
}
void ADXRNA_SetWavFname(void)
{
}
int ADXRNA_SetStmHdInfo(void *a, void *b)
{
    int v;
    mwRnaSetStmHdInfo(a, b, &v);
    return v;
}
