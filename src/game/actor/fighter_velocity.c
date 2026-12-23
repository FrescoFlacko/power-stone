/* @unit 0c09db78-0c09f6a8 -extra=a=400 -macsave=1 */
#include "game/globals.h"

typedef struct {
    float f00, f04, f08, f0c;
    float f10, f14, f18, f1c;
    float f20, f24, f28, f2c;
    float f30, f34, f38, f3c;
    float f40, f44, f48;
} FormParam;
typedef struct {
    FormParam forms[2];
} CharParam;
typedef struct {
    char f0;
    int buttons;
    int dirs;
    int fc;
} MoveCmd;
extern FormParam g_pl_char_param_tbl[][2];
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern signed char pl_get_held_item_class(Fighter *);
extern MoveCmd *g_move_cmd_list_tab[];
typedef struct {
    signed char a, b;
} MovePair;
extern MovePair *k_pl_combo_moves_by_char[];
extern void pl_change_state(Fighter *p, int state, int arg);
extern void pl_timer_disable(Fighter *p);
extern void pl_start_motion(Fighter *p, int group, int id);
extern void pl_reset_pose(Fighter *p);
extern void pl_spawn_hit_effect_with_se(Fighter *p);
extern signed char hit_find_floor_obj_type1(Fighter *p);
extern void snd_play_side_se(int side, int id);
extern void snd_play_char_voice(Fighter *p, int id);
extern void snd_play_jump_se(int side, int a);
extern void cam_set_shake_ramp(int a, int b);

int pl_angle_to_opponent(Fighter *p)
{
    register float dx;
    register float dz;
    int ang;

    dx = g_players[1].pos.x - g_players[0].pos.x;
    dz = g_players[1].pos.z - g_players[0].pos.z;
    if (p->slot == 1) {
        dx = -dx;
        dz = -dz;
    }
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    ang = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        ang += 0x8000;
    }
    ang += 0x4000;
    return (unsigned short)ang;
}

int pl_angle_to_target_pos(Fighter *p)
{
    float dx;
    float dz;
    int ang;

    dx = p->opponent->prev_pos.x - p->pos.x;
    dz = p->opponent->prev_pos.z - p->pos.z;
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    ang = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        ang += 0x8000;
    }
    ang += 0x4000;
    return (unsigned short)ang;
}

int math_angle_between_points_xz(Vec3 *a, Vec3 *b)
{
    float dx;
    float dz;
    int ang;

    dx = b->x - a->x;
    dz = b->z - a->z;
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    ang = math_atan_angle16(-dz / dx) & 0xFFFF;
    if (dx < 0.0f) {
        ang += 0x8000;
    }
    ang += 0x4000;
    return (unsigned short)ang;
}

void pl_turn_to_opponent(Fighter *p, int step)
{
    int ang;
    int diff;

    ang = pl_angle_to_opponent(p);
    diff = p->rot.y;
    diff -= ang;
    diff &= 0xFFFF;
    if (diff & 0x8000) {
        diff |= 0xFFFF0000;
    }
    if (diff >= -step && diff <= step) {
        p->rot.y = ang;
        return;
    }
    if (diff > 0) {
        p->rot.y -= step;
    } else {
        p->rot.y += step;
    }
    p->rot.y &= 0xFFFF;
}

void pl_turn_to_opponent_within(Fighter *p, int range)
{
    int ang;
    int diff;
    float spd;

    diff = p->rot.y - (ang = pl_angle_to_opponent(p));
    diff &= 0xFFFF;
    if (diff & 0x8000) {
        diff |= 0xFFFF0000;
    }
    if (diff >= -range && diff <= range) {
        p->rot.y = pl_angle_to_opponent(p);
        if (p->move_class == 2 || p->move_class == 3) {
            spd = math_signed_sqrt(p->vel.x * p->vel.x + p->vel.z * p->vel.z);
            p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * spd;
            p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * spd;
        }
    }
}

void pl_aim_move_at_opponent(Fighter *p)
{
    float spd;

    if (p->f72ae) {
        p->rot.y = pl_angle_to_opponent(p);
        if (p->move_class == 2 || p->move_class == 3) {
            spd = math_signed_sqrt(p->vel.x * p->vel.x + p->vel.z * p->vel.z);
            p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * spd;
            p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * spd;
        }
    }
}

int pl_stick_dir_angle(Fighter *p)
{
    int d;
    int ret;

    d = p->held & 0xF0;
    if (d == 0x10) {
        ret = 0x8000;
    } else if (d == 0x90) {
        ret = 0x6000;
    } else if (d == 0x80) {
        ret = 0x4000;
    } else if (d == 0xA0) {
        ret = 0x2000;
    } else if (d == 0x20) {
        ret = 0;
    } else if (d == 0x60) {
        ret = 0xE000;
    } else if (d == 0x40) {
        ret = 0xC000;
    } else {
        ret = 0xA000;
    }
    return ret;
}

int pl_get_stick_dir_index(Fighter *p)
{
    int d;

    d = p->held & 0xF0;
    if (d == 0x10) {
        return 1;
    } else if (d == 0x90) {
        return 2;
    } else if (d == 0x80) {
        return 3;
    } else if (d == 0xA0) {
        return 4;
    } else if (d == 0x20) {
        return 5;
    } else if (d == 0x60) {
        return 6;
    } else if (d == 0x40) {
        return 7;
    } else {
        return 8;
    }
}

int pl_stick_zone(Fighter *p)
{
    int ang;
    int diff;

    if (!(p->held & 0xF0)) {
        return 4;
    }
    ang = (unsigned short)(pl_stick_dir_angle(p) + g_cam_yaw16);
    diff = (unsigned short)(ang - p->rot.y);
    if (diff & 0x8000) {
        diff |= 0xFFFF0000;
    }
    if (diff < 0x2000 && diff > -0x2000) {
        return 0;
    } else if (diff < -0x2000 && diff > -0x6000) {
        return 1;
    } else if (diff > 0x2000 && diff < 0x6000) {
        return 2;
    }
    return 3;
}

void pl_set_velocity_from_move_table(Fighter *p, int angle_in)
{
    p->acc.x = p->acc.z = 0.0f;
    switch (pl_get_held_item_class(p)) {
    case 0:
    default:
        if (p->f7237 != 3) {
            p->vel.x = math_cos_angle16(0x14000 - angle_in) *
                       g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f04;
            p->vel.z = math_sin_angle16(0x14000 - angle_in) *
                       g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f04;
        } else {
            p->vel.x = math_cos_angle16(0x14000 - angle_in) *
                       g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f08;
            p->vel.z = math_sin_angle16(0x14000 - angle_in) *
                       g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f08;
        }
        break;
    case 1:
    case 2:
    case 3:
    case 15:
    case 16:
        p->vel.x = math_cos_angle16(0x14000 - angle_in) *
                   g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f0c;
        p->vel.z = math_sin_angle16(0x14000 - angle_in) *
                   g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f0c;
        break;
    }
}

void pl_load_gravity(Fighter *p)
{
    p->gravity = g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f00;
}

void pl_set_velocity_toward_target(Fighter *p)
{
    int ang;
    int diff;

    ang = (unsigned short)(pl_stick_dir_angle(p) + g_cam_yaw16);
    diff = ang - pl_angle_to_opponent(p);
    diff &= 0xFFFF;
    if (diff & 0x8000) {
        diff |= 0xFFFF0000;
    }
    if (diff >= -5461 && diff <= 5461) {
        ang = pl_angle_to_opponent(p);
    }
    if (p->f71ef == 4) {
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
        p->vel.y = g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f10;
        p->acc.y = g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f18;
    } else {
        p->acc.x = p->acc.z = 0.0f;
        p->vel.y = g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f10;
        p->acc.y = g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f18;
        p->vel.x = math_cos_angle16(0x14000 - ang) *
                   g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f14;
        p->vel.z = math_sin_angle16(0x14000 - ang) *
                   g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f14;
    }
}

void pl_set_velocity_from_heading(Fighter *p)
{
    if (p->f71ef == 4) {
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
        p->vel.y = g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f10;
        p->acc.y = g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f18;
    } else {
        p->acc.x = p->acc.z = 0.0f;
        p->vel.y = g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f10;
        p->acc.y = g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f18;
        p->vel.x = math_cos_angle16(0x14000 - p->rot.y) *
                   g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f38;
        p->vel.z = math_sin_angle16(0x14000 - p->rot.y) *
                   g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f38;
    }
}

void pl_launch_jump(Fighter *p)
{
    p->acc.x = p->acc.z = 0.0f;
    p->vel.y = g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f28;
    p->acc.y = g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f18;
    p->vel.x = math_cos_angle16(0x14000 - p->rot.y) *
               g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f2c;
    p->vel.z = math_sin_angle16(0x14000 - p->rot.y) *
               g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f2c;
}

char pl_is_airborne(Fighter *p)
{
    if (p->ground_height + 150.0f > p->pos.y || p->opponent->ground_mode == 2) {
        return 0;
    }
    return 1;
}

int pl_both_attack_buttons_pressed(Fighter *p)
{
    if (((p->pressed | p->buttons_buffered) & 0x600) == 0x600) {
        return 1;
    }
    return 0;
}

char pl_find_move_input(Fighter *p, char *idx, char *flag)
{
    int bits;
    int held;
    char i;
    MoveCmd *tab;

    if (p->ground_mode == 0 || p->ground_mode == 1) {
        int cur = p->pressed;
        if ((cur | p->buttons_buffered | p->f71fc) & 0x600) {
            bits = p->pressed & 0x600;
            if (bits == 0) {
                bits = p->buttons_buffered & 0x600;
                if (bits == 0) {
                    bits = p->f71fc & 0x600;
                }
            }
            bits |= (p->pressed | p->buttons_buffered | p->f71fc) & 0xf0;
            if ((bits & 0xc0) && p->mirror == 1) {
                bits ^= 0xc0;
            }
            tab = g_move_cmd_list_tab[p->chara];
            for (*idx = 0; tab[*idx].f0 != 99; (*idx)++) {
                if (!tab[*idx].f0 && tab[*idx].dirs) {
                    if ((tab[*idx].buttons & bits & 0x600) &&
                        (tab[*idx].dirs & bits & tab[*idx].dirs & 0xf0)) {
                        *flag = 1;
                        break;
                    }
                }
            }
        }
        if ((held = p->pressed & 0x600) != 0) {
            if (*flag == 0) {
                tab = g_move_cmd_list_tab[p->chara];
                for (i = 0; tab[i].f0 != 99; i++) {
                    if (!tab[i].f0) {
                        if (!tab[i].dirs) {
                            if (tab[i].buttons & held & 0x600) {
                                *idx = i;
                                if (held & 0x400) {
                                    p->f721e = 0;
                                } else {
                                    p->f721e = 1;
                                }
                                return 1;
                            }
                        }
                    }
                }
            } else {
                if (held & 0x400) {
                    p->f721e = 0;
                } else {
                    p->f721e = 1;
                }
                return 1;
            }
        }
    } else {
        if (p->pressed & 0x600) {
            if (p->pressed & 0x400) {
                p->f721e = 0;
            } else {
                p->f721e = 1;
            }
            return 1;
        }
    }
    return 0;
}

char pl_find_move_input_any(Fighter *p)
{
    int bits;
    char i;
    MoveCmd *tab;

    bits = p->pressed;
    if ((bits | p->buttons_buffered | p->f71fc) & 0x600) {
        bits = p->pressed & 0x600;
        if (bits == 0) {
            bits = p->buttons_buffered & 0x600;
            if (bits == 0) {
                bits = p->f71fc & 0x600;
            }
            i++;
        }
        bits |= p->held & 0xf0;
        if ((bits & 0xc0) && p->mirror == 1) {
            bits ^= 0xc0;
        }
        tab = g_move_cmd_list_tab[p->chara];
        i = 0;
        while (tab[i].f0 != 99) {
            if (!tab[i].f0 && tab[i].dirs) {
                if (tab[i].buttons == (bits & 0x600) && (tab[i].dirs & bits & tab[i].dirs & 0xf0)) {
                    if (bits & 0x400) {
                        p->f721e = 0;
                    } else {
                        p->f721e = 1;
                    }
                    return i + 1;
                }
            }
            i++;
        }
    }
    return 0;
}

char pl_try_start_move(Fighter *p)
{
    char flag, idx;

    idx = flag = 0;
    if (pl_get_held_item_class(p) != 13 && pl_find_move_input(p, &idx, &flag)) {
        p->move_slot = idx;
        p->f723a = flag;
        return 1;
    }
    return 0;
}

char pl_try_start_basic_attack(Fighter *p)
{
    if (pl_get_held_item_class(p) == 13) {
        return 0;
    }
    if (!p->f721c) {
        if (p->pressed & 0x600) {
            if (p->pressed & 0x400) {
                p->f721e = 0;
            } else {
                p->f721e = 1;
            }
            return 1;
        }
    }
    return 0;
}

char pl_button_jump_pressed(Fighter *p)
{
    if (p->pressed & 4) {
        return 1;
    }
    return 0;
}

char pl_landed(Fighter *p, float unused)
{
    if (p->ground_contact > 0.0f) {
        p->ground_mode = 0;
        return 1;
    }
    return 0;
}

char pl_no_ground(Fighter *p)
{
    if (p->ground_contact <= 0.0f) {
        return 1;
    }
    return 0;
}

char pl_should_walk(Fighter *p)
{
    signed char item;
    int diff;

    item = pl_get_held_item_class(p);
    if (p->f2fe > 15 && p->f2fe < 40) {
        return 1;
    } else {
        if (item == 0 || item == 5 || item == 6 || item == 7 || item == 8 || item == 13 ||
            item == 14) {
            if (!p->f72ad) {
                return 0;
            }
            if (p->held & 0xf0) {
                diff = (pl_angle_to_opponent(p) - g_cam_yaw16 - pl_stick_dir_angle(p)) & 0xffff;
                if (diff & 0x8000) {
                    diff |= 0xffff0000;
                }
                if (diff > -0x6000 && diff < 0x6000) {
                    return 1;
                }
                return 0;
            }
        }
    }
    return 1;
}

char pl_has_item_action(Fighter *p)
{
    if (pl_get_held_item_class(p)) {
        return 0;
    }
    if (p->f7221) {
        return 1;
    }
    return 0;
}

char pl_has_item_action_copy(Fighter *p)
{
    if (pl_get_held_item_class(p)) {
        return 0;
    }
    if (p->f7221) {
        return 1;
    }
    return 0;
}

char pl_check_evade_input(Fighter *p)
{
    int diff;

    if (pl_get_held_item_class(p)) {
        return 0;
    }
    if (0U) {
        p++;
    }
    if (p->f72af == 0) {
        return 0;
    }
    if ((((float *)p)[9] - ((Fighter *)((int *)p)[7])->pos.y < 0.0f
             ? -(p->pos.y - p->opponent->pos.y)
             : p->pos.y - p->opponent->pos.y) > 100.0f) {
        return 0;
    }
    if (p->opponent->ground_mode) {
        return 0;
    }
    if ((10 == p->opponent->state_id && p->opponent->state_ticks <= 15 && p->opponent->record_id) ||
        (p->opponent->state_id == 11 && p->opponent->state_ticks <= 15 && p->opponent->record_id)) {
        if (p->pressed & 4) {
            p->combo_flag = 1;
            p->f7221 = 12;
            return 1;
        }
        if (p->pressed & 0xF0) {
            p->combo_flag = 1;
            diff = (unsigned short)(pl_stick_dir_angle(p) + g_cam_yaw16);
            diff = (unsigned short)(diff - pl_angle_to_opponent(p));
            if (diff & 0x8000) {
                diff |= 0xFFFF0000;
            }
            if (p->opponent->state_id != 11 && -3640 <= diff && diff <= 3640) {
                p->f7221 = 9;
            } else if (0 < diff && diff <= 18204) {
                p->f7221 = 10;
                if (0U) {
                    diff = 0;
                }
            } else if (diff < 0 && diff >= -18204) {
                p->f7221 = 11;
                if (0U) {
                    diff = 0;
                }
            } else {
                p->f7221 = pl_get_stick_dir_index(p);
            }
            return 1;
        }
    }
    return 0;
}

void pl_start_state28_item(Fighter *p)
{
    p->f720a = 2;
    pl_change_state(p, 28, 0);
    p->opponent->step = 3;
}

void pl_start_item_action(Fighter *p)
{
    switch (p->f7221) {
    case 9:
        pl_start_state28_item(p);
        break;
    case 12:
        pl_change_state(p, 5, 4);
        break;
    default:
        pl_change_state(p, 7, p->f7221);
        break;
    }
}

int pl_holds_left_or_right(Fighter *p)
{
    if (p->held & 0xC0) {
        return -1;
    }
    return 0;
}

int pl_holds_forward(Fighter *p)
{
    if (!p->mirror) {
        if (p->held & 0x80) {
            return 1;
        }
    } else {
        if (p->held & 0x40) {
            return 1;
        }
    }
    return 0;
}

int pl_holds_back(Fighter *p)
{
    if (!p->mirror) {
        if (p->held & 0x40) {
            return 1;
        }
    } else {
        if (p->held & 0x80) {
            return 1;
        }
    }
    return 0;
}

char pl_match_neutral_move_input(Fighter *p, signed char i)
{
    MoveCmd *c;
    int bits;

    bits = (p->pressed | p->buttons_buffered | (p->held & 0xF0)) & 0x6F0;
    c = &g_move_cmd_list_tab[p->chara][i];
    if (c->f0 != 99) {
        if (!c->dirs) {
            if (0U) {
                i = 0;
            }
            if (c->buttons & bits & 0x600) {
                if (bits & 0x400) {
                    p->f721e = 0;
                } else {
                    p->f721e = 1;
                }
                return 1;
            }
        }
    }
    return 0;
}

char pl_check_any_combo_input(Fighter *p)
{
    char r;

    if (!p->f723a) {
        if ((r = pl_find_move_input_any((Fighter *)p)) != 0) {
            p->f723a = 1;
            return r;
        }
    }
    return 0;
}

char pl_check_next_combo_move(Fighter *p)
{
    MovePair *m;

    m = &k_pl_combo_moves_by_char[p->chara][p->move_slot];
    if (m->a != 98) {
        if (pl_match_neutral_move_input(p, m->a)) {
            return m->a + 1;
        }
    }
    if (m->b != 98) {
        if (pl_match_neutral_move_input(p, m->b)) {
            return m->b + 1;
        }
    }
    return 0;
}

void pl_start_idle_motion(Fighter *p)
{
    switch (pl_get_held_item_class(p)) {
    case 0:
    case 17:
    case 18:
    case 19:
        pl_start_motion(p, 0, 0);
        break;
    case 13:
        pl_start_motion(p, 2, 55);
        break;
    case 1:
    case 11:
        pl_start_motion(p, 2, 220);
        break;
    case 2:
    case 3:
        pl_start_motion(p, 2, 238);
        break;
    case 15:
        pl_start_motion(p, 2, 104);
        break;
    case 4:
    case 16:
        pl_start_motion(p, 2, 81);
        break;
    case 5:
    case 6:
    case 7:
        pl_start_motion(p, 2, 194);
        break;
    case 14:
        pl_start_motion(p, 2, 26);
        break;
    case 8:
        pl_start_motion(p, 2, 248);
        break;
    case 9:
    case 10:
    case 12:
        pl_start_motion(p, 2, 230);
        break;
    }
}

void pl_state_idle_init(Fighter *p, char moving)
{
    p->state_id = 0;
    pl_timer_disable(p);
    p->vel.x = p->vel.z = p->vel.y = 0.0f;
    p->acc.x = p->acc.z = p->acc.y = 0.0f;
    if (moving) {
        p->ground_mode = 1;
        pl_start_motion(p, 0, 1);
    } else {
        if (0U) {
            p++;
        }
        p->ground_mode = 0;
        pl_start_idle_motion(p);
    }
}

void pl_update_walk_motion(Fighter *p)
{
    int ang;
    int diff;
    int zone;

    ang = (unsigned short)(pl_stick_dir_angle(p) + g_cam_yaw16);
    diff = (unsigned short)(ang - p->rot.y);
    if (diff & 0x8000) {
        diff |= 0xFFFF0000;
    }
    if (diff < 0x2000 && diff > -0x2000) {
        zone = 0;
    } else if (diff < -0x2000 && diff > -0x6000) {
        zone = 1;
    } else if (diff > 0x2000 && diff < 0x6000) {
        zone = 2;
    } else {
        zone = 3;
    }
    if (p->f7237 != (signed char)zone || p->held_kind == 8) {
        p->f7237 = zone;
        switch (pl_get_held_item_class(p)) {
        case 0:
        case 17:
        case 18:
        case 19:
            switch (p->f7237) {
            case 0:
                pl_start_motion(p, 0, 3);
                break;
            case 1:
                pl_start_motion(p, 0, 28);
                break;
            case 2:
                pl_start_motion(p, 0, 27);
                break;
            default:
                pl_start_motion(p, 0, 4);
                break;
            }
            break;
        case 13:
            pl_start_motion(p, 2, 56);
            break;
        case 1:
        case 11:
            pl_start_motion(p, 2, 221);
            break;
        case 2:
        case 3:
            pl_start_motion(p, 2, 239);
            break;
        case 15:
            pl_start_motion(p, 2, 105);
            break;
        case 4:
        case 16:
            pl_start_motion(p, 2, 82);
            break;
        case 5:
        case 6:
        case 7:
            pl_start_motion(p, 2, 196);
            break;
        case 14:
            pl_start_motion(p, 2, 31);
            break;
        case 8:
            pl_start_motion(p, 2, 249);
            break;
        case 9:
        case 10:
        case 12:
            pl_start_motion(p, 2, 231);
            break;
        }
        p->motion_dirty_a = 0;
        p->motion_dirty_b = 8;
    }
}

void pl_state_walk_init(Fighter *p)
{
    p->state_id = 2;
    p->ground_mode = 0;
    pl_timer_disable(p);
    if (pl_get_held_item_class(p)) {
        p->timer = 10;
    } else {
        p->timer = 7;
    }
    p->count_a = 0;
    p->count_c = 15;
    p->vel.y = p->acc.y = 0.0f;
    p->f7243 = 4;
    p->f7237 = 99;
    pl_update_walk_motion(p);
    p->target_yaw = (unsigned short)(pl_stick_dir_angle(p) + g_cam_yaw16);
    pl_set_velocity_from_move_table(p, p->target_yaw);
    p->motion_dirty_a = p->motion_dirty_b = 1;
}

void pl_state04_init(Fighter *p)
{
    p->state_id = 4;
    p->ground_mode = 0;
    pl_timer_disable(p);
    p->f721b = 0;
    p->timer = 0;
    p->count_b = 6;
    p->f721c = 0;
    p->vel.x = p->vel.z = p->vel.y = p->acc.x = p->acc.z = p->acc.y = 0.0f;
    switch (pl_get_held_item_class(p)) {
    case 0:
    case 17:
    case 18:
    case 19:
        pl_start_motion(p, 0, 5);
        break;
    case 13:
        pl_start_motion(p, 2, 92);
        break;
    case 9:
    case 10:
    case 12:
        pl_start_motion(p, 2, 232);
        break;
    case 1:
    case 11:
        pl_start_motion(p, 2, 222);
        break;
    case 2:
    case 3:
        pl_start_motion(p, 2, 240);
        break;
    case 15:
        pl_start_motion(p, 2, 106);
        break;
    case 4:
    case 16:
        pl_start_motion(p, 2, 83);
        break;
    case 5:
    case 6:
    case 7:
        pl_start_motion(p, 2, 198);
        break;
    case 14:
        pl_start_motion(p, 2, 32);
        break;
    case 8:
        pl_start_motion(p, 2, 250);
        break;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
}

void pl_start_fall_motion(Fighter *p)
{
    switch (pl_get_held_item_class(p)) {
    case 0:
    case 17:
    case 18:
    case 19:
        pl_start_motion(p, 0, 6);
        break;
    case 13:
        pl_start_motion(p, 2, 93);
        break;
    case 9:
    case 10:
    case 12:
        pl_start_motion(p, 2, 233);
        break;
    case 1:
    case 11:
        pl_start_motion(p, 2, 223);
        break;
    case 2:
    case 3:
        pl_start_motion(p, 2, 241);
        break;
    case 15:
        pl_start_motion(p, 2, 107);
        break;
    case 4:
    case 16:
        pl_start_motion(p, 2, 84);
        break;
    case 5:
    case 6:
    case 7:
        pl_start_motion(p, 2, 199);
        break;
    case 14:
        pl_start_motion(p, 2, 66);
        break;
    case 8:
        pl_start_motion(p, 2, 251);
        break;
    }
}

void pl_state05_init(Fighter *p, char sub)
{
    p->state_id = 5;
    p->ground_mode = 2;
    pl_timer_disable(p);
    p->timer = 0;
    p->count_c = 0;
    p->f721b = sub;
    if (!p->held_kind && p->f721b != 5) {
        p->rot.y = pl_angle_to_opponent(p);
    }
    p->f71ef = pl_stick_zone(p);
    if (p->f721b >= 6) {
        if (!(p->acc.y < 0.0f)) {
            p->acc.y = p->gravity;
        }
        pl_start_fall_motion(p);
        p->count_b = 0;
        return;
    }
    if (pl_get_held_item_class(p)) {
        p->f721b = 0;
    }
    p->f71e0 = p->pos.y;
    switch (p->f721b) {
    case 4:
        p->hit_on[1] = 10;
        snd_play_side_se(p->slot, 15);
        snd_play_char_voice(p, 16);
    case 0:
    default:
        pl_start_fall_motion(p);
        pl_set_velocity_toward_target(p);
        p->f7219 = 0;
        p->f721a = 0;
        break;
    case 1:
        switch (p->f71ef) {
        case 0:
        case 1:
        case 2:
            pl_start_motion(p, 0, 13);
            break;
        case 3:
            pl_start_motion(p, 0, 16);
            break;
        case 4:
            pl_start_motion(p, 0, 10);
            break;
        }
        pl_set_velocity_toward_target(p);
        p->f7219 = 0;
        p->f721a = 0;
        p->count_b = 0;
        break;
    case 2:
        if (1U) {
        } else {
            return;
        }
        p->rot.y = (unsigned short)(pl_stick_dir_angle(p) + g_cam_yaw16);
        p->f721c = 0;
        pl_start_motion(p, 0, 10);
        pl_set_velocity_from_heading(p);
        p->f7219 = 0;
        p->f721a = 0;
        p->count_b = 0;
        break;
    case 3:
        pl_start_motion(p, 0, 13);
        pl_launch_jump(p);
        p->count_b = 0;
        snd_play_jump_se(p->slot, 1);
        return;
    case 5:
        pl_start_motion(p, 0, 6);
        p->acc.x = p->acc.z = 0.0f;
        p->vel.y = 25.0f;
        p->acc.y = -1.0999999f;
        p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * 2.1999998f;
        p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * 2.1999998f;
        break;
    }
    snd_play_jump_se(p->slot, 0);
    if (1U) {
    } else {
        return;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
}

void pl_apply_air_control(Fighter *p)
{
    int ang;

    if (!(p->held & 0xF0)) {
        return;
    }
    ang = (unsigned short)(pl_stick_dir_angle(p) + g_cam_yaw16);
    switch (p->f721b) {
    case 0:
    case 1:
    case 4:
    case 6:
    default:
        p->pos.x += math_cos_angle16(0x14000 - ang) *
                    g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f1c;
        p->pos.z += math_sin_angle16(0x14000 - ang) *
                    g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f1c;
        break;
    case 3:
        p->pos.x += math_cos_angle16(0x14000 - ang) *
                    g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f30;
        p->pos.z += math_sin_angle16(0x14000 - ang) *
                    g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f30;
        break;
    case 2:
        p->pos.x += math_cos_angle16(0x14000 - ang) *
                    g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f34;
        p->pos.z += math_sin_angle16(0x14000 - ang) *
                    g_pl_char_param_tbl[p->chara][((unsigned char)p->power_form)].f34;
        break;
    case 5:
        break;
    }
}

void pl_state06_init(Fighter *p)
{
    signed char n;
    int ang;

    p->state_id = 6;
    p->ground_mode = 0;
    pl_timer_disable(p);
    pl_reset_pose(p);
    p->effect_flag_a = 0;
    p->effect_flag_b = 0;
    p->effect_flag_c = 0;
    p->vel.x = p->vel.z = 0.0f;
    p->timer = 4;
    p->f721c = 0;
    if (p->pos.y != p->f71e0 && (n = hit_find_floor_obj_type1(p)) != 0) {
        ang = math_angle_between_points_xz(&p->pos, &p->contacts[n - 1]->pos);
        p->pos.x += math_cos_angle16(0x14000 - ang) * 10.0f;
        p->pos.z += math_sin_angle16(0x14000 - ang) * 10.0f;
    }
    switch (pl_get_held_item_class(p)) {
    case 0:
    case 17:
    case 18:
    case 19:
        pl_start_motion(p, 0, 9);
        break;
    case 13:
        pl_start_motion(p, 2, 95);
        break;
    case 9:
    case 10:
    case 12:
        pl_start_motion(p, 2, 234);
        break;
    case 1:
    case 11:
        pl_start_motion(p, 2, 224);
        break;
    case 2:
    case 3:
        pl_start_motion(p, 2, 242);
        break;
    case 15:
        pl_start_motion(p, 2, 118);
        break;
    case 4:
    case 16:
        pl_start_motion(p, 2, 85);
        break;
    case 5:
    case 6:
    case 7:
        pl_start_motion(p, 2, 200);
        break;
    case 14:
        pl_start_motion(p, 2, 67);
        break;
    case 8:
        pl_start_motion(p, 2, 252);
        break;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_spawn_hit_effect_with_se(p);
    if (p->chara == 4) {
        cam_set_shake_ramp(10, 10);
    }
}

void pl_state_fall_init(Fighter *p)
{
    p->state_id = 14;
    p->ground_mode = 2;
    pl_timer_disable(p);
    p->f721c = 0;
    p->vel.x = p->vel.z = p->vel.y = p->acc.x = p->acc.z = p->acc.y = 0.0f;
    pl_start_fall_motion(p);
}
