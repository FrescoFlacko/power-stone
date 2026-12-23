/* @unit 0c0e50ec-0c0e5178 @shc 5.1r13 */

struct BroadcastConfig {
    char reserved[12];
    signed char region;
};

extern void kbCfgIni(int);
extern void *sysinfo_bios_get_id(void);
extern int syCblCheckCable(void);

int syCblCheckBroadcast(void)
{
    int broadcast;
    struct BroadcastConfig *config;

    kbCfgIni(0);
    config = sysinfo_bios_get_id();
    switch (config->region) {
    case '1':
        broadcast = 1;
        break;
    case '2':
        broadcast = 2;
        break;
    case '3':
        broadcast = 3;
        break;
    case '0':
    default:
        broadcast = 0;
        break;
    }
    return broadcast;
}

int sys_get_video_standard(void)
{
    int cable = syCblCheckCable();
    int broadcast = syCblCheckBroadcast();

    if (cable == 0)
        return 1;
    switch (broadcast) {
    case 1:
    case 3:
        return 2;
    case 2:
    case 0:
    default:
        return 0;
    }
}
