/* @unit 0c027b90-0c027c74 */
#include "game/globals.h"
#include "game/protos.h"


int fs_change_dir_ok(char *path)
{
    int r;

    r = gdFsChangeDir(path);
    return r == 0 ? 1 : 0;
}

void fs_change_dir_path(char *path)
{
    char *start, *p;
    short i[1];
    short n;
    signed char c;

    start = g_fs_path_buf;
    strcpy(g_fs_path_buf, path);
    n = strlen(start) + 1;
    for (i[0] = 0; i[0] < n; i[0]++) {
        p = &g_fs_path_buf[i[0]];
        if (*p != '/' && *p != 0)
            continue;
        *p = 0;
        if (p == start)
            break;
        if (fs_change_dir_ok(start))
            g_fs_dir_depth++;
        start = p + 1;
    }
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
