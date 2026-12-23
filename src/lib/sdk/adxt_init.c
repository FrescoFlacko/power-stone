/* @unit 0c0f4644-0c0f46d0 @fill 00 -cpu=sh3 -extra=a=400 */
/* CRI ADXT library start-up and shut-down. */
extern void ADXF_Init(void);
extern void SJRBF_Init(void);
extern void SJMEM_Init(void);
extern void ADXCRS_Init(void);
extern void ADXRNA_Init(void);
extern void ADXSTM_Init(void);
extern void ADXSJD_Init(void);
extern void ADXERR_Init(void);
extern void ADXRNA_Finish(void);
extern void ADXSJD_Finish(void);
extern void ADXSTM_Finish(void);
extern void *memset(void *, int, unsigned int);
extern unsigned char g_adxt_objs[928];

void ADXT_Init(void)
{
    ADXF_Init();
    SJRBF_Init();
    SJMEM_Init();
    ADXCRS_Init();
    ADXRNA_Init();
    ADXSTM_Init();
    ADXSJD_Init();
    ADXERR_Init();
    memset(g_adxt_objs, 0, sizeof(g_adxt_objs));
}

void adxt_init_entry(void)
{
    ADXT_Init();
}

void ADXT_Finish(void)
{
    ADXRNA_Finish();
    ADXSJD_Finish();
    ADXSTM_Finish();
}
