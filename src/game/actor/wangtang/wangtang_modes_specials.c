/* @unit 0c06e2c0-0c06f4f0  */
/* Wang Tang: update of the normal attacks, the dive of mode 4, the leaps from walls, poles and objects (modes 7,
   10, 11 and 12), throw 3, the choice of the power attack, and the start of the unused dash punch. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char p00[6];
    unsigned char f6; /* 0x06 */
} Hit;
typedef struct {
    char p00[2];
    signed char script; /* 0x02 */
    signed char mode[5]; /* 0x03 */
    signed char count[5]; /* 0x08 */
} ScaleScript;
typedef struct {
    char pad0[2];
    signed char f2;
    char pad3[20 - 3];
} MoveRec;
extern void pl_mode10_alt_update(Fighter *);
extern MoveRec *k_pl_throw_hit_records[];
extern void pl_set_velocity_forward(Fighter *f, int frames, float speed);

/* Wang Tang attack update: dispatches by move mode */
void pl_wangtang_attack_update(Fighter *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        k_wangtang_attack_handlers[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        pl_mode01_03_update(fighter);
        break;
    case MOVE_CLASS_DIVE:
        pl_wangtang_mode04_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_THROW_OBJECT:
        pl_mode05_update(fighter);
        break;
    case MOVE_CLASS_KICK_OBJECT:
        pl_mode06_update(fighter);
        break;
    case MOVE_CLASS_POLE_JUMP:
        pl_wangtang_mode07_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_EDGE:
        pl_mode08_update(fighter);
        break;
    case MOVE_CLASS_BAR:
        pl_mode09_update(fighter);
        break;
    case MOVE_CLASS_POLE:
        if (!fighter->power_form) {
            pl_wangtang_mode10_update((Fighter *)fighter);
        } else {
            pl_mode10_alt_update(fighter);
        }
        break;
    case MOVE_CLASS_WALL_RUN:
        pl_wangtang_mode11_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_WALL_AIR:
        pl_wangtang_mode12_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_BEHIND:
        pl_mode13_update(fighter);
        break;
    case MOVE_CLASS_GET_UP:
        pl_mode14_update(fighter);
        break;
    case MOVE_CLASS_ITEM:
        pl_mode15_update(fighter);
        break;
    }
}

/* Plays the attack motion with its own movement and leaves the state when it ends. The hook called in the power
   form does nothing. */
void pl_wangtang_update_action_default(Fighter *fighter)
{
    if (fighter->power_form && ++fighter->timer == 10) {
        pl_wangtang_action_default_noop_hook(fighter->slot);
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
    }
}

/* Same for the move that also has a speed of its own. */
void pl_wangtang_update_action_22(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
    }
}

/* End of the hop: drops straight down. */
void pl_wangtang_mode04_phase0(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = -8.0f;
        fighter->acc.y = -1.5f;
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 20;
        fighter->step++;
    }
}

/* Dive: drifts toward an opponent within 200 units. A hit goes on to the next blow, the ground ends it. */
void pl_wangtang_mode04_phase1(Fighter *fighter)
{
    if (pl_landed(fighter, 0.0f)) {
        pl_change_state(fighter, PL_STATE_LAND, 0);
        return;
    }
    if (fighter->timer) {
        pl_step_motion(fighter);
        fighter->timer--;
    }
    if (g_fighter_distance < 200.0f) {
        fighter->pos.x += (fighter->opponent->pos.x - fighter->pos.x) / 8.0f;
        fighter->pos.z += (fighter->opponent->pos.z - fighter->pos.z) / 8.0f;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter) == 1) {
        fighter->hit_count = 0;
        fighter->vel.y = 0.0f;
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_NEXT);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
    }
}

/* Second blow on the opponent. A hit throws Wang Tang up. */
void pl_wangtang_mode04_phase2(Fighter *fighter)
{
    if (pl_landed(fighter, 0.0f)) {
        pl_change_state(fighter, PL_STATE_LAND, 0);
        return;
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (g_fighter_distance < 200.0f) {
        fighter->pos.x += (fighter->opponent->pos.x - fighter->pos.x) / 8.0f;
        fighter->pos.z += (fighter->opponent->pos.z - fighter->pos.z) / 8.0f;
    }
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter) == 1) {
        fighter->hit_count = 0;
        fighter->vel.y = 25.0f;
        fighter->acc.y = -1.0f;
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_END);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 24;
        fighter->step++;
    }
}

/* Rises for 24 frames, then dives again. */
void pl_wangtang_mode04_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->timer == 0) {
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 20;
        fighter->step++;
    }
}

/* Second dive, like the first; its last blow has hit record 88. */
void pl_wangtang_mode04_phase4(Fighter *fighter)
{
    if (pl_landed(fighter, 0.0f)) {
        pl_change_state(fighter, PL_STATE_LAND, 0);
        return;
    }
    if (fighter->timer) {
        pl_step_motion(fighter);
        fighter->timer--;
    }
    if (g_fighter_distance < 200.0f) {
        fighter->pos.x += (fighter->opponent->pos.x - fighter->pos.x) / 8.0f;
        fighter->pos.z += (fighter->opponent->pos.z - fighter->pos.z) / 8.0f;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter) == 1) {
        fighter->hit_count = 0;
        fighter->vel.y = 0.0f;
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_NEXT);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        obj_set_record_char((GameObject *)fighter, 88);
        fighter->step++;
    }
}

/* Last blow. A hit makes Wang Tang bounce off forward. */
void pl_wangtang_mode04_phase5(Fighter *fighter)
{
    if (pl_landed(fighter, 0.0f)) {
        pl_change_state(fighter, PL_STATE_LAND, 0);
        return;
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (g_fighter_distance < 200.0f) {
        fighter->pos.x += (fighter->opponent->pos.x - fighter->pos.x) / 8.0f;
        fighter->pos.z += (fighter->opponent->pos.z - fighter->pos.z) / 8.0f;
    }
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter) == 1) {
        fighter->hit_count = 0;
        fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 6.0f;
        fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 6.0f;
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = 20.0f;
        fighter->acc.y = -1.0f;
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_END);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
    }
}

/* Falls and lands. */
void pl_wangtang_mode04_phase6(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_landed(fighter, 0.0f)) {
        pl_change_state(fighter, PL_STATE_LAND, 0);
    }
}

/* Wang Tang mode 4 phase dispatcher */
void pl_wangtang_mode04_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_wangtang_mode04_phase0(fighter);
        break;
    case 1:
        pl_wangtang_mode04_phase1(fighter);
        break;
    case 2:
        pl_wangtang_mode04_phase2(fighter);
        break;
    case 3:
        pl_wangtang_mode04_phase3(fighter);
        break;
    case 4:
        pl_wangtang_mode04_phase4(fighter);
        break;
    case 5:
        pl_wangtang_mode04_phase5(fighter);
        break;
    case 6:
        pl_wangtang_mode04_phase6(fighter);
        break;
    }
}

/* End of the wind-up: leaps at the opponent. */
void pl_wangtang_mode12_phase0(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->ground_mode = GROUND_AIR;
        pl_start_motion(fighter, 1, -96);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->rot.y = pl_angle_to_opponent(fighter);
        pl_set_jump_to_opponent(fighter, 35.0f, -3.5f);
        fighter->step = 1;
    }
}

/* Flight. A hit slows him down and leads to a second motion, a miss ends on the ground. */
void pl_wangtang_mode12_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter) == 1) {
        fighter->hit_count = 0;
        pl_start_motion(fighter, 1, -89);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->vel.x /= 2.0f;
        fighter->acc.x = 0.0f;
        fighter->vel.y = -4.0f;
        fighter->acc.y = 0.5f;
        fighter->vel.z /= 2.0f;
        fighter->acc.z = 0.0f;
        fighter->step = 2;
        return;
    }
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, 1, -95);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step = 3;
    }
}

/* Floats down after the hit. */
void pl_wangtang_mode12_phase2(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Waits for the end of the motion. */
void pl_wangtang_wait_anim_end(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Mode 12: phase dispatcher. */
void pl_wangtang_mode12_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_wangtang_mode12_phase0(fighter);
        break;
    case 1:
        pl_wangtang_mode12_phase1(fighter);
        break;
    case 2:
        pl_wangtang_mode12_phase2(fighter);
        break;
    case 3:
        pl_wangtang_wait_anim_end(fighter);
        break;
    }
}

/* End of the wind-up: leaps at the opponent. */
void pl_wangtang_mode07_phase0(Fighter *fighter)
{
    fighter->special_flag = PUSH_OFF;
    if (pl_step_motion(fighter)) {
        fighter->ground_mode = GROUND_AIR;
        pl_start_motion(fighter, 1, -105);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->rot.y = pl_angle_to_opponent(fighter);
        pl_set_jump_to_opponent(fighter, 35.0f, -3.5f);
        fighter->step++;
    }
}

/* Flight. A hit turns into throw 3, except against the final boss. */
void pl_wangtang_mode07_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->hit_count && fighter->opponent->chara != CHARA_VALGAS_BOSS &&
        pl_get_hit_count_of_opponent(fighter) == 1) {
        fighter->hit_count = 0;
        pl_enter_state_27_28(fighter, 3);
        fighter->opponent->hit_b = 12;
        return;
    }
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, 1, -104);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
    }
}

/* Missed: waits for the end of the landing motion. */
void pl_wangtang_mode07_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        pl_end_action_choose_state(fighter);
}

/* Mode 7, the leap that grabs: phase dispatcher. */
void pl_wangtang_mode07_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_wangtang_mode07_phase0(fighter);
        break;
    case 1:
        pl_wangtang_mode07_phase1(fighter);
        break;
    case 2:
        pl_wangtang_mode07_phase2(fighter);
        break;
    }
}

/* Throw 3, phase 0: grabs the opponent in flight; both slide on together. */
void pl_wangtang_special3_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, 1, -91);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, 1, -90);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->hit_b = 12;
    fighter->opponent->hit_b = 12;
    obj_place_linked_ahead(fighter, 0, 100.0f);
    fighter->pos.y = fighter->opponent->pos.y;
    fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 5.0f;
    fighter->vel.y = 0.0f;
    fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 5.0f;
    fighter->acc.x = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->opponent->vel.x = fighter->vel.x;
    fighter->opponent->vel.y = fighter->vel.y;
    fighter->opponent->vel.z = fighter->vel.z;
    fighter->opponent->acc.x = fighter->acc.x;
    fighter->opponent->acc.y = fighter->acc.y;
    fighter->opponent->acc.z = fighter->acc.z;
    fighter->opponent->step2 = 0;
    fighter->step++;
}

/* Both fighters slide on together. The end of the opponent's motion brings the damage (hit record 52). */
void pl_wangtang_special3_phase1(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    pl_apply_velocity(fighter->opponent);
    pl_apply_acceleration(fighter->opponent);
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_step_motion_owner(fighter->opponent);
    pl_apply_motion_translation(fighter->opponent);
    fighter->hit_b = 12;
    fighter->opponent->hit_b = 12;
    if (fighter->opponent->key_flags) {
        obj_set_owner_hit_record(fighter, 52);
        obj_force_owner_state27(fighter, 52);
        fighter->step++;
    }
}

/* Waits for the end of the motion. */
void pl_wangtang_special3_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        pl_end_action_choose_state(fighter);
}

/* Throw 3: phase dispatcher. */
void pl_wangtang_special3_dispatch(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_wangtang_special3_phase0(fighter);
        break;
    case 1:
        pl_wangtang_special3_phase1(fighter);
        break;
    case 2:
        pl_wangtang_special3_phase2(fighter);
        break;
    }
}

/* End of the push off the wall: turns around and flies at the opponent. The speed grows with the distance, which
   counts as 100 to 500 units. */
void pl_wangtang_mode11_phase0(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, 1, -99);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_b = (fighter->effect_flag_b, 1);
        fighter->effect_flag_c = (fighter->effect_flag_c, 1);
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        pl_turn_to_opponent(fighter, 0x1555);
        fighter->rot.y = pl_angle_to_opponent(fighter);
        fighter->dash_speed = fighter->opponent_dist;
        if (fighter->dash_speed <= 100.0f)
            fighter->dash_speed = 100.0f;
        if (fighter->dash_speed >= 500.0f)
            fighter->dash_speed = 500.0f;
        fighter->dash_speed = fighter->dash_speed - (200.0f - fighter->dash_speed) / 4.0f;
        fighter->dash_speed = fighter->dash_speed / 20.0f;
        fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * fighter->dash_speed;
        fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * fighter->dash_speed;
        fighter->vel.y = 10.0f;
        fighter->acc.y = -3.0f;
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->step++;
    }
    fighter->ground_mode = GROUND_AIR;
    pl_apply_motion_translation(fighter);
}

/* Flies until the motion ends or he lands, then turns around again. */
void pl_wangtang_mode11_phase1(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_step_motion(fighter) || pl_landed(fighter, 0.0f)) {
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        pl_start_motion(fighter, 1, -98);
        fighter->step++;
    }
}

/* Waits for the end of the motion. */
void pl_wangtang_wait_anim_end_b(Fighter *fighter)
{
    if (pl_step_motion(fighter))
        pl_end_action_choose_state(fighter);
}

/* Mode 11: phase dispatcher. */
void pl_wangtang_mode11_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_wangtang_mode11_phase0(fighter);
        break;
    case 1:
        pl_wangtang_mode11_phase1(fighter);
        break;
    case 2:
        pl_wangtang_wait_anim_end_b(fighter);
        break;
    }
}

/* Turns to the opponent during the wind-up, then kicks forward. */
void pl_wangtang_mode10_phase0(Fighter *fighter)
{
    int diff;

    fighter->special_flag = PUSH_OFF;
    if (fighter->timer) {
        diff = pl_angle_to_opponent(fighter) - fighter->rot.y;
        if (diff & ANGLE_SIGN) {
            diff |= ANGLE_SIGN_EXT;
        }
        diff /= fighter->timer;
        fighter->rot.y = (unsigned short)(fighter->rot.y + diff);
        fighter->timer--;
    }
    if (pl_step_motion(fighter)) {
        fighter->ground_mode = GROUND_STAND;
        fighter->rot.y = pl_angle_to_opponent(fighter);
        pl_set_velocity_forward(fighter, 30, 30.0f);
        pl_start_motion(fighter, 1, -108);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_c = (fighter->effect_flag_b = (fighter->power_form, 1), 1);
        fighter->timer = 12;
        fighter->step++;
    }
}

/* Flies forward and slows down after 12 frames. A hit leads to the second kick. */
void pl_wangtang_mode10_phase1(Fighter *fighter)
{
    pl_apply_motion_translation(fighter);
    pl_apply_velocity(fighter);
    if (fighter->hit_count) {
        if (pl_get_hit_count_of_opponent(fighter) == 1) {
            fighter->hit_count = 0;
            pl_start_motion(fighter, 1, -88);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->step++;
        }
    }
    if (--fighter->timer < 0) {
        fighter->vel.x -= fighter->vel.x / 6.0f;
        fighter->vel.z -= fighter->vel.z / 6.0f;
    }
    if (pl_step_motion(fighter)) {
        {
            char one = 1;
            fighter->effect_flag_c = fighter->effect_flag_b = one;
        }
        pl_end_action_choose_state(fighter);
    }
}

/* End of the second kick: hops away backward. */
void pl_wangtang_mode10_phase2(Fighter *fighter)
{
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        fighter->ground_mode = GROUND_AIR;
        pl_start_motion(fighter, 1, -87);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_set_velocity_forward(fighter, 30, -10.0f);
        fighter->vel.y = 15.0f;
        fighter->acc.y = -1.0f;
        fighter->step++;
    }
}

/* Flies to the end of the motion. */
void pl_wangtang_mode10_phase3(Fighter *fighter)
{
    pl_apply_motion_translation(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Mode 10: phase dispatcher. */
void pl_wangtang_mode10_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_wangtang_mode10_phase0(fighter);
        break;
    case 1:
        pl_wangtang_mode10_phase1(fighter);
        break;
    case 2:
        pl_wangtang_mode10_phase2(fighter);
        break;
    case 3:
        pl_wangtang_mode10_phase3(fighter);
        break;
    }
}

/* The power attacks: runs the step machine of the attack kind. 1 and 3 are the three shots, 2 and 4 the whirl, 5
   and 7 the big ball, 6 and 8 the chain of blows from all sides. The second number of a pair is the one used in
   the air. */
void pl_wangtang_attack_state_update(Fighter *fighter)
{
    switch (fighter->attack_kind) {
    case POWER_ATTACK_GROUND_X:
    case POWER_ATTACK_AIR_X:
        pl_wangtang_attack_kind13(fighter);
        break;
    case POWER_ATTACK_GROUND_Y:
    case POWER_ATTACK_AIR_Y:
        pl_wangtang_attack_kind24(fighter);
        break;
    case POWER_CHORD_GROUND_X:
    case POWER_CHORD_AIR_X:
        pl_wangtang_attack_kind57(fighter);
        break;
    case POWER_CHORD_GROUND_Y:
    case POWER_CHORD_AIR_Y:
        pl_wangtang_attack_kind68(fighter);
        break;
    }
}

/* Puts a fighter into the hit state with an entry of the throw hit records. */
void pl_wangtang_enter_state27_hit(Fighter *fighter, char id)
{
    fighter->ctrl = PL_CTRL_HIT;
    fighter->step = 0;
    fighter->step2 = fighter->step3 = fighter->work_b = 0;
    fighter->state_prev = fighter->state_id;
    fighter->state_id = PL_STATE_HIT;
    fighter->recv_attack_id = id;
    fighter->recv_rec = (HitRecord *)(&k_pl_throw_hit_records[0][fighter->recv_attack_id]);
    fighter->hitstop = ((MoveRec *)fighter->recv_rec)->f2;
}

/* Unused dash punch: starts to charge. */
void pl_wangtang_dash_punch_start(Fighter *fighter)
{
    fighter->ground_mode = GROUND_STAND;
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.z = 0.0f;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 96);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->step2++;
}

/* Unused dash punch: charges while X is held. The run lasts 20, 40 or 60 frames, for less than 30, less than 90,
   or more frames of charging. */
void pl_wangtang_dash_punch_charge(Fighter *fighter)
{
    fighter->timer++;
    pl_run_attack_steer(fighter);
    pl_step_motion(fighter);
    if ((((unsigned int)fighter->held) & BTN_X) != BTN_X) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 98);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        if (fighter->timer < 30) {
            fighter->timer = 20;
        } else if (fighter->timer < 90) {
            fighter->timer = 40;
        } else {
            fighter->timer = 60;
        }
        fighter->step2++;
    }
}

/* Unused Wang Tang dash punch: steers and runs until a hit or time-out */
void pl_wangtang_dash_punch_run(Fighter *fighter)
{
    pl_run_attack_steer(fighter);
    pl_set_run_velocity(fighter);
    fighter->vel.x = fighter->vel.x * 1.5f;
    fighter->vel.y = fighter->vel.y * 1.5f;
    fighter->vel.z = fighter->vel.z * 1.5f;
    pl_apply_velocity(fighter);
    pl_step_motion(fighter);
    if (fighter->hit_count) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 100);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2++;
        return;
    }
    if (--fighter->timer == 0) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 99);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2++;
        fighter->step2++;
    }
}
