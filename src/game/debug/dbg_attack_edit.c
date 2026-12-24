/* @unit 0c0d24ec-0c0d2a70 -extra=a=400 -macsave=1 */
/* The debug editor's page of attack parameters */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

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
    unsigned short atk_set; /* 0x64 */
    unsigned short f66;
    unsigned short def_set; /* 0x68 */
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

/* Draws the attack/defence editor for one player: the current ATK and DEF set numbers, the three
   values of every entry in each set, the hit value list, the cursor for the current mode and a
   one-line prompt. It only draws; the input is handled elsewhere. */
void dbgatk_edit_params(DbgEdit *edit)
{
    int i;
    HitEntry *attack;
    short *field;

    sprintf(g_dbg_text_buf, k_txt_atk);
    dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + 5) * 8, 168.0f, DBG_COLOR_TEXT,
                 DBG_CHAR_W, DBG_CHAR_H);
    sprintf(g_dbg_text_buf, k_fmt_02x_attack_edit, edit->atk_set);
    dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + 6) * 8, 176.0f, DBG_COLOR_TEXT,
                 DBG_CHAR_W, DBG_CHAR_H);
    sprintf(g_dbg_text_buf, k_txt_def);
    dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + 5) * 8, 200.0f, DBG_COLOR_TEXT,
                 DBG_CHAR_W, DBG_CHAR_H);
    sprintf(g_dbg_text_buf, k_fmt_02x_attack_edit, edit->def_set);
    dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + 6) * 8, 208.0f, DBG_COLOR_TEXT,
                 DBG_CHAR_W, DBG_CHAR_H);
    attack = edit->atk;
    for (i = 0; i < edit->atk_count; i++) {
        sprintf(g_dbg_text_buf, k_fmt_03d, attack->b0);
        dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + i * 4 + 10) * 8, 168.0f,
                     DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
        sprintf(g_dbg_text_buf, k_fmt_03d, attack->b1);
        dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + i * 4 + 10) * 8, 176.0f,
                     DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
        sprintf(g_dbg_text_buf, k_fmt_03d, attack->w2);
        dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + i * 4 + 10) * 8, 184.0f,
                     DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
        attack++;
    }
    attack = edit->def;
    for (i = 0; i < edit->def_count; i++) {
        sprintf(g_dbg_text_buf, k_fmt_03d, attack->b0);
        dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + i * 4 + 10) * 8, 200.0f,
                     DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
        sprintf(g_dbg_text_buf, k_fmt_03d, attack->b1);
        dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + i * 4 + 10) * 8, 208.0f,
                     DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
        sprintf(g_dbg_text_buf, k_fmt_03d, attack->w2);
        dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + i * 4 + 10) * 8, 216.0f,
                     DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
        attack++;
    }
    if (edit->mode <= 2) {
        sprintf(g_dbg_text_buf, k_txt_cursor_attack_edit);
        if (edit->mode == 0) {
            if (edit->side == 0) {
                dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + 8) * 8, 176.0f,
                             DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
            } else {
                dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + 8) * 8, 208.0f,
                             DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
            }
        } else {
            if (edit->side == 0) {
                dbg_print_at(g_dbg_text_buf,
                             (edit->id * DBG_PANEL_COLS + edit->atk_col * 4 + 9) * 8,
                             (edit->atk_row + 21) * 8, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
            } else {
                dbg_print_at(g_dbg_text_buf,
                             (edit->id * DBG_PANEL_COLS + edit->def_col * 4 + 9) * 8,
                             (edit->def_row + 25) * 8, DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
            }
        }
    }
    if (edit->mode >= 2) {
        sprintf(g_dbg_text_buf, k_txt_hit);
        dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + 5) * 8, 232.0f, DBG_COLOR_TEXT,
                     DBG_CHAR_W, DBG_CHAR_H);
        sprintf(g_dbg_text_buf, k_fmt_03d, edit->entry->w2);
        dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + 5) * 8, 240.0f, DBG_COLOR_TEXT,
                     DBG_CHAR_W, DBG_CHAR_H);
        field = edit->list;
        for (i = 0; i < edit->list_count; i++) {
            sprintf(g_dbg_text_buf, k_fmt_04d, *field++);
            dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + 10) * 8, (i + 29) * 8,
                         DBG_COLOR_TEXT, DBG_CHAR_W, DBG_CHAR_H);
        }
        sprintf(g_dbg_text_buf, k_txt_cursor_attack_edit);
        dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + 9) * 8, (edit->list_row + 29) * 8,
                     7, 8.0f, 8.0f);
    }
    if (edit->mode == 0) {
        sprintf(g_dbg_text_buf, k_txt_select_atk_def_index);
        dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + 5) * 8, 152.0f, DBG_COLOR_TEXT,
                     DBG_CHAR_W, DBG_CHAR_H);
    }
    if (edit->mode == 1) {
        sprintf(g_dbg_text_buf, k_txt_select_koumoku);
        dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + 5) * 8, 152.0f, DBG_COLOR_TEXT,
                     DBG_CHAR_W, DBG_CHAR_H);
    }
    if (edit->mode == 2) {
        sprintf(g_dbg_text_buf, k_txt_select_suuchi);
        dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + 5) * 8, 152.0f, DBG_COLOR_TEXT,
                     DBG_CHAR_W, DBG_CHAR_H);
    }
    if (edit->mode == 3) {
        sprintf(g_dbg_text_buf, k_txt_select_hit_suuchi);
        dbg_print_at(g_dbg_text_buf, (edit->id * DBG_PANEL_COLS + 5) * 8, 152.0f, DBG_COLOR_TEXT,
                     DBG_CHAR_W, DBG_CHAR_H);
    }
}
