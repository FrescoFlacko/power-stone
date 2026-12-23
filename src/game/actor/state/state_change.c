/* @unit 0c0a18f8-0c0a2ee8 -extra=a=400 -macsave=1 */

#define OWN_g_cam_yaw16
#define OWN_g_players
#include "game/globals.h"

typedef struct {
    unsigned char kind;
    char p1[3];
    float dist;
    float y_off;
    float radius;
    int angle;
} SpCmd;

typedef struct {
    signed char f0;
    signed char f1;
    signed char f2;
    signed char f3;
} StateFlag;

typedef struct {
    signed char f0;
    char pad1[11];
    signed char f0c;
    char pad0d[3];
} MoveCmd;

typedef struct {
    signed char f0;
    signed char f1;
} AttackAttr;

typedef struct {
    char p0[20];
} AttackRec;

typedef struct {
    char p0[7];
    unsigned char f7;
} HitRec;

typedef struct {
    short count;
    signed char used;
} Work;

extern Fighter g_players[2];
extern int g_cam_yaw16;
extern StateFlag g_pl_state_flags_tbl[];
extern MoveCmd *g_move_cmd_list_tab[];
extern AttackAttr k_pl_attack_attrs[];
extern AttackRec *g_attack_record_tab[];
extern AttackRec k_attack_records[];

extern int pl_stick_dir_angle(Fighter *p);
extern signed char obj_touched_by_slot(GameObject *o, int slot);
extern int obj_can_interact(GameObject *o, int mode, int slot);
extern void pl_reset_pose(Fighter *p);
extern signed char pl_get_held_item_class(Fighter *p);
extern void pl_gauge_on_cpu_state10_b(GameObject *);
extern int pl_angle_to_opponent(Fighter *p);
extern int math_angle_between_points_xz(Vec3 *a, Vec3 *b);
extern void pl_gauge_on_cpu_state10_a(GameObject *);
extern void pl_turn_to_opponent(Fighter *p, int limit);
extern void pl_aim_move_at_opponent(Fighter *p);
extern void pl_timer_arm_forever(Fighter *p);
extern void pl_timer_disable(Fighter *p);
extern void pl_reset_combo_counter(Fighter *p);
extern void pl_vib_stop(Fighter *p);
extern void pl_gauge_on_cpu_state11_12_a(GameObject *);
extern void pl_gauge_on_cpu_state11_12_b(GameObject *);
extern void pl_start_motion(Fighter *p, int bank, int motion);
extern void fx_spawn_joint_marker(GameObject *);
extern void fx_spawn_state13_ring(signed char);
extern void fx_spawn_state13_scatter(signed char);
extern signed char pl_is_touching_wall_kind9(Fighter *p);
extern signed char pl_is_below_wall_kind10(Fighter *p);
extern int pl_no_ground(Fighter *p);
extern signed char pl_has_item_action(Fighter *p);
extern int pl_button_jump_pressed(Fighter *p);
extern void pl_start_fall_motion(Fighter *p);
extern void obj_set_mode_owner(GameObject *o, int mode, int slot);
extern float hit_get_body_top_or_bottom(Fighter *, int);
extern signed char hit_find_contact_direction(Fighter *p);
extern signed char hit_probe_step_first(Fighter *p, float *out, float d);
extern void snd_play_throw_start_se(int id, int k);
extern void pl_set_power_form_off(Fighter *p);
extern int hit_is_within_range_of_owner(Fighter *p, float d);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern signed char hit_find_interactable_contact(Fighter *, int);
extern char hit_probe_step_by_velocity(Fighter *p, float *out, float d);
extern void pl_apply_acceleration(Fighter *p);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);

void pl_change_state(Fighter *p, char state, char sub);

signed char pl_can_start_throw(Fighter *p, signed char arg)
{
    if (!p->held_kind && !p->f720c && !p->opponent->f720c) {
        if (g_pl_state_flags_tbl[p->state_id].f1 &&
            g_pl_state_flags_tbl[p->opponent->state_id].f2) {
            if (g_pl_check_special_input_tbl[p->chara](p) != 99) {
                if (((unsigned int)p->held) & 0xF0) {
                    if (p->chara == 4 || p->chara == 5) {
                        p->target_yaw =
                            (unsigned short)(pl_stick_dir_angle(p) + g_cam_yaw16 + 0x8000);
                    } else {
                        p->target_yaw = (unsigned short)(pl_stick_dir_angle(p) + g_cam_yaw16);
                    }
                } else {
                    p->target_yaw = p->rot.y;
                }
                if (p->ground_mode == 2) {
                    p->cmd_a = 1;
                } else {
                    return 1;
                }
            }
        }
    }
    return 0;
}

signed char pl_try_start_pickup_touched(Fighter *p)
{
    GameObject *o;

    o = p->near_obj;
    if (o && obj_touched_by_slot(o, p->slot)) {
        if (o->kind == 6) {
            if (o->item_kind == 15 || o->item_kind == 16 || o->item_kind == 17) {
                return 0;
            }
        }
        if (o->mode == 0) {
            if (o->kind == 1 || o->kind == 6) {
                pl_change_state(p, 35, 0);
                return 1;
            }
        } else if (o->kind == 1) {
            pl_change_state(p, 25, 0);
            return 1;
        }
    }
    return 0;
}

void pl_start_button_special(Fighter *p)
{
    if (p->ground_mode != 2) {
        if (p->f721e == 0) {
            p->f7222 = 1;
        }
        if (p->f721e == 1) {
            p->f7222 = 2;
        }
    } else {
        if (p->f721e == 0) {
            p->f7222 = 3;
        }
        if (p->f721e == 1) {
            p->f7222 = 4;
        }
    }
    pl_change_state(p, 11, 0);
}

void pl_enter_state_10(Fighter *p, signed char arg)
{
    signed char cls;
    int diff;
    MoveCmd **tab;

    p->state_id = 10;
    p->move_class = arg;
    pl_reset_pose(p);
    p->effect_flag_a = 0;
    p->effect_flag_b = 0;
    p->effect_flag_c = 0;
    if (p->held_kind) {
        if ((cls = pl_get_held_item_class(p)) != 0) {
            if (cls != 13) {
                if (cls == 1) {
                    p->move_class = 5;
                } else {
                    p->move_class = 15;
                }
                pl_gauge_on_cpu_state10_b((GameObject *)p);
            }
        }
    }
    p->f7200 = 0;
    p->f71f0 = 6;
    p->state_ticks = 1;
    p->f7239 = 0;
    tab = g_move_cmd_list_tab;
    p->state_limit = tab[p->chara][p->move_slot].f0c;
    if (p->move_class == 0 || p->move_class == 2) {
        if (tab[p->chara][p->move_slot].f0 == 0) {
            diff = (unsigned short)(p->rot.y - pl_angle_to_opponent(p));
            if (diff & 0x8000) {
                diff |= 0xffff0000;
            }
            if (!p->power_form && p->f72ae && (diff >= 0x6000 || diff <= -0x6000)) {
                p->move_class = 13;
            } else if (!p->power_form && !p->power_gauge) {
                GameObject *o = p->near_obj;
                if (o && obj_touched_by_slot(o, p->slot) && obj_can_interact(o, 7, p->slot) &&
                    !o->mode) {
                    if (p->f721e == 1) {
                        diff = math_angle_between_points_xz(&p->pos, &o->pos);
                        diff = (unsigned short)(diff - p->rot.y);
                        if (diff & 0x8000) {
                            diff |= 0xffff0000;
                        }
                        if (diff <= 10922 && diff >= -10922) {
                            pl_change_state(p, 10, 6);
                            pl_gauge_on_cpu_state10_b((GameObject *)p);
                            return;
                        }
                    } else {
                        pl_change_state(p, 10, 6);
                        pl_gauge_on_cpu_state10_b((GameObject *)p);
                        return;
                    }
                }
            }
        }
    }
    if (p->power_form || p->power_gauge) {
        if (p->move_class != 5 && p->move_class != 15) {
            if (!k_pl_attack_attrs[p->move_class].f0) {
                pl_start_button_special(p);
            }
        }
    }
    switch (p->move_class) {
    case 1:
        p->f721c++;
    case 3:
        p->rot.y = pl_angle_to_opponent(p);
        break;
    case 4:
    case 5:
    case 8:
        break;
    case 7:
        pl_turn_to_opponent(p, 0x4000);
        pl_gauge_on_cpu_state10_a((GameObject *)p);
        break;
    case 10:
        pl_turn_to_opponent(p, 0x4000);
        pl_gauge_on_cpu_state10_a((GameObject *)p);
        break;
    case 11:
        pl_gauge_on_cpu_state10_a((GameObject *)p);
        break;
    case 12:
        pl_gauge_on_cpu_state10_a((GameObject *)p);
        break;
    case 15:
        if (p->ground_mode == 2) {
            p->f721c++;
        }
        break;
    default:
        pl_aim_move_at_opponent(p);
        break;
    }
    g_char_attack_init_tab[p->chara](p);
}

void obj_set_record_char(GameObject *o, signed char id)
{
    int i;

    o->record_id = id;
    o->attack_rec = (void *)(&g_attack_record_tab[g_players[o->slot].chara][(unsigned char)id]);
    o->hit_count = 0;
    for (i = 0; i < 10; i++) {
        ((int *)o->hits)[i] = 0;
    }
    o->nhits = 0;
}

void obj_set_record_common(GameObject *o, unsigned char id)
{
    int i;

    o->record_id = id;
    o->attack_rec = (void *)(&g_attack_record_tab[11][id]);
    o->hit_count = 0;
    for (i = 0; i < 10; i++) {
        ((int *)o->hits)[i] = 0;
    }
    o->nhits = 0;
}

void obj_set_record(GameObject *o, signed char id)
{
    int i;

    o->record_id = id;
    o->attack_rec = (void *)(&k_attack_records[(unsigned char)id]);
    o->hit_count = 0;
    for (i = 0; i < 10; i++) {
        ((int *)o->hits)[i] = 0;
    }
    o->nhits = 0;
}

void pl_enter_state_11_12(Fighter *p)
{
    p->state_id = 11;
    p->attack_kind = p->f7222;
    pl_timer_arm_forever(p);
    p->state_ticks = 0;
    p->held_kind = 0;
    if ((float)p->power_gauge < 1680.0f) {
        p->power_level = 0;
    } else if ((float)p->power_gauge < 1920.0f) {
        p->power_level = 1;
    } else if ((float)p->power_gauge < 2160.0f) {
        p->power_level = 2;
    } else {
        p->power_level = 3;
    }
    if (p->f7222 < 5) {
        pl_gauge_on_cpu_state11_12_a((GameObject *)p);
    } else {
        pl_gauge_on_cpu_state11_12_b((GameObject *)p);
    }
}

void pl_enter_state_13(Fighter *p, signed char arg)
{
    unsigned char flag;

    p->state_id = 13;
    p->ground_mode = 0;
    p->vel.y = 0.0f;
    p->vel.z = 0.0f;
    p->vel.x = 0.0f;
    p->acc.y = 0.0f;
    p->acc.z = 0.0f;
    p->acc.x = 0.0f;
    p->f71df = 1;
    pl_reset_pose(p);
    p->effect_flag_a = 0;
    p->effect_flag_b = 0;
    p->effect_flag_c = 0;
    p->f7214 = k_pl_stun_limit_by_char[p->chara];
    p->input_buffer[0] = k_pl_state13_input_delay_by_char[p->chara];
    pl_start_motion(p, 2, 175);
    p->motion_dirty_b = 1;
    p->motion_dirty_a = 1;
    p->timer = 180;
    flag = 0;
    if (((HitRec *)p->recv_rec) != 0) {
        flag = ((HitRec *)p->recv_rec)->f7 & 0xC0;
    }
    p->step = 0;
    if (arg == 96) {
        p->step = 1;
        pl_start_motion(p, 2, 174);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->ground_mode = 0;
        p->timer = 180;
        p->input_buffer[0] = 20;
        fx_spawn_joint_marker((GameObject *)p);
    } else {
        switch (flag) {
        case 0:
        default:
            flag = k_pl_state13_opponent_flags[p->opponent->chara];
            switch (flag) {
            case 64:
                fx_spawn_state13_ring(p->slot);
                break;
            case 128:
            case 192:
            default:
                fx_spawn_state13_scatter(p->slot);
                break;
            }
            break;
        case 64:
        case 128:
            if (flag == 64) {
                fx_spawn_state13_ring(p->slot);
            } else {
                fx_spawn_state13_scatter(p->slot);
            }
            break;
        }
    }
}

void pl_end_action_choose_state(Fighter *p)
{
    p->ctrl = 0;
    p->step = p->step2 = p->f0c = p->f0d = 0;
    pl_reset_pose(p);
    p->effect_flag_a = 0;
    p->effect_flag_b = 0;
    p->effect_flag_c = 0;
    pl_reset_combo_counter(p);
    p->state_limit = 0;
    p->f720a = 0;
    pl_timer_disable(p);
    p->f71df = 0;
    p->f71e0 = p->pos.y;
    p->f729c = 0.0f;
    {
        short *q = p->f72a0;
        q[1] = 0;
        q[0] = 0;
    }
    pl_vib_stop(p);
    p->record_id = 0;
    p->attack_rec = 0;
    p->move_slot = 0;
    if (p->power_form || p->power_gauge) {
        if (p->ground_contact > 0.0f) {
            pl_change_state(p, 0, 0);
        } else {
            pl_change_state(p, 5, 6);
        }
        return;
    }
    if (p->state_id == 10 && p->move_class == 8 && p->state_prev == 36 && pl_is_touching_wall_kind9(p)) {
        p->pos.y += 3.0f;
        pl_change_state(p, 36, 1);
        return;
    }
    if (p->state_id == 10 && p->move_class == 9 && p->state_prev == 39 && pl_is_below_wall_kind10(p)) {
        p->pos.y += 3.0f;
        pl_change_state(p, 39, 1);
        return;
    }
    p->move_class = 0;
    if (p->ground_contact > 0.0f) {
        if (p->ground_mode == 1) {
            pl_change_state(p, 0, 1);
            return;
        }
        if (pl_no_ground(p)) {
            pl_change_state(p, 14, 0);
            return;
        }
        p->ground_mode = 0;
        if (pl_has_item_action(p)) {
            pl_change_state(p, 31, 0);
            return;
        } else if (pl_button_jump_pressed(p)) {
            pl_change_state(p, 4, 0);
            return;
        } else if (((unsigned int)p->held) & 0xF0) {
            pl_change_state(p, 2, 0);
            return;
        } else {
            pl_change_state(p, 0, 0);
            return;
        }
    } else {
        p->state_id = 5;
        p->ground_mode = 2;
        p->f721b = 0;
        p->f7219++;
        p->f721a++;
        p->acc.x = p->acc.z = 0.0f;
        if (p->vel.x < -3.0f) {
            p->vel.x = -3.0f;
        }
        if (p->vel.x > 3.0f) {
            p->vel.x = 3.0f;
        }
        if (p->vel.z < -3.0f) {
            p->vel.z = -3.0f;
        }
        if (p->vel.z > 3.0f) {
            p->vel.z = 3.0f;
        }
        if (p->acc.y >= 0.0f) {
            p->acc.y = p->gravity;
        }
        pl_start_fall_motion(p);
        p->motion_dirty_a = p->motion_dirty_b = 1;
    }
}

int pl_check_dual_button_input(Fighter *p)
{
    if (p->ground_mode == 2 || p->ground_contact != 0.0f) {
        if ((((unsigned int)p->pressed) & 0x400) && (((unsigned int)p->held) & 0x200)) {
            return 1;
        }
        if ((((unsigned int)p->pressed) & 0x200) && (((unsigned int)p->held) & 0x400)) {
            return 1;
        }
    }
    return 0;
}

signed char pl_check_power_form_attack_input(Fighter *p)
{
    if (pl_get_held_item_class(p) == 13) {
        return 0;
    }
    if (p->power_form && p->power_gauge) {
        if ((((unsigned int)p->pressed) & 4) && (((unsigned int)p->held) & 0x600)) {
            return 1;
        }
        if (((((unsigned int)p->pressed) | ((unsigned int)p->buttons_buffered)) & 0x404) == 0x404) {
            return 1;
        }
        if (((((unsigned int)p->pressed) | ((unsigned int)p->buttons_buffered)) & 0x204) == 0x204) {
            return 1;
        }
    }
    return 0;
}

signed char pl_try_grab_target_object(Fighter *p)
{
    float a, b;

    if (p->ground_mode != 2 && p->near_obj && obj_can_interact(p->near_obj, 1, p->slot)) {
        if (p->chara == 4 || p->chara == 5 || p->chara == 9 || p->power_form) {
            if (p->near_obj->mode) {
                return 0;
            }
            obj_set_mode_owner(p->near_obj, 5, p->slot);
            pl_change_state(p, 10, 10);
            p->held_kind = 1;
        } else {
            if ((a = hit_get_body_top_or_bottom((Fighter *)p->near_obj, 0)) < hit_get_body_top_or_bottom(p, 0)) {
                p->pos.y = a;
            }
            if ((b = hit_get_body_top_or_bottom((Fighter *)p->near_obj, 1)) > hit_get_body_top_or_bottom(p, 1)) {
                p->pos.y = b;
            }
            pl_change_state(p, 10, 10);
        }
        return 1;
    }
    return 0;
}

signed char pl_try_dual_button_action(Fighter *p)
{
    signed char dir;

    if (pl_get_held_item_class(p)) {
        if (p->f7204 == 1 && pl_get_held_item_class(p) != 13) {
            return 0;
        }
    }
    if (pl_get_held_item_class(p)) {
        p->held_kind = 0;
        p->held_obj = 0;
        p->pressed = ~0x600 & ((unsigned int)p->pressed);
        if (p->ground_mode != 2) {
            pl_change_state(p, 0, 0);
        } else {
            pl_change_state(p, 5, 6);
        }
        return 1;
    }
    if (p->state_id != 16 && pl_can_start_throw(p, p->move_class)) {
        pl_change_state(p, 37, 0);
        return 1;
    }
    if (pl_try_grab_target_object(p)) {
        return 1;
    }
    if (p->ground_mode != 2 && pl_try_start_pickup_touched(p)) {
        return 1;
    }
    if (p->ground_mode == 2 && p->ground_contact == 0.0f && (((unsigned int)p->held) & 0xF0)) {
        if ((dir = hit_find_contact_direction(p)) != 0) {
            p->rot.y = (unsigned short)((dir + 0xFFFC) * 0x4000);
            pl_change_state(p, 10, 12);
            return 1;
        }
    }
    if (p->state_id == 31 || p->state_id == 16) {
        float *o = &p->move_speed;
        if (hit_probe_step_first(p, o, 60.0f) == 1) {
            p->rot.y = (p->rot.y + 0x2000) & 0xC000;
            pl_change_state(p, 10, 11);
            return 1;
        }
    }
    return 0;
}

signed char pl_start_power_form_attack(Fighter *p)
{
    if (p->ground_mode != 2) {
        if ((((unsigned int)p->pressed) | ((unsigned int)p->held) |
             ((unsigned int)p->buttons_buffered)) &
            0x400) {
            p->f7222 = 5;
        } else {
            p->f7222 = 6;
        }
    } else {
        if ((((unsigned int)p->pressed) | ((unsigned int)p->held) |
             ((unsigned int)p->buttons_buffered)) &
            0x400) {
            p->f7222 = 7;
        } else {
            p->f7222 = 8;
        }
    }
    pl_change_state(p, 11, 0);
    return 1;
}

signed char pl_try_cancel_into_special(Fighter *p, signed char arg)
{
    int mask;

    if (p->power_form && p->power_gauge) {
        if (pl_check_power_form_attack_input(p) && pl_start_power_form_attack(p)) {
            return 1;
        }
        if (arg != 3) {
            switch (arg) {
            case 0:
                mask = 0x600;
                break;
            case 1:
                mask = 0x400;
                break;
            case 2:
                mask = 0x200;
                break;
            }
            if (((unsigned int)p->pressed) & 0x600) {
                if (((unsigned int)p->pressed) & mask) {
                    if (((unsigned int)p->pressed) & mask & 0x400) {
                        p->f721e = 0;
                    } else {
                        p->f721e = 1;
                    }
                    pl_start_button_special(p);
                    return 1;
                }
            }
        }
    }
    return 0;
}

void pl_enter_state_27_28(Fighter *p, char k)
{
    p->ctrl = 2;
    p->step = p->step2 = 0;
    p->f7243 = 10;
    p->f721e = 0;
    if (p->f720a == 0 && p->state_id != 37) {
        p->target_yaw = p->rot.y;
    }
    p->state_prev = p->state_id;
    p->state_id = 28;
    p->special_cam = 0;
    p->f720b = 10;
    p->special_index = k;
    pl_timer_arm_forever(p);
    p->effect_flag_a = 0;
    p->effect_flag_b = 0;
    p->effect_flag_c = 0;
    p->held_kind = 0;
    p->hit_on[1] = 1;
    p->opponent->ctrl = 3;
    p->opponent->step = p->opponent->step2 = p->opponent->f0c = p->opponent->f0d = 0;
    p->opponent->state_prev = p->opponent->state_id;
    p->opponent->state_id = 29;
    p->opponent->state_flag = 0;
    pl_timer_arm_forever(p->opponent);
    p->opponent->f720b = 0;
    p->opponent->f7228 = 0;
    p->opponent->hit_on[1] = 1;
    p->opponent->held_kind = 0;
    pl_reset_pose(p->opponent);
    if (p->f720a != 2) {
        snd_play_throw_start_se(p->opponent->slot, 0);
    }
    if (p->power_form && p->stones == 0) {
        pl_set_power_form_off(p);
    }
}

void pl_put_opponent_in_state29(Fighter *p)
{
    p->opponent->ctrl = 3;
    p->opponent->step = 7;
    p->opponent->step2 = p->opponent->f0c = p->opponent->f0d = 0;
    p->opponent->state_prev = p->opponent->state_id;
    p->opponent->state_id = 29;
    pl_timer_arm_forever(p->opponent);
    p->opponent->f720b = 0;
    p->opponent->f7228 = 0;
    p->opponent->held_kind = 0;
    pl_reset_pose(p->opponent);
    if (p->power_form && !p->stones) {
        pl_set_power_form_off(p);
    }
}

signed char pl_detect_special_input(Fighter *p, SpCmd *cmd)
{
    Vec3 p2, p1;
    register float k;
    register unsigned int ang;

    if (p->opponent->chara == 10) {
        goto fail;
    }
    if ((cmd->kind != 3 || p->opponent->state_id != 24) && (p->f720c || p->opponent->f720c)) {
        goto fail;
    }
    if (g_pl_state_flags_tbl[p->opponent->state_id].f2 == 0) {
        goto fail;
    }
    if (g_pl_state_flags_tbl[p->state_id].f1 == 0) {
        goto fail;
    }
    if (p->state_id == 10 && !k_pl_attack_no_special_cancel[p->move_class * 2]) {
        goto fail;
    }
    if (p->state_id == 10 && p->move_class == 2) {
        goto fail;
    }
    switch (cmd->kind) {
    case 0:
        if (p->ground_mode != 0) {
            goto fail;
        }
        {
            int g = p->opponent->ground_mode;
            if (g == 0 || g == 1) {
            } else if (g == 2) {
                if (p->pos.y > p->ground_height + 50.0f) {
                    goto fail;
                }
            } else {
                goto fail;
            }
        }
        if (100.0f > ((p->pos.y - p->opponent->pos.y < 0.0f) ? (p->opponent->pos.y - p->pos.y)
                                                             : (p->pos.y - p->opponent->pos.y))) {
            goto c1chk;
        }
        goto fail;
    case 1:
        if (p->ground_mode != 2 || p->opponent->ground_mode != 2 || p->pos.y < 50.0f) {
            goto fail;
        }
        thunk_math_mat_get_translate(&g_players[p->slot].body[g_players[p->slot].power_form][2],
                                     &p2);
        thunk_math_mat_get_translate(
            &g_players[p->opponent->slot].body[g_players[p->opponent->slot].power_form][2], &p1);
        if (p2.y + cmd->y_off - p1.y + cmd->radius > cmd->radius * 2.0f) {
            goto fail;
        }
    c1chk:
        if (!hit_is_within_range_of_owner(p, cmd->dist)) {
            goto fail;
        }
        return 1;
    case 2:
        k = 100.0f;
        if (p->ground_mode != 0) {
            goto fail;
        }
        if (p->opponent->ground_mode != 0 && p->opponent->ground_mode != 1) {
            goto fail;
        }
        {
            register float b;
            if (k >
                ((p->pos.y - (b = p->opponent->pos.y) < 0.0f) ? (b - p->pos.y) : (p->pos.y - b)))
                ;
            else
                goto fail;
        }
        ang = (unsigned short)(p->rot.y - pl_angle_to_opponent(p));
        if (ang & 0x8000)
            ang |= 0xFFFF0000;
        if ((int)ang < -cmd->angle || (int)ang > cmd->angle) {
            goto fail;
        }
        ang = (unsigned short)(p->rot.y - p->opponent->rot.y);
        if (ang & 0x8000)
            ang |= 0xFFFF0000;
        if ((int)ang < -10922) {
            goto fail;
        } else if ((int)ang > 10922) {
            goto fail;
        }
        if (!hit_is_within_range_of_owner(p, cmd->dist)) {
            goto fail;
        }
        return 1;
    case 3:
        if (p->ground_mode != 0 || p->power_form != 0) {
            goto fail;
        }
        if (p->opponent->ground_mode != 0 && p->opponent->ground_mode != 1) {
            goto fail;
        }
        {
            float a = p->pos.y;
            if (100.0f > ((a - p->opponent->pos.y < 0.0f) ? (p->opponent->pos.y - a)
                                                          : (a - p->opponent->pos.y)))
                ;
            else
                goto fail;
        }
        ang = (unsigned short)(p->rot.y - pl_angle_to_opponent(p));
        if (ang & 0x8000)
            ang |= 0xFFFF0000;
        if ((int)ang < -cmd->angle || (int)ang > cmd->angle) {
            goto fail;
        }
        break;
    default:
        goto fail;
    }
    if (!hit_is_within_range_of_owner(p, cmd->dist)) {
        goto fail;
    }
    return 1;
fail:
    return 0;
}

void pl_set_command_stage2(Fighter *p, char v)
{
    p->cmd_b = v;
    p->cmd_a = 2;
}

char pl_try_char_special_move(Fighter *p)
{
    signed char mv;

    p->cmd_a = 0;
    p->f720a = 0;
    if ((mv = g_pl_check_special_input_tbl[p->chara](p)) != 99) {
        pl_change_state(p, 28, mv);
        if (++p->combo_count > 99) {
            p->combo_count = 99;
        }
        return 1;
    }
}

void pl_special_input_noop_hook(void)
{
}

void pl_update_pos_delta(Fighter *p)
{
    p->pos_delta.x = p->pos.x - p->prev_pos.x;
    p->pos_delta.y = p->pos.y - p->prev_pos.y;
    p->pos_delta.z = p->pos.z - p->prev_pos.z;
}

char pl_trigger_obj_on_contact10(Fighter *p, GameObject *o)
{
    if (hit_find_interactable_contact(p, 10)) {
        o->mode = 1;
        return 0;
    }
    return 1;
}

void pl_run_attack_steer(Fighter *p)
{
    int diff;

    float *out = &p->move_speed;
    if (hit_probe_step_by_velocity(p, out, 60.0f) == 2) {
        if (++p->f7243 >= 4) {
            p->pos.y += p->move_speed;
            p->f7243 = 4;
        }
    } else {
        p->f7243 = 0;
    }
    if (pl_no_ground(p)) {
        pl_apply_acceleration(p);
    } else {
        p->vel.y = 0.0f;
        p->acc.y = p->gravity;
    }
    if (((unsigned int)p->held) & 0xF0) {
        diff = g_cam_yaw16 + pl_stick_dir_angle(p);
        diff -= p->rot.y;
        diff = (unsigned short)diff;
        if (diff & 0x8000)
            diff |= 0xFFFF0000;
        if (diff <= -1274) {
            p->rot.y -= 1274;
        } else if (diff >= 1274) {
            p->rot.y += 1274;
        } else {
            p->rot.y += diff / 2;
        }
        p->rot.y &= 0xFFFF;
    }
}

void pl_set_velocity_forward(Fighter *p, float speed, char frames)
{
    p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * speed;
    p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * speed;
    p->acc.x = -p->vel.x / frames;
    p->acc.z = -p->vel.z / frames;
    p->vel.y = p->acc.y = 0.0f;
    p->timer = frames;
}

void pl_change_state(Fighter *p, char state, char sub)
{
    p->ctrl = 0;
    p->step = p->step2 = p->f0c = p->f0d = 0;
    if (state != 9) {
        p->effect_flag_a = 0;
        p->effect_flag_b = 0;
        p->effect_flag_c = 0;
    }
    if (state != 10) {
        p->move_slot = 0;
        p->move_class = 0;
    }
    p->state_prev = p->state_id;
    pl_reset_combo_counter(p);
    p->f7210 = 0;
    pl_timer_arm_forever(p);
    p->state_flag = g_pl_state_flags_tbl[state].f0;
    if (g_pl_state_enter_off == 0) {
        g_pl_state_enter_tbl[state](p, sub);
    }
}
