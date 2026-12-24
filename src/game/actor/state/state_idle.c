/* @unit 0c09303c-0c093998 -extra=a=400 -macsave=1 */
/* Frame update of a fighter, and the state idle. */
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct FighterView FighterView;
struct FighterView {
    char p0000[0x1];
    signed char visible;
    char p0002[0x1];
    signed char slot;
    signed char chara;
    char p0005[0x3];
    signed char state;
    signed char ctrl;
    signed char step;
    signed char step2;
    char p000c[0x14];
    Vec3 pos;
    int rot_x;
    int yaw;
    int rot_z;
    Vec3 vel;
    Vec3 acc;
    char p0050[0x9C];
    short timer;
    char p00ee[0x17];
    signed char f105;
    signed char f106;
    signed char f107;
    signed char hit_count;
    char p0109[0x2];
    signed char hitstop;
    char p010c[0x1CD];
    signed char special_flag;
    char p02da[0x2];
    unsigned int held;
    char p02e0[0x4];
    int pressed;
    char p02e8[0x6E23];
    signed char effect_flag_b;
    signed char effect_flag_c;
    char p710d[0x7F];
    int key_data;
    int key_data_prev;
    int key_data_older;
    char p7198[0x6];
    short motion_frame;
    char p71a0[0x4];
    signed char motion_bank;
    signed char motion_id;
    signed char key_frames_left;
    signed char key_length;
    signed char motion_dirty_a;
    signed char motion_dirty_b;
    char p71aa[0xB];
    signed char sfx_motion_bank;
    signed char sfx_motion_id;
    char p71b7[0x1];
    short sfx_motion_frame;
    signed char state_id;
    char p71bb[0x1];
    signed char ground_mode;
    char p71bd[0xF];
    int held_obj;
    char p71d0[0x20];
    signed char input_lock;
    signed char power_form;
    char p71f2[0x2];
    short power_gauge;
    char p71f6[0x2];
    int buttons_buffered;
    int buttons_buffered_prev;
    char p7200[0xC];
    short throw_protect_timer;
    char p720e[0x6];
    signed char stun_meter;
    unsigned char stun_refill_timer;
    char p7216[0x10];
    signed char status_effect;
    char p7227[0x1];
    short status_timer;
    char p722a[0x6];
    signed char stones;
    char p7231[0x5];
    signed char held_kind;
    char p7237[0x7];
    signed char input_buffer[3];
    signed char f7241;
    char p7242[0x22];
    Vec3 prev_pos;
    char p7270[0x2C];
    float hang_y;
    short f72a0;
    short f72a2;
    char p72a4[0xC];
    signed char sfx_off;
    char p72b1[0x1F];
};
extern void pl_start_motion(FighterView *f, char group, int id);
extern void (*g_pl_state_update_tbl[])(FighterView *f);
extern char pl_step_extra_pushback(FighterView *f);
extern char pl_can_start_state33(FighterView *f);
typedef struct {
    signed char v[1];
} VibByte;
typedef struct {
    unsigned char power, freq, time, mode, inc;
} VibTest;
typedef struct {
    char p0[8];
    int held;
    char p0c[0x2C - 0x0C];
    int trig;
} PadPair;
typedef struct {
    char p0[0x27];
    signed char round_result[1];
    char p28[0x50 - 0x28];
    int frame;
    char p54[0x166 - 0x54];
    signed char freeze_mask;
    char p167[0x172 - 0x167];
    signed char f172;
} GameStateView;
typedef struct {
    unsigned char unit, flag, power, freq, inc;
} VibParam;
extern VibByte k_vib_byte_default;
extern VibTest g_vib_test;
extern void (*g_pl_char_frame_hook_tbl[])(FighterView *f);
extern int pdVibStart(int port, void *p, int n);
extern int pdVibSetStopTime(int port, void *a, void *b, int n);
extern int pdVibMxStop(int port);
extern void obj_clear_slot_contact(int id);
extern void obj_collect_slot_contacts(Fighter *);
extern char pl_check_item_pickup(FighterView *f);
extern char pl_is_below_wall_kind9(FighterView *f);
extern void pl_hitreact_update(FighterView *f);
extern void pl_apply_part_changes_by_motion(FighterView *f, void *tbl);
static void pl_idle_frame_init(FighterView *f);
static void pl_idle_frame_update(FighterView *f);
void pl_update_state(FighterView *f);

/* Debug screen that edits and starts a vibration */
void dbg_vibration_test_screen(void)
{
    VibParam param;
    signed char vib_byte[1];
    signed char stop_time;
    signed char *stop_time_ptr;

    *(VibByte *)vib_byte = k_vib_byte_default;
    stop_time = k_vib_menu_marks[0];
    stop_time_ptr = &stop_time;
    dbg_set_cursor_cell(20, 20);
    dbg_printf(k_fmt_power_x, g_vib_test.power);
    dbg_set_cursor_cell(20, 21);
    dbg_printf(k_fmt_freq_x, g_vib_test.freq);
    dbg_set_cursor_cell(20, 22);
    dbg_printf(k_fmt_time_d, g_vib_test.time);
    dbg_set_cursor_cell(20, 23);
    dbg_printf(k_fmt_inc_d, g_vib_test.inc);
    switch (g_vib_test.mode) {
    case 0:
        dbg_set_cursor_cell(20, 24);
        dbg_printf(k_txt_continuous);
        break;
    case 1:
        dbg_set_cursor_cell(20, 24);
        dbg_printf(k_txt_exhalation);
        break;
    case 2:
        dbg_set_cursor_cell(20, 24);
        dbg_printf(k_txt_convergence);
        break;
    }
    if ((*(PadPair *)g_pad_buttons).trig & BTN_UP)
        g_vib_test.power++;
    if ((*(PadPair *)g_pad_buttons).trig & BTN_DOWN)
        g_vib_test.power--;
    if ((*(PadPair *)g_pad_buttons).trig & BTN_LEFT)
        g_vib_test.freq++;
    if ((*(PadPair *)g_pad_buttons).trig & BTN_RIGHT)
        g_vib_test.freq--;
    if ((*(PadPair *)g_pad_buttons).trig & BTN_L)
        g_vib_test.time++;
    if ((*(PadPair *)g_pad_buttons).trig & BTN_R)
        g_vib_test.time--;
    if ((*(PadPair *)g_pad_buttons).held & BTN_UP)
        g_vib_test.inc++;
    if ((*(PadPair *)g_pad_buttons).held & BTN_DOWN)
        g_vib_test.inc--;
    if ((*(PadPair *)g_pad_buttons).trig & BTN_B) {
        unsigned char *mode = &g_vib_test.mode;

        (*mode)++;
        if (*mode > 2)
            g_vib_test.mode = 0;
    }
    if ((*(PadPair *)g_pad_buttons).trig & BTN_X) {
        param.unit = 1;
        switch (g_vib_test.mode) {
        case 0:
            param.flag = 1;
            break;
        case 1:
            param.flag = 8;
            break;
        case 2:
            param.flag = 0x80;
            break;
        }
        param.power = g_vib_test.power;
        param.freq = g_vib_test.freq;
        param.inc = g_vib_test.inc;
        *stop_time_ptr = g_vib_test.time;
        switch (pdVibStart(2, &param, 1)) {
        case -2:
            break;
        case -1:
            break;
        case 0:
            break;
        }
    }
    if ((*(PadPair *)g_pad_buttons).trig & BTN_Y) {
        *stop_time_ptr = g_vib_test.time;
        switch (pdVibSetStopTime(2, vib_byte, stop_time_ptr, 1)) {
        case -2:
            break;
        case -1:
            break;
        case 0:
            break;
        }
    }
    if ((*(PadPair *)g_pad_buttons).trig & BTN_A) {
        switch (pdVibMxStop(2)) {
        case -2:
            break;
        case -1:
            break;
        case 0:
            break;
        }
    }
}

/* Frame update of a fighter: the first frame sets it up. */
void pl_update_frame(FighterView *fighter)
{
    switch (fighter->state) {
    case 0:
        pl_idle_frame_init(fighter);
        break;
    case 1:
        pl_idle_frame_update(fighter);
        break;
    }
}

/* First frame: idle with full stun meter. */
static void pl_idle_frame_init(FighterView *fighter)
{
    fighter->state++;
    fighter->state_id = PL_STATE_IDLE;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_BASIC, MOT_IDLE);
    fighter->key_data_older = fighter->key_data;
    fighter->key_data_prev = fighter->key_data;
    fighter->stun_meter = k_pl_stun_limit_by_char[fighter->chara];
    pl_change_state((Fighter *)fighter, PL_STATE_IDLE, 0);
}

/* One frame of a fighter. In this order: the object in reach; pickups, where the third stone starts the change to
   the power form; stun and status timers with the colour of the status; the power gauge, which runs out a point a
   frame; the switches that turn hits off for some frames; the hook of the character. Then `ctrl` says who decides:
   the own state, a hit, a throw as thrower or as victim. At the end it sets hands and face and keeps buttons and
   motion for the next frame. */
static void pl_idle_frame_update(FighterView *fighter)
{
    GameStateView *game = ((GameStateView *)&g_game_state);
    int (*is_active)(void);

    obj_clear_slot_contact(fighter->slot);
    if ((fighter->ctrl == PL_CTRL_SELF && k_pl_state_idle_attrs[fighter->state_id][0]) ||
        fighter->ctrl == PL_CTRL_HIT ||
        (fighter->state_id == PL_STATE_GET_UP && fighter->step == 1)) {
        if (!pl_get_held_item_class((Fighter *)fighter))
            obj_collect_slot_contacts((Fighter *)fighter);
    }
    if (fighter->ctrl == PL_CTRL_SELF && game_is_battle_active()) {
        if (pl_check_item_pickup(fighter) == 1 ||
            (!fighter->power_form && fighter->state_id != PL_STATE_POWER_CHANGE &&
             fighter->stones >= 3)) {
            if (fighter->stones < 3) {
                snd_play_side_se(fighter->slot, SE_STONE_PICKUP);
                item_spawn_pickup_popup((GameObject *)fighter, 0);
            }
            if (!fighter->power_form && fighter->stones >= 3) {
                pl_change_state((Fighter *)fighter, PL_STATE_POWER_CHANGE, 0);
                return;
            }
        }
    }
    if (!game->freeze_mask) {
        if (fighter->throw_protect_timer)
            fighter->throw_protect_timer--;
        if (fighter->stun_refill_timer) {
            if (--fighter->stun_refill_timer == 0)
                fighter->stun_meter = k_pl_stun_limit_by_char[fighter->chara];
        }
    }
    if (fighter->status_timer || fighter->status_effect || game_should_end_effects()) {
        switch (fighter->status_effect) {
        case STATUS_MAGENTA:
            pl_set_tint_magenta((Fighter *)fighter);
            pl_mash_reduce_counter((Fighter *)fighter, (unsigned char *)&fighter->input_buffer[2]);
            if (fighter->input_buffer[2] == 0 && fighter->status_timer > 0) {
                fighter->input_buffer[2] = 20;
                if ((fighter->status_timer -= 30) <= 0)
                    fighter->status_timer = 0;
            }
            break;
        case STATUS_ORANGE:
            pl_set_tint_orange((Fighter *)fighter);
            break;
        case STATUS_CYCLE:
            pl_set_tint_cycle((Fighter *)fighter);
            break;
        case STATUS_CYAN:
            pl_set_tint_cyan((Fighter *)fighter);
            break;
        }
        if (--fighter->status_timer <= 0) {
            fighter->status_effect = 0;
            fighter->status_timer = 0;
            pl_clear_tint_flag((Fighter *)fighter);
        }
    } else {
        pl_clear_tint_flag((Fighter *)fighter);
    }
    is_active = game_is_battle_active;
    if (fighter->power_form) {
        if (is_active()) {
            if (fighter->power_form && fighter->power_gauge <= 0 && !fighter->ctrl &&
                fighter->state_id != PL_STATE_ATTACK && fighter->state_id != PL_STATE_SPECIAL &&
                fighter->state_id != PL_STATE_POWER_CHANGE && !game->round_result[0]) {
                pl_change_state((Fighter *)fighter, PL_STATE_POWER_CHANGE, 0);
                return;
            }
            if (fighter->power_gauge) {
                if (!g_pl_effect_timer_frozen)
                    fighter->power_gauge--;
                if (fighter->visible && !game->f172 && is_active() && !(game->frame & 7))
                    fx_spawn_joint_glitter(fighter->slot);
            }
        }
    } else if (fighter->stones >= 2 && fighter->visible && !game->f172 && is_active() &&
               !(game->frame & 7)) {
        fx_spawn_joint_glitter(fighter->slot);
    }
    pl_update_camera_side_flag((Fighter *)fighter);
    fighter->prev_pos = fighter->pos;
    if (fighter->f105)
        fighter->f105 = fighter->f105 - 1;
    if (fighter->f106)
        fighter->f106 = fighter->f106 - 1;
    if (fighter->f107)
        fighter->f107 = fighter->f107 - 1;
    if (fighter->f7241)
        fighter->f7241 = fighter->f7241 - 1;
    fighter->special_flag = PUSH_NORMAL;
    if (fighter->ground_mode == GROUND_AIR && !fighter->hang_y && pl_is_below_wall_kind9(fighter)) {
        fighter->hang_y = fighter->pos.y;
        fighter->f72a0 = fighter->pos.x;
        fighter->f72a2 = fighter->pos.z;
    }
    g_pl_char_frame_hook_tbl[fighter->chara](fighter);
    switch (fighter->ctrl) {
    case PL_CTRL_SELF:
        pl_update_state(fighter);
        break;
    case PL_CTRL_HIT:
        pl_hitreact_update(fighter);
        break;
    case PL_CTRL_THROWING:
        pl_state_dispatch_720a((Fighter *)fighter);
        break;
    case PL_CTRL_THROWN:
        pl_state29_update((Fighter *)fighter);
        break;
    }
    pl_apply_part_changes_by_motion(fighter, g_pl_char_param_ptr_tbl[fighter->chara]);
    pl_update_hand_face_by_motion((Fighter *)fighter);
    fighter->buttons_buffered_prev = fighter->buttons_buffered;
    fighter->buttons_buffered = fighter->pressed;
    fighter->held_obj = 0;
    pl_update_pos_delta((Fighter *)fighter);
    if (fighter->motion_bank == fighter->sfx_motion_bank &&
        fighter->motion_id == fighter->sfx_motion_id &&
        fighter->motion_frame == fighter->sfx_motion_frame)
        fighter->sfx_off = 1;
    else
        fighter->sfx_off = 0;
    fighter->sfx_motion_bank = fighter->motion_bank;
    fighter->sfx_motion_id = fighter->motion_id;
    fighter->sfx_motion_frame = fighter->motion_frame;
}

/* Runs hit stop and the state handler of a fighter */
void pl_update_state(FighterView *fighter)
{
    if (fighter->input_lock && !fighter->hitstop) {
        fighter->input_lock--;
    }
    if (fighter->state_id != PL_STATE_ATTACK && fighter->state_id != PL_STATE_SPECIAL) {
        if (pl_tick_hitstop((GameObject *)fighter)) {
            return;
        }
    }
    if (fighter->power_form && fighter->state_id != PL_STATE_SPECIAL && game_is_battle_active() &&
        pl_step_extra_pushback(fighter)) {
        if (fighter->state_id == PL_STATE_HANG) {
            fighter->pos.y += 2.0f;
        }
        return;
    }
    g_pl_state_update_tbl[fighter->state_id](fighter);
}

/* Round lost: idle again when the next fight begins. */
void pl_state08_update(FighterView *fighter)
{
    if (game_is_battle_active()) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Idle: drops a used up item, then looks for something to do: fall, power attack, throw or grab, attack, sidestep,
   jump, run, walk, character action. */
void pl_state_idle_update(FighterView *fighter)
{
    if (fighter->held_kind && pl_can_release_held_item((Fighter *)fighter)) {
        pl_held_item_release((Fighter *)fighter);
        pl_start_idle_motion((Fighter *)fighter);
    }
    pl_step_motion((Fighter *)fighter);
    if (pl_no_ground((Fighter *)fighter)) {
        pl_change_state((Fighter *)fighter, PL_STATE_FALL, 0);
        return;
    }
    if (pl_check_power_form_attack_input((Fighter *)fighter) &&
        pl_start_power_form_attack((Fighter *)fighter)) {
        return;
    }
    if (pl_check_dual_button_input((Fighter *)fighter) &&
        pl_try_dual_button_action((Fighter *)fighter)) {
        return;
    }
    if (pl_try_start_move((Fighter *)fighter)) {
        pl_change_state((Fighter *)fighter, PL_STATE_ATTACK, MOVE_CLASS_GROUND);
        return;
    }
    if (pl_check_evade_input((Fighter *)fighter)) {
        pl_start_item_action((Fighter *)fighter);
        return;
    }
    if (pl_button_jump_pressed((Fighter *)fighter)) {
        pl_change_state((Fighter *)fighter, PL_STATE_JUMP_START, 0);
        return;
    }
    if (pl_has_item_action((Fighter *)fighter)) {
        pl_change_state((Fighter *)fighter, PL_STATE_RUN, 0);
        return;
    }
    if (fighter->held & BTN_DIRS) {
        if (pl_should_walk((Fighter *)fighter)) {
            if (0U) { /* no effect: steers SHC's registers */
                fighter = 0;
            }
            pl_change_state((Fighter *)fighter, PL_STATE_WALK, 0);
            return;
        }
        pl_change_state((Fighter *)fighter, PL_STATE_RUN, 1);
        return;
    }
    if (pl_can_start_state33(fighter)) {
        pl_change_state((Fighter *)fighter, PL_STATE_CHAR_ACTION, 0);
        return;
    }
    if (fighter->ground_mode == GROUND_RISE) {
        fighter->ground_mode = GROUND_STAND;
        pl_change_state((Fighter *)fighter, PL_STATE_IDLE, 0);
        fighter->key_frames_left = fighter->key_length = 10;
    }
}
