/* @unit 0c062b1c-0c062de8 -macsave=1 -extra=a=400 */
#include "game/game.h"

typedef struct {
    char *motion[5];
    char motion_buf[0xa1234 - 20];
    char *key[5];
    char key_buf[0xaae88 - 0xa1248];
    char table[5][0x200];
    char extra[0xb5ec8 - 0xab888];
} PlMotionData;

extern PlMotionData g_pl_motion_data[2];
extern unsigned short *g_hit_table_desc[][8];
extern char *k_hit_player_tables[];
extern char k_hit_object_table[];
extern int k_pl_motion_files_packed[];
extern int k_pl_motion_chunks[13][15][2];
extern int k_pl_motion_files[];
extern int res_load_file_raw(int);
extern void memcpy(void *, void *, int);

#define LOAD_BUF ((char *)0x0CC00000)

int res_load_pl_motion_data(char pl, char no)
{
    int n;
    char i, j, k;
    int size;

    n = 0;
    res_load_file_raw(k_pl_motion_files_packed[no]);
    for (i = n; i < 5; i++) {
        char *src;
        src = LOAD_BUF + k_pl_motion_chunks[no][n][0];
        size = k_pl_motion_chunks[no][n][1];
        n++;
        memcpy(g_pl_motion_data[pl].table[0] + i * 0x200, src, size);
    }
    g_pl_motion_data[pl].motion[0] = g_pl_motion_data[pl].motion_buf;
    for (j = 0; j < 5; j++) {
        char *src;
        src = LOAD_BUF + k_pl_motion_chunks[no][n][0];
        size = k_pl_motion_chunks[no][n][1];
        n++;
        memcpy(((PlMotionData *)((char *)g_pl_motion_data + pl * sizeof(PlMotionData)))->motion[j],
               src, size);
        if (5 > j + 1) {
            ((PlMotionData *)((char *)g_pl_motion_data + pl * sizeof(PlMotionData)))
                ->motion[j + 1] =
                ((PlMotionData *)((char *)g_pl_motion_data + pl * sizeof(PlMotionData)))
                    ->motion[j] +
                size;
        }
    }
    g_pl_motion_data[pl].key[0] = g_pl_motion_data[pl].key_buf;
    for (k = 0; k < 5; k++) {
        char *src;
        int *e;
        e = k_pl_motion_chunks[no][n];
        src = LOAD_BUF + e[0];
        size = e[1];
        n++;
        memcpy(((PlMotionData *)((char *)g_pl_motion_data + pl * sizeof(PlMotionData)))->key[k],
               src, size);
        if (5 > k + 1) {
            ((PlMotionData *)((char *)g_pl_motion_data + pl * sizeof(PlMotionData)))->key[k + 1] =
                ((PlMotionData *)((char *)g_pl_motion_data + pl * sizeof(PlMotionData)))->key[k] +
                size;
        }
    }
    size = res_load_file_raw(k_pl_motion_files[no]);
    memcpy(g_pl_motion_data[pl].extra, LOAD_BUF, size);
    return 0;
}

void res_player_noop(void)
{
}

int hit_load_player_table(char a, char b)
{
    g_hit_table_desc[a * 2][0] = (unsigned short *)k_hit_player_tables[b];
    g_hit_table_desc[a * 2][1] = (unsigned short *)(k_hit_player_tables[b] + 0x640);
    g_hit_table_desc[a * 2][2] = (unsigned short *)(k_hit_player_tables[b] + 0x1900);
    g_hit_table_desc[a * 2][3] = (unsigned short *)(k_hit_player_tables[b] + 0x1F40);
    g_hit_table_desc[a * 2][4] = (unsigned short *)(k_hit_player_tables[b] + 0x20D0);
    g_hit_table_desc[a * 2][5] = (unsigned short *)(k_hit_player_tables[b] + 0x22C4);
    (g_hit_table_desc + a * 2 + 1)[0][0] = (unsigned short *)(k_hit_player_tables[b] + 0x251C);
    (g_hit_table_desc + a * 2 + 1)[0][1] = (unsigned short *)(k_hit_player_tables[b] + 0x26AC);
    (g_hit_table_desc + a * 2 + 1)[0][2] = (unsigned short *)(k_hit_player_tables[b] + 0x2904);
    (g_hit_table_desc + a * 2 + 1)[0][3] = (unsigned short *)(k_hit_player_tables[b] + 0x2C24);
    (g_hit_table_desc + a * 2 + 1)[0][4] = (unsigned short *)(k_hit_player_tables[b] + 0x2DB4);
    (g_hit_table_desc + a * 2 + 1)[0][5] = (unsigned short *)(k_hit_player_tables[b] + 0x2FA8);
    return 0;
}

int hit_load_object_table(void)
{
    char *p;
    char **t;
    t = (char **)g_hit_table_desc[4];
    t[0] = k_hit_object_table;
    p = t[0];
    t[1] = p + 0x800;
    t[2] = p + 0x1400;
    t[3] = p + 0x1C00;
    t[4] = p + 0x2400;
    t[5] = p + 0x2E00;
    return 0;
}

int dbgedit_player_load_noop_stub_a(void)
{
    return 0;
}

int dbgedit_player_load_noop_stub_b(void)
{
    return 0;
}
