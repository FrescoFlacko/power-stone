/* @unit 0c027b90-0c027c74 */
/* Moves between directories of the disc */
#include "game/globals.h"
#include "game/protos.h"


int fs_change_dir_ok(char *path)
{
    int result;

    result = gdFsChangeDir(path);
    return result == 0 ? 1 : 0;
}

void fs_change_dir_path(char *path)
{
    char *start, *cursor;
    short i[1];
    short length;
    signed char unused_c;

    start = g_fs_path_buf;
    strcpy(g_fs_path_buf, path);
    length = strlen(start) + 1;
    for (i[0] = 0; i[0] < length; i[0]++) {
        cursor = &g_fs_path_buf[i[0]];
        if (*cursor != '/' && *cursor != 0)
            continue;
        *cursor = 0;
        if (cursor == start)
            break;
        if (fs_change_dir_ok(start))
            g_fs_dir_depth++;
        start = cursor + 1;
    }
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        *path = 0;
    }
}

void fs_change_dir_up(void)
{
    signed char i[1];

    for (i[0] = 0; i[0] < g_fs_dir_depth; i[0]++)
        fs_change_dir_ok(g_1437b0);
    g_fs_dir_depth = 0;
}
