/* @unit 0c101140-0c10121c @fill 00 @shc 5.1r13 */
typedef struct {
    unsigned int reserved[12];
    int directory_entries;
} VmsGeometry;
typedef struct {
    unsigned char reserved0[2], mounted, reserved3[5], ready, reserved9[15];
    int search_index;
    VmsGeometry *geometry;
    int reserved32[4], requests, errors;
    char reserved56[272];
} VmsDrive;
extern VmsDrive vmsfs_drives[];
typedef struct {
    int reserved[2], progress;
    char trailing[116];
} VmsCallbacks;
extern VmsCallbacks vmsfs_workers[];
extern int vmsfs_retry_count;
extern int k_vmsfs_fail_fast;
extern void vmsfs_c_progress(int, int, int, int);
extern int vmsio_get_media_info(int, void *);

int vmsfs_setretry(int count)
{
    vmsfs_retry_count = count;
    return count;
}

int vmsfs_mediainfo_retry(int drive, void *info)
{
    unsigned int offset;
    VmsDrive *work;
    VmsCallbacks *callbacks;
    int retries = vmsfs_retry_count;
    int result;
    work = (VmsDrive *)((char *)vmsfs_drives + (offset = drive * sizeof(VmsDrive)));
    do {
        result = vmsio_get_media_info(drive, info);
        if (result == 0)
            break;
        if (k_vmsfs_fail_fast) {
            if (result == -208)
                return -255;
        }
        work->errors = work->errors + 1;
    } while (retries-- || vmsfs_retry_count == -1);
    work = &vmsfs_drives[drive];
    callbacks = &vmsfs_workers[drive];
    vmsfs_c_progress(drive, callbacks->progress, work->requests++, work->errors);
    switch (result) {
    case 0:
        return 0;
    case -255:
        return -255;

    default:
        return -65536;
    }
}
