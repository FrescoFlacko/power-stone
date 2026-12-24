/* @unit 0c0d57a4-0c0d5bc0 */
/* Pad update for the game code, coin counter and a debug print of the buttons. */
#define OWN_g_game_work
#define OWN_g_pad_buttons
#define OWN_g_pad_state
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    unsigned int cur, prev, press, release; /* 0x00 */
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

/* Turns the raw pads into g_pad_buttons once per frame: buttons with their pressed and released edges, the stick
   and triggers with their last values and changes. A trigger pulled over 10 counts as the button BTN_L or BTN_R.
   The first call clears everything. The step for coins is left over from the arcade version. */
void game_pad_update(void)
{
    PadButtonsView *pad_a, *pad_b;
    int i;

    if (0U) { /* no effect: steers SHC's registers */
        g_game_work.frame++;
        g_pad_buttons[0].cur++;
    }
    switch (g_debug_entry_step) {
    case 0:
        if (0U) { /* no effect: steers SHC's registers */
            pad_a = g_pad_buttons;
            i = pad_a->cur;
        }
        g_debug_entry_step++;
        pad_b = &g_pad_buttons[1];
        g_pad_buttons[0].cur = g_pad_buttons[0].prev = g_pad_buttons[0].press =
            g_pad_buttons[0].release = pad_b->cur = pad_b->prev = pad_b->press = pad_b->release = 0;
        memset(&g_coin_work, 0, 28);
        g_game_work.slow_rate = g_game_work.debug_pause = g_game_work.pause_latched = 0;
    case 1:
        if (g_game_work.f22 == 0) {
            g_coin_work.f19 = g_coin_work.f18;
            if (g_coin_work.f18) {
                g_coin_work.f18 = 0;
                snd_play_coin_se();
            }
        }
        snd_pad_update_noop();
        if (g_game_work.debug_pause) {
            break;
        }
        if (0U) { /* no effect: steers SHC's registers */
            i = 0;
        }
        if (g_game_work.update_off != 0) {
            break;
        }
        pad_a = &g_pad_buttons[0];
        pad_a->prev = pad_a->cur;
        pad_b = pad_a + 1;
        pad_b->prev = pad_b->cur;
        pad_a->cur = g_pad_state[0].held;
        pad_b->cur = g_pad_state[1].held;
        pad_a->press = ~pad_a->prev & pad_a->cur;
        pad_b->press = ~pad_b->prev & pad_b->cur;
        pad_a->release = ~pad_a->cur & pad_a->prev;
        pad_b->release = ~pad_b->cur & pad_b->prev;
        pad_a->pax0 = pad_a->ax0;
        pad_a->pax1 = pad_a->ax1;
        pad_a->pax2 = pad_a->ax2;
        pad_a->pax3 = pad_a->ax3;
        pad_b->pax0 = pad_b->ax0;
        pad_b->pax1 = pad_b->ax1;
        pad_b->pax2 = pad_b->ax2;
        pad_b->pax3 = pad_b->ax3;
        pad_a->ax0 = g_pad_state[0].axis[2];
        pad_a->ax1 = g_pad_state[0].axis[3];
        pad_a->ax2 = g_pad_state[0].axis[0];
        pad_a->ax3 = g_pad_state[0].axis[1];
        pad_b->ax0 = g_pad_state[1].axis[2];
        pad_b->ax1 = g_pad_state[1].axis[3];
        pad_b->ax2 = g_pad_state[1].axis[0];
        pad_b->ax3 = g_pad_state[1].axis[1];
        pad_a->d0 = pad_a->ax0 - pad_a->pax0;
        pad_a->d1 = pad_a->ax1 - pad_a->pax1;
        pad_a->d2 = pad_a->ax2 - pad_a->pax2;
        pad_a->d3 = pad_a->ax3 - pad_a->pax3;
        pad_b->d0 = pad_b->ax0 - pad_b->pax0;
        pad_b->d1 = pad_b->ax1 - pad_b->pax1;
        pad_b->d2 = pad_b->ax2 - pad_b->pax2;
        pad_b->d3 = pad_b->ax3 - pad_b->pax3;
        for (i = 0; i <= 1; i++) {
            if (g_pad_buttons[i].ax3 > 10) {
                g_pad_buttons[i].cur |= BTN_L;
            }
            if (g_pad_buttons[i].ax2 > 10) {
                g_pad_buttons[i].cur |= BTN_R;
            }
            g_pad_buttons[i].press = ~g_pad_buttons[i].prev & g_pad_buttons[i].cur;
            g_pad_buttons[i].release = ~g_pad_buttons[i].cur & g_pad_buttons[i].prev;
        }
        g_game_work.frame++;
        break;
    }
}

/* Prints the buttons of a pad as two rows of digits. */
void dbg_print_entry_flag_bits(signed char slot)
{
    int flag;

    dbg_set_cursor_cell(slot * 20 + 10, 30);
    flag = (g_pad_state[slot].held & BTN_A) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, flag);
    dbg_set_cursor_cell(slot * 20 + 11, 30);
    flag = (g_pad_state[slot].held & BTN_B) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, flag);
    dbg_set_cursor_cell(slot * 20 + 12, 30);
    flag = (g_pad_state[slot].held & 1) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, flag);
    dbg_set_cursor_cell(slot * 20 + 13, 30);
    flag = (g_pad_state[slot].held & 0) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, flag);
    dbg_set_cursor_cell(slot * 20 + 10, 31);
    flag = (g_pad_state[slot].held & BTN_X) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, flag);
    dbg_set_cursor_cell(slot * 20 + 11, 31);
    flag = (g_pad_state[slot].held & BTN_Y) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, flag);
    dbg_set_cursor_cell(slot * 20 + 12, 31);
    flag = (g_pad_state[slot].held & BTN_R) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, flag);
    dbg_set_cursor_cell(slot * 20 + 13, 31);
    flag = (g_pad_state[slot].held & BTN_L) ? 1 : 0;
    dbg_printf(k_fmt_entry_flag_d, flag);
}

/* Prints the entry flags of both sides */
void dbg_print_entry_flags_both(void)
{
    dbg_print_entry_flag_bits(0);
    dbg_print_entry_flag_bits(1);
}
