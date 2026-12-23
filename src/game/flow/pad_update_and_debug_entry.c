/* @unit 0c0d57a4-0c0d5bc0 */
#define OWN_g_game_work
#define OWN_g_pad_buttons
#define OWN_g_pad_state
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    unsigned int cur, prev, press, rel; /* 0x00 */
    unsigned char ax0, ax1, ax2, ax3; /* 0x10 */
    unsigned char pax0, pax1, pax2, pax3; /* 0x14 */
    short d0, d1, d2, d3; /* 0x18 */
    int f20;
} PadButtonsView;
extern GameWork g_game_work;
extern PadButtonsView g_pad_buttons[2];
extern PadState g_pad_state[2];
typedef struct {
    char p0[24];
    signed char f18; /* 0x18 */
    signed char f19; /* 0x19 */
    char p1a[2];
} PadWork;
extern PadWork g_coin_work;

void game_pad_update(void)
{
    PadButtonsView *p, *q;
    int i;

    if (0U) {
        g_game_work.frame++;
        g_pad_buttons[0].cur++;
    }
    switch (g_debug_entry_step) {
    case 0:
        if (0U) {
            p = g_pad_buttons;
            i = p->cur;
        }
        g_debug_entry_step++;
        q = &g_pad_buttons[1];
        g_pad_buttons[0].cur = g_pad_buttons[0].prev = g_pad_buttons[0].press =
            g_pad_buttons[0].rel = q->cur = q->prev = q->press = q->rel = 0;
        memset(&g_coin_work, 0, 28);
        g_game_work.f12d = g_game_work.f12b = g_game_work.f12c = 0;
    case 1:
        if (g_game_work.f22 == 0) {
            g_coin_work.f19 = g_coin_work.f18;
            if (g_coin_work.f18) {
                g_coin_work.f18 = 0;
                snd_play_coin_se();
            }
        }
        snd_pad_update_noop();
        if (g_game_work.f12b) {
            break;
        }
        if (0U) {
            i = 0;
        }
        if (g_game_work.f12e != 0) {
            break;
        }
        p = &g_pad_buttons[0];
        p->prev = p->cur;
        q = p + 1;
        q->prev = q->cur;
        p->cur = g_pad_state[0].held;
        q->cur = g_pad_state[1].held;
        p->press = ~p->prev & p->cur;
        q->press = ~q->prev & q->cur;
        p->rel = ~p->cur & p->prev;
        q->rel = ~q->cur & q->prev;
        p->pax0 = p->ax0;
        p->pax1 = p->ax1;
        p->pax2 = p->ax2;
        p->pax3 = p->ax3;
        q->pax0 = q->ax0;
        q->pax1 = q->ax1;
        q->pax2 = q->ax2;
        q->pax3 = q->ax3;
        p->ax0 = g_pad_state[0].axis[2];
        p->ax1 = g_pad_state[0].axis[3];
        p->ax2 = g_pad_state[0].axis[0];
        p->ax3 = g_pad_state[0].axis[1];
        q->ax0 = g_pad_state[1].axis[2];
        q->ax1 = g_pad_state[1].axis[3];
        q->ax2 = g_pad_state[1].axis[0];
        q->ax3 = g_pad_state[1].axis[1];
        p->d0 = p->ax0 - p->pax0;
        p->d1 = p->ax1 - p->pax1;
        p->d2 = p->ax2 - p->pax2;
        p->d3 = p->ax3 - p->pax3;
        q->d0 = q->ax0 - q->pax0;
        q->d1 = q->ax1 - q->pax1;
        q->d2 = q->ax2 - q->pax2;
        q->d3 = q->ax3 - q->pax3;
        for (i = 0; i <= 1; i++) {
            if (g_pad_buttons[i].ax3 > 10) {
                g_pad_buttons[i].cur |= 0x20000;
            }
            if (g_pad_buttons[i].ax2 > 10) {
                g_pad_buttons[i].cur |= 0x10000;
            }
            g_pad_buttons[i].press = ~g_pad_buttons[i].prev & g_pad_buttons[i].cur;
            g_pad_buttons[i].rel = ~g_pad_buttons[i].cur & g_pad_buttons[i].prev;
        }
        g_game_work.frame++;
        break;
    }
}

void dbg_print_entry_flag_bits(signed char n)
{
    int v;

    dbg_set_cursor_cell(n * 20 + 10, 30);
    v = (g_pad_state[n].held & 4) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, v);
    dbg_set_cursor_cell(n * 20 + 11, 30);
    v = (g_pad_state[n].held & 2) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, v);
    dbg_set_cursor_cell(n * 20 + 12, 30);
    v = (g_pad_state[n].held & 1) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, v);
    dbg_set_cursor_cell(n * 20 + 13, 30);
    v = (g_pad_state[n].held & 0) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, v);
    dbg_set_cursor_cell(n * 20 + 10, 31);
    v = (g_pad_state[n].held & 0x400) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, v);
    dbg_set_cursor_cell(n * 20 + 11, 31);
    v = (g_pad_state[n].held & 0x200) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, v);
    dbg_set_cursor_cell(n * 20 + 12, 31);
    v = (g_pad_state[n].held & 0x10000) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, v);
    dbg_set_cursor_cell(n * 20 + 13, 31);
    v = (g_pad_state[n].held & 0x20000) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, v);
}

void dbg_print_entry_flags_both(void)
{
    dbg_print_entry_flag_bits(0);
    dbg_print_entry_flag_bits(1);
}
