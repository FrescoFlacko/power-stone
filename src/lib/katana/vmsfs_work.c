/* @unit 0c101cf8-0c101e40 @fill 00 */
typedef int Int;
typedef float Float;
typedef struct {
    unsigned short year;
    unsigned char month;
    unsigned char day;
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    unsigned char dayofweek;
} BUS_TIME;
typedef struct {
    char vms_comment[18];
    char btr_comment[34];
    unsigned char game_name[16];
    void *icon_palette;
    void *icon_data;
    unsigned short icon_num;
    unsigned short icon_speed;
    void *visual_data;
    unsigned short visual_type;
    unsigned short reserved;
    void *save_data;
    unsigned long save_size;
} BUS_BACKUPFILEHEADER;
long buMakeBackupFileImage(void *buffer, const BUS_BACKUPFILEHEADER *header);
long buCalcBackupFileSize(unsigned long icon_num, unsigned long visual_type,
                            unsigned long save_size);
long buAnalyzeBackupFileImage(BUS_BACKUPFILEHEADER *header, void *buffer);
unsigned short buCalcCRC(const void *buffer, unsigned long size);
typedef struct {
    unsigned char volume[32];
    unsigned short total_blocks;
    unsigned short total_user_blocks;
    unsigned short free_blocks;
    unsigned short free_user_blocks;
    unsigned short total_exe_blocks;
    unsigned short free_exe_blocks;
    unsigned short block_size;
    unsigned short icon_no;
    BUS_TIME time;
} BUS_DISKINFO;
typedef struct {
    unsigned long filesize;
    unsigned short blocks;
    unsigned char type;
    unsigned char copyflag;
    unsigned short headerofs;
    BUS_TIME time;
} BUS_FILEINFO;
typedef long (*BU_COMPLETECALLBACK)(long drive, long operation,
                                      long result, unsigned long argument);
typedef long (*BU_PROGRESSCALLBACK)(long drive, long operation,
                                      long done, long total);
long buInit(long capacity, long drives, void *workspace,
              void (*initialized)(void));
long buExit(void);
long buExitForce(void);
void buExecServer(void);
void buSetCompleteCallback(BU_COMPLETECALLBACK callback);
void buSetProgressCallback(BU_PROGRESSCALLBACK callback);
void buSetCallbackParam(unsigned long argument);
unsigned long buGetVersion(void);
long buIsReady(long drive);
long is_multi_bank(long drive);
long buMount(long drive);
long buRemount(long drive);
long buFormatDisk(long drive, const unsigned char *label, long icon,
                    const BUS_TIME *time, unsigned long flags);
long buDeleteFile(long drive, const char *name);
long buDeleteFileEx(long drive, const char **names, long count);
long buSetFileAttr(long drive, const char *name, unsigned short header, unsigned char copy);
long buRenameFile(long drive, const char *name, const char *new_name);
long buDefragDisk(long drive, void *workspace);
long buLoadFile(long drive, const char *name, void *buffer, unsigned long blocks);
long buSaveFile(long drive, const char *name, const void *buffer,
                  unsigned long blocks, BUS_TIME *time, unsigned long flags);
long buSaveExecFile(long drive, const char *name, const void *buffer,
                      unsigned long blocks, BUS_TIME *time, unsigned long flags);
long buLoadFileEx(long drive, const char *name, void *buffer, unsigned long first,
                    unsigned long blocks);
long buRewriteExecFile(long drive, const char *name, const void *buffer,
                         unsigned long first, unsigned long blocks);
long buRewriteFile(long drive, const char *name, const void *buffer,
                     unsigned long first, unsigned long blocks);
long buGetBankInfo(long drive, long *current, long *locked);
long buChangeBank(long drive, long bank);
long buLockBank(long drive, long locked);
long buMountDisk(long drive, void *workspace, long size);
long buUnmount(long drive);
long buUnmountDisk(long drive);
long buIsFormat(long drive);
long buGetDiskInfo(long drive, BUS_DISKINFO *info);
long buGetDiskFree(long drive, long kind);
long buFindFirstFile(long drive, char *name);
long buFindNextFile(long drive, char *name);
long buFindFirstFileEx(long drive, char *name, BUS_FILEINFO *info);
long buFindNextFileEx(long drive, char *name, BUS_FILEINFO *info);
long buFindExecFile(long drive, char *name);
long buIsExistFile(long drive, const char *name);
long buGetFileInfo(long drive, const char *name, BUS_FILEINFO *info);
long buGetFileSize(long drive, const char *name);
long buStat(long drive);
long buGetLastError(long drive);
void buSetPrintFunc(void (*print)(const char *message));
void buSetRetryCount(long count);
typedef char *va_list;
extern int vsprintf(char *, const char *, va_list);
extern void *memset(void *, int, unsigned int);
typedef struct {
    long last_block;
    long partition;
    long system_block;
    long fat_block;
    long fat_blocks;
    long directory_block;
    long directory_blocks;
    long extra_block;
    long extra_blocks;
    long icon;
    long sort;
    long last_byte;
    long user_blocks;
    long exec_block;
    long exec_blocks;
    long read_count;
    long write_count;
    long read_bytes;
    long write_bytes;
} VMS_MEDIA;
typedef struct {
    long byte_order;
    long cache_class;
    long separate_workspaces;
    unsigned short (*read_word)(void *buffer, long offset);
    void (*write_word)(void *buffer, long offset, unsigned short value);
} VMS_CONTEXT;
extern VMS_CONTEXT buVmsContext;
extern VMS_CONTEXT *vmsfs_ctrl;
typedef struct bu_file {
    char open;
    unsigned char copy;
    unsigned short header;
    long mode;
    long type;
    long index;
    char name[16];
    unsigned char time[8];
    long drive;
    long directory_slot;
    long written_blocks;
    long remaining_blocks;
    long first_block;
    long previous_block;
    long next_block;
    long pad_44;
} BU_FILE;
typedef struct {
    long pad_00;
    long kind;
    unsigned short header;
    unsigned char copy;
    char pad_0b;
    long first_block;
    char name[16];
    unsigned char time[8];
    long blocks;
} VMS_DIRINFO;
typedef struct {
    short drive;
    char enabled;
    long capacity_class;
    char mounted;
    char connected;
    char system_cached;
    char fat_cached;
    char directory_cached;
    short system_capacity;
    short fat_capacity;
    short directory_capacity;
    short guard_size;
    long directory_cursor;
    VMS_MEDIA *media;
    unsigned char *system_cache;
    unsigned char *fat_cache;
    unsigned char *directory_cache;
    unsigned char *guard;
    long progress_done;
    long progress_total;
    char reserved_38[16];
    char dir_unsaved[256];
} VMS_DRIVE;
extern VMS_DRIVE vmsfs_drives[8];
long vmsio_isready(long drive);
long vmsio_ismount(long drive);
void vmsio_init(void);
void vmsio_exit(void);
long vmsio_get_media_info(long drive, VMS_MEDIA *media);
long vmsio_block_read(long drive, long block, void *buffer);
long vmsio_block_write(long drive, long block, const void *buffer);
long vmsio_bank_change(long drive, long bank);
long vmsio_bank_lock(long drive, long locked);
long vmsio_bank_info(long drive, long *current, long *locked,
                       long *count);
long vmsfs_setretry(long count);
long vmsfs_mediainfo_retry(long drive, VMS_MEDIA *media);
long vmsfs_read_retry(long drive, long block, void *buffer);
long vmsfs_write_retry(long drive, long block, const void *buffer);
long vmsfs_bank_change_retry(long drive, long bank);
long vmsfs_bank_lock_retry(long drive, long locked);
long vmsfs_bank_info_retry(long drive, long *current, long *locked,
                             long *count);
extern void (*_vmsfs_dbg_out)(const char *message);
long vmsfs_init(long capacity, long enabled_drives, void *workspace);
long vmsfs_setwork(long drive, void *workspace, long size);
long vmsfs_exit(void);
long vmsfs_isready(void);
long vmsfs_ismount(long drive);
long vmsfs_mount(long drive);
long vmsfs_connect(long drive);
long vmsfs_unmount(long drive);
long vmsfs_isformat(long drive);
long vmsfs_format(long drive, const char *label, long icon,
                    const BUS_TIME *timestamp, long erase_blocks);
long vmsfs_getinfo(long drive, BUS_DISKINFO *output);
long vmsfs_diskfree(long drive, long kind);
long vmsfs_fgetinfo(long drive, const char *name, BUS_FILEINFO *output);
long vmsfs_fgetsize(long drive, const char *name);
long vmsfs_fisexist(long drive, const char *name);
long vmsfs_findfirst(long drive, char *name);
long vmsfs_findnext(long drive, char *name);
long vmsfs_findfirst_ex(long drive, char *name, BUS_FILEINFO *output);
long vmsfs_findnext_ex(long drive, char *name, BUS_FILEINFO *output);
long vmsfs_xfind(long drive, char *name);
long vmsfs_fsetattr(long drive, const char *name, unsigned short header_offset,
                      unsigned char copy_flag);
long vmsfs_frename(long drive, const char *old_name, const char *new_name);
long vmsfs_fdelete(long drive, const char *name);
long vmsfs_fdelete_ex(long drive, const char **names, long count);
long vmsfs_xdefrag(long drive, void *buffer);
long vmsfs_fopen(long drive, const char *name, BU_FILE **output);
long vmsfs_fcreate(long drive, const char *name, const BUS_TIME *timestamp,
                     BU_FILE **opened);
long vmsfs_xcreate(long drive, const char *name, const BUS_TIME *timestamp,
                     BU_FILE **opened);
long vmsfs_fsetparam(BU_FILE *file, unsigned short header_offset, unsigned char copy_flag);
long vmsfs_fclose(BU_FILE *file, long report_progress);
long vmsfs_fread(BU_FILE *file, void *buffer, long count);
long vmsfs_fwrite(BU_FILE *file, const void *buffer, long count);
long vmsfs_read_disk_image(long drive, void *buffer);
long vmsfs_write_disk_image(long drive, const void *buffer);
long vmsfs_load_file(long drive, const char *name, void *buffer,
                       unsigned long block_count);
long vmsfs_load_file_ex(long drive, const char *name, void *buffer,
                          unsigned long first_block, unsigned long block_count);
long vmsfs_save_file(long drive, const char *name, const void *buffer,
                       unsigned long block_count, BUS_TIME *timestamp, long flags);
long vmsfs_save_exec_file(long drive, const char *name, const void *buffer,
                            unsigned long block_count, BUS_TIME *timestamp,
                            long flags);
long vmsfs_rewrite_exec_file(long drive, const char *name,
                               const void *buffer, unsigned long first_block,
                               unsigned long block_count);
long vmsfs_rewrite_file(long drive, const char *name, const void *buffer,
                          unsigned long first_block, unsigned long block_count);
long vmsfs_getbankinfo(long drive, long *current, long *locked,
                         long *count);
long vmsfs_changebank(long drive, long bank);
long vmsfs_lockbank(long drive, long locked);
typedef struct {
    long pad_00;
    volatile long state;
    long operation;
    long pad_0c;
    long drive;
    long argument[6];
    char name[16];
    char new_name[16];
    char label[32];
    BUS_TIME time;
    BU_COMPLETECALLBACK completed;
    BU_PROGRESSCALLBACK progress;
    unsigned long callback_argument;
} VMS_COMMAND;
extern long buLastError[8];
extern VMS_COMMAND vmsfs_workers[8];
long vmsfs_c_init(long drives);
long vmsfs_c_exit(void);
void vmsfs_c_synch(void);
void vmsfs_c_execcallback(long drive, long operation, long result);
void vmsfs_c_progress(long drive, long operation, long done,
                      long total);
void vmsfs_c_setcompletecallback(BU_COMPLETECALLBACK callback);
void vmsfs_c_setprogresscallback(BU_PROGRESSCALLBACK callback);
void vmsfs_c_setcallbackparam(unsigned long argument);
long vmsfs_c_getstate(long drive);
void vmsfs_c_setfunc(long drive, long operation);
void vmsfs_c_setparam(long drive, long param0, long param1, long param2,
                      long param3, long param4, long param5);
void vmsfs_c_setvolume(long drive, const unsigned char *label);
void vmsfs_c_setfname(long drive, const char *name, const char *new_name);
void vmsfs_c_settime(long drive, const BUS_TIME *time);
typedef struct bu_fbr_server BU_FBR_SERVER;
void buFbrInit(void);
BU_FBR_SERVER *buFbrCreateServer(long fibers);
long buFbrCreateFiber(BU_FBR_SERVER *server, void (*entry)(void),
                        unsigned long *stack, unsigned long size);
void buFbrDestroyServer(BU_FBR_SERVER *server);
void buFbrEndFiber(void);
void buFbrSleepVFiber(void);
void buFbrExecFiberServer(BU_FBR_SERVER *server);
BU_FBR_SERVER *vmsfb_init(void);
long vmsfb_create(void (*entry)(void), void *stack, long size);
void vmsfb_exec(void);
void vmsfb_sleep(void);
long vmsfs_memcmp(const unsigned char *first, const unsigned char *second);
void vmsfs_memcpyl(void *destination, const void *source, long bytes);
unsigned short vmsfs_getword_big(void *buffer, long offset);
unsigned short vmsfs_getword_little(void *buffer, long offset);
void vmsfs_setword_big(void *buffer, long offset, unsigned short value);
void vmsfs_setword_little(void *buffer, long offset, unsigned short value);
typedef struct dir_entry VMS_DIRENTRY;
struct dir_entry {
    unsigned char kind;
    unsigned char copy;
    unsigned short first_block;
    char name[12];
    unsigned char time[8];
    unsigned short blocks;
    unsigned short header;
    unsigned char pad_1c[4];
};
long vmsfs_fat_find_system(long drive, unsigned short value);
long vmsfs_fat_find_in(long drive, unsigned short value, long first,
                          long last);
long vmsfs_drop_file(long drive, const char *name);
long vmsfs_first_used_block(long drive);
long vmsfs_last_free_block(long drive, long first);
VMS_DIRENTRY *vmsfs_entry_starting_at(long drive, long block);
long vmsfs_check_links(long drive);
long vmsfs_cache_dir(long drive);
long vmsfs_rechain_dir(long drive);
long vmsfs_flush_dir(long drive);
long vmsfs_name_length(const char *name);
long vmsfs_name_equal(const char *first, const char *second);
void vmsfs_unpack_entry(struct dir_entry *entry, VMS_DIRINFO *output);
long vmsfs_find_file(long drive, const char *name, VMS_DIRINFO *output);
long vmsfs_find_exec_file(long drive, VMS_DIRINFO *output);
long vmsfs_find_free_slot(long drive);
long vmsfs_read_system_block(long drive);
long vmsfs_write_system_block(long drive);
long vmsfs_read_fat(long drive);
long vmsfs_write_fat_once(long drive);
long vmsfs_find_fat_run(long drive);
long vmsfs_write_fat(long drive);
long vmsfs_fat_find_user(long drive, unsigned short value);
long vmsfs_find_free_block(long drive);
long vmsfs_unclaimed_block(long drive, unsigned short block);
void vmsfs_fat_store(long drive, long index, unsigned short value);
unsigned short vmsfs_fat_fetch(long drive, long index);
long vmsfs_load_caches(long drive);
VMS_DIRENTRY *vmsfs_dir_slot(long drive, long index);
void vmsfs_dir_mark_unsaved(long drive, long index);
BU_FILE * vmsfs_alloc_file();
void vmsfs_free_file(BU_FILE *file);
long vmsfs_check_name();
long vmsfs_check_chain(long drive, const char *name);
unsigned char vmsfs_pack_bcd(unsigned long value);
unsigned short vmsfs_unpack_bcd(unsigned long value);
void vmsfs_pack_time(unsigned char *output, const BUS_TIME *time);
void vmsfs_unpack_time(BUS_TIME *time, const unsigned char *input);
long vms_validate_media_layout(VMS_DRIVE *record);
extern VMS_CONTEXT buVmsContext;
extern VMS_CONTEXT *vmsfs_ctrl;
extern VMS_DRIVE vmsfs_drives[8];
extern void (*_vmsfs_dbg_out)(const char *message);
void vmsfs_dpf(char *format, ...);
void vmsfs_setdevicetype(long byte_order);
long vmsfs_init_work_new();
long vmsfs_init_work_normal(long capacity, long enabled_drives,
                              void *workspace);
long vmsfs_resetwork(long drive);
long vmsfs_mount2(long drive);
long vmsfs_stat(void);
long vmsfs_sysdiskfree(long drive);
long vmsfs_getvolume(long drive, char *output);
long vmsfs_setvolume(long drive, const char *label);
long vmsfs_fsettime(long drive, const char *name, const BUS_TIME *time);
long vmsfs_fgettime(long drive, const char *name, BUS_TIME *time);
long vmsfs_fread1(BU_FILE *file, void *buffer);
long vmsfs_foverwrite1(BU_FILE *file, const void *buffer);
long vmsfs_fwrite1(BU_FILE *file, const void *buffer);
long vmsfs_xwrite1(BU_FILE *file, const void *buffer);
long vmsfs_scanfile(long drive, const char *name, unsigned short *chain);
long vmsfs_fseek();
long vmsfs_save_file_verify(long drive, const char *name,
                              const void *buffer, unsigned long block_count,
                              BUS_TIME *timestamp, long flags);
long vmsfs_save_exec_file_verify(long drive, const char *name,
                                   const void *buffer, unsigned long block_count,
                                   BUS_TIME *timestamp, long flags);
extern const long buRealFree;
extern const unsigned long buEnableHeaderOffset;
extern long k_vmsfs_fat_block_counts[];
extern long k_vmsfs_directory_block_counts[];
extern long buProgMaxTbl[][20];
extern long buIllegalFormat[8];
extern unsigned long vmsfs_read_buffers[8][2048 / sizeof(unsigned long)];
extern VMS_MEDIA vmsfs_media_table[8];
extern BU_FILE files[8];
extern long file_limit;
extern long vmsfs_file_lookup_status;
extern long drive_count;
extern long blank_blocks[8][512 / sizeof(long)];
extern char dpf_buffer[512];
extern long probe_block[512 / sizeof(long)];
long vmsfs_setwork(long drive, void *workspace, long size)
{
    long unused_local;
    unsigned char *cursor;
    long fat_blocks;
    long directory_blocks;
    long capacity_class;
    long needed;
    VMS_DRIVE *record;
    if (vmsfs_ctrl->separate_workspaces == 0) {
        return ((long)0xffffff00);
    }
    if (!workspace) {
        return ((long)0xffffff00);
    }
    record = (VMS_DRIVE *)((char *)vmsfs_drives + drive * sizeof(VMS_DRIVE));
    capacity_class = record->capacity_class;
    switch (capacity_class) {
    case 0:
        fat_blocks = k_vmsfs_fat_block_counts[0];
        directory_blocks = k_vmsfs_directory_block_counts[0];
        break;
    case 1:
        fat_blocks = k_vmsfs_fat_block_counts[1];
        directory_blocks = k_vmsfs_directory_block_counts[1];
        break;
    case 2:
        fat_blocks = k_vmsfs_fat_block_counts[2];
        directory_blocks = k_vmsfs_directory_block_counts[2];
        break;
    case 3:
        fat_blocks = k_vmsfs_fat_block_counts[3];
        directory_blocks = k_vmsfs_directory_block_counts[3];
        break;
    default:
        return ((long)0xffffff00);
    }
    needed =
        ((fat_blocks + directory_blocks + 1) * 512) + 32;
    if (needed > size) {
        return ((long)0xffffff00);
    }
    cursor = workspace;
    record->enabled = 1;
    record->drive = drive;
    record->media = (VMS_MEDIA *)((char *)vmsfs_media_table + drive * sizeof(VMS_MEDIA));
    record->system_cached = 0;
    record->fat_cached = 0;
    record->directory_cached = 0;
    record->guard = cursor;
    record->system_cache = cursor + 32;
    record->fat_cache = cursor + 512 + 32;
    record->directory_cache =
        cursor + ((fat_blocks + 1) * 512) + 32;
    record->system_capacity = 1;
    record->fat_capacity = fat_blocks;
    record->directory_capacity = directory_blocks;
    record->guard_size = 32;
    memset(record->reserved_38, 0, sizeof(record->reserved_38));
    memset(record->dir_unsaved, 0, sizeof(record->dir_unsaved));
    memset(record->guard, 'G', 32);
    memset(record->system_cache, 'S', 32);
    memset(record->fat_cache, 'F', 32);
    memset(record->directory_cache, 'D', 32);
    record->media->user_blocks = record->media->extra_block;
    record->mounted = 1;
    record->connected = 1;
    return 0;
}
long vmsfs_exit(void)
{
    memset(vmsfs_drives, 0, sizeof(vmsfs_drives));
    vmsio_exit();
    return 0;
}
