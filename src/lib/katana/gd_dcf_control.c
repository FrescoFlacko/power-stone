/* @unit 0c0fe224-0c0fe370 @fill 00 */
extern unsigned char k_gdfs_gd_dcf[];
extern int gdGdcGetDrvStat(void);
extern int gdGdcCheckDmaTrans(void);
extern int gdGdcReqCmd(int command, int *arguments);
extern void gdGdcExecServer(void);
extern void gdGdcReset(void);

int gdDcfGetDrvStat_(void)
{
    int status;
    status = gdGdcGetDrvStat();
    if (status == 1) {
        status = 0;
        return status;
    }
    return 1;
}

void gdDcfChkDmaTrans_(void)
{
    int status = gdGdcCheckDmaTrans();
    (void)status;
}

void gdDcfDaPlay_(int first, int second, int third)
{
    int args[4];
    args[0] = first;
    args[1] = second;
    args[2] = third;
    args[3] = 0;
    gdGdcReqCmd(20, args);
}

void gdDcfDaPlay2_(int first, int second, int third)
{
    int args[4];
    args[0] = first;
    args[1] = second;
    args[2] = third;
    args[3] = 0;
    gdGdcReqCmd(21, args);
}

void gdDcfDaPause_(void)
{
    int status = gdGdcReqCmd(22, 0);
    (void)status;
}

void gdDcfDaRelease_(int first)
{
    int args[2];
    args[0] = first;
    args[1] = 0;
    gdGdcReqCmd(23, args);
}

void gdDcfGetToc_(int first, int second)
{
    int args[2];
    args[0] = first;
    args[1] = second;
    gdGdcReqCmd(19, args);
}

void gdDcfGetScd_(int first, int second, int third)
{
    int args[4];
    args[0] = first;
    args[1] = second;
    args[2] = third;
    args[3] = 0;
    gdGdcReqCmd(34, args);
}

int gdDcfSvr_(void)
{
    gdGdcExecServer();
    return 1;
}

void gdDcfSoftReset_(void)
{
    gdGdcReset();
}

void gdDcfReqStat_(int first, int second, int third, int fourth)
{
    int args[4];
    args[0] = first;
    args[1] = second;
    args[2] = third;
    args[3] = fourth;
    gdGdcReqCmd(36, args);
}

void gdDcfGetVer_(int first)
{
    int args[2];
    args[0] = first;
    args[1] = 0;
    gdGdcReqCmd(40, args);
}

unsigned char *gdFsGetGdDcf(void)
{
    return k_gdfs_gd_dcf;
}
