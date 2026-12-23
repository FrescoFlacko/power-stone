/* @unit 0c0d5bc0-0c0d7108 -macsave=1 -extra=a=400 */
/* Per-player status line over the match: join / challenger texts, continue countdown, ranking checks and name entry. */
#define OWN_g_boot_screen_step
#define OWN_g_game_state
#define OWN_g_game_work
#define OWN_g_pad_buttons
#define OWN_g_pad_state
#define OWN_g_player_win_records
#include "game/globals.h"

typedef struct {
    signed char state; /* +0 */
    signed char step; /* +1 */
    signed char pos; /* +2: letter being entered */
    signed char letter; /* +3 */
} EntryCursor;

typedef struct {
    signed char c[4];
} RankName;

typedef struct {
    unsigned short press;
    char p02[20 - 2];
} PadPress;

typedef struct {
    float x, y;
    char *text;
} JoinText;

extern GameWork g_game_work;
extern GameState g_game_state;
extern WinRecord g_player_win_records[2];
extern PadState g_pad_state[2];
extern PadButtons g_pad_buttons[2];
extern PadPress g_keycfg_pad_press[2];
extern unsigned char g_boot_screen_step[];
extern signed char g_start_both_sides[];
extern JoinText k_entry_messages[8];
extern void *memset(void *, int, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void ui_draw_text_stub(char *text, float x, float y, int mode, float sx, float sy);
extern void snd_play_side_se(int side, int se);
extern void pl_gauge_adjust_by_table(unsigned char);
void entry_update_slot(WinRecord *r);
void ui_entry_draw_blinking_start_a(char side);
void ui_entry_draw_blinking_start_b(char side);
void entry_slot_wait_start(WinRecord *r);
void entry_slot_check_leave(WinRecord *r);
void ui_draw_continue_countdown(WinRecord *r);
void name_entry_update(WinRecord *r);
void entry_slot_game_over_countdown(WinRecord *r);
void name_entry_update_pad_repeat(char side);
int entry_slot_begin_wait(WinRecord *r);
int entry_try_join(int side, int kind);

float ui_get_text_y_offset(void)
{
    if (g_tv_mode)
        return 16.0f;
    return 0.0f;
}

void ui_draw_please_wait(char side)
{
    if (g_entry_message_off[0] == 0)
        ui_draw_text_stub(k_txt_please_wait, (side * 27 + 1) * 16.0f, ui_get_text_y_offset() + 16.0f, 0, 1.0f,
                          1.0f);
}

void ui_draw_no_challenge(char side)
{
    if (!((unsigned char)((signed char)g_game_state.vs_mode) & (side + 1)) && g_entry_message_off[0] == 0)
        ui_draw_text_stub(k_txt_no_challenge, (side * 26 + 1) * 16.0f, ui_get_text_y_offset() + 16.0f, 0, 1.0f,
                          1.0f);
}

void ui_draw_challenger_info(void)
{
    if (g_pl_pose_adjust_off_a == 0) {
        entry_update_slot(&g_player_win_records[0]);
        entry_update_slot(&g_player_win_records[1]);
    }
}

void ui_entry_draw_empty_slot(WinRecord *r)
{
    if (g_game_state.f43 || g_game_state.f42)
        ui_draw_please_wait(r->side);
    else
        ui_entry_draw_blinking_start_a(r->side);
}

void ui_entry_draw_waiting_slot(WinRecord *r)
{
    if (g_game_state.f43 || g_game_state.f42)
        ui_draw_please_wait(r->side);
    else
        ui_entry_draw_blinking_start_b(r->side);
}

void ui_entry_draw_playing_slot(WinRecord *r)
{
    short h, m, s;

    if (g_boot_screen_step[0] == 4) {
        switch ((unsigned char)((signed char)g_game_state.vs_kind)) {
        case 1:
        case 2:
            if ((unsigned char)((signed char)g_game_state.vs_mode) - 1 == r->side) {
                s = r->time[0][2] + r->time[1][2];
                m = r->time[0][1] + r->time[1][1];
                h = r->time[0][0] + r->time[1][0];
                if (s >= 60) {
                    s -= 60;
                    m++;
                }
                if (m >= 60) {
                    m -= 60;
                    h++;
                }
                sprintf(g_dbg_text_buf, !r->side ? k_fmt_time_d_d_d_a : k_fmt_time_d_d_d_b, h, m,
                        (int)(s * 1.66666591f));
                ui_draw_text_stub(g_dbg_text_buf, (r->side * 19 + 1) * 16.0f,
                                  ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
            }
            break;
        case 3:
        default:
            if (!g_game_state.f4a)
                break;
            if (g_game_state.f4a == r->side + 1) {
                ui_draw_text_stub(k_txt_challenger, (r->side == 0 ? 1 : 29) * 16.0f,
                                  ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
                break;
            }
            if (!r->streak)
                break;
            if (0U) {
            }
            if (r->streak > 1)
                sprintf(g_dbg_text_buf, !r->side ? k_fmt_d_wins_c : k_fmt_d_wins_d, r->streak);
            else
                sprintf(g_dbg_text_buf, !r->side ? k_fmt_d_win_c : k_fmt_d_win_d, r->streak);
            ui_draw_text_stub(g_dbg_text_buf, (r->side * 19 + 1) * 16.0f, ui_get_text_y_offset() + 16.0f, 0,
                              1.0f, 1.0f);
            break;
        }
    }
}

void ui_entry_draw_continue_slot(WinRecord *r)
{
    if (g_game_state.f43 || g_game_state.f42)
        ui_draw_please_wait(r->side);
}

void ui_entry_draw_wait_unused_a(WinRecord *r)
{
    if (g_game_state.f43 || g_game_state.f42)
        ui_draw_please_wait(r->side);
}

void ui_entry_draw_wait_unused_b(WinRecord *r)
{
    if (g_game_state.f43 || g_game_state.f42)
        ui_draw_please_wait(r->side);
}

int entry_is_challenge_blocked(WinRecord *r)
{
    if (g_challenge_blocked_off == 0) {
        if (((unsigned char)((signed char)g_game_state.vs_mode) |
             (unsigned char)((signed char)g_game_state.vs_kind)) &
            (1 << (1 - r->side)))
            return 1;
    }
    return 0;
}

void entry_update_slot(WinRecord *r)
{
    if (entry_is_challenge_blocked(r)) {
        if (g_game_work.step[0] < 8)
            ui_draw_no_challenge(r->side);
        return;
    }
    if (g_entry_update_off)
        return;
    switch (r->f01[0]) {
    case 0:
        entry_slot_begin_wait(r);
        if (g_game_work.step[0] < 8)
            if (g_entry_slot_flags[7] == 0)
                ui_entry_draw_empty_slot(r);
        break;
    case 1:
        entry_slot_wait_start(r);
        if (g_game_work.step[0] < 8)
            if (g_entry_slot_flags[7] == 0)
                ui_entry_draw_waiting_slot(r);
        break;
    case 2:
        entry_slot_check_leave(r);
        if (g_game_work.step[0] < 8)
            if (g_entry_slot_flags[7] == 0)
                ui_entry_draw_playing_slot(r);
        break;
    case 3:
        ui_draw_continue_countdown(r);
        if (g_game_work.step[0] < 8)
            if (g_entry_slot_flags[7] == 0)
                ui_entry_draw_continue_slot(r);
        break;
    case 4:
        name_entry_update(r);
        break;
    case 5:
        entry_slot_game_over_countdown(r);
        break;
    }
}

int entry_slot_begin_wait(WinRecord *r)
{
    r->f01[0] = 1;
}

void ui_entry_draw_message(char side, int id)
{
    ui_draw_text_stub(k_entry_messages[side * 4 + id].text, k_entry_messages[side * 4 + id].x,
                      k_entry_messages[side * 4 + id].y + ui_get_text_y_offset(), 0, 0.75f, 1.0f);
}

void ui_entry_draw_blinking_start_a(char side)
{
    if (!g_game_state.f42 && !g_game_state.f43 && (g_tick_counter & 16))
        ui_entry_draw_message(side, 0);
}

void entry_join_player(WinRecord *r)
{
    char side;

    if (g_game_state.f42 == 0) {
        g_game_state.vs_mode |= r->side + 1;
        if (r->f4c == 0)
            r->f4c += r->f01[0] == 3 ? 1 : 0;
        if (r->f4c == 0) {
            side = r->side;
            memset(r, 0, sizeof(WinRecord));
            r->side = side;
        } else {
            if ((unsigned char)((signed char)g_game_state.vs_kind) != 3)
                r->f4d = 1;
            r->streak = 0;
            pl_gauge_adjust_by_table(r->f4c);
            r->cursor[0] = r->cursor[1] = r->cursor[2] = r->cursor[3] = 0;
        }
        r->f01[0] = 2;
    }
}

void entry_slot_wait_start(WinRecord *r)
{
    if (g_entry_blocked == 0 && entry_try_join(r->side, 0))
        snd_play_side_se(0, 67);
}

void ui_entry_draw_blinking_start_b(char side)
{
    if ((g_tick_counter & 16))
        if (g_game_state.f42 == 0)
            if (g_game_state.f43 == 0)
                ui_entry_draw_message(side, 0);
}

int ui_winner_start_held(WinRecord *r)
{
    if (g_winner_start_off == 0) {
        switch (r->side) {
        case 0:
            if (g_pad_state[0].held & 8)
                return 1;
            break;
        default:
            if (g_pad_state[1].held & 8)
                return 1;
            break;
        }
    }
    return 0;
}

void entry_slot_check_leave(WinRecord *r)
{
    if (!(g_select_player_mode & (r->side + 1))) {
        r->f01[0] = (g_game_work.step[0] >= 8 || g_game_work.f2d == 0) ? 4 : 3;
        r->f01[1] = 0;
        r->f01[2] = 0;
        r->f01[3] = 0;
    }
}

void ui_draw_continue_countdown(register WinRecord *r)
{
    float k, l;

    switch (r->f01[1]) {
    case 0:
        r->f01[1]++;
        r->count[0] = 10;
        r->count[1] = 90;
        /* fall through */
    case 1:
        if (g_continue_skip_on) {
            if (r->count[0] < 9) {
                r->count[0] = 9;
                r->count[1] = 90;
            }
        }
        if (g_game_state.f54)
            goto end;
        if (g_game_state.f42)
            return;
        if (r->count[0] <= 0 && r->count[1] <= 0) {
        end:
            r->f01[0] = 4;
            r->f01[1] = 0;
            break;
        }
        if (!r->f4e) {
            if (--r->count[1] < 0) {
                r->count[1] = 90;
                r->count[0]--;
            }
        }
        if (r->count[0] < 7 && (g_pad_buttons[r->side].press & 0x604))
            r->count[1] = 1;
        if (!g_game_state.f42 && !g_game_state.f43) {
            if (r->count[0] <= 9 && !r->f4e) {
                k = 16.0f;
                l = 1.0f;
                sprintf(g_dbg_text_buf, !r->side ? k_fmt_continue_d_a : k_fmt_continue_d_b, r->count[0]);
                ui_draw_text_stub(g_dbg_text_buf, (r->side * 19 + 1) * 16.0f,
                                  ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
            } else {
                k = 16.0f;
                l = 1.0f;
                ui_draw_text_stub(!r->side ? k_txt_continue_a : k_txt_continue_b, (r->side * 19 + 1) * k,
                                  ui_get_text_y_offset() + k, 0, l, l);
            }
        }
        if (entry_try_join(r->side, 0))
            snd_play_side_se(0, 67);
        break;
    }
}

void name_entry_reset_initials(WinRecord *r)
{
    r->name[0] = k_name_entry_letters[0];
    r->name[1] = k_name_entry_letters[42];
    r->name[2] = k_name_entry_letters[42];
    r->name[3] = k_name_entry_letters[43];
}

int rank_find_time_rank(WinRecord *r)
{
    short *q;
    int t, u, i;

    u = r->time[0][0] * 60;
    t = r->time[0][1] + u;
    t *= 60;
    t += r->time[0][2];
    for (i = 0; i < 5; i++) {
        q = g_game_state.time[i];
        u = q[0] * 60;
        u = (q[1] + u) * 60;
        u = u + q[2];
        if (t <= u)
            break;
    }
    return i;
}

void rank_insert_time(WinRecord *r)
{
    int n;
    int i;

    if ((n = rank_find_time_rank(r)) < 5) {
        for (i = 9; i > n; i--) {
            ((RankName *)g_game_state.time_name)[i].c[0] =
                ((RankName *)g_game_state.time_name)[i - 1].c[0];
            ((RankName *)g_game_state.time_name)[i].c[1] =
                ((RankName *)g_game_state.time_name)[i - 1].c[1];
            ((RankName *)g_game_state.time_name)[i].c[2] =
                ((RankName *)g_game_state.time_name)[i - 1].c[2];
            ((RankName *)g_game_state.time_name)[i].c[3] =
                ((RankName *)g_game_state.time_name)[i - 1].c[3];
            g_game_state.time[i][0] = g_game_state.time[i - 1][0];
            g_game_state.time[i][1] = g_game_state.time[i - 1][1];
            g_game_state.time[i][2] = g_game_state.time[i - 1][2];
            g_game_state.time_chara[i] = g_game_state.time_chara[i - 1];
        }
        ((RankName *)g_game_state.time_name)[n].c[0] = r->name[0];
        ((RankName *)g_game_state.time_name)[n].c[1] = r->name[1];
        ((RankName *)g_game_state.time_name)[n].c[2] = r->name[2];
        ((RankName *)g_game_state.time_name)[n].c[3] = r->name[3];
        g_game_state.time[n][0] = r->time[0][0];
        g_game_state.time[n][1] = r->time[0][1];
        g_game_state.time[n][2] = r->time[0][2];
        g_game_state.time_chara[n] = r->f49;
    }
}

int rank_find_score_rank(WinRecord *r)
{
    int i;

    for (i = 0; i < 5; i++) {
        if (g_game_state.score_value[i] < r->score)
            break;
    }
    return i;
}

void rank_insert_score(WinRecord *r)
{
    int n;
    int i;

    if ((n = rank_find_score_rank(r)) < 5) {
        for (i = 9; i > n; i--) {
            g_game_state.score_value[i] = g_game_state.score_value[i - 1];
            ((RankName *)g_game_state.score_name)[i].c[0] =
                ((RankName *)g_game_state.score_name)[i - 1].c[0];
            ((RankName *)g_game_state.score_name)[i].c[1] =
                ((RankName *)g_game_state.score_name)[i - 1].c[1];
            ((RankName *)g_game_state.score_name)[i].c[2] =
                ((RankName *)g_game_state.score_name)[i - 1].c[2];
            ((RankName *)g_game_state.score_name)[i].c[3] =
                ((RankName *)g_game_state.score_name)[i - 1].c[3];
            g_game_state.score_chara[i] = g_game_state.score_chara[i - 1];
        }
        ((RankName *)g_game_state.score_name)[n].c[0] = r->name[0];
        ((RankName *)g_game_state.score_name)[n].c[1] = r->name[1];
        ((RankName *)g_game_state.score_name)[n].c[2] = r->name[2];
        ((RankName *)g_game_state.score_name)[n].c[3] = r->name[3];
        g_game_state.score_value[n] = r->score;
        g_game_state.score_chara[n] = r->f49;
    }
}

int rank_find_win_rank(WinRecord *r)
{
    int i;

    for (i = 0; i < 5; i++) {
        if (!(g_game_state.win[i] > r->streak))
            break;
    }
    return i;
}

void rank_insert_win(WinRecord *r)
{
    int n;
    int i;

    if ((n = rank_find_win_rank(r)) < 5) {
        for (i = 9; i > n; i--) {
            g_game_state.win[i] = g_game_state.win[i - 1];
            ((RankName *)g_game_state.win_name)[i].c[0] =
                ((RankName *)g_game_state.win_name)[i - 1].c[0];
            ((RankName *)g_game_state.win_name)[i].c[1] =
                ((RankName *)g_game_state.win_name)[i - 1].c[1];
            ((RankName *)g_game_state.win_name)[i].c[2] =
                ((RankName *)g_game_state.win_name)[i - 1].c[2];
            ((RankName *)g_game_state.win_name)[i].c[3] =
                ((RankName *)g_game_state.win_name)[i - 1].c[3];
            g_game_state.win_chara[i] = g_game_state.win_chara[i - 1];
        }
        ((RankName *)g_game_state.win_name)[n].c[0] = r->name[0];
        ((RankName *)g_game_state.win_name)[n].c[1] = r->name[1];
        ((RankName *)g_game_state.win_name)[n].c[2] = r->name[2];
        ((RankName *)g_game_state.win_name)[n].c[3] = r->name[3];
        g_game_state.win[n] = r->streak;
        g_game_state.win_chara[n] = r->f49;
    }
}

void name_entry_draw(WinRecord *r)
{
    int i, n;

    sprintf(g_dbg_text_buf, k_fmt_name_entry_s, k_rank_ordinal_names[r->rank[1]]);
    ui_draw_text_stub(g_dbg_text_buf, (r->side * 30 + 1) * 16.0f, ui_get_text_y_offset() + 16.0f, 0, 1.0f,
                      1.0f);
    if (r->f01[1] < 2) {
        n = r->f01[2];
        if (n > 3)
            n = 3;
        for (i = 0; i <= n; i++) {
            if (i != r->f01[2] || (g_tick_counter & 16)) {
                sprintf(g_dbg_text_buf, k_fmt_name_entry_c, r->name[i]);
                ui_draw_text_stub(g_dbg_text_buf, (r->side * 30 + i + 5) * 16.0f,
                                  ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
            }
        }
    } else if (!(g_tick_counter & 8)) {
        for (i = 0; i < 3; i++) {
            sprintf(g_dbg_text_buf, k_fmt_name_entry_c, r->name[i]);
            ui_draw_text_stub(g_dbg_text_buf, (r->side * 30 + i + 5) * 16.0f,
                              ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
        }
    }
}

void name_entry_replace_listed_initials(WinRecord *r)
{
    int i;

    for (i = 0; i <= 20; i++) {
        if (k_name_entry_replacements[i][0][0] == r->name[0] && k_name_entry_replacements[i][0][1] == r->name[1] &&
            k_name_entry_replacements[i][0][2] == r->name[2]) {
            r->name[0] = k_name_entry_replacements[i][1][0];
            r->name[1] = k_name_entry_replacements[i][1][1];
            r->name[2] = k_name_entry_replacements[i][1][2];
            return;
        }
    }
}

int name_entry_is_button_pressed(WinRecord *e)
{
    return ((g_pad_buttons[e->side].press & 0x400) || (g_pad_buttons[e->side].press & 0x200) ||
            (g_pad_buttons[e->side].press & 4))
               ? 1
               : 0;
}

#define PUT(e)                                       \
    ((e)->name[((EntryCursor *)&(e)->f01[0])->pos] = \
         k_name_entry_letters[((EntryCursor *)&(e)->f01[0])->letter])

void name_entry_handle_input(WinRecord *e)
{
    int i;

    switch (e->f01[2]) {
    case 0:
        if (e->buttons & 0x40) {
            snd_play_side_se(e->side, 68);
            if (--e->f01[3] < 0) {
                e->f01[3] = 43;
            }
        } else if (e->buttons & 0x80) {
            snd_play_side_se(e->side, 68);
            if (++e->f01[3] > 43) {
                e->f01[3] = 0;
            }
        }
        PUT(e);
        if (name_entry_is_button_pressed(e) == 0) {
            break;
        }
        snd_play_side_se(e->side, 69);
        if (e->f01[3] == 43) {
            e->timer[0] = 1;
        } else {
            e->f01[2]++;
        }
        break;
    case 1:
    case 2:
        if (e->buttons & 0x40) {
            snd_play_side_se(e->side, 68);
            if (--e->f01[3] < 0) {
                e->f01[3] = 44;
            }
        } else if (e->buttons & 0x80) {
            snd_play_side_se(e->side, 68);
            if (++e->f01[3] > 44) {
                e->f01[3] = 0;
            }
        }
        PUT(e);
        if (name_entry_is_button_pressed(e) == 0) {
            break;
        }
        if (e->f01[3] == 43) {
            e->timer[0] = 1;
            snd_play_side_se(e->side, 69);
        } else if (e->f01[3] == 44) {
            e->f01[2]--;
            for (i = 0; i <= 44; i++) {
                if (e->name[e->f01[2]] == k_name_entry_letters[i]) {
                    e->f01[3] = i;
                }
            }
            snd_play_side_se(e->side, 70);
        } else {
            snd_play_side_se(e->side, 69);
            e->f01[2]++;
            if (e->f01[2] == 3) {
                e->f01[3] = 43;
            }
        }
        break;
    case 3:
        if (e->buttons & 0xC0) {
            snd_play_side_se(e->side, 68);
            if (e->f01[3] == 44) {
                e->f01[3] = 43;
            } else {
                e->f01[3] = 44;
            }
        }
        PUT(e);
        if (name_entry_is_button_pressed(e) == 0) {
            break;
        }
        if (e->f01[3] == 43) {
            e->timer[0] = 1;
            snd_play_side_se(e->side, 69);
        } else if (e->f01[3] == 44) {
            e->f01[2]--;
            for (i = 0; i <= 44; i++) {
                if (e->name[e->f01[2]] == k_name_entry_letters[i]) {
                    e->f01[3] = i;
                }
            }
            snd_play_side_se(e->side, 70);
        }
        break;
    case 4:
        e->timer[0] = 1;
        e->f01[3] = 42;
        e->name[3] = k_name_entry_letters[e->f01[3]];
        break;
    }
}

void name_entry_update(WinRecord *r)
{
    int i;
    int mode = g_game_work.step[0];

    if (mode == 8)
        return;
    if (mode == 9)
        return;
    name_entry_update_pad_repeat(r->side);
    switch (r->f01[1]) {
    case 0:
        r->rank[0] = 0;
        r->rank[1] = r->rank[2] = 5;
        if (r->level >= 9) {
            r->rank[0] |= (r->rank[1] = rank_find_time_rank(r)) < 5 ? 2 : 0;
        }
        r->rank[0] |= (r->rank[2] = rank_find_win_rank(r)) < 5 ? 4 : 0;
        if (r->rank[1] > r->rank[2])
            r->rank[1] = r->rank[2];
        if (r->rank[0] == 0)
            goto end;
        r->f01[1]++;
        r->f01[2] = 0;
        r->f01[3] = 0;
        r->timer[0] = 1800;
        r->timer[1] = 300;
        name_entry_reset_initials(r);
        g_game_work.f139 = 1;
        if (r->rank[0] & 2)
            g_game_work.f138 = 0;
        else
            g_game_work.f138 = 1;
        return;
    case 1:
        if (g_pad_buttons[r->side].cur)
            r->timer[1] = 300;
        name_entry_handle_input(r);
        if (r->timer[0])
            r->timer[0]--;
        if (r->timer[1])
            r->timer[1]--;
        if (r->timer[0] == 0 || r->timer[1] == 0) {
            if (r->f01[2] == 0) {
                for (i = r->f01[2]; i < 3; i++)
                    r->name[i] = k_name_entry_letters[0];
            } else if (r->f01[2] < 3) {
                for (i = r->f01[2]; i < 3; i++)
                    r->name[i] = k_name_entry_letters[42];
            }
            for (i = 0; i < 3; i++) {
                if (r->name[i] == k_name_entry_letters[43] || r->name[i] == k_name_entry_letters[44])
                    r->name[i] = k_name_entry_letters[42];
            }
            name_entry_replace_listed_initials(r);
            r->f01[1]++;
            r->timer[0] = 240;
        }
        name_entry_draw(r);
        return;
    case 2:
        if (--r->timer[0] <= 0)
            r->f01[1]++;
        name_entry_draw(r);
        return;
    case 3:
        if (r->rank[0] & 2)
            rank_insert_time(r);
        if (r->rank[0] & 4)
            rank_insert_win(r);
    end:
        r->f01[0] = 5;
        r->f01[1] = 0;
        r->f01[2] = 0;
        r->f01[3] = 0;
        return;
    }
}

void entry_slot_game_over_countdown(WinRecord *r)
{
    char side;

    if (g_boot_screen_step[0] == 8 || g_boot_screen_step[0] == 9)
        return;
    switch (r->f01[1]) {
    case 0:
        r->f01[1]++;
        r->timer[0] = 180;
        break;
    case 1:
        if (r->timer[0])
            r->timer[0]--;
        if (!r->timer[0] && g_entry_blocked == 0) {
            side = r->side;
            memset(r, 0, sizeof(WinRecord));
            r->side = side;
            r->f01[0] = 0;
        } else {
            ui_draw_text_stub(k_txt_the_end, (r->side * 31 + 1) * 16.0f, ui_get_text_y_offset() + 16.0f, 0,
                              1.0f, 1.0f);
        }
        break;
    }
}

void name_entry_update_pad_repeat(char side)
{
    short *p;

    g_player_win_records[side].buttons = g_pad_buttons[side].press;
    if (g_pad_buttons[side].cur & 0xF0) {
        if (g_player_win_records[side].rep[0] < 15)
            g_player_win_records[side].rep[0]++;
    } else {
        g_player_win_records[side].rep[0] = 0;
    }
    p = g_player_win_records[side].rep;
    if (p[0] >= 15 && (p[1] ^= 1))
        g_player_win_records[side].buttons = g_pad_buttons[side].cur;
}

void entry_start_player(int side, int kind)
{
    WinRecord *r = &g_player_win_records[side];

    r->side = side;
    r->f4c = kind;
    entry_join_player(r);
}

int entry_is_start_pressed(int side)
{
    if (g_keycfg_pad_press[side].press & 8)
        return 1;
    return 0;
}

int entry_count_play(int side, int kind)
{
    g_game_work.f50++;
    g_game_work.f44++;
    return 1;
}

int entry_try_join(int side, int kind)
{
    if (entry_is_start_pressed(side)) {
        if (g_start_both_sides[0]) {
            if (entry_count_play(side, kind)) {
                entry_start_player(0, kind);
                entry_start_player(1, kind);
                return 1;
            }
        } else {
            if (entry_count_play(side, kind)) {
                entry_start_player(side, kind);
                return 1;
            }
        }
    }
    return 0;
}
