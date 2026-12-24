/* @unit 0c0921bc-0c092894 -macsave=1 -extra=a=400 */
/* Hit reactions 28 and 29, and the reaction to a hit that was blocked. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    char pad0[6];
    char hit_side;
} HitRec;
typedef struct {
    char pad0[6];
    unsigned char reaction;
    char pad7[3];
    unsigned char block_time;
    unsigned char block_kind;
    char padc[3];
    char block_effect;
} HitRec_2;
typedef struct {
    char pad0[4];
    char flag;
    char frames;
    char pad6[2];
} MotionKey;
typedef struct {
    char pad0[0xA1234];
    MotionKey *list[0x100];
    char pad1[0xB5EC8 - 0xA1634];
} MotionData;
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
extern void pl_set_power_form_off(Fighter *);
extern void pl_change_state(Fighter *, int, int);
extern void pl_start_motion(Fighter *, int, int);
extern void cam_set_shake_ramp(int, int);
extern void pl_hitreact_calc_launch_velocity(void *);
extern void pl_spawn_floor_impact(void *);
extern void pl_clear_status_timer(void *);
extern void fx_spawn_falling_sprite_kind85(Vec3 *, int);
extern char pl_start_knockback_reaction(void *);
extern char pl_landed(void *);
extern signed char pl_step_motion(Fighter *);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_reduce_life_clamped(void *);
extern void hit_block_effect_noop(void *, char);
extern void pl_reset_pose(Fighter *);
extern void pl_timer_arm_forever(Fighter *);
extern void snd_block_se_noop(int);
extern signed char pl_get_held_item_class(Fighter *);
extern float math_rand_float(void);
extern void pl_hitreact_step_knockback(void *, short *);
extern void pl_end_action_choose_state(Fighter *);
extern MotionData g_pl_motion_data[];
void pl_hitreact_phase4_slide(Fighter *p);

/* Hit reaction 28: loses the power form when defeated, then lies down */
void pl_hitreact_28_update(Fighter *fighter)
{
    if (fighter->hp < 0 && fighter->power_active) {
        pl_set_power_form_off(fighter);
        fighter->stones = 0;
    }
    fighter->hit_side = ((HitRec *)fighter->recv_rec)->hit_side;
    pl_change_state(fighter, PL_STATE_DOWN, fighter->hit_side);
}

/* Hit reaction 29, phase 0: bounces up from the ground */
void pl_hitreact_29_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CRUMPLE_FLIGHT);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->ground_mode = GROUND_AIR;
    cam_set_shake_ramp(10, 10);
    pl_hitreact_calc_launch_velocity(fighter);
    fighter->vel.y = 16.666666f;
    fighter->acc.y = -1.3888888f;
    fighter->pos.y = fighter->ground_height + -5.0f;
    fighter->timer = 0;
    if (fighter->hp < 0 && fighter->power_active) {
        pl_set_power_form_off(fighter);
        fighter->stones = 0;
    }
    fighter->step2++;
}

/* Hit reaction 29, phase 1: flight and second bounce */
void pl_hitreact_29_phase1(Fighter *fighter)
{
    if (fighter->timer == 0) {
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
        fighter->timer++;
    }
    if (pl_start_knockback_reaction(fighter)) {
        return;
    }
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        fighter->vel.x *= 0.5f;
        fighter->vel.z *= 0.5f;
        fighter->vel.y = 11.599999f;
        fighter->acc.y = -0.96999997f;
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BOUNCE_FRONT);
        fighter->step2++;
        cam_set_shake_ramp(10, 10);
        pl_spawn_floor_impact(fighter);
        pl_clear_status_timer(fighter);
        if (fighter->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        }
    }
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Hit reaction 29, phase 2: lands and lies down */
void pl_hitreact_29_phase2(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    pl_step_motion(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter)) {
        pl_change_state(fighter, PL_STATE_DOWN, 1);
    }
}

/* Hit reaction 29: phase dispatcher */
void pl_hitreact_29_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_hitreact_29_phase0(fighter);
        break;
    case 1:
        pl_hitreact_29_phase1(fighter);
        break;
    case 2:
        pl_hitreact_29_phase2(fighter);
        break;
    }
}

/* Hit state 4 (blocked hit), step 0: starts the block motion */
void pl_hitreact_phase4_init(Fighter *fighter)
{
    char block_count;

    fighter->hit_side = 0;
    if (((HitRec_2 *)fighter->recv_rec)->block_kind == 4 ||
        ((HitRec_2 *)fighter->recv_rec)->block_kind == 5 ||
        ((HitRec_2 *)fighter->recv_rec)->block_kind == 6) {
        pl_reduce_life_clamped(fighter);
    } else {
        hit_block_effect_noop(fighter, ((HitRec_2 *)fighter->recv_rec)->block_effect);
    }
    if (fighter->hp < 0) {
        fighter->ctrl = PL_CTRL_HIT;
        fighter->step = 0;
        fighter->step2 = fighter->step3 = fighter->work_b = 0;
        fighter->state_prev = fighter->state_id;
        fighter->state_id = PL_STATE_HIT;
        return;
    }
    fighter->state_flag = 1;
    pl_reset_pose(fighter);
    pl_timer_arm_forever(fighter);
    snd_block_se_noop(fighter->chara);
    if (++fighter->hitreact_count > 99) {
        fighter->hitreact_count = 99;
    }
    if (pl_get_held_item_class(fighter) == ITEM_CLASS_CARRY) {
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_CARRY);
    } else if (fighter->chara != CHARA_WANGTANG) {
        if (fighter->ground_mode == GROUND_STAND) {
            if (((HitRec_2 *)fighter->recv_rec)->reaction == 1 ||
                ((HitRec_2 *)fighter->recv_rec)->reaction == 4) {
                pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_A);
            } else {
                pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_B);
            }
        } else {
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_AIR);
        }
    } else {
        block_count = fighter->hitreact_count;
        if (block_count > 5) {
            block_count = 5;
        }
        if (fighter->ground_mode == GROUND_STAND) {
            if (((HitRec_2 *)fighter->recv_rec)->reaction == 1 ||
                ((HitRec_2 *)fighter->recv_rec)->reaction == 4) {
                if (k_hitreact_phase4_drop_chances[block_count] > RAND(32)) {
                    pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_A);
                    fighter->recoil_kind = 0;
                } else {
                    pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_B);
                    fighter->recoil_kind = 1;
                }
            } else if (fighter->recoil_kind == 0) {
                if (k_hitreact_phase4_drop_chances[block_count] > RAND(32)) {
                    pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_B);
                    fighter->recoil_kind = 0;
                } else {
                    pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_B);
                    fighter->recoil_kind = 1;
                }
            } else if (fighter->recoil_kind == 1) {
                if (k_hitreact_phase4_drop_chances[block_count] > RAND(32)) {
                    pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_B);
                    fighter->recoil_kind = 1;
                } else {
                    pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_B);
                    fighter->recoil_kind = 0;
                }
            } else {
                pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_B);
                fighter->recoil_kind = 0;
            }
        } else {
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_AIR);
            fighter->recoil_kind = 2;
        }
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->rot.y = (unsigned short)((*(short *)&fighter->push_heading) + ANGLE_180);
    fighter->target_yaw = (unsigned short)(fighter->rot.y + ANGLE_180);
    fighter->vel.y = fighter->acc.y = 0.0f;
    fighter->timer = 0;
    fighter->count_a = ((HitRec_2 *)fighter->recv_rec)->block_time;
    fighter->step2++;
}

/* Hit state 4 (blocked hit), step 1: starts the recovery motion */
void pl_hitreact_phase4_start_slide(Fighter *fighter)
{
    MotionKey *k;
    char i;
    char sum;

    if (fighter->chara != CHARA_WANGTANG) {
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_AIR_END);
    } else if (fighter->ground_mode == GROUND_STAND) {
        switch (fighter->recoil_kind) {
        case 0:
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_A_END);
            break;
        case 1:
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_B_END);
            break;
        case 2:
        default:
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_A_END);
            break;
        }
    } else {
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RECOIL_A_END);
    }
    i = fighter->key_index;
    k = g_pl_motion_data[fighter->slot].list[fighter->motion_bank] + fighter->motion_base + i;
    sum = k->frames;
    while (!k->flag) {
        sum += k->frames;
        i++;
        k = g_pl_motion_data[fighter->slot].list[fighter->motion_bank] + fighter->motion_base + i;
    }
    fighter->count_b = fighter->count_a - sum;
    if (fighter->count_b > 0) {
        fighter->motion_dirty_a = 0;
    }
    fighter->motion_dirty_b = fighter->count_b;
    fighter->step2++;
    pl_hitreact_phase4_slide(fighter);
}

/* Hit state 4 (blocked hit), step 2: slides back and ends */
void pl_hitreact_phase4_slide(Fighter *fighter)
{
    pl_hitreact_step_knockback(fighter, &fighter->timer);
    if (--fighter->count_b < 0) {
        pl_step_motion(fighter);
    }
    if (--fighter->count_a <= 0) {
        pl_end_action_choose_state(fighter);
    }
}

/* Blocked hit (step 4 of the hit state): hit stop and falling, then its own steps. */
void pl_hitreact_phase4_update(Fighter *fighter)
{
    if (fighter->hitstop) {
        fighter->hitstop--;
    }
    if (fighter->step2 <= 0 || fighter->hitstop == 0) {
        if (fighter->ground_mode != GROUND_AIR && !(fighter->ground_contact > 0.0f)) {
            fighter->fall_speed += fighter->gravity;
            fighter->pos.y += fighter->fall_speed;
        } else {
            fighter->fall_speed = 0.0f;
        }
        switch (fighter->step2) {
        case 0:
            pl_hitreact_phase4_init(fighter);
            break;
        case 1:
            pl_hitreact_phase4_start_slide(fighter);
            break;
        case 2:
            pl_hitreact_phase4_slide(fighter);
            break;
        }
    }
}
