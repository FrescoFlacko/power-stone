/* @unit 0c0921bc-0c092894 -macsave=1 -extra=a=400 */
#include "game/globals.h"

typedef struct {
    char pad0[6];
    char f6;
} HitRec;
typedef struct {
    char pad0[6];
    unsigned char f6;
    char pad7[3];
    unsigned char f10;
    unsigned char f11;
    char padc[3];
    char f15;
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
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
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

void pl_hitreact_28_update(Fighter *p)
{
    if (p->hp < 0 && p->f71f3) {
        pl_set_power_form_off(p);
        p->stones = 0;
    }
    p->f7205 = ((HitRec *)p->recv_rec)->f6;
    pl_change_state(p, 15, p->f7205);
}

void pl_hitreact_29_phase0(Fighter *p)
{
    pl_start_motion(p, 2, 111);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->ground_mode = 2;
    cam_set_shake_ramp(10, 10);
    pl_hitreact_calc_launch_velocity(p);
    p->vel.y = 16.666666f;
    p->acc.y = -1.3888888f;
    p->pos.y = p->ground_height + -5.0f;
    p->timer = 0;
    if (p->hp < 0 && p->f71f3) {
        pl_set_power_form_off(p);
        p->stones = 0;
    }
    p->step2++;
}

void pl_hitreact_29_phase1(Fighter *p)
{
    if (p->timer == 0) {
        pl_spawn_floor_impact(p);
        pl_clear_status_timer(p);
        if (p->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&p->pos, p->rot.y);
        }
        p->timer++;
    }
    if (pl_start_knockback_reaction(p)) {
        return;
    }
    if (p->vel.y < 0.0f && pl_landed(p)) {
        p->vel.x *= 0.5f;
        p->vel.z *= 0.5f;
        p->vel.y = 11.599999f;
        p->acc.y = -0.96999997f;
        pl_start_motion(p, 2, 131);
        p->step2++;
        cam_set_shake_ramp(10, 10);
        pl_spawn_floor_impact(p);
        pl_clear_status_timer(p);
        if (p->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&p->pos, p->rot.y);
        }
    }
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_hitreact_29_phase2(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    pl_step_motion(p);
    if (p->vel.y < 0.0f && pl_landed(p)) {
        pl_change_state(p, 15, 1);
    }
}

void pl_hitreact_29_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_hitreact_29_phase0(p);
        break;
    case 1:
        pl_hitreact_29_phase1(p);
        break;
    case 2:
        pl_hitreact_29_phase2(p);
        break;
    }
}

void pl_hitreact_phase4_init(Fighter *p)
{
    char n;

    p->f7205 = 0;
    if (((HitRec_2 *)p->recv_rec)->f11 == 4 || ((HitRec_2 *)p->recv_rec)->f11 == 5 ||
        ((HitRec_2 *)p->recv_rec)->f11 == 6) {
        pl_reduce_life_clamped(p);
    } else {
        hit_block_effect_noop(p, ((HitRec_2 *)p->recv_rec)->f15);
    }
    if (p->hp < 0) {
        p->ctrl = 1;
        p->step = 0;
        p->step2 = p->f0c = p->f0d = 0;
        p->state_prev = p->state_id;
        p->state_id = 27;
        return;
    }
    p->state_flag = 1;
    pl_reset_pose(p);
    pl_timer_arm_forever(p);
    snd_block_se_noop(p->chara);
    if (++p->f7210 > 99) {
        p->f7210 = 99;
    }
    if (pl_get_held_item_class(p) == 1) {
        pl_start_motion(p, 0, 91);
    } else if (p->chara != 2) {
        if (p->ground_mode == 0) {
            if (((HitRec_2 *)p->recv_rec)->f6 == 1 || ((HitRec_2 *)p->recv_rec)->f6 == 4) {
                pl_start_motion(p, 0, 33);
            } else {
                pl_start_motion(p, 0, 35);
            }
        } else {
            pl_start_motion(p, 0, 37);
        }
    } else {
        n = p->f7210;
        if (n > 5) {
            n = 5;
        }
        if (p->ground_mode == 0) {
            if (((HitRec_2 *)p->recv_rec)->f6 == 1 || ((HitRec_2 *)p->recv_rec)->f6 == 4) {
                if (k_hitreact_phase4_drop_chances[n] > RAND(32)) {
                    pl_start_motion(p, 0, 33);
                    p->f7217 = 0;
                } else {
                    pl_start_motion(p, 0, 35);
                    p->f7217 = 1;
                }
            } else if (p->f7217 == 0) {
                if (k_hitreact_phase4_drop_chances[n] > RAND(32)) {
                    pl_start_motion(p, 0, 35);
                    p->f7217 = 0;
                } else {
                    pl_start_motion(p, 0, 35);
                    p->f7217 = 1;
                }
            } else if (p->f7217 == 1) {
                if (k_hitreact_phase4_drop_chances[n] > RAND(32)) {
                    pl_start_motion(p, 0, 35);
                    p->f7217 = 1;
                } else {
                    pl_start_motion(p, 0, 35);
                    p->f7217 = 0;
                }
            } else {
                pl_start_motion(p, 0, 35);
                p->f7217 = 0;
            }
        } else {
            pl_start_motion(p, 0, 37);
            p->f7217 = 2;
        }
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->rot.y = (unsigned short)((*(short *)&p->f72a8) + 0x8000);
    p->target_yaw = (unsigned short)(p->rot.y + 0x8000);
    p->vel.y = p->acc.y = 0.0f;
    p->timer = 0;
    p->count_a = ((HitRec_2 *)p->recv_rec)->f10;
    p->step2++;
}

void pl_hitreact_phase4_start_slide(Fighter *p)
{
    MotionKey *k;
    char i;
    char sum;

    if (p->chara != 2) {
        pl_start_motion(p, 0, 38);
    } else if (p->ground_mode == 0) {
        switch (p->f7217) {
        case 0:
            pl_start_motion(p, 0, 34);
            break;
        case 1:
            pl_start_motion(p, 0, 36);
            break;
        case 2:
        default:
            pl_start_motion(p, 0, 34);
            break;
        }
    } else {
        pl_start_motion(p, 0, 34);
    }
    i = p->key_index;
    k = g_pl_motion_data[p->slot].list[p->motion_bank] + p->motion_base + i;
    sum = k->frames;
    while (!k->flag) {
        sum += k->frames;
        i++;
        k = g_pl_motion_data[p->slot].list[p->motion_bank] + p->motion_base + i;
    }
    p->count_b = p->count_a - sum;
    if (p->count_b > 0) {
        p->motion_dirty_a = 0;
    }
    p->motion_dirty_b = p->count_b;
    p->step2++;
    pl_hitreact_phase4_slide(p);
}

void pl_hitreact_phase4_slide(Fighter *p)
{
    pl_hitreact_step_knockback(p, &p->timer);
    if (--p->count_b < 0) {
        pl_step_motion(p);
    }
    if (--p->count_a <= 0) {
        pl_end_action_choose_state(p);
    }
}

void pl_hitreact_phase4_update(Fighter *p)
{
    if (p->hitstop) {
        p->hitstop--;
    }
    if (p->step2 <= 0 || p->hitstop == 0) {
        if (p->ground_mode != 2 && !(p->ground_contact > 0.0f)) {
            p->fall_speed += p->gravity;
            p->pos.y += p->fall_speed;
        } else {
            p->fall_speed = 0.0f;
        }
        switch (p->step2) {
        case 0:
            pl_hitreact_phase4_init(p);
            break;
        case 1:
            pl_hitreact_phase4_start_slide(p);
            break;
        case 2:
            pl_hitreact_phase4_slide(p);
            break;
        }
    }
}
