/* @unit 0c063318-0c0641a0 -extra=a=400 -macsave=1 */
#include "game/globals.h"

typedef struct {
    short count;
    signed char used;
} Work;
extern int obj_can_interact(GameObject *o, int mode, int slot);
extern signed char obj_touched_by_slot(GameObject *o, int slot);
extern void obj_set_mode_owner(GameObject *, int, int);
extern void snd_play_side_se(int side, int id);
extern char pl_get_hit_count_of_opponent(void *p);
extern signed char pl_step_motion(Fighter *);
extern signed char pl_landed(Fighter *, float);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_end_action_choose_state(Fighter *);
extern void pl_change_state(Fighter *, int, int);
extern void pl_start_motion(void *p, char bank, int motion);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern char hit_probe_step_list(void *, float, void *);
extern void pl_spawn_hit_effect_with_se(Fighter *);
extern void pl_apply_motion_translation(Fighter *p);
extern int pl_angle_to_opponent(Fighter *p);
extern void snd_play_char_voice(Fighter *p, int id);
extern void cam_set_shake_ramp(int a, int b);
extern int pl_snap_to_climb_obj_kind1(Fighter *, float);
extern int math_angle_between_points_xz(Vec3 *a, Vec3 *b);

int pl_near_obj_set_mode12(Fighter *p)
{
    GameObject *o = p->near_obj;

    if (o && obj_can_interact(o, 7, p->slot) && obj_touched_by_slot(o, p->slot)) {
        obj_set_mode_owner(o, 12, p->slot);
        snd_play_side_se(p->slot, 35);
        return 1;
    }
    return 0;
}

int pl_near_obj_set_mode11(Fighter *p)
{
    GameObject *o = p->near_obj;

    if (o && obj_can_interact(o, 7, p->slot) && obj_touched_by_slot(o, p->slot)) {
        obj_set_mode_owner(o, 11, p->slot);
        snd_play_side_se(p->slot, 35);
        return 1;
    }
    return 0;
}

int pl_near_obj_set_mode10(Fighter *p)
{
    GameObject *o = p->near_obj;

    if (o && obj_can_interact(o, 7, p->slot) && obj_touched_by_slot(o, p->slot)) {
        obj_set_mode_owner(o, 10, p->slot);
        snd_play_side_se(p->slot, 35);
        return 1;
    }
    return 0;
}

char pl_held_item_set_mode15(Fighter *p)
{
    if (p->held_obj) {
        if (p->held_obj->kind == 6) {
            if (p->held_obj->mode == 5) {
                obj_set_mode_owner(p->held_obj, 15, p->slot);
                return 1;
            }
        }
    }
    return 0;
}

char pl_held_item_fire(Fighter *p)
{
    if (p->held_obj) {
        if (p->held_obj->kind == 6) {
            if (p->held_obj->mode == 5 || p->held_obj->mode == 14) {
                obj_set_mode_owner(p->held_obj, 14, p->slot);
                return 1;
            }
        }
    }
    return 0;
}

char pl_held_item_release(Fighter *p)
{
    if (p->held_obj) {
        p->held_kind = 0;
        obj_set_mode_owner(p->held_obj, 4, p->slot);
        p->held_obj = 0;
        return 1;
    }
    return 0;
}

void pl_start_motion_10(Fighter *p)
{
    pl_start_motion(p, 1, 10);
}

void pl_mode01_03_update_v0(Fighter *p)
{
    if (p->vel.y <= 0.0f && pl_landed(p, 0.0f)) {
        pl_change_state(p, 6, 0);
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_mode01_03_enter_v1(Fighter *p)
{
    pl_start_motion(p, 1, 12);
    p->timer = 8;
}

void pl_mode01_03_update_v1(Fighter *p)
{
    char hits;

    switch (p->step) {
    case 0:
        pl_step_motion(p);
        if (--p->timer == 0) {
            p->vel.y = -17.5f;
            p->acc.y = 0.0f;
            if (p->move_class == 3) {
                p->vel.x += math_cos_angle16(0x14000 - p->rot.y) * 17.5f;
                p->vel.z += math_sin_angle16(0x14000 - p->rot.y) * 17.5f;
            } else {
                p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * 17.5f;
                p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * 17.5f;
            }
            p->step++;
        }
        break;
    case 1:
        pl_step_motion(p);
        hits = pl_get_hit_count_of_opponent(p);
        if (!(char)hits && hit_probe_step_list(p, 60.0f, (Vec3 *)&p->move_speed) == 1) {
            pl_start_motion(p, 2, 205);
            p->timer = 9;
            p->motion_dirty_a = p->motion_dirty_b = 1;
            p->vel.x = -(math_cos_angle16(0x14000 - p->rot.y) * 6.0f);
            p->vel.z = -(math_sin_angle16(0x14000 - p->rot.y) * 6.0f);
            p->vel.y = 15.0f;
            p->acc.y = -1.2249999f;
            p->acc.x = p->acc.z = 0.0f;
            p->step++;
            return;
        }
        if ((char)hits == 2) {
            pl_start_motion(p, 0, 8);
            p->motion_dirty_a = p->motion_dirty_b = 1;
            p->vel.x = -(math_cos_angle16(0x14000 - p->rot.y) * 4.5f);
            p->vel.z = -(math_sin_angle16(0x14000 - p->rot.y) * 4.5f);
            p->vel.y = 14.0f;
            p->acc.y = -2.5f;
            p->acc.x = p->acc.z = 0.0f;
            p->step = 3;
            return;
        }
        if (pl_landed(p, 0.0f)) {
            pl_change_state(p, 6, 0);
            return;
        }
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        break;
    case 2:
        if (pl_step_motion(p) || --p->timer == 0) {
            p->step++;
        }
        break;
    case 3:
        pl_step_motion(p);
        if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
            pl_change_state(p, 6, 0);
            return;
        }
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        break;
    }
}

void pl_mode01_03_enter(Fighter *p)
{
    switch (p->f721e) {
    case 0:
        pl_start_motion_10(p);
        break;
    case 1:
        pl_mode01_03_enter_v1(p);
        break;
    }
}

void pl_mode01_03_update(Fighter *p)
{
    switch (p->f721e) {
    case 0:
        pl_mode01_03_update_v0(p);
        break;
    case 1:
        pl_mode01_03_update_v1(p);
        break;
    }
}

void pl_mode04_enter(Fighter *p)
{
    pl_start_motion(p, 1, 53);
    p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
    p->vel.y = 20.0f;
    p->acc.y = -2.8f;
}

void pl_mode04_phase0(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (pl_step_motion(p)) {
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
        p->vel.y = -15.0f;
        p->acc.y = -1.0f;
        pl_start_motion(p, 1, 54);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step++;
    }
}

void pl_mode04_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (p->opponent->ground_mode != 2 && p->pos.y > p->opponent->pos.y &&
        g_fighter_distance < 200.0f) {
        p->pos.x += (p->opponent->pos.x - p->pos.x) / 6.0f;
        p->pos.z += (p->opponent->pos.z - p->pos.z) / 6.0f;
    }
    if (p->hit_count && pl_get_hit_count_of_opponent(p)) {
        pl_start_motion(p, 1, 55);
        p->step++;
        return;
    }
    if (pl_landed(p, 0.0f)) {
        pl_start_motion(p, 1, 146);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->effect_flag_c = p->effect_flag_b = (p->motion_dirty_a, 1);
        pl_spawn_hit_effect_with_se(p);
        p->step = 5;
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_mode04_phase2(Fighter *p)
{
    if (p->opponent->ground_mode != 2 && p->pos.y > p->opponent->pos.y &&
        g_fighter_distance < 200.0f) {
        p->pos.x += (p->opponent->pos.x - p->pos.x) / 6.0f;
        p->pos.z += (p->opponent->pos.z - p->pos.z) / 6.0f;
    }
    if (p->motion_frame <= 43) {
        pl_step_motion(p);
    } else {
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
    }
    if (p->hit_count && pl_get_hit_count_of_opponent(p)) {
        pl_start_motion(p, 1, 56);
        p->step++;
        return;
    }
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_start_motion(p, 1, 146);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        pl_spawn_hit_effect_with_se(p);
        p->step = 5;
        return;
    }
    pl_apply_motion_translation(p);
}

void pl_mode04_phase3(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->ground_mode = 2;
        p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * 1.0f;
        p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * 1.0f;
        p->acc.x = p->acc.z = 0.0f;
        p->vel.y = 20.0f;
        p->acc.y = -1.5f;
        pl_start_motion(p, 0, 10);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->effect_flag_b = 1;
        p->effect_flag_c = 1;
        p->step++;
    }
}

void pl_mode04_phase4(Fighter *p)
{
    pl_step_motion(p);
    p->hit_a = 0;
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_start_motion(p, 1, 146);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        pl_spawn_hit_effect_with_se(p);
        p->step++;
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_wait_anim_end(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_mode04_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_mode04_phase0(p);
        break;
    case 1:
        pl_mode04_phase1(p);
        break;
    case 2:
        pl_mode04_phase2(p);
        break;
    case 3:
        pl_mode04_phase3(p);
        break;
    case 4:
        pl_mode04_phase4(p);
        break;
    case 5:
        pl_wait_anim_end(p);
        break;
    }
}

void pl_mode05_enter(Fighter *p)
{
    if (p->ground_mode != 2) {
        pl_start_motion(p, 1, 60);
        p->timer = 15;
    } else {
        pl_start_motion(p, 2, 225);
        p->timer = 15;
        p->effect_flag_b = 1;
        p->effect_flag_c = 1;
        p->vel.x = -(math_cos_angle16(0x1C000 - p->rot.y) * 5.0f);
        p->vel.z = -(math_sin_angle16(0x1C000 - p->rot.y) * 5.0f);
        p->vel.y = 18.0f;
        p->acc.y = -1.2249999f;
        p->acc.x = p->acc.z = 0.0f;
    }
}

void pl_mode05_update(Fighter *p)
{
    int diff;

    if (p->f721e == 0 && p->timer) {
        diff = (pl_angle_to_opponent(p) - p->rot.y) & 0xffff;
        if (diff & 0x8000) {
            diff |= 0xffff0000;
        }
        if (p->timer > 0) {
            p->rot.y = (p->rot.y + diff / p->timer) & 0xffff;
        }
    }
    if (--p->timer == 0 && p->held_obj) {
        if (p->ground_mode != 2) {
            snd_play_char_voice(p, 9);
            if (!p->f721e) {
                obj_set_mode_owner(p->held_obj, 6, p->slot);
            } else {
                obj_set_mode_owner(p->held_obj, 7, p->slot);
            }
        } else {
            snd_play_char_voice(p, 9);
            if (!p->f721e) {
                obj_set_mode_owner(p->held_obj, 8, p->slot);
            } else {
                obj_set_mode_owner(p->held_obj, 9, p->slot);
            }
        }
        p->held_kind = 0;
    }
    if (p->ground_mode != 2) {
        if (pl_step_motion(p)) {
            pl_end_action_choose_state(p);
        }
    } else {
        pl_step_motion(p);
        if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
            pl_change_state(p, 6, 0);
            return;
        }
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
    }
}

void pl_mode06_enter(Fighter *p)
{
    int diff;
    GameObject *o = p->near_obj;

    if (o && obj_touched_by_slot(p->near_obj, p->slot) && obj_can_interact(o, 7, p->slot)) {
        if (!p->f721e) {
            diff =
                (pl_angle_to_opponent(p) - math_angle_between_points_xz(&p->pos, &o->pos)) & 0xffff;
            if (diff & 0x8000) {
                diff |= 0xffff0000;
            }
            if (diff < 0x4000 && diff > -0x4000) {
                p->rot.y = pl_angle_to_opponent(p);
                pl_start_motion(p, 1, 78);
                p->effect_flag_b = 1;
                p->timer = 8;
                p->step = 0;
                return;
            } else {
                p->rot.y = (pl_angle_to_opponent(p) + 0x8000) & 0xffff;
                pl_start_motion(p, 1, 153);
                p->effect_flag_b = 1;
                p->effect_flag_c = 1;
                p->step = 2;
                return;
            }
        } else {
            pl_start_motion(p, 1, 59);
            p->effect_flag_b = 1;
            p->timer = 13;
            p->step = 1;
            return;
        }
    } else {
        if (0U) {
        }
        pl_start_motion(p, 2, 59);
        p->effect_flag_b = 1;
        p->timer = 13;
        p->step = 0;
        return;
    }
}

void pl_mode06_update_obj_mode10(Fighter *p)
{
    if (--p->timer == 0) {
        snd_play_char_voice(p, 9);
        pl_near_obj_set_mode10(p);
    }
    if (pl_step_motion(p)) {
        p->held_kind = 0;
        pl_end_action_choose_state(p);
    }
}

void pl_mode06_update_obj_mode12(Fighter *p)
{
    if (--p->timer == 0) {
        pl_near_obj_set_mode12(p);
        snd_play_char_voice(p, 9);
    }
    if (pl_step_motion(p)) {
        p->held_kind = 0;
        pl_end_action_choose_state(p);
    }
}

void pl_mode06_update_obj_mode11(Fighter *p)
{
    switch (p->step2) {
    case 0:
        if (pl_step_motion(p)) {
            pl_start_motion(p, 1, 154);
            p->effect_flag_b = 1;
            p->effect_flag_c = 1;
            p->timer = 6;
            p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * 4.0816326f;
            p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * 4.0816326f;
            p->vel.y = 0.0f;
            p->step2++;
        }
        break;
    case 1:
        if (--p->timer == 0) {
            pl_near_obj_set_mode11(p);
            snd_play_char_voice(p, 9);
        }
        pl_apply_velocity(p);
        if (pl_step_motion(p)) {
            pl_end_action_choose_state(p);
        }
        break;
    }
}

void pl_mode06_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_mode06_update_obj_mode10(p);
        break;
    case 1:
        pl_mode06_update_obj_mode12(p);
        break;
    case 2:
        pl_mode06_update_obj_mode11(p);
        break;
    }
}

void pl_mode07_enter(Fighter *p)
{
    p->special_flag = 2;
    pl_start_motion(p, 1, 150);
    p->timer = 10;
    pl_snap_to_climb_obj_kind1(p, 0.099999994f);
}
