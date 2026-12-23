/* @unit 0c098160-0c098c48 @data 0c150a84-0c150a94 -extra=a=400 */
#include "game/globals.h"

typedef struct {
    int a[4];
} Angles;
extern ScreenFade g_screen_fade_rgb;
extern Angles k_pl_state28_angles;
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern int game_is_battle_active(void);
extern signed char pl_step_motion(Fighter *p);
extern void pl_step_motion_owner(Fighter *p);
extern void pl_start_motion(Fighter *p, char a, int b);
extern void pl_start_motion_owner(Fighter *p, int a, int b);
extern void obj_place_linked_ahead(Fighter *p, int a, float d);
extern void ui_draw_mash_prompt(int id);
extern void pl_mash_reduce_counter(Fighter *, unsigned char *);
extern void pl_change_state(Fighter *p, int a, int b);
extern void pl_end_action_choose_state(Fighter *p);
extern void pl_spawn_hit_effect_with_se(Fighter *p);
extern void pl_apply_motion_translation(Fighter *p);
extern void pl_apply_velocity(Fighter *p);
extern void pl_apply_acceleration(Fighter *p);
extern void fx_spawn_player_afterimage(int id, int n);
extern void pl_set_hand_face_by_char(Fighter *, char *);
extern int pl_angle_to_opponent(Fighter *p);
extern void obj_set_owner_hit_record(Fighter *p, int n);
extern void obj_force_owner_state27(Fighter *p, int n);
extern signed char pl_tick_hitstop(GameObject *);
extern void pl_boss_victim_dispatch(Fighter *p);
void pl_state28_sub3_update(Fighter *p);

void pl_state28_sub0_update(Fighter *p)
{
    int d, a;
    float dx, dz;
    int k;

    g_pl_special_move_tbl[p->chara](p);
    if (p->chara != 10 && p->state_id == 28 && !p->special_index) {
        if (p->f7243) {
            d = (unsigned short)((short)p->target_yaw - p->rot.y);
            if (d & 0x8000) {
                d |= 0xFFFF0000;
            }
            d /= p->f7243;
            p->rot.y = (unsigned short)(p->rot.y + d);
            a = (unsigned short)-d;
            p->opponent->rot.y = (unsigned short)(p->opponent->rot.y + d);
            dx = p->opponent->pos.x - p->pos.x;
            dz = p->opponent->pos.z - p->pos.z;
            p->opponent->pos.x = p->pos.x + dx * math_cos_angle16(a) - math_sin_angle16(a) * dz;
            p->opponent->pos.z = p->pos.z + dx * math_sin_angle16(a) + math_cos_angle16(a) * dz;
            p->f7243--;
        }
        if (game_is_battle_active() && p->f720b && p->opponent->state_prev != 13) {
            k = p->opponent->pressed | p->opponent->buttons_buffered;
            if ((k & 0x600) == 0x600) {
                p->f720b = 0;
                p->f720a = 4;
                p->step = 0;
                p->step2 = 0;
                pl_state28_sub3_update(p);
                if (p->opponent->ctrl == 3) {
                    p->opponent->rot.y = (unsigned short)(p->rot.y + 0x8000);
                    p->opponent->step = 6;
                    p->opponent->step2 = 0;
                }
                g_screen_fade_rgb.mode = 1;
                g_screen_fade_rgb.count = 2;
                if (1U) {
                } else
                    return;
            } else {
                p->f720b -= 1;
            }
        }
    }
}

void pl_state28_sub1_phase0(Fighter *p)
{
    pl_start_motion(p, 1, 86);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_start_motion_owner(p->opponent, 1, 87);
    p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
    p->opponent->rot.y = (unsigned short)(p->rot.y + 0x8000);
    obj_place_linked_ahead(p, 0, 100.0f);
    p->opponent->pos.y = p->pos.y;
    p->opponent->input_buffer[0] = 50;
    p->timer = 15;
    p->step2++;
}

void pl_state28_sub1_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (--p->timer <= 0) {
        p->timer = 300;
        p->count_a = 0;
        p->input_buffer[0] = k_pl_state28_hop_params[0];
        p->target_yaw = 0x10000 / k_pl_state28_hop_params[1];
        p->count_b = k_pl_state28_hop_params[2];
        p->step2++;
        p->f727c.x = p->opponent->pos.x;
        p->f727c.z = p->opponent->pos.z;
    }
}

void pl_state28_sub1_phase2(Fighter *p)
{
    int ang[4] = {0, 0x4000, 0x8000, 0xC000};
    int i, best, min, d;

    if (p->opponent->ctrl != 3) {
        pl_start_motion(p, 1, 83);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step2 = 3;
        return;
    }
    pl_step_motion(p);
    if (p->count_b) {
        p->count_b--;
    }
    ui_draw_mash_prompt(p->slot);
    pl_mash_reduce_counter(p, (unsigned char *)&p->input_buffer[0]);
    if ((unsigned char)p->input_buffer[0] <= 0 || !p->count_b) {
        if (p->count_a < 5) {
            p->count_a = p->count_a + 1;
            p->input_buffer[0] = k_pl_state28_hop_params[p->count_a * 3];
            p->target_yaw = 0x10000 / k_pl_state28_hop_params[p->count_a * 3 + 1];
            p->count_b = k_pl_state28_hop_params[p->count_a * 3 + 2];
        }
    }
    ui_draw_mash_prompt(p->opponent->slot);
    pl_mash_reduce_counter(p->opponent, (unsigned char *)&p->opponent->input_buffer[0]);
    if (!p->opponent->input_buffer[0]) {
        pl_change_state(p->opponent, 19, 0);
        return;
    }
    p->rot.y = (unsigned short)(p->rot.y - (short)p->target_yaw);
    p->opponent->rot.y = p->rot.y;
    p->opponent->rot.y = p->rot.y + 0x8000;
    p->rot.y &= 0xFFFF;
    p->opponent->pos.x = p->pos.x + math_cos_angle16(0x14000 - p->rot.y) * 100.0f;
    p->opponent->pos.z = p->pos.z + math_sin_angle16(0x14000 - p->rot.y) * 100.0f;
    if (--p->timer == 0 || !(p->held & 0x600)) {
        min = 0x10000;
        best = 0;
        for (i = 0; i <= 3; i++) {
            d = p->rot.y - ang[i];
            if (d & 0x8000) {
                d = -d;
            }
            d = (unsigned short)d;
            if (d < min) {
                min = d;
                best = i;
            }
        }
        p->opponent->rot.y = p->rot.y = ang[best];
        p->opponent->pos.x = p->pos.x + math_cos_angle16(0x14000 - p->rot.y) * 100.0f;
        p->opponent->pos.z = p->pos.z + math_sin_angle16(0x14000 - p->rot.y) * 100.0f;
        pl_change_state(p->opponent, 20, p->count_a);
        p->f7241 = 20;
        pl_start_motion(p, 1, 83);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step2++;
        return;
    }
}

void pl_state28_sub1_phase3(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_state28_sub1_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_state28_sub1_phase0(p);
        break;
    case 1:
        pl_state28_sub1_phase1(p);
        break;
    case 2:
        pl_state28_sub1_phase2(p);
        break;
    case 3:
        pl_state28_sub1_phase3(p);
        break;
    }
}

void pl_state28_sub2_phase1(Fighter *p)
{
    p->hit_on[2] = 1;
    if (pl_step_motion(p)) {
        p->rot.y = (unsigned short)(p->rot.y + 0x8000);
        p->hit_on[2] = 0;
        p->ground_contact = 1.0f;
        if (p->count_a) {
            pl_change_state(p, 37, 1);
        } else {
            pl_change_state(p, 0, 0);
        }
        p->motion_dirty_a = p->motion_dirty_b = 1;
    }
    if ((p->chara == 0 && p->motion_frame == 35) || (p->chara == 1 && p->motion_frame == 35) ||
        (p->chara == 2 && p->motion_frame == 35) || (p->chara == 4 && p->motion_frame == 35) ||
        (p->chara == 5 && p->motion_frame == 29) || (p->chara == 7 && p->motion_frame == 41) ||
        (p->chara == 8 && p->motion_frame == 40) || (p->chara == 9 && p->motion_frame == 35)) {
        pl_spawn_hit_effect_with_se(p);
    }
    pl_apply_motion_translation(p);
    if (p->motion_frame == 1) {
        fx_spawn_player_afterimage(p->slot, 1);
    }
}

void pl_state28_sub2_phase0(Fighter *p)
{
    p->hit_on[2] = 1;
    pl_start_motion(p, 0, 55);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_set_hand_face_by_char(p->opponent, k_state28_sub2_phase0_hand_faces_a);
    pl_start_motion(p->opponent, 0, 56);
    p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
    pl_set_hand_face_by_char(p->opponent, k_state28_sub2_phase0_hand_faces_b);
    p->rot.y = pl_angle_to_opponent(p);
    obj_place_linked_ahead(p, 0, 100.0f);
    p->count_a = 0;
    p->step2++;
}

void pl_state28_sub2_update(Fighter *p)
{
    if (p->step2) {
        if (p->count_a == 0) {
            if (((p->pressed | p->buttons_buffered) & 0x600) == 0x600) {
                p->count_a++;
            }
        }
    }
    switch (p->step2) {
    case 0:
        pl_state28_sub2_phase0(p);
        break;
    case 1:
        pl_state28_sub2_phase1(p);
        break;
    }
}

void pl_state28_sub3_phase0(Fighter *p)
{
    pl_start_motion(p, 1, 83);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 20;
    p->count_a = 10;
    p->vel.x = -(math_cos_angle16(0x14000 - p->rot.y) * 16.0f);
    p->vel.z = -(math_sin_angle16(0x14000 - p->rot.y) * 16.0f);
    p->acc.x = -p->vel.x / 10.0f;
    p->acc.z = -p->vel.z / 10.0f;
    p->vel.y = p->acc.y = 0.0f;
    p->step2++;
}

void pl_state28_sub3_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (p->count_a) {
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        p->count_a--;
    }
    if (--p->timer <= 0) {
        pl_end_action_choose_state(p);
    }
}

void pl_state28_sub3_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_state28_sub3_phase0(p);
        break;
    case 1:
        pl_state28_sub3_phase1(p);
        break;
    }
}

void pl_state29_run_thrower_handler(Fighter *p)
{
    g_pl_victim_tbl[p->opponent->chara](p);
}

void pl_state29_wait_release(Fighter *p)
{
    if (p->opponent->ctrl != 2) {
        pl_end_action_choose_state(p);
    }
}

void pl_state29_motion_then_down(Fighter *p)
{
    pl_step_motion_owner(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_change_state(p, 15, p->timer);
    }
}

void pl_state29_motion_then_end(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
    }
}

void pl_state29_motion_then_hit(Fighter *p)
{
    pl_step_motion_owner(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        obj_set_owner_hit_record(p->opponent, p->timer);
        obj_force_owner_state27(p->opponent, p->timer);
    }
}

void pl_state29_run_own_handler(Fighter *p)
{
    g_pl_victim_tbl[p->chara](p);
}

void pl_state29_escape_phase0(Fighter *p)
{
    pl_start_motion(p, 1, 83);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 30;
    p->step2++;
}

void pl_state29_escape_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (--p->timer <= 0) {
        pl_end_action_choose_state(p);
    }
}

void pl_state29_escape_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_state29_escape_phase0(p);
        break;
    case 1:
        pl_state29_escape_phase1(p);
        break;
    }
}

void pl_state_dispatch_720a(Fighter *p)
{
    if (pl_tick_hitstop((GameObject *)p)) {
        return;
    }
    switch (p->f720a) {
    case 0:
        pl_state28_sub0_update(p);
        break;
    case 1:
        pl_state28_sub1_update(p);
        break;
    case 2:
        pl_state28_sub2_update(p);
        break;
    case 3:
    case 4:
        pl_state28_sub3_update(p);
        break;
    }
}

void pl_state29_run_boss_handler(Fighter *p)
{
    pl_boss_victim_dispatch(p);
}

void pl_state29_update(Fighter *p)
{
    if (pl_tick_hitstop((GameObject *)p)) {
        return;
    }
    if (p->opponent->ctrl == 1) {
        pl_end_action_choose_state(p);
        return;
    }
    switch (p->step) {
    case 0:
        pl_state29_run_thrower_handler(p);
        break;
    case 1:
        pl_state29_wait_release(p);
        break;
    case 2:
        pl_state29_motion_then_down(p);
        break;
    case 3:
        pl_state29_motion_then_end(p);
        break;
    case 4:
        pl_state29_motion_then_hit(p);
        break;
    case 5:
        pl_state29_run_own_handler(p);
        break;
    case 6:
        pl_state29_escape_update(p);
        break;
    case 7:
        pl_state29_run_boss_handler(p);
        break;
    }
}
