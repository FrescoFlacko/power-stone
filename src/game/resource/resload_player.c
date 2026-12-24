/* @unit 0c062b1c-0c062de8 -macsave=1 -extra=a=400 */
/* Loads a fighter's motion data and the hit tables */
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

int res_load_pl_motion_data(char slot, char chara)
{
    int chunk;
    char i, j, k;
    int size;

    chunk = 0;
    res_load_file_raw(k_pl_motion_files_packed[chara]);
    for (i = chunk; i < 5; i++) {
        char *source;
        source = LOAD_BUF + k_pl_motion_chunks[chara][chunk][0];
        size = k_pl_motion_chunks[chara][chunk][1];
        chunk++;
        memcpy(g_pl_motion_data[slot].table[0] + i * 0x200, source, size);
    }
    g_pl_motion_data[slot].motion[0] = g_pl_motion_data[slot].motion_buf;
    for (j = 0; j < 5; j++) {
        char *source;
        source = LOAD_BUF + k_pl_motion_chunks[chara][chunk][0];
        size = k_pl_motion_chunks[chara][chunk][1];
        chunk++;
        memcpy(
            ((PlMotionData *)((char *)g_pl_motion_data + slot * sizeof(PlMotionData)))->motion[j],
            source, size);
        if (5 > j + 1) {
            ((PlMotionData *)((char *)g_pl_motion_data + slot * sizeof(PlMotionData)))
                ->motion[j + 1] =
                ((PlMotionData *)((char *)g_pl_motion_data + slot * sizeof(PlMotionData)))
                    ->motion[j] +
                size;
        }
    }
    g_pl_motion_data[slot].key[0] = g_pl_motion_data[slot].key_buf;
    for (k = 0; k < 5; k++) {
        char *source;
        int *entry;
        entry = k_pl_motion_chunks[chara][chunk];
        source = LOAD_BUF + entry[0];
        size = entry[1];
        chunk++;
        memcpy(((PlMotionData *)((char *)g_pl_motion_data + slot * sizeof(PlMotionData)))->key[k],
               source, size);
        if (5 > k + 1) {
            ((PlMotionData *)((char *)g_pl_motion_data + slot * sizeof(PlMotionData)))->key[k + 1] =
                ((PlMotionData *)((char *)g_pl_motion_data + slot * sizeof(PlMotionData)))->key[k] +
                size;
        }
    }
    size = res_load_file_raw(k_pl_motion_files[chara]);
    memcpy(g_pl_motion_data[slot].extra, LOAD_BUF, size);
    return 0;
}

void res_player_noop(void)
{
}

/* Loads the hit table of a fighter */
int hit_load_player_table(char slot, char chara)
{
    g_hit_table_desc[slot * 2][0] = (unsigned short *)k_hit_player_tables[chara];
    g_hit_table_desc[slot * 2][1] = (unsigned short *)(k_hit_player_tables[chara] + 0x640);
    g_hit_table_desc[slot * 2][2] = (unsigned short *)(k_hit_player_tables[chara] + 0x1900);
    g_hit_table_desc[slot * 2][3] = (unsigned short *)(k_hit_player_tables[chara] + 0x1F40);
    g_hit_table_desc[slot * 2][4] = (unsigned short *)(k_hit_player_tables[chara] + 0x20D0);
    g_hit_table_desc[slot * 2][5] = (unsigned short *)(k_hit_player_tables[chara] + 0x22C4);
    (g_hit_table_desc + slot * 2 + 1)[0][0] =
        (unsigned short *)(k_hit_player_tables[chara] + 0x251C);
    (g_hit_table_desc + slot * 2 + 1)[0][1] =
        (unsigned short *)(k_hit_player_tables[chara] + 0x26AC);
    (g_hit_table_desc + slot * 2 + 1)[0][2] =
        (unsigned short *)(k_hit_player_tables[chara] + 0x2904);
    (g_hit_table_desc + slot * 2 + 1)[0][3] =
        (unsigned short *)(k_hit_player_tables[chara] + 0x2C24);
    (g_hit_table_desc + slot * 2 + 1)[0][4] =
        (unsigned short *)(k_hit_player_tables[chara] + 0x2DB4);
    (g_hit_table_desc + slot * 2 + 1)[0][5] =
        (unsigned short *)(k_hit_player_tables[chara] + 0x2FA8);
    return 0;
}

/* Loads the hit table of the stage objects */
int hit_load_object_table(void)
{
    char *base;
    char **table;
    table = (char **)g_hit_table_desc[4];
    table[0] = k_hit_object_table;
    base = table[0];
    table[1] = base + 0x800;
    table[2] = base + 0x1400;
    table[3] = base + 0x1C00;
    table[4] = base + 0x2400;
    table[5] = base + 0x2E00;
    return 0;
}

/* Empty fighter load hook of the debug editor (first) */
int dbgedit_player_load_noop_stub_a(void)
{
    return 0;
}

/* Empty fighter load hook of the debug editor (second) */
int dbgedit_player_load_noop_stub_b(void)
{
    return 0;
}
