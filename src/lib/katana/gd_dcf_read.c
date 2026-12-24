/* @unit 0c0fe010-0c0fe224 @fill 00 @shc 5.1r13 */
extern void gdGdcInitSystem(void);
extern int gdGdcReqCmd(int, int *);
extern void syCacheOCBI(unsigned int, unsigned int);
extern void cache_purge_range(unsigned int, unsigned int);
extern int gdGdcReqDmaTrans(int, int *);
typedef struct {
    int error, detail, position, limit;
} DriveReply;
extern int gdGdcGetCmdStat(int, DriveReply *);
extern void gdGdcReadAbort(void);

int gdDcfInit_(void)
{
    gdGdcInitSystem();
    return 1;
}

int gdDcfRead_(int first, unsigned int count, unsigned int address, int mode)
{
    int args[4], command, status;
    int *destination;
    unsigned int bus_address;

    args[0] = first;
    args[1] = count;
    args[3] = 0;
    destination = &args[2];
    bus_address = address & 0x1fffffffU;
    if (mode == 1) {
        command = 17;
        *destination = bus_address;
    } else if (mode == 0) {
        command = 16;
        *destination = bus_address | 0xa0000000U;
    } else {
        return -18;
    }
    status = gdGdcReqCmd(command, args);
    if (status != 0 && (((int)address >> 28) & 14) != 10) {
        if ((address & 31) == 0)
            syCacheOCBI(address, count << 11);
        else
            cache_purge_range(address, count << 11);
    }
    return status;
}

void gdDcfReqGdRd_(int first, int second)
{
    int args[2];
    args[0] = first;
    args[1] = second;
    gdGdcReqCmd(28, args);
}

int gdDcfTrans32_(int channel, unsigned int address, unsigned int size)
{
    int args[2], status;

    args[0] = address;
    args[1] = size;
    status = gdGdcReqDmaTrans(channel, args);
    if (status == 0 && size != 0 && (((int)address >> 28) & 15) != 10) {
        if ((address & 31) == 0)
            syCacheOCBI(address, size);
        else
            cache_purge_range(address, size);
    }
    return status;
}

int gdDcfRepStat_(int channel, int *values)
{
    DriveReply reply;
    int status, position;
    status = gdGdcGetCmdStat(channel, &reply);
    position = reply.position;
    switch (status) {
    case 0:
        status = 0;
        break;
    case 1:
        status = 4;
        values[0] = position;
        values[2] = reply.limit;
        break;
    case 2:
        status = 1;
        values[0] = position;
        break;
    case 3:
        status = 65;
        break;
    case 4:
        status = 67;
        break;
    case -1:
        values[1] = reply.detail;
        status = 5;
        switch (reply.error) {
        case 0:
            values[0] = -27;
            break;
        case 1:
            values[0] = -28;
            break;
        case 2:
            values[0] = -29;
            break;
        case 3:
            values[0] = -30;
            break;
        case 4:
            values[0] = -31;
            break;
        case 5:
            values[0] = -32;
            break;
        case 6:
            values[0] = -33;
            break;
        case 7:
            values[0] = -34;
            break;
        case 11:
            values[0] = -35;
            break;
        case 16:
            values[0] = -36;
            break;
        default:
            values[0] = -26;
            break;
        }
    }
    return status;
}

void gdDcfStop_(void)
{
    gdGdcReadAbort();
}

void gdDcfSeek_(int first)
{
    int args[2];
    args[0] = first;
    args[1] = 0;
    gdGdcReqCmd(27, args);
}

void gdDcfReset_(void)
{
    int status = gdGdcReqCmd(24, 0);
    (void)status;
}
