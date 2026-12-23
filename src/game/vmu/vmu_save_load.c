/* @unit 0c010160-0c011dec @fill 00 -extra=a=400 -macsave=1 */
#include "game/globals.h"

typedef struct {
    int port;
    int op;
    int status;
    int fc;
    int f10;
    int save;
    int game;
    int exec;
    int free0;
    int free1;
} VmuSlot;
typedef struct {
    char f0[9];
    char pad9;
    short fa;
    int fc;
    int f10;
    char f14;
    char f15;
    char f16;
    char f17;
    char f18;
    char f19;
    char f1a;
    char f1b;
    char f1c;
    char f1d[2][8];
} SaveOptionsView;
typedef struct {
    signed char c[4];
} Name;
typedef struct {
    short a, b, c;
} Rec;
typedef struct {
    short year;
    char month;
    char day;
    char hour;
    char minute;
    char second;
    char dayofweek;
    char reserved[2];
} RtcDate;
typedef struct {
    unsigned short year;
    unsigned char month;
    unsigned char day;
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    unsigned char dayofweek;
} BackupTime;
typedef struct {
    RtcDate date;
    char f0a[10];
    char f14[10][4];
    short f3c[10][3];
    char f78[10];
    char f82[10][4];
    short faa[10];
    char fbe;
    char fbf;
    char fc0;
    char padc1;
    char fc2;
    char fc3;
    char padc4[2];
    char fc6;
    char padc7;
    SaveOptionsView options;
} SaveBuffer;
typedef struct {
    char vms_comment[18];
    char btr_comment[34];
    char game_name[16];
    void *icon_palette;
    void *icon_data;
    short icon_num;
    short icon_speed;
    void *visual_data;
    short visual_type;
    short reserved;
    void *save_data;
    int save_size;
} BackupHeader;
typedef struct {
    char p0[0x48];
    int size;
} FileImage;
extern int pdVmsLcdIsReady(void *);
extern int pdLcdGetDirection(void *);
extern void pdVmsLcdWrite(void *, void *, int);
extern VmuSlot g_vmu_port_slots[8];
extern int buIsExistFile(int port, char *name);
extern int buFindExecFile(int port, char *name);
extern int buGetDiskFree(int port, int kind);
typedef struct {
    char p0[0x12e];
    unsigned char count;
} VmgameImage;
extern VmgameImage g_vmu_vmgame_buf;
extern unsigned int g_vmu_ctl;
extern void *memset(void *s, int c, unsigned int n);
extern void buInit(int ports, int mask, int arg, void (*cb)(void));
extern void buExit(void);
extern int buUnmount(int port);
extern int buMountDisk(int port, void *work, int size);
extern SaveOptionsView g_save_options;
extern SaveBuffer g_save_buffer;
extern int syRtcGetDate(RtcDate *date);
extern void *memcpy(void *, void *, unsigned int);
extern char *strcpy(char *dst, const char *src);
extern int buMakeBackupFileImage(void *buf, BackupHeader *header);
extern int buSaveFile(void *disk, char *name, void *buf, int blocks, BackupTime *time, int flag);
extern FileImage g_vmu_file_image;
extern int buAnalyzeBackupFileImage(BackupHeader *header, void *image);
extern int buGetFileSize(void *disk, char *name);
extern unsigned int buLoadFile(void *disk, char *name, void *buf, unsigned int size);
extern void buSetCompleteCallback(int (*cb)(int, int, int, int));
extern int buDefragDisk(int disk, void *work);
extern int buSaveExecFile(int disk, char *name, void *buf, int blocks, BackupTime *time, int flag);
extern int buRewriteExecFile(int disk, char *name, void *buf, int blocks, int flag);
extern int buLoadFileEx(int disk, char *name, void *buf, int blocks, int flag);

void vmu_lcd_set_idle_image(void)
{
    unsigned char *src = k_vmu_lcd_idle_image;
    char *dst = g_vmu_lcd_buf;
    int i, j;

    for (i = 0; i < 192; i++) {
        unsigned char b = *src++;
        for (j = 0; j < 8; j++) {
            if ((b >> (7 - j)) & 1) {
                *dst++ = 0;
            } else {
                *dst++ = 8;
            }
        }
    }
}

void vmu_lcd_set_busy_image(void)
{
    unsigned char *src = k_vmu_lcd_busy_image;
    char *dst = g_vmu_lcd_buf;
    int i, j;

    for (i = 0; i < 192; i++) {
        unsigned char b = *src++;
        for (j = 0; j < 8; j++) {
            if ((b >> (7 - j)) & 1) {
                *dst++ = 8;
            } else {
                *dst++ = 0;
            }
        }
    }
}

void vmu_lcd_refresh(int port)
{
    if (pdVmsLcdIsReady(g_vmu_port_handles[port])) {
        if (pdLcdGetDirection(g_vmu_port_handles[port]) == 1) {
            pdVmsLcdWrite(g_vmu_port_handles[port], g_vmu_lcd_buf, 3);
        } else {
            pdVmsLcdWrite(g_vmu_port_handles[port], g_vmu_lcd_buf, 0);
        }
    }
}

int vmu_event_handler(int port, int op, int status, int arg)
{
    switch (op) {
    case 18:
        g_vmu_port_slots[port].port = port;
        g_vmu_port_slots[port].op = op;
        g_vmu_port_slots[port].status = 0xFFFF0000;
        g_vmu_port_slots[port].fc = status;
        g_vmu_port_slots[port].f10 = arg;
        g_vmu_port_slots[port].save = 0;
        g_vmu_port_slots[port].game = 0;
        g_vmu_port_slots[port].exec = 0;
        g_vmu_port_slots[port].free0 = 0;
        g_vmu_port_slots[port].free1 = 0;
        return 0;
    case 1:
        g_vmu_port_slots[port].op = op;
        g_vmu_port_slots[port].status = status;
        if (status == 0) {
            switch (buIsExistFile(port, k_txt_powstone_dat)) {
            case 0:
                g_vmu_port_slots[port].save = 2;
                break;
            case -251:
                g_vmu_port_slots[port].save = 1;
                break;
            }
            if (0U)
                op = 0;
            switch (buFindExecFile(port, g_vmu_event_file_name)) {
            case 0:
                switch (buIsExistFile(port, k_txt_powstone_vm)) {
                case 0:
                    g_vmu_port_slots[port].game = 2;
                    g_vmu_port_slots[port].exec = 1;
                    break;
                case -251:
                    g_vmu_port_slots[port].game = 1;
                    g_vmu_port_slots[port].exec = 2;
                    break;
                }
                break;
            case -251:
                g_vmu_port_slots[port].game = 1;
                g_vmu_port_slots[port].exec = 1;
                break;
            }
            if (0U)
                g_vmu_op_pending = 0;
            g_vmu_port_slots[port].free0 = buGetDiskFree(port, 0);
            g_vmu_port_slots[port].free1 = buGetDiskFree(port, 1);
            g_vmu_mounted_port = port;
            vmu_lcd_refresh(port);
        }
        break;
    case 2:
        if (0U)
            op = 0;
        g_vmu_port_slots[port].op = op;
        g_vmu_port_slots[port].status = -255;
        g_vmu_port_slots[port].save = 0;
        g_vmu_port_slots[port].game = 0;
        g_vmu_port_slots[port].exec = 0;
        g_vmu_port_slots[port].free0 = 0;
        g_vmu_port_slots[port].free1 = 0;
        if (g_vmu_mounted_port == port)
            g_vmu_mounted_port = -1;
        break;
    case 11:
        g_vmu_port_slots[port].status = status;
        if (0U)
            status = 0;
        break;
    case 12:
        g_vmu_port_slots[port].status = status;
        if (status == 0) {
            switch (buIsExistFile(port, k_txt_powstone_dat)) {
            case 0:
                g_vmu_port_slots[port].save = 2;
                break;
            case -251:
                g_vmu_port_slots[port].save = 1;
                break;
            }
            if (0U)
                op = 0;
            g_vmu_port_slots[port].free0 = buGetDiskFree(port, 0);
            g_vmu_port_slots[port].free1 = buGetDiskFree(port, 1);
        }
        break;
    case 9:
        g_vmu_port_slots[port].status = status;
        if (status == 0) {
            g_vmu_port_slots[port].free0 = buGetDiskFree(port, 0);
            g_vmu_port_slots[port].free1 = buGetDiskFree(port, 1);
        }
        break;
    case 13:
        if (0U)
            op = 0;
        g_vmu_port_slots[port].status = status;
        if (status == 0) {
            switch (buFindExecFile(port, g_vmu_event_file_name)) {
            case 0:
                switch (buIsExistFile(port, k_txt_powstone_vm)) {
                case 0:
                    g_vmu_port_slots[port].game = 2;
                    g_vmu_port_slots[port].exec = 1;
                    break;
                case -251:
                    g_vmu_port_slots[port].game = 1;
                    g_vmu_port_slots[port].exec = 2;
                    break;
                }
                break;
            case -251:
                g_vmu_port_slots[port].game = 1;
                g_vmu_port_slots[port].exec = 1;
                break;
            }
            if (0U)
                g_vmu_op_pending = 0;
            g_vmu_port_slots[port].free0 = buGetDiskFree(port, 0);
            g_vmu_port_slots[port].free1 = buGetDiskFree(port, 1);
        }
        break;
    case 14:
        g_vmu_port_slots[port].status = status;
        if (0U)
            g_vmu_port_slots[port].status = 0;
        break;
    case 20:
        g_vmu_port_slots[port].status = status;
        break;
    default:
        return 0;
    }
    if (0U)
        return 0;
    g_vmu_op_pending = 0;
    return 0;
}

void vmu_event_callback(void)
{
    buSetCompleteCallback(vmu_event_handler);
}

void vmu_init(void)
{
    int i;

    memset(&g_vmu_file_image, 0, 0x800);
    memset(&g_vmu_vmgame_buf, 0, 0x200);
    vmu_lcd_set_idle_image();
    g_vmu_step_state = 0;
    g_vmu_event_flag_a = 0;
    g_vmu_event_flag_b = 0;
    g_vmu_event_flag_c = 0;
    g_vmu_event_flag_d = 0;
    g_vmu_event_flag_e = 0;
    g_vmu_mounted_port = -1;
    g_vmu_op_pending = g_vmu_ctl = 0;
    for (i = 0; i < 8; i++) {
        g_vmu_port_slots[i].op = 2;
        g_vmu_port_slots[i].status = 0xFFFF0000;
        g_vmu_port_slots[i].fc = 122;
        g_vmu_port_slots[i].save = 0;
        g_vmu_port_slots[i].game = 0;
        g_vmu_port_slots[i].exec = 0;
        g_vmu_port_slots[i].free0 = 0;
        g_vmu_port_slots[i].free1 = 0;
    }
    buInit(122, 255, 0, vmu_event_callback);
}

void thunk_buExit(void)
{
    buExit();
}

void vmu_unmount_current(void)
{
    int i;
    int err;

    if (g_vmu_op_pending == 0) {
        for (i = 0; i < 8; i++) {
            if (g_vmu_port_slots[i].op == 18 && g_vmu_port_slots[i].status == 0xFFFF0000) {
                if (g_vmu_mounted_port != -1) {
                    err = buUnmount(g_vmu_port_slots[g_vmu_mounted_port].port);
                    if (err == 0) {
                        g_vmu_port_slots[g_vmu_mounted_port].op = 18;
                        g_vmu_mounted_port = -1;
                        break;
                    }
                } else {
                    err = buMountDisk(g_vmu_port_slots[i].port, g_vmu_mount_work + 0,
                                      (g_vmu_port_slots[i].fc << 9) + 32);
                    if (err == 0) {
                        g_vmu_op_pending = 1;
                        break;
                    }
                }
            }
        }
    }
}

int vmu_get_ready_mask(void)
{
    int i;
    int mask;

    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].op == 18 && g_vmu_port_slots[i].status == 0xFFFF0000) {
            return -1;
        }
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].op == 18 || g_vmu_port_slots[i].op == 1) {
            if (g_vmu_port_slots[i].status != 0xFFFF0000) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}

int vmu_get_savefile_mask(void)
{
    int i;
    int mask;

    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].op == 18 && g_vmu_port_slots[i].status == 0xFFFF0000) {
            return -1;
        }
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].op == 18 || g_vmu_port_slots[i].op == 1) {
            if (g_vmu_port_slots[i].save == 2) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}

int vmu_get_vmgame_mask(void)
{
    int i;
    int mask;

    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].op == 18 && g_vmu_port_slots[i].status == 0xFFFF0000) {
            return -1;
        }
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].op == 18 || g_vmu_port_slots[i].op == 1) {
            if (g_vmu_port_slots[i].game == 2) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}

int vmu_get_foreign_exec_mask(void)
{
    int i;
    int mask;

    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].op == 18 && g_vmu_port_slots[i].status == 0xFFFF0000) {
            return -1;
        }
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].op == 18 || g_vmu_port_slots[i].op == 1) {
            if (g_vmu_port_slots[i].exec == 2) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}

int vmu_get_free_space_mask(void)
{
    int i;
    int mask;

    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].op == 18 && g_vmu_port_slots[i].status == 0xFFFF0000) {
            return -1;
        }
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].op == 18 || g_vmu_port_slots[i].op == 1) {
            if (g_vmu_port_slots[i].free0 >= 4) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}

int vmu_get_vmgame_space_mask(void)
{
    int i;
    int mask;

    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].op == 18 && g_vmu_port_slots[i].status == 0xFFFF0000) {
            return -1;
        }
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].op != 18 && g_vmu_port_slots[i].op != 1) {
            continue;
        }
        if (g_vmu_port_slots[i].exec != 1) {
            continue;
        }
        if (g_vmu_port_slots[i].save == 2) {
            if (g_vmu_port_slots[i].free0 >= 128) {
                mask |= 1 << i;
            }
        } else {
            if (g_vmu_port_slots[i].free0 >= 132) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}

void opt_reset_system_settings(void)
{
    g_game_work.f31 = 3;
    g_game_work.f38 = 3;
    g_game_work.f34 = 1;
    g_game_work.f35 = 1;
    g_game_work.f32 = 1;
    g_game_work.vib_disabled = 1;
}

void opt_reset_game_options(void)
{
    g_save_options.f14 = 1;
    g_save_options.f15 = 0;
    g_save_options.f16 = 0;
    g_save_options.f17 = 0;
    g_save_options.f18 = 0;
    g_save_options.f19 = 0;
    g_save_options.f1a = 0;
    g_save_options.f1b = 1;
    g_save_options.f1c = 1;
}

void opt_reset_key_config(int n)
{
    g_save_options.f1d[n][0] = 2;
    g_save_options.f1d[n][1] = 3;
    g_save_options.f1d[n][2] = 0;
    g_save_options.f1d[n][3] = 1;
    g_save_options.f1d[n][4] = 4;
    g_save_options.f1d[n][5] = 5;
    g_save_options.f1d[n][6] = 4;
    g_save_options.f1d[n][7] = 5;
}

void save_reset_all_data(void)
{
    int i;

    g_game_work.f31 = 3;
    g_game_work.f38 = 3;
    g_game_work.f34 = 1;
    g_game_work.f35 = 1;
    g_game_work.f32 = 1;
    g_game_work.vib_disabled = 1;
    g_save_options.f14 = 1;
    g_save_options.f15 = 0;
    g_save_options.f16 = 0;
    g_save_options.f17 = 0;
    g_save_options.f18 = 0;
    g_save_options.f19 = 0;
    g_save_options.f1a = 0;
    g_save_options.f1b = 1;
    g_save_options.f1c = 1;
    for (i = 0; i < 2; i++) {
        g_save_options.f1d[i][0] = 2;
        g_save_options.f1d[i][1] = 3;
        g_save_options.f1d[i][2] = 0;
        g_save_options.f1d[i][3] = 1;
        g_save_options.f1d[i][4] = 4;
        g_save_options.f1d[i][5] = 5;
        g_save_options.f1d[i][6] = 4;
        g_save_options.f1d[i][7] = 5;
    }
    g_save_options.f0[0] = 0;
    g_save_options.f0[1] = 0;
    g_save_options.f0[2] = 0;
    g_save_options.f0[3] = 0;
    g_save_options.f0[4] = 0;
    g_save_options.f0[5] = 0;
    g_save_options.f0[6] = 0;
    g_save_options.f0[7] = 0;
    g_save_options.f0[8] = 0;
    g_save_options.fa = 0;
    g_save_options.fc = 0;
    g_save_options.f10 = 0;
    for (i = 0; i < 10; i++)
        g_game_state.time_chara[i] = 0;
    for (i = 0; i < 10; i++) {
        g_game_state.time_name[i][0] = 'C';
        g_game_state.time_name[i][1] = 'A';
        g_game_state.time_name[i][2] = 'P';
    }
    for (i = 0; i < 10; i++) {
        g_game_state.time[i][0] = 30;
        g_game_state.time[i][1] = 0;
        g_game_state.time[i][2] = 0;
    }
    for (i = 0; i < 10; i++)
        g_game_state.win_chara[i] = 0;
    for (i = 0; i < 10; i++) {
        g_game_state.win_name[i][0] = 'C';
        g_game_state.win_name[i][1] = 'A';
        g_game_state.win_name[i][2] = 'P';
    }
    for (i = 0; i < 10; i++)
        g_game_state.win[i] = 2;
}

void save_pack_data(void)
{
    RtcDate date;
    int i;
    int j;

    if (g_save_buffer.date.year == 0) {
        syRtcGetDate(&date);
        g_save_buffer.date = date;
    }
    g_save_buffer.fbe = g_game_work.f38;
    g_save_buffer.fbf = g_game_work.f31;
    g_save_buffer.fc0 = g_game_work.f32;
    g_save_buffer.fc2 = g_game_work.f34;
    g_save_buffer.fc3 = g_game_work.f35;
    g_save_buffer.fc6 = g_game_work.vib_disabled;
    g_save_buffer.options.f0[0] = g_save_options.f0[0];
    g_save_buffer.options.f0[1] = g_save_options.f0[1];
    g_save_buffer.options.f0[2] = g_save_options.f0[2];
    g_save_buffer.options.f0[3] = g_save_options.f0[3];
    g_save_buffer.options.f0[4] = g_save_options.f0[4];
    g_save_buffer.options.f0[5] = g_save_options.f0[5];
    g_save_buffer.options.f0[6] = g_save_options.f0[6];
    g_save_buffer.options.f0[7] = g_save_options.f0[7];
    g_save_buffer.options.f0[8] = g_save_options.f0[8];
    g_save_buffer.options.fa = g_save_options.fa;
    g_save_buffer.options.fc = g_save_options.fc;
    g_save_buffer.options.f10 = g_save_options.f10;
    g_save_buffer.options.f14 = g_save_options.f14;
    g_save_buffer.options.f15 = g_save_options.f15;
    g_save_buffer.options.f16 = g_save_options.f16;
    g_save_buffer.options.f17 = g_save_options.f17;
    g_save_buffer.options.f18 = g_save_options.f18;
    g_save_buffer.options.f19 = g_save_options.f19;
    g_save_buffer.options.f1a = g_save_options.f1a;
    g_save_buffer.options.f1b = g_save_options.f1b;
    g_save_buffer.options.f1c = g_save_options.f1c;
    for (i = 0; i < 10; i++) {
        g_save_buffer.f0a[i] = g_game_state.time_chara[i];
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            g_save_buffer.f14[i][j] = g_game_state.time_name[i][j];
        }
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 3; j++) {
            g_save_buffer.f3c[i][j] = g_game_state.time[i][j];
        }
    }
    for (i = 0; i < 10; i++) {
        g_save_buffer.f78[i] = g_game_state.win_chara[i];
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            g_save_buffer.f82[i][j] = g_game_state.win_name[i][j];
        }
    }
    for (i = 0; i < 10; i++) {
        g_save_buffer.faa[i] = g_game_state.win[i];
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            g_save_buffer.options.f1d[i][j] = g_save_options.f1d[i][j];
        }
    }
}

int vmu_make_save_image(void)
{
    BackupHeader header;
    int zero = 0;

    memset(&header, 0, sizeof(header));
    strcpy(header.vms_comment, k_txt_p_stone_data);
    strcpy(header.btr_comment, k_txt_power_stone_data);
    memcpy(header.game_name, k_vmu_save_game_name, 16);
    header.icon_palette = k_vmu_save_icon_palette;
    header.icon_data = k_vmu_save_icon_data;
    header.icon_num = 3;
    header.icon_speed = 5;
    header.visual_data = (void *)zero;
    header.visual_type = zero;
    header.save_data = &g_save_buffer;
    header.save_size = 248;
    return buMakeBackupFileImage(&g_vmu_file_image, &header);
}

int vmu_write_save_file(void *disk)
{
    RtcDate date;
    BackupTime time;
    int blocks;

    blocks = vmu_make_save_image();
    syRtcGetDate(&date);
    time.year = date.year;
    time.month = date.month;
    time.day = date.day;
    time.hour = date.hour;
    time.minute = date.minute;
    time.second = date.second;
    time.dayofweek = date.dayofweek;
    return buSaveFile(disk, k_txt_powstone_dat, &g_vmu_file_image, blocks, &time, 0x80000000);
}

int vmu_write_icondata_file(void *disk)
{
    RtcDate date;
    BackupTime time;
    int ret;

    ret = buIsExistFile((int)disk, k_txt_icondata_vms);
    switch (ret) {
    default:
        goto err;
    case -251:
        ret = buGetDiskFree((int)disk, 0);
        if (ret < 0) {
            goto err;
        }
        if (ret < 6) {
        err:
            return -252;
        }
        syRtcGetDate(&date);
        time.year = date.year;
        time.month = date.month;
        time.day = date.day;
        time.hour = date.hour;
        time.minute = date.minute;
        time.second = date.second;
        time.dayofweek = date.dayofweek;
        return buSaveFile(disk, k_txt_icondata_vms, k_txt_capcom_logo_b, 2, &time, 0x800000ff);
    }
}

int vmu_step_save(int port)
{
    int ret;

    switch ((g_vmu_wanted_port = g_vmu_wanted_port, g_vmu_mounted_port = g_vmu_mounted_port,
             g_vmu_step_state)) {
    case 0:
        g_vmu_ctl = 1;
        g_vmu_wanted_port = port;
        vmu_lcd_set_busy_image();
        vmu_lcd_refresh(g_vmu_wanted_port);
        g_vmu_step_state = 1;
    case 1:
        if (g_vmu_mounted_port == g_vmu_wanted_port) {
            g_vmu_step_state = 3;
            break;
        }
        if (g_vmu_mounted_port != -1) {
            if (g_vmu_op_pending != 0) {
                break;
            }
            ret = buUnmount(g_vmu_port_slots[g_vmu_mounted_port].port);
            if (ret == 0) {
                g_vmu_port_slots[g_vmu_mounted_port].op = 18;
                g_vmu_mounted_port = -1;
                g_vmu_step_state = 2;
            } else {
                return -1;
            }
        } else {
            g_vmu_step_state = 2;
        }
        break;
    case 2:
        if (g_vmu_op_pending != 0) {
            break;
        }
        ret = buMountDisk(g_vmu_port_slots[g_vmu_wanted_port].port, g_vmu_mount_work,
                          (g_vmu_port_slots[g_vmu_wanted_port].fc << 9) + 32);
        if (ret != 0) {
            return -1;
        }
        g_vmu_op_pending = 1;
        if (0U) {
            port = 0;
        }
        g_vmu_step_state = 3;
        break;
    case 3:
        if (g_vmu_op_pending == 0) {
            if (g_vmu_mounted_port == g_vmu_wanted_port) {
                ret = vmu_write_icondata_file((void *)g_vmu_port_slots[g_vmu_mounted_port].port);
                if (0U) {
                    port = 0;
                }
                switch (ret) {
                case 0:
                    g_vmu_op_pending = 1;
                    break;
                default:
                    return -1;
                case -252:
                    g_vmu_step_state = 4;
                    if (1U) {
                    } else {
                        return 0;
                    }
                    return -1;
                }
            }
            g_vmu_step_state = 4;
        }
        break;
    case 4:
        if (g_vmu_op_pending == 0) {
            if (g_vmu_mounted_port == g_vmu_wanted_port) {
                save_pack_data();
                ret = vmu_write_save_file((void *)g_vmu_port_slots[g_vmu_mounted_port].port);
                switch (ret) {
                case 0:
                    g_vmu_op_pending = 1;
                    break;
                default:
                    return -1;
                }
            }
            g_vmu_step_state = 5;
        }
        break;
    case 5:
        if (g_vmu_op_pending == 0) {
            vmu_lcd_set_idle_image();
            vmu_lcd_refresh(g_vmu_wanted_port);
            g_vmu_step_state = 0;
            g_vmu_ctl = 0;
            return g_vmu_port_slots[g_vmu_wanted_port].status;
        }
        return -1;
    }
    return -1;
}

void save_unpack_data(void)
{
    int i;
    int j;

    g_game_work.f38 = g_save_buffer.fbe;
    g_game_work.f31 = g_save_buffer.fbf;
    g_game_work.f32 = g_save_buffer.fc0;
    g_game_work.f34 = g_save_buffer.fc2;
    g_game_work.f35 = g_save_buffer.fc3;
    g_game_work.vib_disabled = g_save_buffer.fc6;
    g_save_options.f0[0] = g_save_buffer.options.f0[0];
    g_save_options.f0[1] = g_save_buffer.options.f0[1];
    g_save_options.f0[2] = g_save_buffer.options.f0[2];
    g_save_options.f0[3] = g_save_buffer.options.f0[3];
    g_save_options.f0[4] = g_save_buffer.options.f0[4];
    g_save_options.f0[5] = g_save_buffer.options.f0[5];
    g_save_options.f0[6] = g_save_buffer.options.f0[6];
    g_save_options.f0[7] = g_save_buffer.options.f0[7];
    g_save_options.f0[8] = g_save_buffer.options.f0[8];
    g_save_options.fa = g_save_buffer.options.fa;
    g_save_options.fc = g_save_buffer.options.fc;
    g_save_options.f10 = g_save_buffer.options.f10;
    g_save_options.f14 = g_save_buffer.options.f14;
    g_save_options.f15 = g_save_buffer.options.f15;
    g_save_options.f16 = g_save_buffer.options.f16;
    g_save_options.f17 = g_save_buffer.options.f17;
    g_save_options.f18 = g_save_buffer.options.f18;
    g_save_options.f19 = g_save_buffer.options.f19;
    g_save_options.f1a = g_save_buffer.options.f1a;
    g_save_options.f1b = g_save_buffer.options.f1b;
    g_save_options.f1c = g_save_buffer.options.f1c;
    for (i = 0; i < 10; i++) {
        g_game_state.time_chara[i] = g_save_buffer.f0a[i];
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            g_game_state.time_name[i][j] = g_save_buffer.f14[i][j];
        }
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 3; j++) {
            g_game_state.time[i][j] = g_save_buffer.f3c[i][j];
        }
    }
    for (i = 0; i < 10; i++) {
        g_game_state.win_chara[i] = g_save_buffer.f78[i];
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            g_game_state.win_name[i][j] = g_save_buffer.f82[i][j];
        }
    }
    for (i = 0; i < 10; i++) {
        g_game_state.win[i] = g_save_buffer.faa[i];
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            g_save_options.f1d[i][j] = g_save_buffer.options.f1d[i][j];
        }
    }
}

int vmu_parse_save_image(void)
{
    BackupHeader header;
    FileImage *p = &g_vmu_file_image;
    int ret;
    int i;
    int size;
    char *src;
    char *dst;

    if (p->size != 248) {
        return -191;
    }
    ret = buAnalyzeBackupFileImage(&header, &g_vmu_file_image);
    if (ret == 0) {
        dst = (char *)&g_save_buffer;
        src = header.save_data;
        size = header.save_size;
        for (i = 0; i < size; i++) {
            *dst++ = *src++;
        }
    }
    return ret;
}

int vmu_load_save_file(void *disk)
{
    int size;

    size = buGetFileSize(disk, k_txt_powstone_dat);
    if (size < 0) {
        return size;
    }
    return buLoadFile(disk, k_txt_powstone_dat, &g_vmu_file_image, size);
}

int vmu_step_load(int port)
{
    int ret;

    switch (g_vmu_step_state) {
    case 0:
        g_vmu_ctl = 1;
        g_vmu_wanted_port = port;
        vmu_lcd_set_busy_image();
        vmu_lcd_refresh(g_vmu_wanted_port);
        g_vmu_step_state = 1;
    case 1:
        if (g_vmu_mounted_port == g_vmu_wanted_port) {
            g_vmu_step_state = 3;
            break;
        }
        if (g_vmu_mounted_port != -1) {
            if (g_vmu_op_pending != 0) {
                break;
            }
            ret = buUnmount(g_vmu_port_slots[g_vmu_mounted_port].port);
            if (ret == 0) {
                g_vmu_port_slots[g_vmu_mounted_port].op = 18;
                g_vmu_mounted_port = -1;
                g_vmu_step_state = 2;
            } else {
                return -1;
            }
        } else {
            g_vmu_step_state = 2;
        }
        break;
    case 2:
        if (g_vmu_op_pending != 0) {
            break;
        }
        ret = buMountDisk(g_vmu_port_slots[g_vmu_wanted_port].port, g_vmu_mount_work,
                          (g_vmu_port_slots[g_vmu_wanted_port].fc << 9) + 32);
        if (ret != 0) {
            return -1;
        }
        g_vmu_op_pending = 1;
        g_vmu_step_state = 3;
        break;
    case 3:
        if (g_vmu_op_pending == 0) {
            if (g_vmu_mounted_port == g_vmu_wanted_port) {
                ret = vmu_load_save_file((void *)g_vmu_port_slots[g_vmu_mounted_port].port);
                switch (ret) {
                case 0:
                    g_vmu_op_pending = 1;
                    break;
                case -255:
                    g_vmu_step_state = 4;
                    goto out;
                case -253:
                    g_vmu_step_state = 4;
                    goto out;
                case -251:
                    g_vmu_step_state = 4;
                    goto out;
                default:
                    return -1;
                }
            }
            g_vmu_step_state = 4;
        }
        if (0U) {
            ret = 0;
        }
        break;
    case 4:
        if (g_vmu_op_pending != 0) {
            break;
        }
        if (g_vmu_port_slots[g_vmu_wanted_port].status == 0) {
            ret = vmu_parse_save_image();
            if (!ret) {
                save_unpack_data();
                if (0U) {
                    port = 0;
                }
            } else {
                save_reset_all_data();
            }
            vmu_lcd_set_idle_image();
            vmu_lcd_refresh(g_vmu_wanted_port);
            g_vmu_step_state = 0;
            g_vmu_ctl = 0;
            if (1U) {
            } else {
                return 0;
            }
            return ret;
        }
        save_reset_all_data();
        vmu_lcd_set_idle_image();
        vmu_lcd_refresh(g_vmu_wanted_port);
        g_vmu_step_state = 0;
        g_vmu_ctl = 0;
        return g_vmu_port_slots[g_vmu_wanted_port].status;
    }
out:
    return -1;
}

int vmu_defrag_disk(int disk)
{
    int ret;

    ret = buDefragDisk(disk, g_vmu_defrag_work);
    return ret;
}

int vmu_write_vmgame_file(disk, option)
int disk;
int option;
{
    RtcDate date;
    BackupTime time;

    g_vmu_vmgame_option = option;
    syRtcGetDate(&date);
    time.year = date.year;
    time.month = date.month;
    time.day = date.day;
    time.hour = date.hour;
    time.minute = date.minute;
    time.second = date.second;
    time.dayofweek = date.dayofweek;
    return buSaveExecFile(disk, k_txt_powstone_vm, k_vmu_vmgame_file, 128, &time, 0x800000ff);
}

int vmu_step_write_vmgame(int port, int option)
{
    int ret;
    int n;

    switch (g_vmu_step_state) {
    case 0:
        g_vmu_ctl = 1;
        g_vmu_wanted_port = port;
        vmu_lcd_set_busy_image();
        vmu_lcd_refresh(g_vmu_wanted_port);
        g_vmu_step_state = 1;
    case 1:
        if (g_vmu_mounted_port == g_vmu_wanted_port) {
            g_vmu_step_state = 3;
            break;
        }
        if (g_vmu_mounted_port != -1) {
            if (g_vmu_op_pending != 0) {
                break;
            }
            ret = buUnmount(g_vmu_port_slots[g_vmu_mounted_port].port);
            if (ret == 0) {
                g_vmu_port_slots[g_vmu_mounted_port].op = 18;
                g_vmu_mounted_port = -1;
                g_vmu_step_state = 2;
            } else {
                return -1;
            }
        } else {
            g_vmu_step_state = 2;
        }
        break;
    case 2:
        if (g_vmu_op_pending != 0) {
            break;
        }
        ret = buMountDisk(g_vmu_port_slots[g_vmu_wanted_port].port, g_vmu_mount_work,
                          (g_vmu_port_slots[g_vmu_wanted_port].fc << 9) + 32);
        if (ret != 0) {
            return -1;
        }
        g_vmu_op_pending = 1;
        g_vmu_step_state = 3;
        break;
    case 3:
        if (g_vmu_op_pending == 0) {
            if (g_vmu_mounted_port == g_vmu_wanted_port) {
                n = 128;
                if (g_vmu_port_slots[g_vmu_mounted_port].free0 >= n &&
                    g_vmu_port_slots[g_vmu_mounted_port].free1 < n) {
                    ret = vmu_defrag_disk(g_vmu_port_slots[g_vmu_mounted_port].port);
                    switch (ret) {
                    case 0:
                        g_vmu_op_pending = 1;
                        break;
                    default:
                        return -1;
                    }
                }
            }
            g_vmu_step_state = 4;
        }
        break;
    case 4:
        if (g_vmu_op_pending == 0) {
            if (g_vmu_mounted_port == g_vmu_wanted_port) {
                ret = vmu_write_vmgame_file(g_vmu_port_slots[g_vmu_mounted_port].port);
                switch (ret) {
                case 0:
                    g_vmu_op_pending = 1;
                    break;
                default:
                    return -1;
                }
            }
            g_vmu_step_state = 5;
        }
        break;
    case 5:
        if (g_vmu_op_pending == 0) {
            vmu_lcd_set_idle_image();
            vmu_lcd_refresh(g_vmu_wanted_port);
            g_vmu_step_state = 0;
            g_vmu_ctl = 0;
            return g_vmu_port_slots[g_vmu_wanted_port].status;
        }
        return -1;
    }
    return -1;
}

typedef struct {
    char f0, f1, f2, f3, f4, f5, f6, f7, f8;
} SaveFlags;
void vmu_apply_vmgame_unlock_flags(void)
{
    SaveFlags *p = (SaveFlags *)&g_save_options;

    if (!p->f6) {
        if (((unsigned char *)&g_vmu_vmgame_buf)[0x12e] > 0) {
            p->f6 = 1;
        }
    }
    if (!p->f8) {
        if (((unsigned char *)&g_vmu_vmgame_buf)[0x12e] > 1) {
            p->f8 = 1;
        }
    }
}

int vmu_load_vmgame_data(int disk)
{
    return buLoadFileEx(disk, k_txt_powstone_vm, &g_vmu_vmgame_buf, 4, 1);
}

int vmu_step_load_vmgame(int port)
{
    int m;
    int want;
    VmuSlot *slots;
    int ret;

    want = g_vmu_wanted_port;
    slots = g_vmu_port_slots;
    switch (g_vmu_step_state) {
    case 0:
        g_vmu_ctl = 1;
        g_vmu_wanted_port = port;
        vmu_lcd_set_busy_image();
        vmu_lcd_refresh(g_vmu_wanted_port);
        g_vmu_step_state = 1;
    case 1:
        if (g_vmu_mounted_port == g_vmu_wanted_port) {
            g_vmu_step_state = 3;
            break;
        }
        if (g_vmu_mounted_port != -1) {
            if (g_vmu_op_pending) {
                break;
            }
            ret = buUnmount(g_vmu_port_slots[g_vmu_mounted_port].port);
            if (ret == 0) {
                g_vmu_port_slots[g_vmu_mounted_port].op = 18;
                g_vmu_mounted_port = -1;
                if (0U) {
                    g_vmu_step_state++;
                    g_vmu_op_pending++;
                    g_vmu_op_pending++;
                    g_vmu_wanted_port++;
                    g_vmu_wanted_port++;
                    g_vmu_wanted_port++;
                }
                g_vmu_step_state = 2;
            } else {
                return -1;
            }
        } else {
            g_vmu_step_state = 2;
        }
        break;
    case 2:
        if (g_vmu_op_pending != 0) {
            break;
        }
        ret = buMountDisk((*(VmuSlot(*)[8])slots)[want].port, g_vmu_mount_work,
                          ((*(VmuSlot(*)[8])slots)[want].fc << 9) + 32);
        if (ret != 0) {
            return -1;
        }
        g_vmu_op_pending = 1;
        g_vmu_step_state = 3;
        break;
        do {
        } while (0U);
    case 3:
        if (g_vmu_op_pending == 0) {
            m = g_vmu_mounted_port;
            if (m == want) {
                ret = vmu_load_vmgame_data((*(VmuSlot(*)[8])slots)[m].port);
                switch (ret) {
                case 0:
                    g_vmu_op_pending = 1;
                    break;
                default:
                    return -1;
                }
            }
            if (0U) {
                g_vmu_port_slots[want].op++;
            }
            g_vmu_step_state = 4;
        }
        break;
    case 4:
        if (!g_vmu_op_pending) {
            vmu_apply_vmgame_unlock_flags();
            vmu_lcd_set_idle_image();
            vmu_lcd_refresh(g_vmu_wanted_port);
            g_vmu_step_state = 0;
            g_vmu_ctl = 0;
            return g_vmu_port_slots[g_vmu_wanted_port].status;
        }
        break;
    }
    return -1;
}

int vmu_rewrite_vmgame_data(disk, flag)
int disk;
int flag;
{
    *(char *)&g_vmu_vmgame_buf = flag;
    return buRewriteExecFile(disk, k_txt_powstone_vm, &g_vmu_vmgame_buf, 5, 1);
}

int vmu_step_rewrite_vmgame(int port)
{
    VmuSlot *slots = g_vmu_port_slots;
    int m;
    int want = g_vmu_wanted_port;
    int ret;

    switch ((slots = g_vmu_port_slots, want = g_vmu_wanted_port, g_vmu_step_state)) {
    case 0:
        g_vmu_ctl = 1;
        g_vmu_wanted_port = port;
        vmu_lcd_set_busy_image();
        vmu_lcd_refresh(g_vmu_wanted_port);
        g_vmu_step_state = 1;
    case 1:
        if (g_vmu_mounted_port == g_vmu_wanted_port) {
            g_vmu_step_state = 3;
            break;
        }
        if (g_vmu_mounted_port != -1) {
            if (g_vmu_op_pending != 0) {
                break;
            }
            ret = buUnmount(g_vmu_port_slots[g_vmu_mounted_port].port);
            if (ret == 0) {
                g_vmu_port_slots[g_vmu_mounted_port].op = 18;
                g_vmu_mounted_port = -1;
                g_vmu_step_state = 2;
            } else {
                return -1;
            }
        } else {
            g_vmu_step_state = 2;
        }
        break;
    case 2:
        if (g_vmu_op_pending != 0) {
            break;
        }
        ret = buMountDisk(g_vmu_port_slots[want].port, g_vmu_mount_work,
                          (g_vmu_port_slots[want].fc << 9) + 32);
        if (ret != 0) {
            return -1;
        }
        g_vmu_op_pending = 1;
        if (0U) {
            m = 0;
        }
        g_vmu_step_state = 3;
        break;
    case 3:
        if (g_vmu_op_pending == 0) {
            m = g_vmu_mounted_port;
            if (m == want) {
                ret = vmu_rewrite_vmgame_data(g_vmu_port_slots[m].port);
                switch (ret) {
                case 0:
                    g_vmu_op_pending = 1;
                    break;
                default:
                    return -1;
                }
            }
            g_vmu_step_state = 4;
        }
        break;
    case 4:
        if (g_vmu_op_pending == 0) {
            vmu_lcd_set_idle_image();
            vmu_lcd_refresh(g_vmu_wanted_port);
            if (0U) {
                g_vmu_wanted_port = 0;
            }
            g_vmu_step_state = 0;
            g_vmu_ctl = 0;
            return g_vmu_port_slots[g_vmu_wanted_port].status;
        }
        return -1;
    }
    return -1;
}
