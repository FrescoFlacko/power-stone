/* @unit 0c095430-0c095ef8 @fill 00 */

#include "game/globals.h"
#include "game/protos.h"

typedef void (*PlFunc)(Fighter *);
extern short g_pl_hit_freeze_timer;
extern SaveOptions g_save_options;

extern void obj_spawn_power_stone_knocked_out(Vec3 *pos, int ang, float dist, int kind);
extern void item_director_queue_kind(int a);
extern void snd_spawn_delayed_sound(int id, int se, int delay);

void pl_state19_update(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_state21_update(Fighter *p)
{
    g_char_state21_update_tab[p->chara](p);
}

void pl_state22_update(Fighter *p)
{
    g_char_state22_update_tab[p->chara](p);
}

int game_get_power_form_side(void)
{
    Fighter *p;

    if (g_players[0].state_id != 23 && g_players[1].state_id != 23) {
        if (g_players[0].f71f3) {
            return 1;
        }
        if (g_players[1].f71f3) {
            return 2;
        }
    } else {
        if (g_players[0].state_id == 23 && g_players[0].step) {
            return 1;
        }
        if (g_players[1].state_id == 23 && g_players[1].step) {
            return 2;
        }
    }
    return 0;
}

void pl_state23_phase0(Fighter *p)
{
    if (p->count_a) {
        if (p->count_a < 15) {
            if (p->count_a & 1) {
                p->power_form = 1;
            } else {
                p->power_form = 0;
            }
            pl_reset_model_parts(p);
        }
        if (--p->count_a == 0) {
            pl_set_power_form_on(p);
            p->f71f3 = p->power_form;
            if (game_is_battle_active() && !p->cpu_controlled) {
                g_pl_state23_counts_by_char[p->chara]++;
            }
        }
    }
    switch (p->chara) {
    case 1:
        if (p->ground_mode != 2) {
            if (pl_step_motion(p)) {
                p->timer = 0;
            }
            p->effect_flag_c = 0;
            if (p->motion_frame >= 72 && p->motion_frame <= 94) {
                p->effect_flag_c = 1;
            }
            if (p->motion_frame >= 138 && p->motion_frame <= 150) {
                p->effect_flag_c = 1;
            }
        } else {
            switch (p->step2) {
            case 0:
                pl_step_motion(p);
                if (p->motion_frame == 30) {
                    p->step2++;
                }
                break;
            case 1:
                pl_apply_gravity(p);
                pl_apply_velocity(p);
                pl_step_motion(p);
                if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
                    p->step2++;
                    pl_start_motion(p, 3, 12);
                    return;
                }
                if (p->motion_frame >= 72 && p->motion_frame <= 94) {
                    p->effect_flag_c = 1;
                }
                if (p->motion_frame >= 138 && p->motion_frame <= 150) {
                    p->effect_flag_c = 1;
                }
                break;
            case 2:
                if (pl_step_motion(p)) {
                    p->timer = 0;
                }
                p->effect_flag_c = 0;
                if (p->motion_frame >= 3 && p->motion_frame <= 25) {
                    p->effect_flag_c = 1;
                }
                if (p->motion_frame >= 69 && p->motion_frame <= 80) {
                    p->effect_flag_c = 1;
                }
                break;
            }
        }
        if (0U) {
            p->effect_flag_c = 1;
            p->timer = 0;
            pl_apply_motion_translation(p);
        }
        break;
    case 2:
    case 3:
        switch (p->step2) {
        case 0:
            if (p->ground_mode != 2) {
                if (pl_step_motion(p)) {
                    pl_start_motion(p, 3, 11);
                    p->step2 = 2;
                }
            } else {
                if (pl_step_motion(p)) {
                    p->step2++;
                }
                pl_apply_motion_translation(p);
            }
            break;
        case 1:
            pl_apply_gravity(p);
            pl_apply_velocity(p);
            pl_step_motion(p);
            pl_apply_motion_translation(p);
            if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
                p->step2++;
                pl_start_motion(p, 3, 11);
            }
            break;
        case 2:
            if (pl_step_motion(p)) {
                p->timer = 0;
            }
            pl_apply_motion_translation(p);
            break;
        }
        break;
    case 0:
    case 4:
    case 5:
    case 6:
    case 7:
    default:
        if (0U)
            pl_step_motion(p);
        switch (p->step2) {
        case 0:
            if (pl_step_motion(p)) {
                if (!(p->ground_contact > 0.0f)) {
                    p->step2++;
                } else {
                    p->timer = 0;
                }
            }
            pl_apply_motion_translation(p);
            break;
        case 1:
            pl_apply_gravity(p);
            pl_apply_velocity(p);
            pl_step_motion(p);
            pl_apply_motion_translation(p);
            if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
                p->step2++;
                pl_start_motion(p, 3, 12);
            }
            break;
        case 2:
            if (pl_step_motion(p)) {
                p->timer = 0;
            }
            pl_apply_motion_translation(p);
            break;
        }
        break;
    }
}

void pl_state23_phase1(Fighter *p)
{
    if (--p->count_a == 0) {
        pl_set_power_form_off(p);
        p->f71f3 = p->power_form;
        snd_play_side_se(p->slot, 19);
        p->f7214 = k_pl_stun_limit_by_char[p->chara];
        if (p->stones >= 3) {
            Vec3 pos;
            Vec3 zero;
            int ang;

            pos = p->pos;
            pos.y += 100.0f;
            if (g_fighter_distance > 500.0f) {
                ang = pl_angle_to_opponent(p);
                obj_spawn_power_stone_knocked_out(&pos, ang, g_fighter_distance / 2.0f, 0);
                zero.x = zero.y = zero.z = 0.0f;
                ang = math_angle_between_points_xz(&p->pos, &zero);
                ang = (ang +
                       (int)((float)(short)((unsigned int)(math_rand_float() * 255.0f) % 180) *
                             65536.0f / 360.0f) -
                       0x4000) &
                      0xFFFF;
                if (g_save_options.option[1] && g_save_options.unlock[5]) {
                    obj_spawn_power_stone_knocked_out(&pos, ang, g_fighter_distance * 1.5f, 0);
                    item_director_queue_kind(0);
                } else {
                    obj_spawn_power_stone_knocked_out(&pos, ang, g_fighter_distance * 1.5f, 1);
                    item_director_queue_kind(2);
                }
            } else {
                zero.x = zero.y = zero.z = 0.0f;
                ang = math_angle_between_points_xz(&p->pos, &zero);
                if (g_save_options.option[1] && g_save_options.unlock[5]) {
                    obj_spawn_power_stone_knocked_out(&pos, ang, 1500.0f, 0);
                    obj_spawn_power_stone_knocked_out(&pos, (unsigned short)(ang + 0x1555), 1000.0f, 0);
                    item_director_queue_kind(0);
                } else {
                    obj_spawn_power_stone_knocked_out(&pos, ang, 1500.0f, 0);
                    obj_spawn_power_stone_knocked_out(&pos, (unsigned short)(ang + 0x1555), 1000.0f, 1);
                    item_director_queue_kind(2);
                }
            }
            snd_play_side_se(p->slot, 17);
            snd_spawn_delayed_sound(p->slot, 17, 3);
            snd_spawn_delayed_sound(p->slot, 17, 6);
            p->stones = 0;
            p->stone_bits = 0;
            fx_spawn_pickup_spin_rings((GameObject *)p);
        }
    }
    switch (p->chara) {
    case 0:
    case 4:
    case 9:
    default:
        switch (p->step2) {
        case 0:
            if (pl_step_motion(p)) {
                if (p->ground_contact > 0.0f) {
                    if (p->chara == 4) {
                        pl_start_motion(p, 3, 10);
                    } else {
                        pl_start_motion(p, 0, 9);
                    }
                    p->step2 = 2;
                } else {
                    p->step2++;
                }
            }
            break;
        case 1:
            pl_apply_gravity(p);
            pl_apply_velocity(p);
            pl_step_motion(p);
            if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
                if (p->chara == 4) {
                    pl_start_motion(p, 3, 10);
                } else {
                    pl_start_motion(p, 0, 9);
                }
                p->step2++;
            }
            break;
        case 2:
            if (pl_step_motion(p)) {
                if (!p->power_form) {
                    p->timer = 0;
                }
            }
            break;
        }
        break;
    case 1:
        switch (p->step2) {
        case 0:
            if (pl_step_motion(p)) {
                if (p->ground_contact > 0.0f) {
                    pl_start_motion(p, 3, 10);
                    p->step2 = 2;
                } else {
                    p->step2++;
                }
            }
            break;
        case 1:
            pl_apply_gravity(p);
            pl_apply_velocity(p);
            pl_step_motion(p);
            if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
                pl_start_motion(p, 3, 10);
                p->step2++;
            }
            break;
        case 2:
            if (pl_step_motion(p)) {
                if (!p->power_form) {
                    p->timer = 0;
                }
            }
            break;
        }
        break;
    }
}

void pl_state23_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        p->hit_on[1] = 1;
        pl_state23_phase0(p);
        if (--p->timer <= 0) {
            g_pl_hit_freeze_timer = 0;
            fxslot_stop_dim();
            p->held_kind = 0;
            p->held_obj = 0;
            pl_end_action_choose_state(p);
        }
        break;
    case 1:
        pl_state23_phase1(p);
        if (--p->timer <= 0) {
            p->held_kind = 0;
            p->held_obj = 0;
            pl_end_action_choose_state(p);
        }
        break;
    }
}

void pl_state24_update(Fighter *p)
{
    int ang;
    int diff;

    switch (p->count_b) {
    case 0:
    default:
        pl_step_motion(p);
        if (--p->timer <= 0) {
            pl_end_action_choose_state(p);
        } else {
            diff = p->rot.y - (ang = pl_angle_to_opponent(p));
            diff &= 0xFFFF;
            if (diff & 0x8000) {
                diff |= 0xFFFF0000;
            }
            if (diff <= -1820 || diff >= 1820) {
                p->rot.y += (diff > 0 ? -910 : 910);
                p->rot.y &= 0xFFFF;
            }
            if (pl_no_ground(p)) {
                pl_change_state(p, 14, 0);
                return;
            } else {
                if (pl_button_jump_pressed(p)) {
                    pl_change_state(p, 4, 0);
                    return;
                } else {
                    if (pl_try_start_move(p)) {
                        pl_change_state(p, 10, p->ground_mode == 0 ? 0 : 1);
                        return;
                    } else {
                        if (p->held & 0xF0) {
                            if (pl_should_walk(p)) {
                                pl_change_state(p, 2, 0);
                                return;
                            }
                            pl_change_state(p, 31, 1);
                            return;
                        } else if (pl_has_item_action(p)) {
                            pl_change_state(p, 31, 1);
                            return;
                        }
                    }
                }
            }
        }
        break;
    case 2:
        if (pl_try_start_move(p)) {
            pl_change_state(p, 10, p->ground_mode == 0 ? 0 : 1);
            return;
        }
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
            pl_change_state(p, 6, 0);
            return;
        }
        pl_step_motion(p);
        break;
    case 1:
    case 3:
        pl_step_motion(p);
        if (p->key_flags) {
            pl_end_action_choose_state(p);
            return;
        }
        break;
    case 4:
        pl_step_motion(p);
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
            p->rot.y = pl_angle_to_opponent(p);
            pl_change_state(p, 6, 0);
            return;
        }
        break;
    }
}

void pl_state25_update(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
        return;
    }
    pl_apply_motion_translation(p);
}

void pl_state30_update(Fighter *p)
{
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_spawn_hit_effect_with_se(p);
        pl_change_state(p, 6, 0);
        return;
    }
    pl_step_motion(p);
    switch (p->step) {
    case 0:
        p->pos.y += p->vel.y;
        p->vel.y += p->acc.y;
        if (p->vel.y < 0.0f) {
            p->step++;
        }
        break;
    case 1:
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        break;
    }
}
