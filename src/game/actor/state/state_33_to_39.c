/* @unit 0c096454-0c0975c8 -extra=a=400 -macsave=1 */
#define OWN_pl_snap_to_climb_obj_kind1
#define OWN_g_cam_yaw16
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    float x0, y0, z0;
    float x1, y1, z1;
} WallEnt;
#define ABS(x) ((x) < 0.0f ? -(x) : (x))
typedef struct {
    char p0[0x38];
    float speed;
    char p3c[0x4C - 0x3C];
} CharParam;
extern CharParam g_pl_char_param_tbl[][2];
extern int g_cam_yaw16;
extern signed char hit_find_wall_entry_by_kind(Fighter *p, int kind);
extern signed char hit_find_contact_obj_of_type(Fighter *p, int kind);
extern void hit_get_body_entry_and_shape(Fighter *p, void **out);
extern float hit_get_raw_cylinder_radius(void *a, Fighter *p);
extern signed char pl_is_airborne(Fighter *p);
extern signed char pl_can_enter_state39_hang(Fighter *p);
extern signed char pl_snap_to_climb_obj_kind1(Fighter *p, float k);
extern signed char pl_snap_to_climb_obj_kind2(Fighter *p, float k);
extern signed char pl_can_enter_state36_hang(Fighter *p);

void pl_state33_phase0(Fighter *p)
{
    g_char_state31_update_tab[p->chara](p);
}

void pl_state33_phase1(Fighter *p)
{
    pl_end_action_choose_state(p);
}

void pl_state33_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_state33_phase0(p);
        break;
    case 1:
        pl_state33_phase1(p);
        break;
    }
}

void pl_state34_phase0(Fighter *p)
{
    int t;
    int a;

    if (pl_step_motion(p))
        pl_start_motion(p, 2, 212);
    if (p->held & 0x30) {
        p->f7237 = 99;
        p->step = 2;
    }
    if (p->held & 0x40)
        t = 910;
    else if (p->held & 0x80)
        t = -910;
    else
        t = 0;
    if (p->opponent->state_id == 34) {
        if (ABS(p->pos.y - p->opponent->pos.y) <= 150.0f) {
            if (((Fighter *)p->near_obj)) {
                if (((Fighter *)p->opponent->near_obj)) {
                    if (((Fighter *)p->near_obj) == ((Fighter *)p->opponent->near_obj)) {
                        a = (unsigned short)(p->rot.y + t - p->opponent->rot.y);
                        if (a & 0x8000)
                            a |= 0xFFFF0000;
                        if (a <= 14563 && a >= -14563) {
                            t = 0;
                            if (a <= 13653 && a >= -13653) {
                                if (a > 0)
                                    t = 910;
                                else
                                    t = -910;
                            }
                        }
                    }
                }
            }
        }
    }
    p->rot.y = (unsigned short)(p->rot.y + t);
}

void pl_state34_phase1(Fighter *p)
{
    int d;

    if (pl_step_motion(p)) {
        pl_start_motion(p, 2, 212);
        p->step = 0;
        return;
    }
    if (p->timer) {
        d = (unsigned short)(pl_angle_to_opponent(p) - p->rot.y);
        if (d & 0x8000)
            d |= 0xFFFF0000;
        p->rot.y = (unsigned short)(p->rot.y + d / p->timer--);
    }
}

signed char pl_state34_climb_by_stick(Fighter *p)
{
    if (p->held & 0x10) {
        if (p->f7237 != 0) {
            if (p->state_id == 34)
                pl_start_motion(p, 2, 213);
            p->f7237 = 0;
        }
        {
            signed char n;

            if (n = hit_find_interactable_contact(p, 1)) {
                p->vel.y = hit_get_body_top_or_bottom(p->contacts[n - 1], 0) > hit_get_body_top_or_bottom(p, 0) ? 5.0f : 0.0f;
            }
        }
    } else if (p->held & 0x20) {
        if (p->f7237 != 1) {
            if (p->state_id == 34)
                pl_start_motion(p, 2, 214);
            p->f7237 = 1;
        }
        {
            signed char n;

            if (n = hit_find_interactable_contact(p, 1)) {
                if (p->contacts[n - 1]->pos.y < 300.0f) {
                    if (hit_get_body_top_or_bottom(p->contacts[n - 1], 1) >= p->pos.y + -11.709999f) {
                        p->pos.y = p->ground_height + -1.0f;
                        p->ground_contact = 1.0f;
                        p->vel.y = 0.0f;
                        return 1;
                    }
                }
                p->vel.y = -11.709999f;
            }
        }
    }
    return 0;
}

void pl_state34_phase2(Fighter *p)
{
    if (p->held & 0x30) {
        if (pl_state34_climb_by_stick(p)) {
            pl_change_state(p, 6, 0);
            return;
        }
    } else {
        pl_start_motion(p, 2, 212);
        p->step = 0;
        return;
    }
    pl_step_motion(p);
    pl_apply_velocity(p);
}

void pl_state34_shift_off_object(Fighter *p)
{
    signed char n;
    short b[2];
    short a[2];
    float r1;
    float r2;
    float r;
    int t;
    int ang;

    n = hit_find_contact_obj_of_type(p, 2);
    hit_get_body_entry_and_shape(p, (void **)a);
    hit_get_body_entry_and_shape(p->contacts[n - 1], (void **)b);
    r1 = hit_get_raw_cylinder_radius(*(void **)a, p);
    r2 = hit_get_raw_cylinder_radius(*(void **)b, p->contacts[n - 1]);
    t = pl_stick_dir_angle(p) + g_cam_yaw16;
    r = r1 + r2 + 1.0f;
    ang = (unsigned short)t;
    if (pl_is_wall_along_z(p)) {
        if (ang < 0x4000 || ang > 0xC000)
            p->pos.z += r;
        else
            p->pos.z -= r;
    } else {
        if (ang < 0x8000)
            p->pos.x += r;
        else
            p->pos.x -= r;
    }
}

void pl_state34_update(Fighter *p)
{
    if (pl_button_jump_pressed(p)) {
        if (p->held & 0xF0) {
            p->target_yaw = pl_stick_dir_angle(p) + g_cam_yaw16;
        } else if (p->mirror) {
            p->target_yaw = p->rot.y + 0x4000;
        } else {
            p->target_yaw = p->rot.y + 0xC000;
        }
        p->target_yaw &= 0xFFFF;
        p->pos.x += math_cos_angle16(0x5000 - p->target_yaw) * 50.0f;
        p->pos.z += math_sin_angle16(0x14000 - p->target_yaw) * 50.0f;
        pl_change_state(p, 5, 0);
        return;
    }
    if (pl_try_start_basic_attack(p)) {
        pl_change_state(p, 10, 7);
        return;
    }
    if ((p->pressed & 0xC0) && pl_can_enter_state39_hang(p)) {
        pl_change_state(p, 39, 0);
        pl_state34_shift_off_object(p);
        return;
    }
    switch (p->step) {
    case 0:
        pl_state34_phase0(p);
        break;
    case 1:
        pl_state34_phase1(p);
        break;
    case 2:
        pl_state34_phase2(p);
        break;
    }
    if (p->state_id == 34 && pl_snap_to_climb_obj_kind1(p, 15.0f)) {
        pl_change_state(p, 14, 0);
        return;
    }
}

void pl_state26_phase0(Fighter *p)
{
    if (pl_step_motion(p))
        pl_start_motion(p, 2, 216);
    if (p->held & 0x30) {
        p->f7237 = 99;
        p->step = 2;
        p->count_c = 0;
    }
}

void pl_state26_phase1(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_start_motion(p, 2, 216);
        p->step = 0;
    }
}

signed char pl_state26_climb_by_stick(Fighter *p)
{
    if (p->held & 0x10) {
        if (p->f7237 != 0) {
            if (p->state_id == 26)
                pl_start_motion(p, 2, 217);
            p->f7237 = 0;
        }
        {
            signed char n;

            if (n = hit_find_interactable_contact(p, 2)) {
                if (hit_get_body_top_or_bottom(p->contacts[n - 1], 0) > hit_get_body_top_or_bottom(p, 0)) {
                    p->vel.y = 5.0f;
                } else {
                    p->vel.y = 0.0f;
                    return 2;
                }
            }
        }
    } else if (p->held & 0x20) {
        if (p->f7237 != 1) {
            if (p->state_id == 26)
                pl_start_motion(p, 2, 218);
            p->f7237 = 1;
        }
        {
            signed char n;

            if (n = hit_find_interactable_contact(p, 2)) {
                if (p->contacts[n - 1]->pos.y < 300.0f) {
                    if (hit_get_body_top_or_bottom(p->contacts[n - 1], 1) >= p->pos.y + -5.0f) {
                        p->pos.y = p->ground_height + -1.0f;
                        p->ground_contact = 1.0f;
                        p->vel.y = 0.0f;
                        return 1;
                    }
                }
                p->vel.y = -5.0f;
            }
        }
    }
    return 0;
}

void pl_state26_phase2(Fighter *p)
{
    if (p->held & 0x30) {
        switch (pl_state26_climb_by_stick(p)) {
        case 1:
            pl_change_state(p, 6, 0);
            return;
        case 2:
            p->rot.y = (unsigned short)(p->rot.y + 0x8000);
            pl_change_state(p, 5, 5);
            return;
        }
    } else {
        pl_start_motion(p, 2, 216);
        p->step = 0;
        return;
    }
    pl_step_motion(p);
    pl_apply_velocity(p);
    if (p->count_c == 0) {
        snd_play_floor_footstep_se(p->slot, p->surface_type, 0);
        p->count_c = 24;
    }
    if (p->count_c == 12)
        snd_play_floor_footstep_se(p->slot, p->surface_type, 1);
    p->count_c--;
}

void pl_state26_update(Fighter *p)
{
    if (pl_button_jump_pressed(p)) {
        if (p->held & 0xF0) {
            p->target_yaw = pl_stick_dir_angle(p) + g_cam_yaw16;
        } else if (p->mirror) {
            p->target_yaw = p->rot.y + 0x4000;
        } else {
            p->target_yaw = p->rot.y + 0xC000;
        }
        p->target_yaw &= 0xFFFF;
        p->pos.x += math_cos_angle16(0x5000 - p->target_yaw) * 50.0f;
        p->pos.z += math_sin_angle16(0x14000 - p->target_yaw) * 50.0f;
        pl_change_state(p, 5, 0);
        return;
    }
    if (pl_try_start_basic_attack(p)) {
        pl_change_state(p, 10, 12);
        return;
    }
    switch (p->step) {
    case 0:
        pl_state26_phase0(p);
        break;
    case 1:
        pl_state26_phase1(p);
        break;
    case 2:
        pl_state26_phase2(p);
        break;
    }
    if (p->state_id == 26 && pl_snap_to_climb_obj_kind2(p, 15.0f)) {
        pl_change_state(p, 14, 0);
        return;
    }
}

void pl_state35_phase0(Fighter *p)
{
    if (pl_step_motion(p))
        pl_end_action_choose_state(p);
}

void pl_state35_phase1(Fighter *p)
{
    Fighter *o = (Fighter *)p->near_obj;
    int d;

    if (o) {
        d = math_angle_between_points_xz(&p->pos, &o->pos);
        d = (unsigned short)(d - p->rot.y);
        if (d & 0x8000)
            d |= 0xFFFF0000;
        p->rot.y = (unsigned short)(p->rot.y + d / p->timer);
        if (--p->timer <= 0) {
            p->step = 0;
            if (obj_touched_by_slot((GameObject *)o, p->slot)) {
                obj_set_mode_owner((GameObject *)o, 5, p->slot);
                p->held_obj = (GameObject *)o;
            }
            pl_set_item_carry_motion(p, 0);
        }
    } else {
        pl_end_action_choose_state(p);
    }
    pl_step_motion(p);
}

void pl_state35_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_state35_phase0(p);
        break;
    case 1:
        pl_state35_phase1(p);
        break;
    }
}

void pl_state36_phase0(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_start_motion(p, 2, 208);
        p->step++;
    }
}

void pl_state36_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (p->held & 0xF0) {
        p->rot.y = pl_stick_dir_angle(p) + g_cam_yaw16;
        p->rot.y &= 0xFFFF;
        pl_start_motion(p, 2, 209);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step++;
    }
}

void pl_state36_phase2(Fighter *p)
{
    int d;

    if (!(p->held & 0xF0)) {
        pl_start_motion(p, 2, 208);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step = 1;
        return;
    }
    d = pl_stick_dir_angle(p) + g_cam_yaw16;
    d -= p->rot.y;
    d = (unsigned short)d;
    if (d & 0x8000)
        d |= 0xFFFF0000;
    if (d <= -1820)
        p->rot.y -= 1820;
    else if (d >= 1820)
        p->rot.y += 1820;
    else
        p->rot.y += d / 2;
    p->rot.y &= 0xFFFF;
    pl_set_run_velocity(p);
    pl_step_motion(p);
    pl_apply_velocity(p);
    switch (p->motion_frame) {
    case 19:
    case 39:
        snd_play_side_se(p->slot, 14);
        break;
    }
}

void pl_state36_update(Fighter *p)
{
    if (g_stage_id == 1) {
        if (p->state_prev != 27 && pl_can_enter_state36_hang(p) != 1) {
            pl_change_state(p, 30, 0);
            return;
        }
    }
    if (pl_button_jump_pressed(p) || !pl_can_enter_state36_hang(p)) {
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
        pl_change_state(p, 5, 6);
        p->pos.y -= 0.0099999998f;
        p->f729c = 0.0f;
        return;
    }
    p->pos.y += 1.0f;
    if (p->step != 0 && pl_check_dual_button_input(p) != 0 && p->f7204 != 1 &&
        pl_is_airborne(p) != 0) {
        pl_change_state(p, 10, 4);
        return;
    }
    if (pl_try_start_move(p) != 0) {
        pl_change_state(p, 10, 8);
        return;
    }
    switch (p->step) {
    case 0:
        pl_state36_phase0(p);
        break;
    case 1:
        pl_state36_phase1(p);
        break;
    case 2:
        pl_state36_phase2(p);
        break;
    }
}

void pl_state37_update(Fighter *p)
{
    int d;

    if (p->timer) {
        d = (unsigned short)((*(short *)&p->f7244) - p->rot.y);
        if (d & 0x8000)
            d |= 0xFFFF0000;
        d /= p->timer;
        p->rot.y = (unsigned short)(p->rot.y + d);
    }
    if (--p->timer == 0)
        p->cmd_a = 1;
    if (pl_no_ground(p)) {
        pl_change_state(p, 14, 0);
        return;
    }
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
        return;
    }
    pl_apply_motion_translation(p);
}

void pl_state38_update(Fighter *p)
{
    if (--p->timer == 0) {
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        pl_change_state(p, 5, 3);
    } else {
        if (!pl_try_start_basic_attack(p))
            return;
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        pl_change_state(p, 10, 1);
    }
}

void pl_state39_phase0(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_start_motion(p, 2, 208);
        p->step++;
    }
}

void pl_state39_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (p->held & 0xF0) {
        p->rot.y = pl_stick_dir_angle(p) + g_cam_yaw16;
        p->rot.y &= 0xFFFF;
        pl_start_motion(p, 2, 209);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step++;
    }
}

int pl_is_wall_along_z(Fighter *p)
{
    signed char n = hit_find_wall_entry_by_kind(p, 10);
    WallEnt w;

    w = *((WallEnt **)p->wall_vol)[n - 1];
    if (w.x1 > w.z1)
        return 0;
    return 1;
}

void pl_state39_phase2(Fighter *p)
{
    int t;
    int a;
    signed char n;
    WallEnt w;

    if (!(p->held & 0xF0)) {
        pl_start_motion(p, 2, 208);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step = 1;
        return;
    }
    t = pl_stick_dir_angle(p) + g_cam_yaw16;
    a = (unsigned short)t;
    if (pl_is_wall_along_z(p)) {
        if (a < 0x4000 || a > 0xC000)
            a = 0;
        else
            a = 0x8000;
    } else {
        if (a < 0x8000)
            a = 0x4000;
        else
            a = 0xC000;
    }
    p->rot.y &= 0xFFFF;
    p->move_speed = g_pl_char_param_tbl[p->chara][p->power_form].speed;
    p->vel.x = math_cos_angle16(0x14000 - a) * p->move_speed;
    p->vel.z = math_sin_angle16(0x14000 - a) * p->move_speed;
    n = hit_find_wall_entry_by_kind(p, 10);
    w = *((WallEnt **)p->wall_vol)[n - 1];
    if (w.x1 > w.z1)
        p->pos.z = w.z0;
    else
        p->pos.x = w.x0;
    p->pos.y = w.y0 - w.y1 - hit_get_body_height(p) + 1.0f;
    pl_step_motion(p);
    pl_apply_velocity(p);
    switch (p->motion_frame) {
    case 19:
    case 39:
        snd_play_side_se(p->slot, 14);
        break;
    }
}

void pl_state39_update(Fighter *p)
{
    signed char n;

    if (p->step != 0 && pl_check_dual_button_input(p) != 0 && pl_is_airborne(p) != 0) {
        pl_change_state(p, 10, 4);
        return;
    }
    if (pl_try_start_move(p) != 0) {
        pl_change_state(p, 10, 9);
        return;
    }
    if (n = hit_find_contact_obj_of_type(p, 2)) {
        p->near_obj = (GameObject *)(p->contacts[n - 1]);
        pl_change_state(p, 34, 0);
        return;
    }
    if (pl_button_jump_pressed(p) || !pl_can_enter_state39_hang(p)) {
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
        p->pos.y -= 1.0f;
        pl_change_state(p, 5, 6);
        return;
    }
    p->pos.y += 1.0f;
    switch (p->step) {
    case 0:
        pl_state39_phase0(p);
        break;
    case 1:
        pl_state39_phase1(p);
        break;
    case 2:
        pl_state39_phase2(p);
        break;
    }
}
