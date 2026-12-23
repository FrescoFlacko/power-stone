/* @unit 0c0641a0-0c064a1c @fill 00 -macsave=1 -extra=a=400 */

#define OWN_pl_set_jump_to_opponent
#define OWN_g_players
#define OWN_pl_mode07_update
#define OWN_pl_mode10_enter
#define OWN_pl_mode10_update
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"

typedef struct Player {
    char pad0[0x3 - 0x0];
    char slot;
    char kind;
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
    short fec;
    char padee[0x108 - 0xee];
    char f108;
    char pad109[0x274 - 0x109];
    float f274;
    char pad278[0x2d4 - 0x278];
    float f2d4;
    char pad2d8;
    char f2d9;
    char pad2da[0x300 - 0x2da];
    Joint mats[8][20];
    char pad7100[0x710b - 0x7100];
    char f710b;
    char f710c;
    char pad710d[0x719e - 0x710d];
    unsigned short f719e;
    char pad71a0[0x71a8 - 0x71a0];
    char f71a8;
    char f71a9;
    char pad71aa[0x71bc - 0x71aa];
    char f71bc;
    char pad71bd[0x71c8 - 0x71bd];
    GameObject *item;
    GameObject *target;
    char pad71d0[0x71f1 - 0x71d0];
    char f71f1;
    char pad71f2[0x7236 - 0x71f2];
    char f7236;
    char pad7237[0x7254 - 0x7237];
    float jump[2];
    char pad725c[0x72d0 - 0x725c];
} Player;

extern Player g_players[2];
extern void pl_start_motion(void *, char, int);
extern void pl_set_velocity_forward(Fighter *, int, float);

void pl_set_jump_to_opponent(Player *p, float speed, float gravity)
{
    float dist, t, height;

    dist = g_fighter_distance;
    if (p->kind == 4) {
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
    t = -(speed / gravity);
    height = (speed * t - gravity * t * t) / 2.0f;
    p->jump[0] = height + _builtin_fabsf(p->pos.y - p->opponent->pos.y);
    p->jump[1] = math_signed_sqrt(p->jump[0] * 2.0f / -gravity) + t;
    dist /= p->jump[1];
    p->vel.x = math_cos_angle16(0x14000 - p->angle) * dist;
    p->vel.z = math_sin_angle16(0x14000 - p->angle) * dist;
    p->vel.y = speed;
    p->acc.y = gravity;
    p->acc.x = p->acc.z = 0.0f;
}

void pl_mode07_phase0(Player *p)
{
    p->f2d9 = 2;
    pl_step_motion((Fighter *)p);
    if (--p->fec <= 0) {
        p->f71bc = 2;
        p->angle = pl_angle_to_opponent((Fighter *)p);
        switch (p->kind) {
        case 3:
            pl_set_jump_to_opponent(p, 35.0f, -3.5f);
            break;
        case 5:
            pl_set_jump_to_opponent(p, 45.0f, -2.8f);
            break;
        default:
            pl_set_jump_to_opponent(p, 35.0f, -3.5f);
            break;
        }
        pl_start_motion(p, 1, 151);
        p->f71a8 = p->f71a9 = 1;
        p->fec = 2;
        p->step++;
    }
}

void pl_update_hit_reaction(Player *p)
{
    if (--p->fec > 0) {
        p->f2d9 = 2;
    }
    pl_step_motion((Fighter *)p);
    if (p->f274 < 0.0f) {
        p->vel.y /= 2.0f;
    }
    if (p->kind == 4) {
        if (p->vel.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
            pl_spawn_floor_impact(p);
            cam_set_shake_ramp(30, 20);
            pl_start_motion(p, 1, 152);
            p->step = 3;
            p->f71a8 = p->f71a9 = 1;
            return;
        }
    } else if (p->kind == 5) {
        if (p->vel.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
            pl_spawn_hit_effect_with_se((Fighter *)p);
            p->angle = (unsigned short)(p->angle + 0x8000);
            pl_start_motion(p, 1, 152);
            p->step = 3;
            p->f71a8 = p->f71a9 = 1;
            return;
        }
    } else {
        if (p->vel.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
            if (p->f108 && pl_get_hit_count_of_opponent(p)) {
                if (p->kind == 7) {
                    pl_start_motion(p, 1, 152);
                    p->f71a8 = p->f71a9 = 1;
                    p->step = 3;
                    return;
                }
                if (p->kind != 2) {
                    p->angle = (unsigned short)(p->angle + 0x8000);
                }
                pl_change_state((Fighter *)p, 6, 0);
                return;
            }
            if (p->kind == 7) {
                pl_change_state((Fighter *)p, 6, 0);
                return;
            }
            if (p->kind != 2) {
                p->angle = (unsigned short)(p->angle + 0x8000);
            }
            pl_start_motion(p, 1, 152);
            p->f71a8 = p->f71a9 = 1;
            pl_spawn_hit_effect_with_se((Fighter *)p);
            p->f710b = 1;
            p->fec = 35;
            p->step++;
            return;
        }
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_mode07_phase2(Player *p)
{
    int delta, step;

    if (p->fec < 20 && p->fec) {
        delta = (unsigned short)(pl_angle_to_opponent((Fighter *)p) - p->angle);
        if (delta & 0x8000) {
            delta |= 0xffff0000;
        }
        step = delta / p->fec;
        p->angle = (unsigned short)(p->angle + step);
    }
    if (p->fec) {
        p->fec--;
    }
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_mode07_phase3(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    pl_apply_motion_translation((Fighter *)p);
}

void pl_mode07_update(Player *p)
{
    switch (p->step) {
    case 0:
        pl_mode07_phase0(p);
        break;
    case 1:
        pl_update_hit_reaction(p);
        break;
    case 2:
        pl_mode07_phase2(p);
        break;
    case 3:
        pl_mode07_phase3(p);
        break;
    }
}

void pl_mode10_alt_enter(Player *p)
{
    pl_start_motion(p, 2, 90);
}

void pl_mode10_alt_phase0(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_start_motion(p, 2, 91);
        p->step++;
        return;
    }
    if (p->f719e == 9) {
        if (p->target && p->target->mode == 5) {
            obj_set_mode_owner(p->target, 18, p->slot);
            snd_play_stage_obj_se(0, p->slot, 0);
        } else {
            p->f7236 = 0;
            pl_end_action_choose_state((Fighter *)p);
        }
        snd_play_side_se(p->slot, 14);
    }
    pl_apply_motion_translation((Fighter *)p);
}

void pl_mode10_alt_phase1(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_start_motion(p, 1, 86);
        p->f7236 = 0;
        p->step++;
        return;
    }
    pl_apply_motion_translation((Fighter *)p);
}

void pl_mode10_alt_phase2(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    pl_apply_motion_translation((Fighter *)p);
}

void pl_mode10_alt_update(Player *p)
{
    switch (p->step) {
    case 0:
        pl_mode10_alt_phase0(p);
        break;
    case 1:
        pl_mode10_alt_phase1(p);
        break;
    case 2:
        pl_mode10_alt_phase2(p);
        break;
    }
}

void pl_mode10_enter(Player *p)
{
    if (p->kind == 4 || p->kind == 5 || p->kind == 9 || p->f71f1 != 0) {
        pl_mode10_alt_enter(p);
        return;
    }
    if (p->item) {
        if (obj_can_interact(p->item, 1, p->slot)) {
            p->angle = math_angle_between_points_xz(&p->pos, &p->item->pos);
            p->pos.x = p->item->pos.x;
            p->pos.z = p->item->pos.z;
        }
    }
    snd_play_side_se(p->slot, 14);
    p->f2d9 = 2;
    pl_start_motion(p, 1, 147);
    p->fec = 20;
}

void pl_mode10_phase0(Player *p)
{
    int d;
    int e;

    p->f2d9 = 2;
    if (p->fec) {
        d = (unsigned short)(pl_angle_to_opponent((Fighter *)p) - (e = p->angle));
        d /= p->fec;
        e += d;
        p->angle = (unsigned short)e;
        p->fec--;
    }
    if (pl_step_motion((Fighter *)p)) {
        p->f71bc = 2;
        p->pos.y += 50.0f;
        p->angle = pl_angle_to_opponent((Fighter *)p);
        pl_set_velocity_forward((Fighter *)p, 30, 30.0f);
        p->acc.y = -1.5f;
        pl_start_motion(p, 1, 148);
        p->f71a8 = p->f71a9 = 1;
        p->f710c = p->f710b = (p->f71a8, 1);
        snd_play_floor_step_se(p->slot, 0);
        p->step++;
    }
    pl_snap_to_climb_obj_kind1((Fighter *)p, 0.0f);
}

void pl_mode10_phase1(Player *p)
{
    Vec3 v;

    if (p->kind != 2 && (g_frame_counter & 3) == 0) {
        thunk_math_mat_get_translate(&g_players[p->slot].mats[g_players[p->slot].f71f1][18], &v);
        v.y = p->f2d4;
        fx_spawn_effect_at_point(p->slot, &v);
    }
    if (p->fec) {
        pl_apply_velocity((Fighter *)p);
        pl_apply_acceleration((Fighter *)p);
        p->fec--;
    }
    if (pl_step_motion((Fighter *)p)) {
        pl_start_motion(p, 1, 149);
        p->f710b = 1;
        p->f710c = 1;
        p->step++;
    }
}

void pl_wait_anim_end_b(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_mode10_update(Player *p)
{
    if (p->kind == 4 || p->kind == 5 || p->kind == 9 || p->f71f1 != 0) {
        pl_mode10_alt_update(p);
        return;
    }
    switch (p->step) {
    case 0:
        pl_mode10_phase0(p);
        break;
    case 1:
        pl_mode10_phase1(p);
        break;
    case 2:
        pl_wait_anim_end_b(p);
        break;
    }
}
