/* @unit 0c0d24ec-0c0d2a70 -extra=a=400 -macsave=1 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    signed char b0;
    signed char b1;
    unsigned short w2;
} HitEntry;
typedef struct {
    char p00[5];
    signed char id; /* 0x05 */
    char p06[0x54 - 0x06];
    unsigned short side; /* 0x54 */
    unsigned short mode; /* 0x56 */
    char p58[0x64 - 0x58];
    unsigned short f64; /* 0x64 */
    unsigned short f66;
    unsigned short f68; /* 0x68 */
    unsigned short f6a;
    HitEntry *atk; /* 0x6C */
    HitEntry *def; /* 0x70 */
    char p74[0x80 - 0x74];
    unsigned short atk_count; /* 0x80 */
    unsigned short def_count; /* 0x82 */
    unsigned short atk_row; /* 0x84 */
    unsigned short atk_col; /* 0x86 */
    unsigned short def_row; /* 0x88 */
    unsigned short def_col; /* 0x8A */
    HitEntry *entry; /* 0x8C */
    short *list; /* 0x90 */
    short *f94;
    unsigned short list_row; /* 0x98 */
    unsigned short list_count; /* 0x9A */
} DbgEdit;

void dbgatk_edit_params(DbgEdit *p)
{
    int i;
    HitEntry *e;
    short *s;

    sprintf(g_dbg_text_buf, k_txt_atk);
    dbg_print_at(g_dbg_text_buf, (p->id * 30 + 5) * 8, 168.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_fmt_02x_attack_edit, p->f64);
    dbg_print_at(g_dbg_text_buf, (p->id * 30 + 6) * 8, 176.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_txt_def);
    dbg_print_at(g_dbg_text_buf, (p->id * 30 + 5) * 8, 200.0f, 7, 8.0f, 8.0f);
    sprintf(g_dbg_text_buf, k_fmt_02x_attack_edit, p->f68);
    dbg_print_at(g_dbg_text_buf, (p->id * 30 + 6) * 8, 208.0f, 7, 8.0f, 8.0f);
    e = p->atk;
    for (i = 0; i < p->atk_count; i++) {
        sprintf(g_dbg_text_buf, k_fmt_03d, e->b0);
        dbg_print_at(g_dbg_text_buf, (p->id * 30 + i * 4 + 10) * 8, 168.0f, 7, 8.0f, 8.0f);
        sprintf(g_dbg_text_buf, k_fmt_03d, e->b1);
        dbg_print_at(g_dbg_text_buf, (p->id * 30 + i * 4 + 10) * 8, 176.0f, 7, 8.0f, 8.0f);
        sprintf(g_dbg_text_buf, k_fmt_03d, e->w2);
        dbg_print_at(g_dbg_text_buf, (p->id * 30 + i * 4 + 10) * 8, 184.0f, 7, 8.0f, 8.0f);
        e++;
    }
    e = p->def;
    for (i = 0; i < p->def_count; i++) {
        sprintf(g_dbg_text_buf, k_fmt_03d, e->b0);
        dbg_print_at(g_dbg_text_buf, (p->id * 30 + i * 4 + 10) * 8, 200.0f, 7, 8.0f, 8.0f);
        sprintf(g_dbg_text_buf, k_fmt_03d, e->b1);
        dbg_print_at(g_dbg_text_buf, (p->id * 30 + i * 4 + 10) * 8, 208.0f, 7, 8.0f, 8.0f);
        sprintf(g_dbg_text_buf, k_fmt_03d, e->w2);
        dbg_print_at(g_dbg_text_buf, (p->id * 30 + i * 4 + 10) * 8, 216.0f, 7, 8.0f, 8.0f);
        e++;
    }
    if (p->mode <= 2) {
        sprintf(g_dbg_text_buf, k_txt_cursor_attack_edit);
        if (p->mode == 0) {
            if (p->side == 0) {
                dbg_print_at(g_dbg_text_buf, (p->id * 30 + 8) * 8, 176.0f, 7, 8.0f, 8.0f);
            } else {
                dbg_print_at(g_dbg_text_buf, (p->id * 30 + 8) * 8, 208.0f, 7, 8.0f, 8.0f);
            }
        } else {
            if (p->side == 0) {
                dbg_print_at(g_dbg_text_buf, (p->id * 30 + p->atk_col * 4 + 9) * 8,
                             (p->atk_row + 21) * 8, 7, 8.0f, 8.0f);
            } else {
                dbg_print_at(g_dbg_text_buf, (p->id * 30 + p->def_col * 4 + 9) * 8,
                             (p->def_row + 25) * 8, 7, 8.0f, 8.0f);
            }
        }
    }
    if (p->mode >= 2) {
        sprintf(g_dbg_text_buf, k_txt_hit);
        dbg_print_at(g_dbg_text_buf, (p->id * 30 + 5) * 8, 232.0f, 7, 8.0f, 8.0f);
        sprintf(g_dbg_text_buf, k_fmt_03d, p->entry->w2);
        dbg_print_at(g_dbg_text_buf, (p->id * 30 + 5) * 8, 240.0f, 7, 8.0f, 8.0f);
        s = p->list;
        for (i = 0; i < p->list_count; i++) {
            sprintf(g_dbg_text_buf, k_fmt_04d, *s++);
            dbg_print_at(g_dbg_text_buf, (p->id * 30 + 10) * 8, (i + 29) * 8, 7, 8.0f, 8.0f);
        }
        sprintf(g_dbg_text_buf, k_txt_cursor_attack_edit);
        dbg_print_at(g_dbg_text_buf, (p->id * 30 + 9) * 8, (p->list_row + 29) * 8, 7, 8.0f, 8.0f);
    }
    if (p->mode == 0) {
        sprintf(g_dbg_text_buf, k_txt_select_atk_def_index);
        dbg_print_at(g_dbg_text_buf, (p->id * 30 + 5) * 8, 152.0f, 7, 8.0f, 8.0f);
    }
    if (p->mode == 1) {
        sprintf(g_dbg_text_buf, k_txt_select_koumoku);
        dbg_print_at(g_dbg_text_buf, (p->id * 30 + 5) * 8, 152.0f, 7, 8.0f, 8.0f);
    }
    if (p->mode == 2) {
        sprintf(g_dbg_text_buf, k_txt_select_suuchi);
        dbg_print_at(g_dbg_text_buf, (p->id * 30 + 5) * 8, 152.0f, 7, 8.0f, 8.0f);
    }
    if (p->mode == 3) {
        sprintf(g_dbg_text_buf, k_txt_select_hit_suuchi);
        dbg_print_at(g_dbg_text_buf, (p->id * 30 + 5) * 8, 152.0f, 7, 8.0f, 8.0f);
    }
}
