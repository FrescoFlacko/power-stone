/* @unit 0c0641a0-0c064a1c @fill 00 -macsave=1 -extra=a=400 */
/* Attacks that the characters share, part 2: mode 7 jumps from a pole at the opponent, mode 10 uses the pole
   itself. Heavy characters and power forms tear it out and swing it, the others spin around it. */

#define OWN_pl_set_jump_to_opponent
#define OWN_g_players
#define OWN_pl_mode07_update
#define OWN_pl_mode10_enter
#define OWN_pl_mode10_update
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct Player {
    char pad0[0x3 - 0x0];
    char slot;
    char chara;
    char pad5[0xa - 0x5];
    char step;
    char padb[0x1c - 0xb];
    struct Player *opponent;
    Vec3 pos;
    char pad2c[0x30 - 0x2c];
    int angle;
    char pad34[0x38 - 0x34];
    Vec3 vel;
    Vec3 acc;
    char pad50[0xec - 0x50];
    short timer;
    char padee[0x108 - 0xee];
    char hit_count;
    char pad109[0x274 - 0x109];
    float ground_contact;
    char pad278[0x2d4 - 0x278];
    float ground_height;
    char pad2d8;
    char special_flag;
    char pad2da[0x300 - 0x2da];
    Joint mats[8][20];
    char pad7100[0x710b - 0x7100];
    char effect_flag_b;
    char effect_flag_c;
    char pad710d[0x719e - 0x710d];
    unsigned short motion_frame;
    char pad71a0[0x71a8 - 0x71a0];
    char motion_dirty_a;
    char motion_dirty_b;
    char pad71aa[0x71bc - 0x71aa];
    char ground_mode;
    char pad71bd[0x71c8 - 0x71bd];
    GameObject *near_obj;
    GameObject *held_obj;
    char pad71d0[0x71f1 - 0x71d0];
    char power_form;
    char pad71f2[0x7236 - 0x71f2];
    char held_kind;
    char pad7237[0x7254 - 0x7237];
    float jump[2];
    char pad725c[0x72d0 - 0x725c];
} Player;

extern Player g_players[2];
extern void pl_start_motion(void *, char, int);
extern void pl_set_velocity_forward(Fighter *, int, float);

/* Sets the velocity of a jump that reaches the opponent */
void pl_set_jump_to_opponent(Player *fighter, float speed, float gravity)
{
    float dist, time, height;

    dist = g_fighter_distance;
    if (fighter->chara == CHARA_GUNROCK) {
        dist += 100.0f;
    }
    if (dist < 200.0f) {
        if (speed > 20.0f) {
            speed /= 2.0f;
        }
    }
    if (dist <= 1.0f) {
        dist = 1.0f;
    }
    if (dist >= 800.0f) {
        dist = 800.0f;
    }
    time = -(speed / gravity);
    height = (speed * time - gravity * time * time) / 2.0f;
    fighter->jump[0] = height + _builtin_fabsf(fighter->pos.y - fighter->opponent->pos.y);
    fighter->jump[1] = math_signed_sqrt(fighter->jump[0] * 2.0f / -gravity) + time;
    dist /= fighter->jump[1];
    fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->angle) * dist;
    fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->angle) * dist;
    fighter->vel.y = speed;
    fighter->acc.y = gravity;
    fighter->acc.x = fighter->acc.z = 0.0f;
}

/* Mode 7 phase 0: waits, then jumps at the opponent */
void pl_mode07_phase0(Player *fighter)
{
    fighter->special_flag = PUSH_OFF;
    pl_step_motion((Fighter *)fighter);
    if (--fighter->timer <= 0) {
        fighter->ground_mode = GROUND_AIR;
        fighter->angle = pl_angle_to_opponent((Fighter *)fighter);
        switch (fighter->chara) {
        case CHARA_JACK:
            pl_set_jump_to_opponent(fighter, 35.0f, -3.5f);
            break;
        case CHARA_GARUDA:
            pl_set_jump_to_opponent(fighter, 45.0f, -2.8f);
            break;
        default:
            pl_set_jump_to_opponent(fighter, 35.0f, -3.5f);
            break;
        }
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_JUMP);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 2;
        fighter->step++;
    }
}

/* Mode 7 phase 1: the flight from the pole at the opponent. The name is wrong: no hit reaction runs here. The
   landing depends on the character. Gunrock lands with a shock, Garuda and most others turn around and recover
   from the motion 152, a hit on the way lets the lighter ones land on their feet. */
void pl_update_hit_reaction(Player *fighter)
{
    if (--fighter->timer > 0) {
        fighter->special_flag = PUSH_OFF;
    }
    pl_step_motion((Fighter *)fighter);
    if (fighter->ground_contact < 0.0f) {
        fighter->vel.y /= 2.0f;
    }
    if (fighter->chara == CHARA_GUNROCK) {
        if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
            pl_spawn_floor_impact(fighter);
            cam_set_shake_ramp(30, 20);
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_JUMP_END);
            fighter->step = 3;
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            return;
        }
    } else if (fighter->chara == CHARA_GARUDA) {
        if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
            pl_spawn_hit_effect_with_se((Fighter *)fighter);
            fighter->angle = (unsigned short)(fighter->angle + ANGLE_180);
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_JUMP_END);
            fighter->step = 3;
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            return;
        }
    } else {
        if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
            if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter)) {
                if (fighter->chara == CHARA_ROUGE) {
                    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_JUMP_END);
                    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
                    fighter->step = 3;
                    return;
                }
                if (fighter->chara != CHARA_WANGTANG) {
                    fighter->angle = (unsigned short)(fighter->angle + ANGLE_180);
                }
                pl_change_state((Fighter *)fighter, PL_STATE_LAND, 0);
                return;
            }
            if (fighter->chara == CHARA_ROUGE) {
                pl_change_state((Fighter *)fighter, PL_STATE_LAND, 0);
                return;
            }
            if (fighter->chara != CHARA_WANGTANG) {
                fighter->angle = (unsigned short)(fighter->angle + ANGLE_180);
            }
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_JUMP_END);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            pl_spawn_hit_effect_with_se((Fighter *)fighter);
            fighter->effect_flag_b = 1;
            fighter->timer = 35;
            fighter->step++;
            return;
        }
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Mode 7 phase 2: turns to the opponent while landing */
void pl_mode07_phase2(Player *fighter)
{
    int delta, step;

    if (fighter->timer < 20 && fighter->timer) {
        delta = (unsigned short)(pl_angle_to_opponent((Fighter *)fighter) - fighter->angle);
        if (delta & ANGLE_SIGN) {
            delta |= ANGLE_SIGN_EXT;
        }
        step = delta / fighter->timer;
        fighter->angle = (unsigned short)(fighter->angle + step);
    }
    if (fighter->timer) {
        fighter->timer--;
    }
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Mode 7 phase 3: waits for the end of the motion */
void pl_mode07_phase3(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    pl_apply_motion_translation((Fighter *)fighter);
}

/* Mode 7: phase dispatcher. */
void pl_mode07_update(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_mode07_phase0(fighter);
        break;
    case 1:
        pl_update_hit_reaction(fighter);
        break;
    case 2:
        pl_mode07_phase2(fighter);
        break;
    case 3:
        pl_mode07_phase3(fighter);
        break;
    }
}

/* Mode 10 enter of characters 4, 5, 9 and power forms */
void pl_mode10_alt_enter(Player *fighter)
{
    pl_start_motion(fighter, MOT_BANK_COMMON, MOT_POLE_PULL_START);
}

/* Mode 10 of the power form, with a stage object in the hands: frame 9 puts the object into mode 18. If it is not
   held any more the attack ends. */
void pl_mode10_alt_phase0(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_POLE_PULL);
        fighter->step++;
        return;
    }
    if (fighter->motion_frame == 9) {
        if (fighter->held_obj && fighter->held_obj->mode == OBJ_MODE_HELD) {
            obj_set_mode_owner(fighter->held_obj, OBJ_MODE_SWUNG, fighter->slot);
            snd_play_stage_obj_se(0, fighter->slot, 0);
        } else {
            fighter->held_kind = 0;
            pl_end_action_choose_state((Fighter *)fighter);
        }
        snd_play_side_se(fighter->slot, SE_GRAB);
    }
    pl_apply_motion_translation((Fighter *)fighter);
}

/* Waits for the second motion, then starts the closing one; the hands are empty from there on. */
void pl_mode10_alt_phase1(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_THROW_HOLD);
        fighter->held_kind = 0;
        fighter->step++;
        return;
    }
    pl_apply_motion_translation((Fighter *)fighter);
}

/* Waits for the end of the motion. */
void pl_mode10_alt_phase2(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    pl_apply_motion_translation((Fighter *)fighter);
}

/* Mode 10 update of characters 4, 5, 9 and power forms */
void pl_mode10_alt_update(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_mode10_alt_phase0(fighter);
        break;
    case 1:
        pl_mode10_alt_phase1(fighter);
        break;
    case 2:
        pl_mode10_alt_phase2(fighter);
        break;
    }
}

/* Mode 10: goes to the pole and starts to spin around it; heavy characters have their own version. */
void pl_mode10_enter(Player *fighter)
{
    if (fighter->chara == CHARA_GUNROCK || fighter->chara == CHARA_GARUDA ||
        fighter->chara == CHARA_VALGAS || fighter->power_form != 0) {
        pl_mode10_alt_enter(fighter);
        return;
    }
    if (fighter->near_obj) {
        if (obj_can_interact(fighter->near_obj, INTERACT_CLIMB, fighter->slot)) {
            fighter->angle = math_angle_between_points_xz(&fighter->pos, &fighter->near_obj->pos);
            fighter->pos.x = fighter->near_obj->pos.x;
            fighter->pos.z = fighter->near_obj->pos.z;
        }
    }
    snd_play_side_se(fighter->slot, SE_GRAB);
    fighter->special_flag = PUSH_OFF;
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_START);
    fighter->timer = 20;
}

/* Mode 10 phase 0 */
void pl_mode10_phase0(Player *fighter)
{
    int turn;
    int yaw;

    fighter->special_flag = PUSH_OFF;
    if (fighter->timer) {
        turn = (unsigned short)(pl_angle_to_opponent((Fighter *)fighter) - (yaw = fighter->angle));
        turn /= fighter->timer;
        yaw += turn;
        fighter->angle = (unsigned short)yaw;
        fighter->timer--;
    }
    if (pl_step_motion((Fighter *)fighter)) {
        fighter->ground_mode = GROUND_AIR;
        fighter->pos.y += 50.0f;
        fighter->angle = pl_angle_to_opponent((Fighter *)fighter);
        pl_set_velocity_forward((Fighter *)fighter, 30, 30.0f);
        fighter->acc.y = -1.5f;
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_SPIN);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_c = fighter->effect_flag_b = (fighter->motion_dirty_a, 1);
        snd_play_floor_step_se(fighter->slot, 0);
        fighter->step++;
    }
    pl_snap_to_climb_obj_kind1((Fighter *)fighter, 0.0f);
}

/* Mode 10 phase 1 */
void pl_mode10_phase1(Player *fighter)
{
    Vec3 pos;

    if (fighter->chara != CHARA_WANGTANG && (g_frame_counter & 3) == 0) {
        thunk_math_mat_get_translate(
            &g_players[fighter->slot].mats[g_players[fighter->slot].power_form][18], &pos);
        pos.y = fighter->ground_height;
        fx_spawn_effect_at_point(fighter->slot, &pos);
    }
    if (fighter->timer) {
        pl_apply_velocity((Fighter *)fighter);
        pl_apply_acceleration((Fighter *)fighter);
        fighter->timer--;
    }
    if (pl_step_motion((Fighter *)fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_END);
        fighter->effect_flag_b = 1;
        fighter->effect_flag_c = 1;
        fighter->step++;
    }
}

/* Ends the action with the motion. */
void pl_wait_anim_end_b(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Mode 10: phase dispatcher. */
void pl_mode10_update(Player *fighter)
{
    if (fighter->chara == CHARA_GUNROCK || fighter->chara == CHARA_GARUDA ||
        fighter->chara == CHARA_VALGAS || fighter->power_form != 0) {
        pl_mode10_alt_update(fighter);
        return;
    }
    switch (fighter->step) {
    case 0:
        pl_mode10_phase0(fighter);
        break;
    case 1:
        pl_mode10_phase1(fighter);
        break;
    case 2:
        pl_wait_anim_end_b(fighter);
        break;
    }
}
