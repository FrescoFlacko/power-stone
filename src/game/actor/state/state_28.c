/* @unit 0c098160-0c098c48 @data 0c150a84-0c150a94 -extra=a=400 */
/* The states throw (28) and thrown (29). throw_kind tells which kind of throw it is: 0 a move of the character
   (g_pl_special_move_tbl), 1 the hold in which both spin and mash, 2 the counter, 3 and 4 the escape. The victim
   follows the thrower through its own `step`. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    int a[4];
} Angles;
extern ScreenFade g_screen_fade_rgb;
extern Angles k_pl_state28_angles;
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern int game_is_battle_active(void);
extern signed char pl_step_motion(Fighter *p);
extern void pl_step_motion_owner(Fighter *p);
extern void pl_start_motion(Fighter *p, char a, int b);
extern void pl_start_motion_owner(Fighter *p, int a, int b);
extern void obj_place_linked_ahead(Fighter *p, int a, float d);
extern void ui_draw_mash_prompt(int id);
extern void pl_mash_reduce_counter(Fighter *, unsigned char *);
extern void pl_change_state(Fighter *p, int a, int b);
extern void pl_end_action_choose_state(Fighter *p);
extern void pl_spawn_hit_effect_with_se(Fighter *p);
extern void pl_apply_motion_translation(Fighter *p);
extern void pl_apply_velocity(Fighter *p);
extern void pl_apply_acceleration(Fighter *p);
extern void fx_spawn_player_afterimage(int id, int n);
extern void pl_set_hand_face_by_char(Fighter *, char *);
extern int pl_angle_to_opponent(Fighter *p);
extern void obj_set_owner_hit_record(Fighter *p, int n);
extern void obj_force_owner_state27(Fighter *p, int n);
extern signed char pl_tick_hitstop(GameObject *);
extern void pl_boss_victim_dispatch(Fighter *p);
void pl_state28_sub3_update(Fighter *p);

/* Throw of the character: runs its handler, and turns both fighters around the thrower into the wanted direction.
   For the first 10 frames the opponent can escape with both attack buttons, unless he came from a stun. */
void pl_state28_sub0_update(Fighter *fighter)
{
    int turn, back_turn;
    float dx, dz;
    int k;

    g_pl_special_move_tbl[fighter->chara](fighter);
    if (fighter->chara != CHARA_VALGAS_BOSS && fighter->state_id == PL_STATE_THROW &&
        !fighter->special_index) {
        if (fighter->step_up_timer) {
            turn = (unsigned short)((short)fighter->target_yaw - fighter->rot.y);
            if (turn & ANGLE_SIGN) {
                turn |= ANGLE_SIGN_EXT;
            }
            turn /= fighter->step_up_timer;
            fighter->rot.y = (unsigned short)(fighter->rot.y + turn);
            back_turn = (unsigned short)-turn;
            fighter->opponent->rot.y = (unsigned short)(fighter->opponent->rot.y + turn);
            dx = fighter->opponent->pos.x - fighter->pos.x;
            dz = fighter->opponent->pos.z - fighter->pos.z;
            fighter->opponent->pos.x = fighter->pos.x + dx * math_cos_angle16(back_turn) -
                                       math_sin_angle16(back_turn) * dz;
            fighter->opponent->pos.z = fighter->pos.z + dx * math_sin_angle16(back_turn) +
                                       math_cos_angle16(back_turn) * dz;
            fighter->step_up_timer--;
        }
        if (game_is_battle_active() && fighter->throw_escape_timer &&
            fighter->opponent->state_prev != PL_STATE_STUN) {
            k = fighter->opponent->pressed | fighter->opponent->buttons_buffered;
            if ((k & 0x600) == 0x600) {
                fighter->throw_escape_timer = 0;
                fighter->throw_kind = THROW_KIND_ESCAPE_B;
                fighter->step = 0;
                fighter->step2 = 0;
                pl_state28_sub3_update(fighter);
                if (fighter->opponent->ctrl == PL_CTRL_THROWN) {
                    fighter->opponent->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
                    fighter->opponent->step = 6;
                    fighter->opponent->step2 = 0;
                }
                g_screen_fade_rgb.mode = 1;
                g_screen_fade_rgb.count = 2;
                if (1U) { /* no effect: steers SHC's registers */
                } else
                    return;
            } else {
                fighter->throw_escape_timer -= 1;
            }
        }
    }
}

/* Hold, phase 0: takes hold of the opponent. */
void pl_state28_sub1_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_THROW_HOLD);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_ATTACK, MOT_THROW_HELD);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
    obj_place_linked_ahead(fighter, 0, 100.0f);
    fighter->opponent->pos.y = fighter->pos.y;
    fighter->opponent->input_buffer[0] = 50;
    fighter->timer = 15;
    fighter->step2++;
}

/* Hold, phase 1: after 15 frames the spin begins at its slowest speed. */
void pl_state28_sub1_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (--fighter->timer <= 0) {
        fighter->timer = 300;
        fighter->count_a = 0;
        fighter->input_buffer[0] = k_pl_state28_hop_params[0];
        fighter->target_yaw = ANGLE_360 / k_pl_state28_hop_params[1];
        fighter->count_b = k_pl_state28_hop_params[2];
        fighter->step2++;
        fighter->work_pos.x = fighter->opponent->pos.x;
        fighter->work_pos.z = fighter->opponent->pos.z;
    }
}

/* Hold, phase 2: spins the opponent around at a distance of 100. Both players mash: the thrower to get to the next
   of six speeds, the victim to break free (state 19). When the time is up or the button is released, both turn to
   the nearest quarter and the victim flies off, the farther the faster the spin was. */
void pl_state28_sub1_phase2(Fighter *fighter)
{
    int angle[4] = {0, ANGLE_90, ANGLE_180, ANGLE_270};
    int i, best, min, diff;

    if (fighter->opponent->ctrl != PL_CTRL_THROWN) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_THROW_ESCAPE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2 = 3;
        return;
    }
    pl_step_motion(fighter);
    if (fighter->count_b) {
        fighter->count_b--;
    }
    ui_draw_mash_prompt(fighter->slot);
    pl_mash_reduce_counter(fighter, (unsigned char *)&fighter->input_buffer[0]);
    if ((unsigned char)fighter->input_buffer[0] <= 0 || !fighter->count_b) {
        if (fighter->count_a < 5) {
            fighter->count_a = fighter->count_a + 1;
            fighter->input_buffer[0] = k_pl_state28_hop_params[fighter->count_a * 3];
            fighter->target_yaw = ANGLE_360 / k_pl_state28_hop_params[fighter->count_a * 3 + 1];
            fighter->count_b = k_pl_state28_hop_params[fighter->count_a * 3 + 2];
        }
    }
    ui_draw_mash_prompt(fighter->opponent->slot);
    pl_mash_reduce_counter(fighter->opponent, (unsigned char *)&fighter->opponent->input_buffer[0]);
    if (!fighter->opponent->input_buffer[0]) {
        pl_change_state(fighter->opponent, 19, 0);
        return;
    }
    fighter->rot.y = (unsigned short)(fighter->rot.y - (short)fighter->target_yaw);
    fighter->opponent->rot.y = fighter->rot.y;
    fighter->opponent->rot.y = fighter->rot.y + ANGLE_180;
    fighter->rot.y &= ANGLE_MASK;
    fighter->opponent->pos.x =
        fighter->pos.x + math_cos_angle16(HEADING_BASE - fighter->rot.y) * 100.0f;
    fighter->opponent->pos.z =
        fighter->pos.z + math_sin_angle16(HEADING_BASE - fighter->rot.y) * 100.0f;
    if (--fighter->timer == 0 || !(fighter->held & BTN_XY)) {
        min = ANGLE_360;
        best = 0;
        for (i = 0; i <= 3; i++) {
            diff = fighter->rot.y - angle[i];
            if (diff & ANGLE_SIGN) {
                diff = -diff;
            }
            diff = (unsigned short)diff;
            if (diff < min) {
                min = diff;
                best = i;
            }
        }
        fighter->opponent->rot.y = fighter->rot.y = angle[best];
        fighter->opponent->pos.x =
            fighter->pos.x + math_cos_angle16(HEADING_BASE - fighter->rot.y) * 100.0f;
        fighter->opponent->pos.z =
            fighter->pos.z + math_sin_angle16(HEADING_BASE - fighter->rot.y) * 100.0f;
        pl_change_state(fighter->opponent, 20, fighter->count_a);
        fighter->input_lock_timer = 20;
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_THROW_ESCAPE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2++;
        return;
    }
}

/* Hold, phase 3: ends with the motion. */
void pl_state28_sub1_phase3(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Hold: phase dispatcher. */
void pl_state28_sub1_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_state28_sub1_phase0(fighter);
        break;
    case 1:
        pl_state28_sub1_phase1(fighter);
        break;
    case 2:
        pl_state28_sub1_phase2(fighter);
        break;
    case 3:
        pl_state28_sub1_phase3(fighter);
        break;
    }
}

/* State 28 sub 2, phase 1: motion, landing sound and end */
void pl_state28_sub2_phase1(Fighter *fighter)
{
    fighter->hit_on[2] = 1;
    if (pl_step_motion(fighter)) {
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        fighter->hit_on[2] = 0;
        fighter->ground_contact = 1.0f;
        if (fighter->count_a) {
            pl_change_state(fighter, PL_STATE_THROW_TRY, 1);
        } else {
            pl_change_state(fighter, PL_STATE_IDLE, 0);
        }
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
    if ((fighter->chara == CHARA_FALCON && fighter->motion_frame == 35) ||
        (fighter->chara == CHARA_RYOMA && fighter->motion_frame == 35) ||
        (fighter->chara == CHARA_WANGTANG && fighter->motion_frame == 35) ||
        (fighter->chara == CHARA_GUNROCK && fighter->motion_frame == 35) ||
        (fighter->chara == CHARA_GARUDA && fighter->motion_frame == 29) ||
        (fighter->chara == CHARA_ROUGE && fighter->motion_frame == 41) ||
        (fighter->chara == CHARA_KRAKEN && fighter->motion_frame == 40) ||
        (fighter->chara == CHARA_VALGAS && fighter->motion_frame == 35)) {
        pl_spawn_hit_effect_with_se(fighter);
    }
    pl_apply_motion_translation(fighter);
    if (fighter->motion_frame == 1) {
        fx_spawn_player_afterimage(fighter->slot, 1);
    }
}

/* State 28 sub 2, phase 0: places both fighters and starts the motions */
void pl_state28_sub2_phase0(Fighter *fighter)
{
    fighter->hit_on[2] = 1;
    pl_start_motion(fighter, MOT_BANK_BASIC, MOT_THROW_COUNTER);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_set_hand_face_by_char(fighter->opponent, k_state28_sub2_phase0_hand_faces_a);
    pl_start_motion(fighter->opponent, MOT_BANK_BASIC, MOT_THROW_COUNTERED);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    pl_set_hand_face_by_char(fighter->opponent, k_state28_sub2_phase0_hand_faces_b);
    fighter->rot.y = pl_angle_to_opponent(fighter);
    obj_place_linked_ahead(fighter, 0, 100.0f);
    fighter->count_a = 0;
    fighter->step2++;
}

/* Counter: phase dispatcher; notes when both attack buttons are pressed. */
void pl_state28_sub2_update(Fighter *fighter)
{
    if (fighter->step2) {
        if (fighter->count_a == 0) {
            if (((fighter->pressed | fighter->buttons_buffered) & BTN_XY) == BTN_XY) {
                fighter->count_a++;
            }
        }
    }
    switch (fighter->step2) {
    case 0:
        pl_state28_sub2_phase0(fighter);
        break;
    case 1:
        pl_state28_sub2_phase1(fighter);
        break;
    }
}

/* State 28 subs 3 and 4 (throw escape), phase 0: pushed back */
void pl_state28_sub3_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_THROW_ESCAPE);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 20;
    fighter->count_a = 10;
    fighter->vel.x = -(math_cos_angle16(HEADING_BASE - fighter->rot.y) * 16.0f);
    fighter->vel.z = -(math_sin_angle16(HEADING_BASE - fighter->rot.y) * 16.0f);
    fighter->acc.x = -fighter->vel.x / 10.0f;
    fighter->acc.z = -fighter->vel.z / 10.0f;
    fighter->vel.y = fighter->acc.y = 0.0f;
    fighter->step2++;
}

/* State 28 subs 3 and 4 (throw escape), phase 1: slows down and ends */
void pl_state28_sub3_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->count_a) {
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        fighter->count_a--;
    }
    if (--fighter->timer <= 0) {
        pl_end_action_choose_state(fighter);
    }
}

/* Throw escape: phase dispatcher. */
void pl_state28_sub3_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_state28_sub3_phase0(fighter);
        break;
    case 1:
        pl_state28_sub3_phase1(fighter);
        break;
    }
}

/* State 29, step 0: runs the victim handler of the thrower */
void pl_state29_run_thrower_handler(Fighter *fighter)
{
    g_pl_victim_tbl[fighter->opponent->chara](fighter);
}

/* State 29, step 1: waits until the thrower lets go */
void pl_state29_wait_release(Fighter *fighter)
{
    if (fighter->opponent->ctrl != PL_CTRL_THROWING) {
        pl_end_action_choose_state(fighter);
    }
}

/* State 29, step 2: waits for the motion, then lies down */
void pl_state29_motion_then_down(Fighter *fighter)
{
    pl_step_motion_owner(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_change_state(fighter, PL_STATE_DOWN, fighter->timer);
    }
}

/* State 29, step 3: waits for the motion, then ends the action */
void pl_state29_motion_then_end(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
    }
}

/* State 29, step 4: waits for the motion, then takes the damage */
void pl_state29_motion_then_hit(Fighter *fighter)
{
    pl_step_motion_owner(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        obj_set_owner_hit_record(fighter->opponent, fighter->timer);
        obj_force_owner_state27(fighter->opponent, fighter->timer);
    }
}

/* State 29, step 5: runs the victim handler of the own character */
void pl_state29_run_own_handler(Fighter *fighter)
{
    g_pl_victim_tbl[fighter->chara](fighter);
}

/* State 29, step 6 (throw escape), phase 0: starts motion 83 */
void pl_state29_escape_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_THROW_ESCAPE);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 30;
    fighter->step2++;
}

/* State 29, step 6 (throw escape), phase 1: waits 30 frames */
void pl_state29_escape_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (--fighter->timer <= 0) {
        pl_end_action_choose_state(fighter);
    }
}

/* State 29, step 6 (throw escape): phase dispatcher */
void pl_state29_escape_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_state29_escape_phase0(fighter);
        break;
    case 1:
        pl_state29_escape_phase1(fighter);
        break;
    }
}

/* State 28 (throw): dispatcher by kind. */
void pl_state_dispatch_720a(Fighter *fighter)
{
    if (pl_tick_hitstop((GameObject *)fighter)) {
        return;
    }
    switch (fighter->throw_kind) {
    case THROW_KIND_MOVE:
        pl_state28_sub0_update(fighter);
        break;
    case THROW_KIND_HOLD:
        pl_state28_sub1_update(fighter);
        break;
    case THROW_KIND_COUNTER:
        pl_state28_sub2_update(fighter);
        break;
    case THROW_KIND_ESCAPE_A:
    case THROW_KIND_ESCAPE_B:
        pl_state28_sub3_update(fighter);
        break;
    }
}

/* State 29, step 7: runs the victim handler of the boss */
void pl_state29_run_boss_handler(Fighter *fighter)
{
    pl_boss_victim_dispatch(fighter);
}

/* State 29 (being thrown): step dispatcher */
void pl_state29_update(Fighter *fighter)
{
    if (pl_tick_hitstop((GameObject *)fighter)) {
        return;
    }
    if (fighter->opponent->ctrl == PL_CTRL_HIT) {
        pl_end_action_choose_state(fighter);
        return;
    }
    switch (fighter->step) {
    case 0:
        pl_state29_run_thrower_handler(fighter);
        break;
    case 1:
        pl_state29_wait_release(fighter);
        break;
    case 2:
        pl_state29_motion_then_down(fighter);
        break;
    case 3:
        pl_state29_motion_then_end(fighter);
        break;
    case 4:
        pl_state29_motion_then_hit(fighter);
        break;
    case 5:
        pl_state29_run_own_handler(fighter);
        break;
    case 6:
        pl_state29_escape_update(fighter);
        break;
    case 7:
        pl_state29_run_boss_handler(fighter);
        break;
    }
}
