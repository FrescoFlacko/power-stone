/* @unit 0c091184-0c0921bc @fill 00 -macsave=1 -extra=a=400 */
#include "game/game.h"

typedef struct {
    char p0[6];
    unsigned char f6; /* 0x06 */
} HitEntry;
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void pl_start_motion(Fighter *, int, int);
extern signed char pl_step_motion(Fighter *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern char pl_landed(void *);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_apply_motion_translation(Fighter *);
extern void pl_change_state(Fighter *, int, int);
extern void pl_end_action_choose_state(Fighter *);
extern void cam_set_shake_ramp(int, int);
extern void snd_play_side_se(int, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void pl_spawn_floor_impact(void *);
extern void pl_clear_status_timer(void *);
extern void hit_apply_record_extras(void *);
extern void pl_hitreact_calc_launch_velocity(void *);
extern void pl_hitreact_start_ground_motion(void *);
extern char pl_hitreact_return_zero_stub(void *);
extern char pl_start_knockback_reaction(void *);
extern int game_is_battle_active(void);
extern void fx_spawn_falling_sprite_kind85(Vec3 *, int);
extern void fx_spawn_hitreact_rubble(GameObject *);
extern int math_angle_between_points_xz(Vec3 *, Vec3 *);
extern int pl_stick_dir_angle(Fighter *);
extern void pl_reset_pose(Fighter *);
extern void pl_hitreact_start_vibration(void *);
extern void pl_set_power_form_off(Fighter *);
extern void pl_setup_return_zero(void *);
extern short g_cam_yaw16;
extern signed char k_hitreact23_motions[];
extern signed char k_hitreact00_times_ground[3][6];
extern void (*g_hit_reaction_tab[])(Fighter *);

void pl_hitreact_18_phase0(Fighter *p)
{
    pl_start_motion(p, 2, 181);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->hit_b = 64;
    p->ground_mode = 0;
    p->timer = 180;
    p->input_buffer[0] = 30;
    p->pos.y -= 100.0f;
    p->step2++;
}

void pl_hitreact_18_phase1(Fighter *p)
{
    pl_step_motion(p);
    p->hit_b = 64;
    if (--p->timer == 0) {
        pl_start_motion(p, 2, 182);
        p->vel.y = 12.299999f;
        p->acc.y = -0.94f;
        p->vel.x = math_cos_angle16(-p->rot.y + 0x14000) * 200.0f / 26.0f;
        p->vel.z = math_sin_angle16(-p->rot.y + 0x14000) * 200.0f / 26.0f;
        p->acc.x = p->acc.z = 0.0f;
        p->ground_mode = 2;
        p->timer = 6;
        p->step2++;
    }
}

void pl_hitreact_18_phase2(Fighter *p)
{
    if (p->timer != 0) {
        pl_step_motion(p);
        p->timer--;
    } else {
        if (p->vel.y < 0.0f && pl_landed(p)) {
            pl_change_state(p, 6, 0);
            return;
        }
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        pl_step_motion(p);
    }
}

void pl_hitreact_18_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_hitreact_18_phase0(p);
        break;
    case 1:
        pl_hitreact_18_phase1(p);
        break;
    case 2:
        pl_hitreact_18_phase2(p);
        break;
    }
}

void pl_hitreact_19_phase0(Fighter *p)
{
    p->special_flag = 2;
    pl_start_motion(p, 2, 187);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->ground_mode = 2;
    p->timer = 0;
    p->vel.x = p->vel.z = p->vel.y = p->acc.x = p->acc.z = p->acc.y = 0.0f;
    p->step2++;
}

void pl_hitreact_19_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (p->timer < 60) {
        p->special_flag = 2;
    }
    switch (p->timer++) {
    case 44:
        p->vel.x = math_cos_angle16(0x1c000 - p->rot.y) * 5.7099996f;
        p->vel.z = math_sin_angle16(0x1c000 - p->rot.y) * 5.7099996f;
        break;
    case 52:
        p->acc.y = -2.5f;
        break;
    case 65:
        p->vel.x = p->vel.z = 0.0f;
        break;
    }
    if (p->vel.y < 0.0f && pl_landed(p)) {
        cam_set_shake_ramp(5, 5);
        p->vel.y = 16.0f;
        p->acc.y = -2.0f;
        p->vel.x = p->vel.z = 0.0f;
        pl_start_motion(p, 2, 163);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->ground_mode = 3;
        pl_spawn_floor_impact(p);
        pl_clear_status_timer(p);
        if (p->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&p->pos, p->rot.y);
        }
        p->step2++;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_hitreact_19_phase2(Fighter *p)
{
    if (p->vel.y < 0.0f && pl_landed(p)) {
        cam_set_shake_ramp(5, 5);
        pl_change_state(p, 15, 0);
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    pl_step_motion(p);
}

void pl_hitreact_19_phase3(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_change_state(p, 13, 0);
    }
}

void pl_hitreact_19_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_hitreact_19_phase0(p);
        break;
    case 1:
        pl_hitreact_19_phase1(p);
        break;
    case 2:
        pl_hitreact_19_phase2(p);
        break;
    case 3:
        pl_hitreact_19_phase3(p);
        break;
    }
}

void pl_hitreact_20_phase0(Fighter *p)
{
    pl_start_motion(p, 2, 189);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->ground_mode = 2;
    p->timer = 75;
    p->step2++;
}

void pl_hitreact_20_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (--p->timer == 0) {
        p->acc.y = -2.5f;
        p->step2++;
    }
}

void pl_hitreact_20_phase2(Fighter *p)
{
    pl_step_motion(p);
    if (pl_landed(p)) {
        cam_set_shake_ramp(5, 5);
        p->vel.y = 16.0f;
        p->acc.y = -2.0f;
        p->vel.z = 0.0f;
        p->vel.x = 0.0f;
        p->acc.z = 0.0f;
        p->acc.x = 0.0f;
        pl_start_motion(p, 2, 163);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->ground_mode = 3;
        pl_spawn_floor_impact(p);
        pl_clear_status_timer(p);
        if (p->surface_type != 2) {
            fx_spawn_falling_sprite_kind85(&p->pos, p->rot.y);
        }
        p->step2++;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_hitreact_20_phase3(Fighter *p)
{
    if (p->vel.y < 0.0f && pl_landed(p)) {
        cam_set_shake_ramp(5, 5);
        pl_change_state(p, 15, 0);
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    pl_step_motion(p);
}

void pl_hitreact_20_phase4(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_change_state(p, 13, 0);
    }
}

void pl_hitreact_20_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_hitreact_20_phase0(p);
        break;
    case 1:
        pl_hitreact_20_phase1(p);
        break;
    case 2:
        pl_hitreact_20_phase2(p);
        break;
    case 3:
        pl_hitreact_20_phase3(p);
        break;
    case 4:
        pl_hitreact_20_phase4(p);
        break;
    }
}

void pl_hitreact_21_phase0(Fighter *p)
{
    pl_start_motion(p, 2, 176);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->ground_mode = 2;
    if (((Fighter *)p->f7294) != 0) {
        p->rot.y =
            (math_angle_between_points_xz(&p->pos, &((Fighter *)p->f7294)->pos) + 0x8000) & 0xFFFF;
    } else {
        p->rot.y = (p->rot.y + 0x8000) & 0xFFFF;
    }
    p->vel.x = math_cos_angle16(-p->rot.y + 0x14000) * 4.0f;
    p->vel.z = math_sin_angle16(-p->rot.y + 0x14000) * 4.0f;
    p->acc.x = p->acc.z = 0.0f;
    p->vel.y = 25.0f;
    p->acc.y = -1.1999999f;
    p->timer = 0;
    fx_spawn_hitreact_rubble((GameObject *)p);
    snd_play_side_se(p->slot, 40);
    p->step2++;
}

void pl_hitreact_21_stick_vector(Fighter *p)
{
    int d;

    if (((unsigned int)p->held) & 0xF0) {
        d = (unsigned short)(pl_stick_dir_angle(p) + g_cam_yaw16);
        d = (d - p->rot.y) & 0xFFFF;
        if (d & 0x8000) {
            d |= 0xFFFF0000;
        }
        if (d <= -0x2000) {
            p->rot.y -= 0x2000;
        } else if (d >= 0x2000) {
            p->rot.y += 0x2000;
        } else {
            p->rot.y += d / 2;
        }
        p->rot.y &= 0xFFFF;
        p->vel.x = math_cos_angle16(-p->rot.y + 0x14000) * 4.0f;
        p->vel.z = math_sin_angle16(-p->rot.y + 0x14000) * 4.0f;
    }
}

void pl_hitreact_21_phase1(Fighter *p)
{
    if (pl_step_motion(p) && p->timer == 0) {
        pl_start_motion(p, 2, 193);
        p->timer++;
    }
    if (p->vel.y < 0.0f && pl_landed(p)) {
        cam_set_shake_ramp(5, 5);
        p->vel.y = 15.0f;
        p->acc.y = -1.0f;
        pl_start_motion(p, 2, 178);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->timer = 0;
        pl_hitreact_21_stick_vector(p);
        p->ground_mode = 2;
        p->step2++;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_hitreact_21_phase2(Fighter *p)
{
    pl_step_motion(p);
    if (p->vel.y < 0.0f && pl_landed(p)) {
        if (++p->timer <= 1) {
            p->ground_mode = 2;
            p->vel.y = -(p->timer * 5.0f) + 15.0f;
            pl_start_motion(p, 2, 178);
            pl_hitreact_21_stick_vector(p);
        } else {
            pl_start_motion(p, 2, 99);
            p->ground_mode = 3;
            p->step2++;
        }
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_hitreact_21_phase3(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_change_state(p, 15, 0);
    }
}

void pl_hitreact_21_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_hitreact_21_phase0(p);
        break;
    case 1:
        pl_hitreact_21_phase1(p);
        break;
    case 2:
        pl_hitreact_21_phase2(p);
        break;
    case 3:
        pl_hitreact_21_phase3(p);
        break;
    }
}

void pl_hitreact_22_phase0(Fighter *p)
{
    if (p->timer != 0) {
        p->timer--;
        if (p->count_a) {
            pl_step_motion(p);
        }
        p->count_a--;
    } else {
        pl_step_motion(p);
        if (!pl_hitreact_return_zero_stub(p)) {
            if (p->vel.y < 0.0f && pl_landed(p)) {
                pl_start_motion(p, 2, 153);
                p->step2++;
                return;
            }
            pl_apply_velocity(p);
            pl_apply_acceleration(p);
        }
    }
}

void pl_hitreact_22_phase1(Fighter *p)
{
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        pl_clear_status_timer(p);
        pl_change_state(p, 15, 0);
    }
}

void pl_hitreact_22_update(Fighter *p)
{
    p->hit_on[1] = 1;
    switch (p->step2) {
    case 0:
        pl_hitreact_22_phase0(p);
        break;
    case 1:
        pl_hitreact_22_phase1(p);
        break;
    }
}

void pl_hitreact_23_phase0(Fighter *p)
{
    int n;

    p->timer = 120;
    switch (((HitEntry *)p->recv_rec)->f6) {
    case 0:
        pl_start_motion(p, 2, k_hitreact23_motions[p->f7205]);
        p->hit_a = 0;
        p->hit_b = 10;
        p->step2++;
        break;
    case 98:
        pl_start_motion(p, 2, 15);
        p->hit_a = 0;
        p->hit_b = 10;
        p->rot.y = p->opponent->rot.y;
        p->timer = 150;
        p->step2++;
        break;
    case 99:
        pl_start_motion(p, 2, 175);
        p->step2 = 2;
        p->hit_on[1] = 1;
        break;
    case 96:
        n = 15;
    st:
        pl_start_motion(p, 2, n);
        p->step2 = 2;
        break;
    case 97:
        n = 13;
        goto st;
    default:
        if (p->ground_mode != 2) {
            n = k_hitreact00_times_ground[p->f7205][((HitEntry *)p->recv_rec)->f6 - 1];
        } else {
            thunk_math_mat_get_translate(&PLAYER(p->slot)->body[PLAYER(p->slot)->power_form][2],
                                         &p->pos);
            switch (((HitEntry *)p->recv_rec)->f6) {
            case 1:
            default:
                n = 96;
                break;
            case 2:
                n = 128;
                break;
            case 3:
                n = 112;
                break;
            case 4:
                n = 112;
                break;
            }
        }
        pl_start_motion(p, 2, n);
        if (0U) {
        }
        p->step2 = 2;
        break;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
}

void pl_hitreact_23_phase1(Fighter *p)
{
    pl_step_motion(p);
    p->hit_a = 0;
    p->hit_b = 10;
    if (--p->timer == 0 || p->opponent->state_id != 11) {
        p->hit_reaction_id = 2;
        p->step2 = p->f0c = 0;
    }
}

void pl_hitreact_23_phase2(Fighter *p)
{
    if (p->opponent->chara != 7) {
        if (!game_is_battle_active()) {
            pl_end_action_choose_state(p);
            return;
        }
    } else {
        p->hit_on[1] = 1;
    }
    if (p->opponent->chara != 8) {
        pl_step_motion(p);
        if (--p->timer == 0) {
            p->hit_reaction_id = 1;
            p->step2 = p->f0c = 0;
        }
    } else {
        pl_step_motion(p);
        if (--p->timer == 0 || p->opponent->state_id != 11) {
            pl_end_action_choose_state(p);
        }
    }
}

void pl_hitreact_23_25_26_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_hitreact_23_phase0(p);
        break;
    case 1:
        pl_hitreact_23_phase1(p);
        break;
    case 2:
        pl_hitreact_23_phase2(p);
        break;
    }
}

void pl_hitreact_24_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        cam_set_shake_ramp(10, 10);
        pl_start_motion(p, 2, 145);
        p->count_c = 60;
        p->scale.x = 1.3f;
        p->scale.y = 0.099999994f;
        p->scale.z = 1.3f;
        p->step2++;
        break;
    case 2:
        p->scale.x -= 0.099999994f;
        p->scale.y = 0.099999994f;
        p->scale.z -= 0.099999994f;
        if (--p->count_c == 0) {
            p->count_c = 5;
            snd_play_side_se(p->slot, 36);
            p->step2++;
        }
        break;
    case 3:
        p->scale.x = 1.0f;
        p->scale.y += 0.29999998f;
        p->scale.z = 1.0f;
    case 1:
        if (--p->count_c == 0) {
            p->count_c = 3;
            p->step2++;
        }
        break;
    case 4:
        p->scale.x = 1.0f;
        p->scale.y -= 0.19999999f;
        p->scale.z = 1.0f;
        if (--p->count_c == 0) {
            p->step2++;
        }
        break;
    case 5:
        pl_change_state(p, 15, 1);
        break;
    }
}

void pl_hitreact_run_reaction(Fighter *p)
{
    pl_setup_return_zero(p);
    g_hit_reaction_tab[p->hit_reaction_id](p);
}

void pl_hitreact_finish(Fighter *p)
{
    p->step = 3;
    pl_reset_pose(p);
    if (p->power_form == 0) {
        p->effect_flag_a = 1;
    }
    p->effect_flag_b = 1;
    p->effect_flag_c = 1;
    p->state_flag = 0;
    hit_apply_record_extras(p);
    pl_hitreact_start_vibration(p);
    p->f7225 = 0;
    pl_hitreact_run_reaction(p);
}

void pl_hitreact_27_phase0(Fighter *p)
{
    int n;

    p->ground_mode = 2;
    pl_hitreact_calc_launch_velocity(p);
    p->f7205 = 0;
    if (p->f7212 >= 16) {
        p->count_b = 500;
    } else {
        p->count_b = 10;
    }
    switch (((HitEntry *)p->recv_rec)->f6) {
    case 0:
    default:
        n = 96;
        break;
    case 1:
        n = 128;
        p->f7205 = 1;
        break;
    case 2:
        n = 96;
        p->rot.y += 0x8000;
        p->rot.y &= 0xFFFF;
        break;
    case 3:
        n = 128;
        p->rot.y += 0x8000;
        p->rot.y &= 0xFFFF;
        p->f7205 = 1;
        break;
    case 4:
        n = 97;
        break;
    case 5:
        n = 97;
        p->rot.y += 0x8000;
        p->rot.y &= 0xFFFF;
        break;
    case 6:
        n = 117;
        break;
    }
    pl_start_motion(p, 2, n);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    thunk_math_mat_get_translate(&PLAYER(p->slot)->body[PLAYER(p->slot)->power_form][2], &p->pos);
    if (p->hp < 0 && p->f71f3) {
        pl_set_power_form_off(p);
        p->stones = 0;
    }
    p->step2++;
}

void pl_hitreact_27_phase1(Fighter *p)
{
    if (!pl_start_knockback_reaction(p)) {
        if (p->vel.y < 0.0f && pl_landed(p)) {
            pl_spawn_floor_impact(p);
            pl_clear_status_timer(p);
            if (p->surface_type != 2) {
                fx_spawn_falling_sprite_kind85(&p->pos, p->rot.y);
            }
            pl_hitreact_start_ground_motion(p);
            p->step2++;
            return;
        }
        pl_step_motion(p);
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
    }
}

void pl_hitreact_27_phase2(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_change_state(p, 15, p->f7205);
    }
}

void pl_hitreact_27_update(Fighter *p)
{
    if (p->count_b > 0) {
        p->count_b--;
    }
    switch (p->step2) {
    case 0:
        pl_hitreact_27_phase0(p);
        break;
    case 1:
        pl_hitreact_27_phase1(p);
        break;
    case 2:
        pl_hitreact_27_phase2(p);
        break;
    }
}
