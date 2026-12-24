/* @unit 0c1019b8-0c101cf8 @shc 5.1r13 */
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
extern VMS_CONTEXT g_vmsfs_context;
extern VMS_CONTEXT *vmsfs_ctrl;
extern VMS_DRIVE vmsfs_drives[];
extern void (*g_vms_print)(const char *message);
extern long g_vmsfs_is_formatted[8];
extern VMS_MEDIA vmsfs_media_table[];
extern BU_FILE g_vmsfs_files[8];
extern long g_vmsfs_file_count;
extern long g_vmsfs_last_found_file;
extern long g_vmsfs_init_count;
extern char g_vmsfs_dpf_buf[512];
extern long k_vmsfs_fat_block_counts[];
extern long k_vmsfs_directory_block_counts[];
long vmsfs_setretry(long count);
void vmsio_init(void);
unsigned short vmsfs_getword_big(void *buffer, long offset);
unsigned short vmsfs_getword_little(void *buffer, long offset);
void vmsfs_setword_big(void *buffer, long offset, unsigned short value);
void vmsfs_setword_little(void *buffer, long offset, unsigned short value);
void vmsfs_dpf(char *format, ...);
void vmsfs_setdevicetype(long byte_order);
long vmsfs_init_work_new();
long vmsfs_init_work_normal(long capacity, long enabled_drives, void *workspace);
long vmsfs_resetwork(long drive);

void vmsfs_dpf(char *format, ...)
{
    va_list arguments;
    (void)((arguments) = (int)((char *)&(format) + sizeof(format)) % 4u
                             ? (char *)&(format) + sizeof(format) + (4u - (sizeof(format) % 4u))
                             : (char *)&(format) + sizeof(format));
    vsprintf(g_vmsfs_dpf_buf, format, arguments);
    if (g_vms_print) {
        g_vms_print(g_vmsfs_dpf_buf);
    }
}

void vmsfs_setdevicetype(long byte_order)
{
    byte_order &= 1;
    vmsfs_ctrl->byte_order = byte_order;
    if (byte_order == 1) {
        vmsfs_ctrl->read_word = vmsfs_getword_big;
        vmsfs_ctrl->write_word = vmsfs_setword_big;
    } else {
        vmsfs_ctrl->read_word = vmsfs_getword_little;
        vmsfs_ctrl->write_word = vmsfs_setword_little;
    }
}

long vmsfs_init(long capacity, long enabled_drives, void *workspace)
{
    long drive;
    long bit;
    vmsfs_ctrl = &g_vmsfs_context;
    for (drive = 0; drive < 8; drive++) {
        g_vmsfs_is_formatted[drive] = 0;
    }
    memset(&g_vmsfs_context, 0, sizeof(g_vmsfs_context));
    memset(vmsfs_drives, 0, 8 * sizeof(VMS_DRIVE));
    vmsfs_setdevicetype(0);
    g_vmsfs_init_count = 0;
    for (drive = 0, bit = 1; drive < 8; drive++, bit <<= 1) {
        if (enabled_drives & bit) {
            g_vmsfs_init_count++;
        }
    }
    if (workspace) {
        vmsfs_init_work_normal(capacity, enabled_drives, workspace);
        vmsfs_ctrl->separate_workspaces = 0;
    } else {
        vmsfs_init_work_new(capacity, enabled_drives, workspace);
        vmsfs_ctrl->separate_workspaces = 1;
    }
    g_vmsfs_file_count = 8;
    g_vmsfs_last_found_file = 0;
    vmsfs_setretry(10);
    memset(g_vmsfs_files, 0, sizeof(BU_FILE) * g_vmsfs_file_count);
    vmsio_init();
    return 0;
}

long vmsfs_init_work_new(capacity)
long capacity;
{
    switch (capacity) {
    case 15:
        vmsfs_ctrl->cache_class = 0;
        break;
    case 33:
        vmsfs_ctrl->cache_class = 1;
        break;
    case 65:
        vmsfs_ctrl->cache_class = 2;
        break;
    case 122:
        vmsfs_ctrl->cache_class = 3;
        break;
    default:
        return ((long)0xffffff00);
    }
    return 0;
}

long vmsfs_init_work_normal(long capacity, long enabled_drives, void *workspace)
{
    long drive;
    unsigned char *cursor;
    long workspace_bytes;
    long fat_blocks;
    long directory_blocks;
    long bit;
    VMS_DRIVE *record = vmsfs_drives;
    switch (capacity) {
    case 15:
        vmsfs_ctrl->cache_class = 0;
        fat_blocks = k_vmsfs_fat_block_counts[0];
        directory_blocks = k_vmsfs_directory_block_counts[0];
        break;
    case 33:
        vmsfs_ctrl->cache_class = 1;
        fat_blocks = k_vmsfs_fat_block_counts[1];
        directory_blocks = k_vmsfs_directory_block_counts[1];
        break;
    case 65:
        vmsfs_ctrl->cache_class = 2;
        fat_blocks = k_vmsfs_fat_block_counts[2];
        directory_blocks = k_vmsfs_directory_block_counts[2];
        break;
    case 122:
        vmsfs_ctrl->cache_class = 3;
        fat_blocks = k_vmsfs_fat_block_counts[3];
        directory_blocks = k_vmsfs_directory_block_counts[3];
        break;
    default:
        return ((long)0xffffff00);
    }
    cursor = workspace;
    workspace_bytes = (capacity * 512) + 32;
    for (drive = 0, bit = 1; drive < 8; drive++, bit <<= 1, record++) {
        if (!(enabled_drives & bit)) {
            continue;
        }
        record->enabled = 1;
        record->drive = drive;
        record->media = &vmsfs_media_table[drive];
        record->system_cached = 0;
        record->fat_cached = 0;
        record->directory_cached = 0;
        record->guard = cursor;
        record->system_cache = cursor + 32;
        record->fat_cache = cursor + 512 + 32;
        record->directory_cache = cursor + ((fat_blocks + 1) * 512) + 32;
        record->mounted = 0;
        record->connected = 0;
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
        cursor += workspace_bytes;
    }
    return 0;
}

long vmsfs_resetwork(long drive)
{
    VMS_DRIVE *record;
    record = &vmsfs_drives[drive];
    memset(record, 0, sizeof(VMS_DRIVE));
    record->media = &vmsfs_media_table[drive];
    return 0;
}
