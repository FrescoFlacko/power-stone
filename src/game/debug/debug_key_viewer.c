/* @unit 0c0d2a8c-0c0d2dd8 -macsave=1 */
#define OWN_dbg_print_at
#define OWN_g_pad_buttons
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    int count;
    int phase;
} Repeat;
typedef struct {
    char p0[5];
    signed char id; /* 0x05 */
    signed char f6;
    unsigned char f7;
    signed char f8;
    unsigned char f9;
    char p0a[0x1C - 0xA];
    GameObject *obj; /* 0x1C */
    char p20[0x44 - 0x20];
    int pad_on; /* 0x44 */
    int pad_trig; /* 0x48 */
    int rep[2]; /* 0x4C */
    char p54[0xA2 - 0x54];
    unsigned short fa2; /* 0xA2 */
} DbgKey;
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern PadButtons g_pad_buttons[2];
extern void dbg_print_at(char *, float, float, int, float, float);

void dbgkey_draw_info(DbgKey *k)
{
    sprintf(g_dbg_text_buf, dbgfmt_588, k->f6);
    dbg_print_at(g_dbg_text_buf, (k->id * 30 + 10) * 8, 24.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, dbgfmt_59c, k->f7);
    dbg_print_at(g_dbg_text_buf, (k->id * 30 + 10) * 8, 32.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, dbgfmt_5b0, k->f8);
    dbg_print_at(g_dbg_text_buf, (k->id * 30 + 10) * 8, 40.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, dbgfmt_5c4, k->f9);
    dbg_print_at(g_dbg_text_buf, (k->id * 30 + 10) * 8, 48.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, dbgfmt_5d8, ((unsigned char)PLAYER(k->id)->key_index));
    dbg_print_at(g_dbg_text_buf, (k->id * 30 + 10) * 8, 56.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, dbgfmt_5ec, ((unsigned char)PLAYER(k->id)->key_frames_left));
    dbg_print_at(g_dbg_text_buf, (k->id * 30 + 10) * 8, 64.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, dbgfmt_600, PLAYER(k->id)->motion_frame);
    dbg_print_at(g_dbg_text_buf, (k->id * 30 + 10) * 8, 72.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, dbgfmt_614, k->fa2);
    dbg_print_at(g_dbg_text_buf, (k->id * 30 + 10) * 8, 80.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, dbgfmt_628, ((unsigned char)k->obj->hit_a));
    dbg_print_at(g_dbg_text_buf, (k->id * 30 + 10) * 8, 88.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, dbgfmt_63c, ((unsigned char)k->obj->hit_b));
    dbg_print_at(g_dbg_text_buf, (k->id * 30 + 10) * 8, 96.0f, 7, 8.0f, 8.0f);
}

void dbgkey_update_pad_repeat(DbgKey *k)
{
    k->pad_trig = ((int)g_pad_buttons[k->id].press);
    k->pad_on = ((int)g_pad_buttons[k->id].cur);
    if (((int)g_pad_buttons[k->id].cur) & 0xF0) {
        if (k->rep[0] < 10)
            k->rep[0]++;
    } else {
        k->rep[0] = 0;
    }
    if (k->rep[0] >= 10 && (k->rep[1] ^= 1))
        k->pad_trig = ((int)g_pad_buttons[k->id].cur);
}
