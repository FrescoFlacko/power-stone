/* @unit 0c064a1c-0c06588c -extra=a=400 -macsave=1 */
#define OWN_g_frame_counter
#define OWN_g_players
#include "game/globals.h"

typedef struct {
    short frame;
    short f2;
    signed char f4;
    Vec3 pos;
    Vec3 rot;
} FxEntry;
typedef struct {
    signed char idx;
    signed char part;
} FxRef;
extern Fighter g_players[2];
extern signed char pl_step_motion(Fighter *);
extern int math_atan_angle16(float x);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern void pl_start_motion(Fighter *, int, int);
extern signed char pl_landed(Fighter *, float);
extern char pl_get_hit_count_of_opponent(void *);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_change_state(Fighter *, int, int);
extern int pl_angle_to_opponent(Fighter *p);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void pl_apply_motion_translation(Fighter *);
extern void pl_end_action_choose_state(Fighter *);
extern void cam_set_shake_ramp(int, int);
extern int g_frame_counter;
extern FxEntry k_pl_mode13_fx_entries[];
extern FxRef k_pl_mode13_fx_refs[][2][2][2];
extern void pl_set_jump_to_opponent(void *, float, float);
extern void snd_play_jump_se(int, int);
extern void pl_spawn_floor_impact(void *);
extern void pl_turn_to_opponent(Fighter *, int);
extern void pl_set_velocity_forward(Fighter *p, float speed, int frames);
extern void fx_spawn_effect_at_point(int, Vec3 *);
extern signed char hit_probe_step_max(Fighter *p, float max, float *out);
extern void fx_spawn_on_player_part(int, int, int, int, char, int, Vec3 *, Vec3 *);

void pl_mode10_dive_phase0(Fighter *p)
{
    float d;

    p->special_flag = 2;
    if (pl_step_motion(p)) {
        d = g_fighter_distance;
        if (d == 0.0f) {
            d = 0.00999999978f;
        }
        p->move_speed = p->pos.y - p->opponent->pos.y - 50.0f;
        p->rot.x = (math_atan_angle16(p->move_speed / d) + 0x4000) & 0xffff;
        p->vel.y = math_sin_angle16(0x14000 - p->rot.x) * 25.0f;
        p->move_speed = math_cos_angle16(0x14000 - p->rot.x) * 25.0f;
        p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * p->move_speed;
        p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * p->move_speed;
        p->acc.y = p->acc.x = p->acc.z = 0.0f;
        pl_start_motion(p, 1, 72);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        thunk_math_mat_get_translate(&g_players[p->slot].body[g_players[p->slot].power_form][2],
                                     &p->pos);
        p->timer = 40;
        p->count_c = 2;
        p->step++;
    }
}

void pl_mode10_dive_phase1(Fighter *p)
{
    if (p->count_c) {
        p->special_flag = 2;
        p->count_c--;
    }
    pl_step_motion(p);
    if (pl_landed(p, 0.0f) || pl_get_hit_count_of_opponent(p) == 2) {
        p->rot.x = p->rot.z = 0;
        pl_start_motion(p, 0, 8);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->vel.x = -(math_cos_angle16(0x14000 - p->rot.y) * 3.0f);
        p->vel.z = -(math_sin_angle16(0x14000 - p->rot.y) * 3.0f);
        p->vel.y = 10.0f;
        p->acc.y = -1.2249999f;
        p->acc.x = p->acc.z = 0;
        p->step = 3;
        return;
    }
    if (--p->timer == 0) {
        p->rot.x = p->rot.z = 0;
        pl_start_motion(p, 1, 53);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step++;
    }
    pl_apply_velocity(p);
}

void pl_mode10_dive_phase2(Fighter *p)
{
    if (pl_step_motion(p))
        pl_change_state(p, 14, 0);
}

void pl_mode10_phase3(Fighter *p)
{
    pl_step_motion(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_change_state(p, 6, 0);
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_mode10_dive_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_mode10_dive_phase0(p);
        break;
    case 1:
        pl_mode10_dive_phase1(p);
        break;
    case 2:
        pl_mode10_dive_phase2(p);
        break;
    case 3:
        pl_mode10_phase3(p);
        break;
    }
}

void pl_mode08_09_enter_v0(Fighter *p)
{
    p->rot.y = pl_angle_to_opponent(p);
    pl_start_motion(p, 1, 162);
}

void pl_mode08_09_enter_v1(Fighter *p)
{
    p->rot.y = pl_angle_to_opponent(p);
    pl_start_motion(p, 1, 71);
    if (p->chara == 8) {
        p->effect_flag_c = 2;
    }
}

void pl_mode08_enter(Fighter *p)
{
    switch (p->f721e) {
    case 0:
        pl_mode08_09_enter_v0(p);
        break;
    case 1:
        pl_mode08_09_enter_v1(p);
        break;
    }
}

void pl_mode08_09_phase0_launch(Fighter *p)
{
    if (pl_step_motion(p)) {
        if (p->chara == 7) {
            pl_start_motion(p, 1, 163);
            p->motion_dirty_a = p->motion_dirty_b = 1;
            p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * 25.0f;
            p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * 25.0f;
            p->vel.y = -(math_cos_angle16(4551) * 25.0f);
        } else {
            float d = g_fighter_distance;
            unsigned short angle;
            if (d >= 200.0f) {
                d = 200.0f;
            }
            if (d == 0.0f) {
                d = 0.01f;
            }
            p->move_speed = (p->pos.y - p->opponent->pos.y) + -50.0f;
            angle = math_atan_angle16(p->move_speed / d);
            angle += 0x4000;
            p->rot.x = angle;
            if (p->rot.x < 25486) {
                p->rot.x = 25486;
            }
            p->vel.y = math_sin_angle16(0x14000 - p->rot.x) * 25.0f;
            p->move_speed = math_cos_angle16(0x14000 - p->rot.x) * 25.0f;
            p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * p->move_speed;
            p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * p->move_speed;
            p->acc.y = p->acc.x = p->acc.z = 0.0f;
            pl_start_motion(p, 1, 163);
            p->motion_dirty_a = p->motion_dirty_b = 1;
            thunk_math_mat_get_translate(&g_players[p->slot].body[g_players[p->slot].power_form][2],
                                         &p->pos);
        }
        p->timer = 40;
        p->count_c = 2;
        p->step++;
    }
}

void pl_mode08_09_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (p->chara == 7) {
        if (pl_landed(p, 0.0f)) {
            p->rot.z = 0;
            p->rot.x = 0;
            pl_start_motion(p, 1, 164);
            p->motion_dirty_a = p->motion_dirty_b = (p->motion_dirty_a, 1);
            p->step = 6;
        }
    } else {
        if (p->hit_count && pl_get_hit_count_of_opponent(p)) {
            pl_start_motion(p, 1, 170);
            p->motion_dirty_a = p->motion_dirty_b = (p->motion_dirty_a, 1);
            p->vel.x = -(math_cos_angle16(0x14000 - p->rot.y) * 5.0f);
            p->vel.z = -(math_sin_angle16(0x14000 - p->rot.y) * 5.0f);
            p->vel.y = 15.0f;
            p->acc.y = -1.1999999f;
            p->acc.x = p->acc.z = 0.0f;
            p->rot.x = p->rot.z = 0;
            p->step = 5;
            return;
        }
        if (pl_landed(p, 0.0f)) {
            p->rot.z = 0;
            p->rot.x = 0;
            p->pos.y = p->ground_height;
            pl_start_motion(p, 1, 171);
            p->motion_dirty_a = p->motion_dirty_b = (p->motion_dirty_a, 1);
            p->step = 6;
            return;
        }
        if (--p->timer == 0) {
            p->rot.z = 0;
            p->rot.x = 0;
            pl_start_motion(p, 1, 53);
            p->motion_dirty_a = p->motion_dirty_b = (p->motion_dirty_a, 1);
            p->step++;
        }
    }
    pl_apply_velocity(p);
}

void pl_wait_anim_end_to_state14(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_change_state(p, 14, 0);
    }
}

void pl_mode08_09_phase2_fall(Fighter *p)
{
    pl_step_motion(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        cam_set_shake_ramp(10, 10);
        p->ground_mode = 3;
        p->step++;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_mode08_09_phase4(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->f7205 = 1;
        pl_change_state(p, 16, 0);
    }
}

void pl_mode08_09_phase5_fall(Fighter *p)
{
    pl_step_motion(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_change_state(p, 6, 0);
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_wait_anim_end_move(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
        return;
    }
    pl_apply_motion_translation(p);
}

void pl_mode08_09_update_v0(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_mode08_09_phase0_launch(p);
        break;
    case 1:
        pl_mode08_09_phase1(p);
        break;
    case 2:
        pl_wait_anim_end_to_state14(p);
        break;
    case 3:
        pl_mode08_09_phase2_fall(p);
        break;
    case 4:
        pl_mode08_09_phase4(p);
        break;
    case 5:
        pl_mode08_09_phase5_fall(p);
        break;
    case 6:
        pl_wait_anim_end_move(p);
        break;
    }
}

void pl_mode08_09_update_v1(Fighter *p)
{
    p->pos.y += 3.0f;
    if (pl_step_motion(p)) {
        p->held_kind = 0;
        pl_end_action_choose_state(p);
    }
    if (p->chara == 9 && p->motion_frame == 37) {
        p->held_kind = 0;
        pl_end_action_choose_state(p);
    }
}

void pl_mode08_update(Fighter *p)
{
    switch (p->f721e) {
    case 0:
        pl_mode08_09_update_v0((Fighter *)p);
        break;
    case 1:
        pl_mode08_09_update_v1(p);
        break;
    }
}

void pl_mode09_enter(Fighter *p)
{
    switch (p->f721e) {
    case 0:
        pl_mode08_09_enter_v0((void *)p);
        break;
    case 1:
        pl_mode08_09_enter_v1((void *)p);
        break;
    }
}

void pl_mode09_update(Fighter *p)
{
    switch (p->f721e) {
    case 0:
        pl_mode08_09_update_v0((Fighter *)p);
        break;
    case 1:
        pl_mode08_09_update_v1(p);
        break;
    }
}

void pl_mode11_enter(Fighter *p)
{
    pl_start_motion(p, 1, 156);
    snd_play_jump_se(p->slot, 1);
}

void pl_mode11_phase0(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_start_motion(p, 1, 157);
        p->motion_dirty_a = p->motion_dirty_b = (p->motion_dirty_a, 1);
        p->effect_flag_b = (p->motion_dirty_a, 1);
        p->effect_flag_c = (p->motion_dirty_a, 1);
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        pl_turn_to_opponent(p, 0x1555);
        if (p->chara != 4) {
            pl_set_velocity_forward(p, 30.0f, 44);
        } else {
            pl_set_velocity_forward(p, 15.0f, 84);
        }
        p->f7243 = 4;
        p->step++;
    }
}

void pl_mode11_phase1(Fighter *p)
{
    if (!(g_frame_counter & 3)) {
        fx_spawn_effect_at_point(p->slot, &p->pos);
    }
    if (hit_probe_step_max(p, 60.0f, &p->move_speed) == 2) {
        if (--p->f7243 == 0) {
            p->pos.y += p->move_speed;
            p->f7243 = 4;
        }
    } else {
        p->f7243 = 4;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (pl_step_motion(p) || --p->timer == 0) {
        pl_end_action_choose_state(p);
    }
}

void pl_mode11_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_mode11_phase0(p);
        break;
    case 1:
        pl_mode11_phase1(p);
        break;
    }
}

void pl_mode12_enter(Fighter *p)
{
    pl_start_motion(p, 1, 159);
}

void pl_mode12_phase0(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_start_motion(p, 1, 160);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        pl_turn_to_opponent(p, 0x4000);
        if (p->chara == 5 || p->chara == 9) {
            pl_set_jump_to_opponent(p, 40.0f, -2.6f);
        } else {
            pl_set_jump_to_opponent(p, 35.0f, -3.5f);
        }
        p->step++;
    }
}

void pl_mode12_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        if (p->chara == 5 || p->chara == 9) {
            pl_spawn_floor_impact(p);
            pl_start_motion(p, 1, 161);
            p->motion_dirty_a = p->motion_dirty_b = 1;
            p->step = 3;
        } else {
            if (p->chara == 4) {
                pl_spawn_floor_impact(p);
                if (1U) {
                } else
                    return;
            } else if (p->hit_count && pl_get_hit_count_of_opponent(p)) {
                pl_change_state(p, 6, 0);
                return;
            } else {
            }
            pl_start_motion(p, 1, 161);
            p->motion_dirty_a = p->motion_dirty_b = 1;
            p->step++;
        }
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_wait_anim_end_c(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_mode12_phase3(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->f7205 = 1;
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        pl_change_state(p, 16, 0);
        p->motion_dirty_a = p->motion_dirty_b = 1;
    }
}

void pl_mode12_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_mode12_phase0(p);
        break;
    case 1:
        pl_mode12_phase1(p);
        break;
    case 2:
        pl_wait_anim_end_c(p);
        break;
    case 3:
        pl_mode12_phase3(p);
        break;
    }
}

void pl_mode13_enter(Fighter *p)
{
    switch (p->f721e) {
    case 0:
        pl_start_motion(p, 1, 74);
        break;
    case 1:
        pl_start_motion(p, 1, 57);
        break;
    }
    p->count_b = 0;
}

void pl_mode13_update(Fighter *p)
{
    int side = (1 - p->pad_no) & 1;
    int i;
    FxRef *r;
    FxEntry *e;

    p->count_b++;
    switch (p->f721e) {
    case 0:
        r = k_pl_mode13_fx_refs[p->chara][side][0];
        for (i = 0; i < 2; i++) {
            if (r[i].idx >= 0) {
                e = &k_pl_mode13_fx_entries[r[i].idx];
                if (e->frame == p->count_b) {
                    fx_spawn_on_player_part(p->slot, 0, e->f4, r[i].part, e->f2, 82, &e->pos,
                                            &e->rot);
                }
            }
        }
        break;
    case 1:
        r = k_pl_mode13_fx_refs[p->chara][side][1];
        for (i = 0; i < 2; i++) {
            if (r[i].idx >= 0) {
                e = &k_pl_mode13_fx_entries[r[i].idx];
                if (e->frame == p->count_b) {
                    fx_spawn_on_player_part(p->slot, 0, e->f4, r[i].part, e->f2, 82, &e->pos,
                                            &e->rot);
                }
            }
        }
        break;
    }
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
        p->motion_dirty_a = p->motion_dirty_b = 1;
    }
}

void pl_mode14_enter(Fighter *p)
{
    if (p->f7205) {
        pl_start_motion(p, 1, 76);
    } else {
        pl_start_motion(p, 1, 75);
    }
}
