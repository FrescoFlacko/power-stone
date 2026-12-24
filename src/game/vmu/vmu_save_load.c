/* @unit 0c010160-0c011dec @fill 00 -extra=a=400 -macsave=1 */
/* Memory cards: the library's callback, the save image, and save/load as steps run once a
 * frame */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    int port;
    int event;
    int status;
    int blocks;
    int connect_arg;
    int save_state;
    int vmgame_state;
    int exec_state;
    int free_blocks;
    int free_exec_blocks;
} VmuSlot;
typedef struct {
    char unlock[9];
    char pad9;
    short unlock_mask;
    int f0c;
    int f10;
    char option0;
    char option1;
    char option2;
    char option3;
    char option4;
    char option5;
    char option6;
    char option7;
    char option8;
    char key_config[2][8];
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
    char time_chara[10];
    char time_name[10][4];
    short time[10][3];
    char win_chara[10];
    char win_name[10][4];
    short win[10];
    char round_time;
    char difficulty;
    char damage_level;
    char padc1;
    char rounds_1p;
    char rounds_vs;
    char padc4[2];
    char vib_disabled;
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
    unsigned char *source = k_vmu_lcd_idle_image;
    char *dest = g_vmu_lcd_buf;
    int i, j;

    for (i = 0; i < 192; i++) {
        unsigned char bits = *source++;
        for (j = 0; j < 8; j++) {
            if ((bits >> (7 - j)) & 1) {
                *dest++ = 0;
            } else {
                *dest++ = 8;
            }
        }
    }
}

void vmu_lcd_set_busy_image(void)
{
    unsigned char *source = k_vmu_lcd_busy_image;
    char *dest = g_vmu_lcd_buf;
    int i, j;

    for (i = 0; i < 192; i++) {
        unsigned char bits = *source++;
        for (j = 0; j < 8; j++) {
            if ((bits >> (7 - j)) & 1) {
                *dest++ = 8;
            } else {
                *dest++ = 0;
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

/* Completion callback of the backup library: records what the card holds */
int vmu_event_handler(int port, int event, int status, int arg)
{
    switch (event) {
    case BUD_OP_CONNECT:
        g_vmu_port_slots[port].port = port;
        g_vmu_port_slots[port].event = event;
        g_vmu_port_slots[port].status = VMU_STATUS_BUSY;
        g_vmu_port_slots[port].blocks = status;
        g_vmu_port_slots[port].connect_arg = arg;
        g_vmu_port_slots[port].save_state = VMU_FILE_UNKNOWN;
        g_vmu_port_slots[port].vmgame_state = VMU_FILE_UNKNOWN;
        g_vmu_port_slots[port].exec_state = VMU_EXEC_UNKNOWN;
        g_vmu_port_slots[port].free_blocks = 0;
        g_vmu_port_slots[port].free_exec_blocks = 0;
        return 0;
    case BUD_OP_MOUNT:
        g_vmu_port_slots[port].event = event;
        g_vmu_port_slots[port].status = status;
        if (status == 0) {
            switch (buIsExistFile(port, k_txt_powstone_dat)) {
            case BUD_ERR_OK:
                g_vmu_port_slots[port].save_state = VMU_FILE_EXISTS;
                break;
            case BUD_ERR_FILE_NOT_FOUND:
                g_vmu_port_slots[port].save_state = VMU_FILE_MISSING;
                break;
            }
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U)
                event = 0;
            switch (buFindExecFile(port, g_vmu_event_file_name)) {
            case BUD_ERR_OK:
                switch (buIsExistFile(port, k_txt_powstone_vm)) {
                case BUD_ERR_OK:
                    g_vmu_port_slots[port].vmgame_state = VMU_FILE_EXISTS;
                    g_vmu_port_slots[port].exec_state = VMU_EXEC_FREE;
                    break;
                case BUD_ERR_FILE_NOT_FOUND:
                    g_vmu_port_slots[port].vmgame_state = VMU_FILE_MISSING;
                    g_vmu_port_slots[port].exec_state = VMU_EXEC_FOREIGN;
                    break;
                }
                break;
            case BUD_ERR_FILE_NOT_FOUND:
                g_vmu_port_slots[port].vmgame_state = VMU_FILE_MISSING;
                g_vmu_port_slots[port].exec_state = VMU_EXEC_FREE;
                break;
            }
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U)
                g_vmu_op_pending = 0;
            g_vmu_port_slots[port].free_blocks = buGetDiskFree(port, 0);
            g_vmu_port_slots[port].free_exec_blocks = buGetDiskFree(port, 1);
            g_vmu_mounted_port = port;
            vmu_lcd_refresh(port);
        }
        break;
    case BUD_OP_UNMOUNT:
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U)
            event = 0;
        g_vmu_port_slots[port].event = event;
        g_vmu_port_slots[port].status = BUD_ERR_NO_DISK;
        g_vmu_port_slots[port].save_state = VMU_FILE_UNKNOWN;
        g_vmu_port_slots[port].vmgame_state = VMU_FILE_UNKNOWN;
        g_vmu_port_slots[port].exec_state = VMU_EXEC_UNKNOWN;
        g_vmu_port_slots[port].free_blocks = 0;
        g_vmu_port_slots[port].free_exec_blocks = 0;
        if (g_vmu_mounted_port == port)
            g_vmu_mounted_port = -1;
        break;
    case BUD_OP_LOADFILE:
        g_vmu_port_slots[port].status = status;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U)
            status = 0;
        break;
    case BUD_OP_SAVEFILE:
        g_vmu_port_slots[port].status = status;
        if (status == 0) {
            switch (buIsExistFile(port, k_txt_powstone_dat)) {
            case BUD_ERR_OK:
                g_vmu_port_slots[port].save_state = VMU_FILE_EXISTS;
                break;
            case BUD_ERR_FILE_NOT_FOUND:
                g_vmu_port_slots[port].save_state = VMU_FILE_MISSING;
                break;
            }
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U)
                event = 0;
            g_vmu_port_slots[port].free_blocks = buGetDiskFree(port, 0);
            g_vmu_port_slots[port].free_exec_blocks = buGetDiskFree(port, 1);
        }
        break;
    case BUD_OP_DEFRAGDISK:
        g_vmu_port_slots[port].status = status;
        if (status == 0) {
            g_vmu_port_slots[port].free_blocks = buGetDiskFree(port, 0);
            g_vmu_port_slots[port].free_exec_blocks = buGetDiskFree(port, 1);
        }
        break;
    case BUD_OP_SAVEEXECFILE:
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U)
            event = 0;
        g_vmu_port_slots[port].status = status;
        if (status == 0) {
            switch (buFindExecFile(port, g_vmu_event_file_name)) {
            case BUD_ERR_OK:
                switch (buIsExistFile(port, k_txt_powstone_vm)) {
                case BUD_ERR_OK:
                    g_vmu_port_slots[port].vmgame_state = VMU_FILE_EXISTS;
                    g_vmu_port_slots[port].exec_state = VMU_EXEC_FREE;
                    break;
                case BUD_ERR_FILE_NOT_FOUND:
                    g_vmu_port_slots[port].vmgame_state = VMU_FILE_MISSING;
                    g_vmu_port_slots[port].exec_state = VMU_EXEC_FOREIGN;
                    break;
                }
                break;
            case BUD_ERR_FILE_NOT_FOUND:
                g_vmu_port_slots[port].vmgame_state = VMU_FILE_MISSING;
                g_vmu_port_slots[port].exec_state = VMU_EXEC_FREE;
                break;
            }
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U)
                g_vmu_op_pending = 0;
            g_vmu_port_slots[port].free_blocks = buGetDiskFree(port, 0);
            g_vmu_port_slots[port].free_exec_blocks = buGetDiskFree(port, 1);
        }
        break;
    case BUD_OP_LOADFILEEX:
        g_vmu_port_slots[port].status = status;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U)
            g_vmu_port_slots[port].status = BUD_ERR_OK;
        break;
    case BUD_OP_REWRITEEXECFILE:
        g_vmu_port_slots[port].status = status;
        break;
    default:
        return 0;
    }
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U)
        return 0;
    g_vmu_op_pending = 0;
    return 0;
}

/* Registers the completion callback once the library is ready */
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
    g_vmu_step_state = VMU_STEP_START;
    g_vmu_event_flag_a = 0;
    g_vmu_event_flag_b = 0;
    g_vmu_event_flag_c = 0;
    g_vmu_event_flag_d = 0;
    g_vmu_event_flag_e = 0;
    g_vmu_mounted_port = -1;
    g_vmu_op_pending = g_vmu_ctl = 0;
    for (i = 0; i < 8; i++) {
        g_vmu_port_slots[i].event = BUD_OP_UNMOUNT;
        g_vmu_port_slots[i].status = VMU_STATUS_BUSY;
        g_vmu_port_slots[i].blocks = 122;
        g_vmu_port_slots[i].save_state = VMU_FILE_UNKNOWN;
        g_vmu_port_slots[i].vmgame_state = VMU_FILE_UNKNOWN;
        g_vmu_port_slots[i].exec_state = VMU_EXEC_UNKNOWN;
        g_vmu_port_slots[i].free_blocks = 0;
        g_vmu_port_slots[i].free_exec_blocks = 0;
    }
    buInit(122, 255, 0, vmu_event_callback);
}

/* Jump thunk to `buExit` */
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
            if (g_vmu_port_slots[i].event == BUD_OP_CONNECT &&
                g_vmu_port_slots[i].status == VMU_STATUS_BUSY) {
                if (g_vmu_mounted_port != -1) {
                    err = buUnmount(g_vmu_port_slots[g_vmu_mounted_port].port);
                    if (err == 0) {
                        g_vmu_port_slots[g_vmu_mounted_port].event = BUD_OP_CONNECT;
                        g_vmu_mounted_port = -1;
                        break;
                    }
                } else {
                    err = buMountDisk(g_vmu_port_slots[i].port, g_vmu_mount_work + 0,
                                      (g_vmu_port_slots[i].blocks << 9) + 32);
                    if (err == 0) {
                        g_vmu_op_pending = 1;
                        break;
                    }
                }
            }
        }
    }
}

/* Mask of the ports with a mounted card, or -1 while one is being checked */
int vmu_get_ready_mask(void)
{
    int i;
    int mask;

    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].event == BUD_OP_CONNECT &&
            g_vmu_port_slots[i].status == VMU_STATUS_BUSY) {
            return -1;
        }
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].event == BUD_OP_CONNECT ||
            g_vmu_port_slots[i].event == BUD_OP_MOUNT) {
            if (g_vmu_port_slots[i].status != VMU_STATUS_BUSY) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}

/* Mask of the ports whose card has the save file */
int vmu_get_savefile_mask(void)
{
    int i;
    int mask;

    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].event == BUD_OP_CONNECT &&
            g_vmu_port_slots[i].status == VMU_STATUS_BUSY) {
            return -1;
        }
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].event == BUD_OP_CONNECT ||
            g_vmu_port_slots[i].event == BUD_OP_MOUNT) {
            if (g_vmu_port_slots[i].save_state == VMU_FILE_EXISTS) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}

/* Mask of the ports whose card has the VMU game */
int vmu_get_vmgame_mask(void)
{
    int i;
    int mask;

    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].event == BUD_OP_CONNECT &&
            g_vmu_port_slots[i].status == VMU_STATUS_BUSY) {
            return -1;
        }
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].event == BUD_OP_CONNECT ||
            g_vmu_port_slots[i].event == BUD_OP_MOUNT) {
            if (g_vmu_port_slots[i].vmgame_state == VMU_FILE_EXISTS) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}

/* Mask of the ports whose card holds another game's VMU game */
int vmu_get_foreign_exec_mask(void)
{
    int i;
    int mask;

    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].event == BUD_OP_CONNECT &&
            g_vmu_port_slots[i].status == VMU_STATUS_BUSY) {
            return -1;
        }
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].event == BUD_OP_CONNECT ||
            g_vmu_port_slots[i].event == BUD_OP_MOUNT) {
            if (g_vmu_port_slots[i].exec_state == VMU_EXEC_FOREIGN) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}

/* Mask of the ports with room for the save file */
int vmu_get_free_space_mask(void)
{
    int i;
    int mask;

    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].event == BUD_OP_CONNECT &&
            g_vmu_port_slots[i].status == VMU_STATUS_BUSY) {
            return -1;
        }
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].event == BUD_OP_CONNECT ||
            g_vmu_port_slots[i].event == BUD_OP_MOUNT) {
            if (g_vmu_port_slots[i].free_blocks >= 4) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}

/* Returns the ports that have room for the VMU mini-game (128 free blocks with a save file,
 * 132 without) */
int vmu_get_vmgame_space_mask(void)
{
    int i;
    int mask;

    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].event == BUD_OP_CONNECT &&
            g_vmu_port_slots[i].status == VMU_STATUS_BUSY) {
            return -1;
        }
    }
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (g_vmu_port_slots[i].event != BUD_OP_CONNECT &&
            g_vmu_port_slots[i].event != BUD_OP_MOUNT) {
            continue;
        }
        if (g_vmu_port_slots[i].exec_state != VMU_EXEC_FREE) {
            continue;
        }
        if (g_vmu_port_slots[i].save_state == VMU_FILE_EXISTS) {
            if (g_vmu_port_slots[i].free_blocks >= 128) {
                mask |= 1 << i;
            }
        } else {
            if (g_vmu_port_slots[i].free_blocks >= 132) {
                mask |= 1 << i;
            }
        }
    }
    return mask;
}

void opt_reset_system_settings(void)
{
    g_game_work.difficulty = 3;
    g_game_work.round_time = 3;
    g_game_work.rounds_1p = 1;
    g_game_work.rounds_vs = 1;
    g_game_work.damage_level = 1;
    g_game_work.vib_disabled = 1;
}

void opt_reset_game_options(void)
{
    g_save_options.option0 = 1;
    g_save_options.option1 = 0;
    g_save_options.option2 = 0;
    g_save_options.option3 = 0;
    g_save_options.option4 = 0;
    g_save_options.option5 = 0;
    g_save_options.option6 = 0;
    g_save_options.option7 = 1;
    g_save_options.option8 = 1;
}

void opt_reset_key_config(int side)
{
    g_save_options.key_config[side][0] = 2;
    g_save_options.key_config[side][1] = 3;
    g_save_options.key_config[side][2] = 0;
    g_save_options.key_config[side][3] = 1;
    g_save_options.key_config[side][4] = 4;
    g_save_options.key_config[side][5] = 5;
    g_save_options.key_config[side][6] = 4;
    g_save_options.key_config[side][7] = 5;
}

/* Resets everything a save holds to the defaults: game settings, options, key configuration,
   unlocks, and the two rankings (every entry is CAP, with 30 minutes in the time table and 2 wins
   in the other). */
void save_reset_all_data(void)
{
    int i;

    g_game_work.difficulty = 3;
    g_game_work.round_time = 3;
    g_game_work.rounds_1p = 1;
    g_game_work.rounds_vs = 1;
    g_game_work.damage_level = 1;
    g_game_work.vib_disabled = 1;
    g_save_options.option0 = 1;
    g_save_options.option1 = 0;
    g_save_options.option2 = 0;
    g_save_options.option3 = 0;
    g_save_options.option4 = 0;
    g_save_options.option5 = 0;
    g_save_options.option6 = 0;
    g_save_options.option7 = 1;
    g_save_options.option8 = 1;
    for (i = 0; i < 2; i++) {
        g_save_options.key_config[i][0] = 2;
        g_save_options.key_config[i][1] = 3;
        g_save_options.key_config[i][2] = 0;
        g_save_options.key_config[i][3] = 1;
        g_save_options.key_config[i][4] = 4;
        g_save_options.key_config[i][5] = 5;
        g_save_options.key_config[i][6] = 4;
        g_save_options.key_config[i][7] = 5;
    }
    g_save_options.unlock[0] = 0;
    g_save_options.unlock[1] = 0;
    g_save_options.unlock[2] = 0;
    g_save_options.unlock[3] = 0;
    g_save_options.unlock[4] = 0;
    g_save_options.unlock[5] = 0;
    g_save_options.unlock[6] = 0;
    g_save_options.unlock[7] = 0;
    g_save_options.unlock[8] = 0;
    g_save_options.unlock_mask = 0;
    g_save_options.f0c = 0;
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

/* Copies the settings, unlocks, key configuration and both ranking tables into the save buffer
   that is written to the memory card. The date is filled in the first time only. */
void save_pack_data(void)
{
    RtcDate date;
    int i;
    int j;

    if (g_save_buffer.date.year == 0) {
        syRtcGetDate(&date);
        g_save_buffer.date = date;
    }
    g_save_buffer.round_time = g_game_work.round_time;
    g_save_buffer.difficulty = g_game_work.difficulty;
    g_save_buffer.damage_level = g_game_work.damage_level;
    g_save_buffer.rounds_1p = g_game_work.rounds_1p;
    g_save_buffer.rounds_vs = g_game_work.rounds_vs;
    g_save_buffer.vib_disabled = g_game_work.vib_disabled;
    g_save_buffer.options.unlock[0] = g_save_options.unlock[0];
    g_save_buffer.options.unlock[1] = g_save_options.unlock[1];
    g_save_buffer.options.unlock[2] = g_save_options.unlock[2];
    g_save_buffer.options.unlock[3] = g_save_options.unlock[3];
    g_save_buffer.options.unlock[4] = g_save_options.unlock[4];
    g_save_buffer.options.unlock[5] = g_save_options.unlock[5];
    g_save_buffer.options.unlock[6] = g_save_options.unlock[6];
    g_save_buffer.options.unlock[7] = g_save_options.unlock[7];
    g_save_buffer.options.unlock[8] = g_save_options.unlock[8];
    g_save_buffer.options.unlock_mask = g_save_options.unlock_mask;
    g_save_buffer.options.f0c = g_save_options.f0c;
    g_save_buffer.options.f10 = g_save_options.f10;
    g_save_buffer.options.option0 = g_save_options.option0;
    g_save_buffer.options.option1 = g_save_options.option1;
    g_save_buffer.options.option2 = g_save_options.option2;
    g_save_buffer.options.option3 = g_save_options.option3;
    g_save_buffer.options.option4 = g_save_options.option4;
    g_save_buffer.options.option5 = g_save_options.option5;
    g_save_buffer.options.option6 = g_save_options.option6;
    g_save_buffer.options.option7 = g_save_options.option7;
    g_save_buffer.options.option8 = g_save_options.option8;
    for (i = 0; i < 10; i++) {
        g_save_buffer.time_chara[i] = g_game_state.time_chara[i];
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            g_save_buffer.time_name[i][j] = g_game_state.time_name[i][j];
        }
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 3; j++) {
            g_save_buffer.time[i][j] = g_game_state.time[i][j];
        }
    }
    for (i = 0; i < 10; i++) {
        g_save_buffer.win_chara[i] = g_game_state.win_chara[i];
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            g_save_buffer.win_name[i][j] = g_game_state.win_name[i][j];
        }
    }
    for (i = 0; i < 10; i++) {
        g_save_buffer.win[i] = g_game_state.win[i];
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            g_save_buffer.options.key_config[i][j] = g_save_options.key_config[i][j];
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
    case BUD_ERR_FILE_NOT_FOUND:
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

/* Saves to a port, one step a frame: VMU_STEP_BUSY, VMU_STEP_OK or an error */
int vmu_step_save(int port)
{
    int ret;

    switch ((g_vmu_wanted_port = g_vmu_wanted_port, g_vmu_mounted_port = g_vmu_mounted_port,
             g_vmu_step_state)) {
    case VMU_STEP_START:
        g_vmu_ctl = 1;
        g_vmu_wanted_port = port;
        vmu_lcd_set_busy_image();
        vmu_lcd_refresh(g_vmu_wanted_port);
        g_vmu_step_state = VMU_STEP_UNMOUNT;
    case VMU_STEP_UNMOUNT:
        if (g_vmu_mounted_port == g_vmu_wanted_port) {
            g_vmu_step_state = VMU_STEP_RUN;
            break;
        }
        if (g_vmu_mounted_port != -1) {
            if (g_vmu_op_pending != 0) {
                break;
            }
            ret = buUnmount(g_vmu_port_slots[g_vmu_mounted_port].port);
            if (ret == BUD_ERR_OK) {
                g_vmu_port_slots[g_vmu_mounted_port].event = BUD_OP_CONNECT;
                g_vmu_mounted_port = -1;
                g_vmu_step_state = VMU_STEP_MOUNT;
            } else {
                return -1;
            }
        } else {
            g_vmu_step_state = VMU_STEP_MOUNT;
        }
        break;
    case VMU_STEP_MOUNT:
        if (g_vmu_op_pending != 0) {
            break;
        }
        ret = buMountDisk(g_vmu_port_slots[g_vmu_wanted_port].port, g_vmu_mount_work,
                          (g_vmu_port_slots[g_vmu_wanted_port].blocks << 9) + 32);
        if (ret != BUD_ERR_OK) {
            return -1;
        }
        g_vmu_op_pending = 1;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            port = 0;
        }
        g_vmu_step_state = VMU_STEP_RUN;
        break;
    case VMU_STEP_RUN:
        if (g_vmu_op_pending == 0) {
            if (g_vmu_mounted_port == g_vmu_wanted_port) {
                ret = vmu_write_icondata_file((void *)g_vmu_port_slots[g_vmu_mounted_port].port);
                /* never runs: steers SHC's register and scheduling choices (README.md) */
                if (0U) {
                    port = 0;
                }
                switch (ret) {
                case BUD_ERR_OK:
                    g_vmu_op_pending = 1;
                    break;
                default:
                    return -1;
                case BUD_ERR_DISK_FULL:
                    g_vmu_step_state = VMU_STEP_RUN_2;
                    /* always runs: steers SHC's register and scheduling choices (README.md) */
                    if (1U) {
                    } else {
                        return 0;
                    }
                    return -1;
                }
            }
            g_vmu_step_state = VMU_STEP_RUN_2;
        }
        break;
    case VMU_STEP_RUN_2:
        if (g_vmu_op_pending == 0) {
            if (g_vmu_mounted_port == g_vmu_wanted_port) {
                save_pack_data();
                ret = vmu_write_save_file((void *)g_vmu_port_slots[g_vmu_mounted_port].port);
                switch (ret) {
                case BUD_ERR_OK:
                    g_vmu_op_pending = 1;
                    break;
                default:
                    return -1;
                }
            }
            g_vmu_step_state = VMU_STEP_FINISH;
        }
        break;
    case VMU_STEP_FINISH:
        if (g_vmu_op_pending == 0) {
            vmu_lcd_set_idle_image();
            vmu_lcd_refresh(g_vmu_wanted_port);
            g_vmu_step_state = VMU_STEP_START;
            g_vmu_ctl = 0;
            return g_vmu_port_slots[g_vmu_wanted_port].status;
        }
        return -1;
    }
    return -1;
}

/* Copies the fields of the loaded save image into the game's globals */
void save_unpack_data(void)
{
    int i;
    int j;

    g_game_work.round_time = g_save_buffer.round_time;
    g_game_work.difficulty = g_save_buffer.difficulty;
    g_game_work.damage_level = g_save_buffer.damage_level;
    g_game_work.rounds_1p = g_save_buffer.rounds_1p;
    g_game_work.rounds_vs = g_save_buffer.rounds_vs;
    g_game_work.vib_disabled = g_save_buffer.vib_disabled;
    g_save_options.unlock[0] = g_save_buffer.options.unlock[0];
    g_save_options.unlock[1] = g_save_buffer.options.unlock[1];
    g_save_options.unlock[2] = g_save_buffer.options.unlock[2];
    g_save_options.unlock[3] = g_save_buffer.options.unlock[3];
    g_save_options.unlock[4] = g_save_buffer.options.unlock[4];
    g_save_options.unlock[5] = g_save_buffer.options.unlock[5];
    g_save_options.unlock[6] = g_save_buffer.options.unlock[6];
    g_save_options.unlock[7] = g_save_buffer.options.unlock[7];
    g_save_options.unlock[8] = g_save_buffer.options.unlock[8];
    g_save_options.unlock_mask = g_save_buffer.options.unlock_mask;
    g_save_options.f0c = g_save_buffer.options.f0c;
    g_save_options.f10 = g_save_buffer.options.f10;
    g_save_options.option0 = g_save_buffer.options.option0;
    g_save_options.option1 = g_save_buffer.options.option1;
    g_save_options.option2 = g_save_buffer.options.option2;
    g_save_options.option3 = g_save_buffer.options.option3;
    g_save_options.option4 = g_save_buffer.options.option4;
    g_save_options.option5 = g_save_buffer.options.option5;
    g_save_options.option6 = g_save_buffer.options.option6;
    g_save_options.option7 = g_save_buffer.options.option7;
    g_save_options.option8 = g_save_buffer.options.option8;
    for (i = 0; i < 10; i++) {
        g_game_state.time_chara[i] = g_save_buffer.time_chara[i];
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            g_game_state.time_name[i][j] = g_save_buffer.time_name[i][j];
        }
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 3; j++) {
            g_game_state.time[i][j] = g_save_buffer.time[i][j];
        }
    }
    for (i = 0; i < 10; i++) {
        g_game_state.win_chara[i] = g_save_buffer.win_chara[i];
    }
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 4; j++) {
            g_game_state.win_name[i][j] = g_save_buffer.win_name[i][j];
        }
    }
    for (i = 0; i < 10; i++) {
        g_game_state.win[i] = g_save_buffer.win[i];
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 8; j++) {
            g_save_options.key_config[i][j] = g_save_buffer.options.key_config[i][j];
        }
    }
}

int vmu_parse_save_image(void)
{
    BackupHeader header;
    FileImage *image = &g_vmu_file_image;
    int ret;
    int i;
    int size;
    char *source;
    char *dest;

    if (image->size != 248) {
        return -191;
    }
    ret = buAnalyzeBackupFileImage(&header, &g_vmu_file_image);
    if (ret == BUD_ERR_OK) {
        dest = (char *)&g_save_buffer;
        source = header.save_data;
        size = header.save_size;
        for (i = 0; i < size; i++) {
            *dest++ = *source++;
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

/* Loads from a port, one step a frame */
int vmu_step_load(int port)
{
    int ret;

    switch (g_vmu_step_state) {
    case VMU_STEP_START:
        g_vmu_ctl = 1;
        g_vmu_wanted_port = port;
        vmu_lcd_set_busy_image();
        vmu_lcd_refresh(g_vmu_wanted_port);
        g_vmu_step_state = VMU_STEP_UNMOUNT;
    case VMU_STEP_UNMOUNT:
        if (g_vmu_mounted_port == g_vmu_wanted_port) {
            g_vmu_step_state = VMU_STEP_RUN;
            break;
        }
        if (g_vmu_mounted_port != -1) {
            if (g_vmu_op_pending != 0) {
                break;
            }
            ret = buUnmount(g_vmu_port_slots[g_vmu_mounted_port].port);
            if (ret == BUD_ERR_OK) {
                g_vmu_port_slots[g_vmu_mounted_port].event = BUD_OP_CONNECT;
                g_vmu_mounted_port = -1;
                g_vmu_step_state = VMU_STEP_MOUNT;
            } else {
                return -1;
            }
        } else {
            g_vmu_step_state = VMU_STEP_MOUNT;
        }
        break;
    case VMU_STEP_MOUNT:
        if (g_vmu_op_pending != 0) {
            break;
        }
        ret = buMountDisk(g_vmu_port_slots[g_vmu_wanted_port].port, g_vmu_mount_work,
                          (g_vmu_port_slots[g_vmu_wanted_port].blocks << 9) + 32);
        if (ret != BUD_ERR_OK) {
            return -1;
        }
        g_vmu_op_pending = 1;
        g_vmu_step_state = VMU_STEP_RUN;
        break;
    case VMU_STEP_RUN:
        if (g_vmu_op_pending == 0) {
            if (g_vmu_mounted_port == g_vmu_wanted_port) {
                ret = vmu_load_save_file((void *)g_vmu_port_slots[g_vmu_mounted_port].port);
                switch (ret) {
                case BUD_ERR_OK:
                    g_vmu_op_pending = 1;
                    break;
                case BUD_ERR_NO_DISK:
                    g_vmu_step_state = VMU_STEP_RUN_2;
                    goto out;
                case BUD_ERR_UNFORMAT:
                    g_vmu_step_state = VMU_STEP_RUN_2;
                    goto out;
                case BUD_ERR_FILE_NOT_FOUND:
                    g_vmu_step_state = VMU_STEP_RUN_2;
                    goto out;
                default:
                    return -1;
                }
            }
            g_vmu_step_state = VMU_STEP_RUN_2;
        }
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            ret = BUD_ERR_OK;
        }
        break;
    case VMU_STEP_RUN_2:
        if (g_vmu_op_pending != 0) {
            break;
        }
        if (g_vmu_port_slots[g_vmu_wanted_port].status == BUD_ERR_OK) {
            ret = vmu_parse_save_image();
            if (!ret) {
                save_unpack_data();
                /* never runs: steers SHC's register and scheduling choices (README.md) */
                if (0U) {
                    port = 0;
                }
            } else {
                save_reset_all_data();
            }
            vmu_lcd_set_idle_image();
            vmu_lcd_refresh(g_vmu_wanted_port);
            g_vmu_step_state = VMU_STEP_START;
            g_vmu_ctl = 0;
            /* always runs: steers SHC's register and scheduling choices (README.md) */
            if (1U) {
            } else {
                return 0;
            }
            return ret;
        }
        save_reset_all_data();
        vmu_lcd_set_idle_image();
        vmu_lcd_refresh(g_vmu_wanted_port);
        g_vmu_step_state = VMU_STEP_START;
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

/* Writes the VMU game to a port, one step a frame */
int vmu_step_write_vmgame(int port, int option)
{
    int ret;
    int blocks;

    switch (g_vmu_step_state) {
    case VMU_STEP_START:
        g_vmu_ctl = 1;
        g_vmu_wanted_port = port;
        vmu_lcd_set_busy_image();
        vmu_lcd_refresh(g_vmu_wanted_port);
        g_vmu_step_state = VMU_STEP_UNMOUNT;
    case VMU_STEP_UNMOUNT:
        if (g_vmu_mounted_port == g_vmu_wanted_port) {
            g_vmu_step_state = VMU_STEP_RUN;
            break;
        }
        if (g_vmu_mounted_port != -1) {
            if (g_vmu_op_pending != 0) {
                break;
            }
            ret = buUnmount(g_vmu_port_slots[g_vmu_mounted_port].port);
            if (ret == BUD_ERR_OK) {
                g_vmu_port_slots[g_vmu_mounted_port].event = BUD_OP_CONNECT;
                g_vmu_mounted_port = -1;
                g_vmu_step_state = VMU_STEP_MOUNT;
            } else {
                return -1;
            }
        } else {
            g_vmu_step_state = VMU_STEP_MOUNT;
        }
        break;
    case VMU_STEP_MOUNT:
        if (g_vmu_op_pending != 0) {
            break;
        }
        ret = buMountDisk(g_vmu_port_slots[g_vmu_wanted_port].port, g_vmu_mount_work,
                          (g_vmu_port_slots[g_vmu_wanted_port].blocks << 9) + 32);
        if (ret != BUD_ERR_OK) {
            return -1;
        }
        g_vmu_op_pending = 1;
        g_vmu_step_state = VMU_STEP_RUN;
        break;
    case VMU_STEP_RUN:
        if (g_vmu_op_pending == 0) {
            if (g_vmu_mounted_port == g_vmu_wanted_port) {
                blocks = 128;
                if (g_vmu_port_slots[g_vmu_mounted_port].free_blocks >= blocks &&
                    g_vmu_port_slots[g_vmu_mounted_port].free_exec_blocks < blocks) {
                    ret = vmu_defrag_disk(g_vmu_port_slots[g_vmu_mounted_port].port);
                    switch (ret) {
                    case BUD_ERR_OK:
                        g_vmu_op_pending = 1;
                        break;
                    default:
                        return -1;
                    }
                }
            }
            g_vmu_step_state = VMU_STEP_RUN_2;
        }
        break;
    case VMU_STEP_RUN_2:
        if (g_vmu_op_pending == 0) {
            if (g_vmu_mounted_port == g_vmu_wanted_port) {
                ret = vmu_write_vmgame_file(g_vmu_port_slots[g_vmu_mounted_port].port);
                switch (ret) {
                case BUD_ERR_OK:
                    g_vmu_op_pending = 1;
                    break;
                default:
                    return -1;
                }
            }
            g_vmu_step_state = VMU_STEP_FINISH;
        }
        break;
    case VMU_STEP_FINISH:
        if (g_vmu_op_pending == 0) {
            vmu_lcd_set_idle_image();
            vmu_lcd_refresh(g_vmu_wanted_port);
            g_vmu_step_state = VMU_STEP_START;
            g_vmu_ctl = 0;
            return g_vmu_port_slots[g_vmu_wanted_port].status;
        }
        return -1;
    }
    return -1;
}

typedef struct {
    char unlock0, unlock1, unlock2, unlock3, unlock4, unlock5, unlock6, unlock7, unlock8;
} SaveFlags;
/* Sets two save-option flags from the play counter of the VMU mini-game image */
void vmu_apply_vmgame_unlock_flags(void)
{
    SaveFlags *flags = (SaveFlags *)&g_save_options;

    if (!flags->unlock6) {
        if (((unsigned char *)&g_vmu_vmgame_buf)[0x12e] > 0) {
            flags->unlock6 = 1;
        }
    }
    if (!flags->unlock8) {
        if (((unsigned char *)&g_vmu_vmgame_buf)[0x12e] > 1) {
            flags->unlock8 = 1;
        }
    }
}

int vmu_load_vmgame_data(int disk)
{
    return buLoadFileEx(disk, k_txt_powstone_vm, &g_vmu_vmgame_buf, 4, 1);
}

/* Loads the VMU game's data from a port, one step a frame */
int vmu_step_load_vmgame(int port)
{
    int mounted;
    int want;
    VmuSlot *slots;
    int ret;

    want = g_vmu_wanted_port;
    slots = g_vmu_port_slots;
    switch (g_vmu_step_state) {
    case VMU_STEP_START:
        g_vmu_ctl = 1;
        g_vmu_wanted_port = port;
        vmu_lcd_set_busy_image();
        vmu_lcd_refresh(g_vmu_wanted_port);
        g_vmu_step_state = VMU_STEP_UNMOUNT;
    case VMU_STEP_UNMOUNT:
        if (g_vmu_mounted_port == g_vmu_wanted_port) {
            g_vmu_step_state = VMU_STEP_RUN;
            break;
        }
        if (g_vmu_mounted_port != -1) {
            if (g_vmu_op_pending) {
                break;
            }
            ret = buUnmount(g_vmu_port_slots[g_vmu_mounted_port].port);
            if (ret == BUD_ERR_OK) {
                g_vmu_port_slots[g_vmu_mounted_port].event = BUD_OP_CONNECT;
                g_vmu_mounted_port = -1;
                /* never runs: steers SHC's register and scheduling choices (README.md) */
                if (0U) {
                    g_vmu_step_state++;
                    g_vmu_op_pending++;
                    g_vmu_op_pending++;
                    g_vmu_wanted_port++;
                    g_vmu_wanted_port++;
                    g_vmu_wanted_port++;
                }
                g_vmu_step_state = VMU_STEP_MOUNT;
            } else {
                return -1;
            }
        } else {
            g_vmu_step_state = VMU_STEP_MOUNT;
        }
        break;
    case VMU_STEP_MOUNT:
        if (g_vmu_op_pending != 0) {
            break;
        }
        ret = buMountDisk((*(VmuSlot(*)[8])slots)[want].port, g_vmu_mount_work,
                          ((*(VmuSlot(*)[8])slots)[want].blocks << 9) + 32);
        if (ret != BUD_ERR_OK) {
            return -1;
        }
        g_vmu_op_pending = 1;
        g_vmu_step_state = VMU_STEP_RUN;
        break;
        do {
        } while (0U);
    case VMU_STEP_RUN:
        if (g_vmu_op_pending == 0) {
            mounted = g_vmu_mounted_port;
            if (mounted == want) {
                ret = vmu_load_vmgame_data((*(VmuSlot(*)[8])slots)[mounted].port);
                switch (ret) {
                case BUD_ERR_OK:
                    g_vmu_op_pending = 1;
                    break;
                default:
                    return -1;
                }
            }
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                g_vmu_port_slots[want].event++;
            }
            g_vmu_step_state = VMU_STEP_RUN_2;
        }
        break;
    case VMU_STEP_RUN_2:
        if (!g_vmu_op_pending) {
            vmu_apply_vmgame_unlock_flags();
            vmu_lcd_set_idle_image();
            vmu_lcd_refresh(g_vmu_wanted_port);
            g_vmu_step_state = VMU_STEP_START;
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

/* Writes over the VMU game on a port, one step a frame */
int vmu_step_rewrite_vmgame(int port)
{
    VmuSlot *slots = g_vmu_port_slots;
    int mounted;
    int want = g_vmu_wanted_port;
    int ret;

    switch ((slots = g_vmu_port_slots, want = g_vmu_wanted_port, g_vmu_step_state)) {
    case VMU_STEP_START:
        g_vmu_ctl = 1;
        g_vmu_wanted_port = port;
        vmu_lcd_set_busy_image();
        vmu_lcd_refresh(g_vmu_wanted_port);
        g_vmu_step_state = VMU_STEP_UNMOUNT;
    case VMU_STEP_UNMOUNT:
        if (g_vmu_mounted_port == g_vmu_wanted_port) {
            g_vmu_step_state = VMU_STEP_RUN;
            break;
        }
        if (g_vmu_mounted_port != -1) {
            if (g_vmu_op_pending != 0) {
                break;
            }
            ret = buUnmount(g_vmu_port_slots[g_vmu_mounted_port].port);
            if (ret == BUD_ERR_OK) {
                g_vmu_port_slots[g_vmu_mounted_port].event = BUD_OP_CONNECT;
                g_vmu_mounted_port = -1;
                g_vmu_step_state = VMU_STEP_MOUNT;
            } else {
                return -1;
            }
        } else {
            g_vmu_step_state = VMU_STEP_MOUNT;
        }
        break;
    case VMU_STEP_MOUNT:
        if (g_vmu_op_pending != 0) {
            break;
        }
        ret = buMountDisk(g_vmu_port_slots[want].port, g_vmu_mount_work,
                          (g_vmu_port_slots[want].blocks << 9) + 32);
        if (ret != BUD_ERR_OK) {
            return -1;
        }
        g_vmu_op_pending = 1;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            mounted = 0;
        }
        g_vmu_step_state = VMU_STEP_RUN;
        break;
    case VMU_STEP_RUN:
        if (g_vmu_op_pending == 0) {
            mounted = g_vmu_mounted_port;
            if (mounted == want) {
                ret = vmu_rewrite_vmgame_data(g_vmu_port_slots[mounted].port);
                switch (ret) {
                case BUD_ERR_OK:
                    g_vmu_op_pending = 1;
                    break;
                default:
                    return -1;
                }
            }
            g_vmu_step_state = VMU_STEP_RUN_2;
        }
        break;
    case VMU_STEP_RUN_2:
        if (g_vmu_op_pending == 0) {
            vmu_lcd_set_idle_image();
            vmu_lcd_refresh(g_vmu_wanted_port);
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                g_vmu_wanted_port = 0;
            }
            g_vmu_step_state = VMU_STEP_START;
            g_vmu_ctl = 0;
            return g_vmu_port_slots[g_vmu_wanted_port].status;
        }
        return -1;
    }
    return -1;
}
