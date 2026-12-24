/* @unit 0c0d5bc0-0c0d7108 -macsave=1 -extra=a=400 */
/* Per-player status line over the match: join / challenger texts, continue countdown, ranking checks and name entry. */
#define OWN_g_boot_screen_step
#define OWN_g_game_state
#define OWN_g_game_work
#define OWN_g_pad_buttons
#define OWN_g_pad_state
#define OWN_g_player_win_records
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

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

/* Returns the vertical text offset of the screen mode */
float ui_get_text_y_offset(void)
{
    if (g_tv_mode)
        return 16.0f;
    return 0.0f;
}

/* "Please wait" on one side of the screen */
void ui_draw_please_wait(char side)
{
    if (g_entry_message_off[0] == 0)
        ui_draw_text_stub(k_txt_please_wait, (side * 27 + 1) * 16.0f,
                          ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
}

/* "No challenge" on the side of a player who has not joined */
void ui_draw_no_challenge(char side)
{
    if (!((unsigned char)((signed char)g_game_state.vs_mode) & (side + 1)) &&
        g_entry_message_off[0] == 0)
        ui_draw_text_stub(k_txt_no_challenge, (side * 26 + 1) * 16.0f,
                          ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
}

/* Updates the status line of both players */
void ui_draw_challenger_info(void)
{
    if (g_pl_pose_adjust_off_a == 0) {
        entry_update_slot(&g_player_win_records[0]);
        entry_update_slot(&g_player_win_records[1]);
    }
}

/* Entry slot step 0: draws the start or wait text */
void ui_entry_draw_empty_slot(WinRecord *record)
{
    if (g_game_state.join_locked_b || g_game_state.join_locked)
        ui_draw_please_wait(record->side);
    else
        ui_entry_draw_blinking_start_a(record->side);
}

/* Entry slot step 1: draws the start or wait text */
void ui_entry_draw_waiting_slot(WinRecord *record)
{
    if (g_game_state.join_locked_b || g_game_state.join_locked)
        ui_draw_please_wait(record->side);
    else
        ui_entry_draw_blinking_start_b(record->side);
}

/* Entry slot step 2: draws play time or wins */
void ui_entry_draw_playing_slot(WinRecord *record)
{
    short hours, minutes, seconds;

    if (g_boot_screen_step[0] == PLAY_MATCH) {
        switch ((unsigned char)((signed char)g_game_state.vs_kind)) {
        case SLOT_MASK_P1:
        case SLOT_MASK_P2:
            if ((unsigned char)((signed char)g_game_state.vs_mode) - 1 == record->side) {
                seconds = record->time[0][2] + record->time[1][2];
                minutes = record->time[0][1] + record->time[1][1];
                hours = record->time[0][0] + record->time[1][0];
                if (seconds >= 60) {
                    seconds -= 60;
                    minutes++;
                }
                if (minutes >= 60) {
                    minutes -= 60;
                    hours++;
                }
                sprintf(g_dbg_text_buf, !record->side ? k_fmt_time_d_d_d_a : k_fmt_time_d_d_d_b,
                        hours, minutes, (int)(seconds * 1.66666591f));
                ui_draw_text_stub(g_dbg_text_buf, (record->side * 19 + 1) * 16.0f,
                                  ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
            }
            break;
        case SLOT_MASK_BOTH:
        default:
            if (!g_game_state.challenger)
                break;
            if (g_game_state.challenger == record->side + 1) {
                ui_draw_text_stub(k_txt_challenger, (record->side == 0 ? 1 : 29) * 16.0f,
                                  ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
                break;
            }
            if (!record->streak)
                break;
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
            }
            if (record->streak > 1)
                sprintf(g_dbg_text_buf, !record->side ? k_fmt_d_wins_c : k_fmt_d_wins_d,
                        record->streak);
            else
                sprintf(g_dbg_text_buf, !record->side ? k_fmt_d_win_c : k_fmt_d_win_d,
                        record->streak);
            ui_draw_text_stub(g_dbg_text_buf, (record->side * 19 + 1) * 16.0f,
                              ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
            break;
        }
    }
}

/* Entry slot step 3: draws the wait text */
void ui_entry_draw_continue_slot(WinRecord *record)
{
    if (g_game_state.join_locked_b || g_game_state.join_locked)
        ui_draw_please_wait(record->side);
}

/* Unused copy of the entry slot wait text (first) */
void ui_entry_draw_wait_unused_a(WinRecord *record)
{
    if (g_game_state.join_locked_b || g_game_state.join_locked)
        ui_draw_please_wait(record->side);
}

/* Unused copy of the entry slot wait text (second) */
void ui_entry_draw_wait_unused_b(WinRecord *record)
{
    if (g_game_state.join_locked_b || g_game_state.join_locked)
        ui_draw_please_wait(record->side);
}

/* Tests if a side cannot join because the other side plays */
int entry_is_challenge_blocked(WinRecord *record)
{
    if (g_challenge_blocked_off == 0) {
        if (((unsigned char)((signed char)g_game_state.vs_mode) |
             (unsigned char)((signed char)g_game_state.vs_kind)) &
            (1 << (1 - record->side)))
            return 1;
    }
    return 0;
}

/* Runs the step of an entry slot and draws its text */
void entry_update_slot(WinRecord *record)
{
    if (entry_is_challenge_blocked(record)) {
        if (g_game_work.step[0] < PLAY_ENDING)
            ui_draw_no_challenge(record->side);
        return;
    }
    if (g_entry_update_off)
        return;
    switch (record->step[0]) {
    case ENTRY_BEGIN:
        entry_slot_begin_wait(record);
        if (g_game_work.step[0] < PLAY_ENDING)
            if (g_entry_slot_flags[7] == 0)
                ui_entry_draw_empty_slot(record);
        break;
    case ENTRY_WAIT_START:
        entry_slot_wait_start(record);
        if (g_game_work.step[0] < PLAY_ENDING)
            if (g_entry_slot_flags[7] == 0)
                ui_entry_draw_waiting_slot(record);
        break;
    case ENTRY_PLAYING:
        entry_slot_check_leave(record);
        if (g_game_work.step[0] < PLAY_ENDING)
            if (g_entry_slot_flags[7] == 0)
                ui_entry_draw_playing_slot(record);
        break;
    case ENTRY_CONTINUE:
        ui_draw_continue_countdown(record);
        if (g_game_work.step[0] < PLAY_ENDING)
            if (g_entry_slot_flags[7] == 0)
                ui_entry_draw_continue_slot(record);
        break;
    case ENTRY_NAME:
        name_entry_update(record);
        break;
    case ENTRY_GAME_OVER:
        entry_slot_game_over_countdown(record);
        break;
    }
}

/* Entry slot step 0: goes to the wait for start */
int entry_slot_begin_wait(WinRecord *record)
{
    record->step[0] = ENTRY_WAIT_START;
}

/* Draws an entry message of a side */
void ui_entry_draw_message(char side, int message)
{
    ui_draw_text_stub(
        k_entry_messages[side * 4 + message].text, k_entry_messages[side * 4 + message].x,
        k_entry_messages[side * 4 + message].y + ui_get_text_y_offset(), 0, 0.75f, 1.0f);
}

/* Draws the blinking start text of an empty slot */
void ui_entry_draw_blinking_start_a(char side)
{
    if (!g_game_state.join_locked && !g_game_state.join_locked_b && (g_tick_counter & 16))
        ui_entry_draw_message(side, 0);
}

/* Puts a player into the game and resets the win record */
void entry_join_player(WinRecord *record)
{
    char side;

    if (g_game_state.join_locked == 0) {
        g_game_state.vs_mode |= record->side + 1;
        if (record->continued == 0)
            record->continued += record->step[0] == ENTRY_CONTINUE ? 1 : 0;
        if (record->continued == 0) {
            side = record->side;
            memset(record, 0, sizeof(WinRecord));
            record->side = side;
        } else {
            if ((unsigned char)((signed char)g_game_state.vs_kind) != SLOT_MASK_BOTH)
                record->rejoined = 1;
            record->streak = 0;
            pl_gauge_adjust_by_table(record->continued);
            record->cursor[0] = record->cursor[1] = record->cursor[2] = record->cursor[3] = 0;
        }
        record->step[0] = ENTRY_PLAYING;
    }
}

/* Entry slot step 1: waits for the start button */
void entry_slot_wait_start(WinRecord *record)
{
    if (g_entry_blocked == 0 && entry_try_join(record->side, 0))
        snd_play_side_se(0, SE_JOIN);
}

/* Draws the blinking start text of a waiting slot */
void ui_entry_draw_blinking_start_b(char side)
{
    if ((g_tick_counter & 16))
        if (g_game_state.join_locked == 0)
            if (g_game_state.join_locked_b == 0)
                ui_entry_draw_message(side, 0);
}

int ui_winner_start_held(WinRecord *record)
{
    if (g_winner_start_off == 0) {
        switch (record->side) {
        case 0:
            if (g_pad_state[0].held & BTN_START)
                return 1;
            break;
        default:
            if (g_pad_state[1].held & BTN_START)
                return 1;
            break;
        }
    }
    return 0;
}

/* Entry slot step 2: goes to continue or name entry when the player is out */
void entry_slot_check_leave(WinRecord *record)
{
    if (!(g_select_player_mode & (record->side + 1))) {
        record->step[0] = (g_game_work.step[0] >= PLAY_ENDING || g_game_work.continue_on == 0)
                              ? ENTRY_NAME
                              : ENTRY_CONTINUE;
        record->step[1] = 0;
        record->step[2] = 0;
        record->step[3] = 0;
    }
}

/* Continue countdown from 10; A, X or Y skips a second and START rejoins */
void ui_draw_continue_countdown(register WinRecord *record)
{
    float k, scale;

    switch (record->step[1]) {
    case 0:
        record->step[1]++;
        record->count[0] = 10;
        record->count[1] = 90;
        /* fall through */
    case 1:
        if (g_continue_skip_on) {
            if (record->count[0] < 9) {
                record->count[0] = 9;
                record->count[1] = 90;
            }
        }
        if (g_game_state.f54)
            goto end;
        if (g_game_state.join_locked)
            return;
        if (record->count[0] <= 0 && record->count[1] <= 0) {
        end:
            record->step[0] = ENTRY_NAME;
            record->step[1] = 0;
            break;
        }
        if (!record->lost) {
            if (--record->count[1] < 0) {
                record->count[1] = 90;
                record->count[0]--;
            }
        }
        if (record->count[0] < 7 && (g_pad_buttons[record->side].press & BTN_AXY))
            record->count[1] = 1;
        if (!g_game_state.join_locked && !g_game_state.join_locked_b) {
            if (record->count[0] <= 9 && !record->lost) {
                k = 16.0f;
                scale = 1.0f;
                sprintf(g_dbg_text_buf, !record->side ? k_fmt_continue_d_a : k_fmt_continue_d_b,
                        record->count[0]);
                ui_draw_text_stub(g_dbg_text_buf, (record->side * 19 + 1) * 16.0f,
                                  ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
            } else {
                k = 16.0f;
                scale = 1.0f;
                ui_draw_text_stub(!record->side ? k_txt_continue_a : k_txt_continue_b,
                                  (record->side * 19 + 1) * k, ui_get_text_y_offset() + k, 0, scale,
                                  scale);
            }
        }
        if (entry_try_join(record->side, 0))
            snd_play_side_se(0, SE_JOIN);
        break;
    }
}

/* Sets the default initials */
void name_entry_reset_initials(WinRecord *record)
{
    record->name[0] = k_name_entry_letters[0];
    record->name[1] = k_name_entry_letters[NAME_LETTER_SPACE];
    record->name[2] = k_name_entry_letters[NAME_LETTER_SPACE];
    record->name[3] = k_name_entry_letters[NAME_LETTER_END];
}

/* Rank of a clear time in the time table */
int rank_find_time_rank(WinRecord *record)
{
    short *ranked;
    int time, total, i;

    total = record->time[0][0] * 60;
    time = record->time[0][1] + total;
    time *= 60;
    time += record->time[0][2];
    for (i = 0; i < 5; i++) {
        ranked = g_game_state.time[i];
        total = ranked[0] * 60;
        total = (ranked[1] + total) * 60;
        total = total + ranked[2];
        if (time <= total)
            break;
    }
    return i;
}

/* Inserts a play time into the time ranking */
void rank_insert_time(WinRecord *record)
{
    int rank;
    int i;

    if ((rank = rank_find_time_rank(record)) < 5) {
        for (i = 9; i > rank; i--) {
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
        ((RankName *)g_game_state.time_name)[rank].c[0] = record->name[0];
        ((RankName *)g_game_state.time_name)[rank].c[1] = record->name[1];
        ((RankName *)g_game_state.time_name)[rank].c[2] = record->name[2];
        ((RankName *)g_game_state.time_name)[rank].c[3] = record->name[3];
        g_game_state.time[rank][0] = record->time[0][0];
        g_game_state.time[rank][1] = record->time[0][1];
        g_game_state.time[rank][2] = record->time[0][2];
        g_game_state.time_chara[rank] = record->last_chara;
    }
}

/* Finds the rank of a score */
int rank_find_score_rank(WinRecord *record)
{
    int i;

    for (i = 0; i < 5; i++) {
        if (g_game_state.score_value[i] < record->score)
            break;
    }
    return i;
}

/* Inserts a score into the score ranking */
void rank_insert_score(WinRecord *record)
{
    int rank;
    int i;

    if ((rank = rank_find_score_rank(record)) < 5) {
        for (i = 9; i > rank; i--) {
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
        ((RankName *)g_game_state.score_name)[rank].c[0] = record->name[0];
        ((RankName *)g_game_state.score_name)[rank].c[1] = record->name[1];
        ((RankName *)g_game_state.score_name)[rank].c[2] = record->name[2];
        ((RankName *)g_game_state.score_name)[rank].c[3] = record->name[3];
        g_game_state.score_value[rank] = record->score;
        g_game_state.score_chara[rank] = record->last_chara;
    }
}

/* Finds the rank of a number of wins */
int rank_find_win_rank(WinRecord *record)
{
    int i;

    for (i = 0; i < 5; i++) {
        if (!(g_game_state.win[i] > record->streak))
            break;
    }
    return i;
}

/* Inserts a number of wins into the versus ranking */
void rank_insert_win(WinRecord *record)
{
    int rank;
    int i;

    if ((rank = rank_find_win_rank(record)) < 5) {
        for (i = 9; i > rank; i--) {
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
        ((RankName *)g_game_state.win_name)[rank].c[0] = record->name[0];
        ((RankName *)g_game_state.win_name)[rank].c[1] = record->name[1];
        ((RankName *)g_game_state.win_name)[rank].c[2] = record->name[2];
        ((RankName *)g_game_state.win_name)[rank].c[3] = record->name[3];
        g_game_state.win[rank] = record->streak;
        g_game_state.win_chara[rank] = record->last_chara;
    }
}

/* Draws the rank and the initials */
void name_entry_draw(WinRecord *record)
{
    int i, letters;

    sprintf(g_dbg_text_buf, k_fmt_name_entry_s, k_rank_ordinal_names[record->rank[1]]);
    ui_draw_text_stub(g_dbg_text_buf, (record->side * 30 + 1) * 16.0f,
                      ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
    if (record->step[1] < 2) {
        letters = record->step[2];
        if (letters > 3)
            letters = 3;
        for (i = 0; i <= letters; i++) {
            if (i != record->step[2] || (g_tick_counter & 16)) {
                sprintf(g_dbg_text_buf, k_fmt_name_entry_c, record->name[i]);
                ui_draw_text_stub(g_dbg_text_buf, (record->side * 30 + i + 5) * 16.0f,
                                  ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
            }
        }
    } else if (!(g_tick_counter & 8)) {
        for (i = 0; i < 3; i++) {
            sprintf(g_dbg_text_buf, k_fmt_name_entry_c, record->name[i]);
            ui_draw_text_stub(g_dbg_text_buf, (record->side * 30 + i + 5) * 16.0f,
                              ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
        }
    }
}

/* Replaces initials that are in a table */
void name_entry_replace_listed_initials(WinRecord *record)
{
    int i;

    for (i = 0; i <= 20; i++) {
        if (k_name_entry_replacements[i][0][0] == record->name[0] &&
            k_name_entry_replacements[i][0][1] == record->name[1] &&
            k_name_entry_replacements[i][0][2] == record->name[2]) {
            record->name[0] = k_name_entry_replacements[i][1][0];
            record->name[1] = k_name_entry_replacements[i][1][1];
            record->name[2] = k_name_entry_replacements[i][1][2];
            return;
        }
    }
}

/* Tests the confirm buttons of the name entry */
int name_entry_is_button_pressed(WinRecord *record)
{
    return ((g_pad_buttons[record->side].press & BTN_X) ||
            (g_pad_buttons[record->side].press & BTN_Y) ||
            (g_pad_buttons[record->side].press & BTN_A))
               ? 1
               : 0;
}

#define PUT(e)                                        \
    ((e)->name[((EntryCursor *)&(e)->step[0])->pos] = \
         k_name_entry_letters[((EntryCursor *)&(e)->step[0])->letter])

/* Changes letters and moves between the initials */
void name_entry_handle_input(WinRecord *record)
{
    int i;

    switch (record->step[2]) {
    case 0:
        if (record->buttons & BTN_LEFT) {
            snd_play_side_se(record->side, SE_NAME_MOVE);
            if (--record->step[3] < 0) {
                record->step[3] = NAME_LETTER_END;
            }
        } else if (record->buttons & BTN_RIGHT) {
            snd_play_side_se(record->side, SE_NAME_MOVE);
            if (++record->step[3] > NAME_LETTER_END) {
                record->step[3] = 0;
            }
        }
        PUT(record);
        if (name_entry_is_button_pressed(record) == 0) {
            break;
        }
        snd_play_side_se(record->side, SE_NAME_DECIDE);
        if (record->step[3] == NAME_LETTER_END) {
            record->timer[0] = 1;
        } else {
            record->step[2]++;
        }
        break;
    case 1:
    case 2:
        if (record->buttons & BTN_LEFT) {
            snd_play_side_se(record->side, SE_NAME_MOVE);
            if (--record->step[3] < 0) {
                record->step[3] = NAME_LETTER_BACK;
            }
        } else if (record->buttons & BTN_RIGHT) {
            snd_play_side_se(record->side, SE_NAME_MOVE);
            if (++record->step[3] > NAME_LETTER_BACK) {
                record->step[3] = 0;
            }
        }
        PUT(record);
        if (name_entry_is_button_pressed(record) == 0) {
            break;
        }
        if (record->step[3] == NAME_LETTER_END) {
            record->timer[0] = 1;
            snd_play_side_se(record->side, SE_NAME_DECIDE);
        } else if (record->step[3] == NAME_LETTER_BACK) {
            record->step[2]--;
            for (i = 0; i <= NAME_LETTER_BACK; i++) {
                if (record->name[record->step[2]] == k_name_entry_letters[i]) {
                    record->step[3] = i;
                }
            }
            snd_play_side_se(record->side, SE_NAME_BACK);
        } else {
            snd_play_side_se(record->side, SE_NAME_DECIDE);
            record->step[2]++;
            if (record->step[2] == 3) {
                record->step[3] = NAME_LETTER_END;
            }
        }
        break;
    case 3:
        if (record->buttons & BTN_LEFT_RIGHT) {
            snd_play_side_se(record->side, SE_NAME_MOVE);
            if (record->step[3] == NAME_LETTER_BACK) {
                record->step[3] = NAME_LETTER_END;
            } else {
                record->step[3] = NAME_LETTER_BACK;
            }
        }
        PUT(record);
        if (name_entry_is_button_pressed(record) == 0) {
            break;
        }
        if (record->step[3] == NAME_LETTER_END) {
            record->timer[0] = 1;
            snd_play_side_se(record->side, SE_NAME_DECIDE);
        } else if (record->step[3] == NAME_LETTER_BACK) {
            record->step[2]--;
            for (i = 0; i <= NAME_LETTER_BACK; i++) {
                if (record->name[record->step[2]] == k_name_entry_letters[i]) {
                    record->step[3] = i;
                }
            }
            snd_play_side_se(record->side, SE_NAME_BACK);
        }
        break;
    case 4:
        record->timer[0] = 1;
        record->step[3] = NAME_LETTER_SPACE;
        record->name[3] = k_name_entry_letters[record->step[3]];
        break;
    }
}

/* Entry slot step 4: rank check, name entry and ranking insert */
void name_entry_update(WinRecord *record)
{
    int i;
    int mode = g_game_work.step[0];

    if (mode == PLAY_ENDING)
        return;
    if (mode == PLAY_ENDING_SCENE)
        return;
    name_entry_update_pad_repeat(record->side);
    switch (record->step[1]) {
    case 0:
        record->rank[0] = 0;
        record->rank[1] = record->rank[2] = 5;
        if (record->level >= 9) {
            record->rank[0] |= (record->rank[1] = rank_find_time_rank(record)) < 5 ? 2 : 0;
        }
        record->rank[0] |= (record->rank[2] = rank_find_win_rank(record)) < 5 ? 4 : 0;
        if (record->rank[1] > record->rank[2])
            record->rank[1] = record->rank[2];
        if (record->rank[0] == 0)
            goto end;
        record->step[1]++;
        record->step[2] = 0;
        record->step[3] = 0;
        record->timer[0] = 1800;
        record->timer[1] = 300;
        name_entry_reset_initials(record);
        g_game_work.name_entered = 1;
        if (record->rank[0] & 2)
            g_game_work.ranking_shown = 0;
        else
            g_game_work.ranking_shown = 1;
        return;
    case 1:
        if (g_pad_buttons[record->side].cur)
            record->timer[1] = 300;
        name_entry_handle_input(record);
        if (record->timer[0])
            record->timer[0]--;
        if (record->timer[1])
            record->timer[1]--;
        if (record->timer[0] == 0 || record->timer[1] == 0) {
            if (record->step[2] == 0) {
                for (i = record->step[2]; i < 3; i++)
                    record->name[i] = k_name_entry_letters[0];
            } else if (record->step[2] < 3) {
                for (i = record->step[2]; i < 3; i++)
                    record->name[i] = k_name_entry_letters[NAME_LETTER_SPACE];
            }
            for (i = 0; i < 3; i++) {
                if (record->name[i] == k_name_entry_letters[NAME_LETTER_END] ||
                    record->name[i] == k_name_entry_letters[44])
                    record->name[i] = k_name_entry_letters[NAME_LETTER_SPACE];
            }
            name_entry_replace_listed_initials(record);
            record->step[1]++;
            record->timer[0] = 240;
        }
        name_entry_draw(record);
        return;
    case 2:
        if (--record->timer[0] <= 0)
            record->step[1]++;
        name_entry_draw(record);
        return;
    case 3:
        if (record->rank[0] & 2)
            rank_insert_time(record);
        if (record->rank[0] & 4)
            rank_insert_win(record);
    end:
        record->step[0] = ENTRY_GAME_OVER;
        record->step[1] = 0;
        record->step[2] = 0;
        record->step[3] = 0;
        return;
    }
}

/* Entry slot step 5: shows game over, then clears the slot */
void entry_slot_game_over_countdown(WinRecord *record)
{
    char side;

    if (g_boot_screen_step[0] == PLAY_ENDING || g_boot_screen_step[0] == PLAY_ENDING_SCENE)
        return;
    switch (record->step[1]) {
    case 0:
        record->step[1]++;
        record->timer[0] = 180;
        break;
    case 1:
        if (record->timer[0])
            record->timer[0]--;
        if (!record->timer[0] && g_entry_blocked == 0) {
            side = record->side;
            memset(record, 0, sizeof(WinRecord));
            record->side = side;
            record->step[0] = ENTRY_BEGIN;
        } else {
            ui_draw_text_stub(k_txt_the_end, (record->side * 31 + 1) * 16.0f,
                              ui_get_text_y_offset() + 16.0f, 0, 1.0f, 1.0f);
        }
        break;
    }
}

/* Repeats a held direction during the name entry */
void name_entry_update_pad_repeat(char side)
{
    short *repeat;

    g_player_win_records[side].buttons = g_pad_buttons[side].press;
    if (g_pad_buttons[side].cur & BTN_DIRS) {
        if (g_player_win_records[side].rep[0] < 15)
            g_player_win_records[side].rep[0]++;
    } else {
        g_player_win_records[side].rep[0] = 0;
    }
    repeat = g_player_win_records[side].rep;
    if (repeat[0] >= 15 && (repeat[1] ^= 1))
        g_player_win_records[side].buttons = g_pad_buttons[side].cur;
}

/* Sets the side and kind of a win record and joins the player */
void entry_start_player(int side, int kind)
{
    WinRecord *record = &g_player_win_records[side];

    record->side = side;
    record->continued = kind;
    entry_join_player(record);
}

/* Tests the start button of a side */
int entry_is_start_pressed(int side)
{
    if (g_keycfg_pad_press[side].press & BTN_START)
        return 1;
    return 0;
}

/* Counts a started play and always allows it */
int entry_count_play(int side, int kind)
{
    g_game_work.f50++;
    g_game_work.f44++;
    return 1;
}

/* Joins a side, or both sides, when start is pressed */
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
