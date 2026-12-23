/* @unit 0c07ac20-0c07b3cc */

#include "game/globals.h"
#include "game/protos.h"


void pl_garuda_attack_init(Fighter *p)
{
    switch (p->move_class) {
    case 0:
    case 2:
        p->count_b = 0;
        g_garuda_move_init_tab[p->move_slot](p);
        break;
    case 1:
    case 3:
        pl_mode01_03_enter(p);
        break;
    case 4:
        pl_garuda_mode04_enter(p);
        break;
    case 5:
        pl_mode05_enter(p);
        break;
    case 6:
        pl_mode06_enter(p);
        break;
    case 7:
        pl_mode07_enter(p);
        break;
    case 8:
        pl_mode08_enter(p);
        break;
    case 9:
        pl_mode09_enter(p);
        break;
    case 10:
        pl_mode10_enter(p);
        break;
    case 11:
        pl_mode11_enter(p);
        break;
    case 12:
        pl_mode12_enter(p);
        break;
    case 13:
        pl_mode13_enter(p);
        break;
    case 14:
        pl_mode14_enter(p);
        break;
    case 15:
        pl_mode15_enter(p);
        break;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
}

void pl_garuda_move00_init(Fighter *p)
{
    pl_start_motion(p, 1, 16);
}
void pl_garuda_move01_init(Fighter *p)
{
    pl_start_motion(p, 1, 24);
}
void pl_garuda_move02_init(Fighter *p)
{
    pl_start_motion(p, 1, 18);
}
void pl_garuda_move03_init(Fighter *p)
{
    pl_start_motion(p, 1, 26);
}
void pl_garuda_move04_init(Fighter *p)
{
    pl_start_motion(p, 1, 20);
}
void pl_garuda_move05_init(Fighter *p)
{
    pl_start_motion(p, 1, 1);
}
void pl_garuda_move06_init(Fighter *p)
{
    pl_start_motion(p, 1, 21);
}
void pl_garuda_move07_init(Fighter *p)
{
    pl_start_motion(p, 1, 27);
}
void pl_garuda_move08_init(Fighter *p)
{
    pl_start_motion(p, 1, 19);
}
void pl_garuda_move09_init(Fighter *p)
{
    pl_start_motion(p, 1, 2);
}
void pl_garuda_move10_init(Fighter *p)
{
    pl_start_motion(p, 1, 28);
}
void pl_garuda_move11_init(Fighter *p)
{
    pl_start_motion(p, 1, 0);
}
void pl_garuda_move12_init(Fighter *p)
{
    pl_start_motion(p, 1, 22);
    p->timer = 10;
}
void pl_garuda_move13_init(Fighter *p)
{
    pl_start_motion(p, 1, 29);
}
void pl_garuda_move14_init(Fighter *p)
{
    pl_start_motion(p, 1, 22);
    p->timer = 10;
}

void pl_garuda_attack_update(Fighter *p)
{
    switch (p->move_class) {
    case 0:
    case 2:
        g_garuda_move_update_tab[p->move_slot](p);
        break;
    case 1:
    case 3:
        pl_mode01_03_update(p);
        break;
    case 4:
        pl_garuda_mode04_update(p);
        break;
    case 5:
        pl_mode05_update(p);
        break;
    case 6:
        pl_mode06_update(p);
        break;
    case 7:
        pl_mode07_update(p);
        break;
    case 8:
        pl_mode08_update(p);
        break;
    case 9:
        pl_mode09_update(p);
        break;
    case 10:
        pl_mode10_update(p);
        break;
    case 11:
        pl_mode11_update(p);
        break;
    case 12:
        pl_mode12_update(p);
        break;
    case 13:
        pl_garuda_mode13_update(p);
        break;
    case 14:
        pl_mode14_update(p);
        break;
    case 15:
        pl_mode15_update(p);
        break;
    }
}

void pl_garuda_move_update_default(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
    }
}

void pl_garuda_move12_update(Fighter *p)
{
    float my, py;

    pl_apply_motion_translation(p);
    if (game_is_battle_active() == 1 && !p->opponent->ground_mode) {
        my = p->pos.y;
        py = p->opponent->pos.y;
        if (my <= py + 100.0f && my >= py + -100.0f) {
            if (pl_get_hit_count_of_opponent(p) == 1 && p->opponent->chara != 10) {
                p->f720a = 0;
                pl_enter_state_27_28(p, 6);
                return;
            }
        }
    }
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_garuda_move14_update(Fighter *p)
{
    float my, py;

    pl_apply_motion_translation(p);
    if (game_is_battle_active() == 1 && !p->opponent->ground_mode) {
        my = p->pos.y;
        py = p->opponent->pos.y;
        if (my <= py + 100.0f && my >= py + -100.0f) {
            if (pl_get_hit_count_of_opponent(p) == 1 && p->opponent->chara != 10) {
                p->f720a = 0;
                pl_enter_state_27_28(p, 7);
                return;
            }
        }
    }
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_garuda_mode13_phase0(Fighter *p)
{
    float my, py;

    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (game_is_battle_active() == 1 && !p->opponent->ground_mode) {
        my = p->pos.y;
        py = p->opponent->pos.y;
        if (my <= py + 100.0f && my >= py + -100.0f) {
            if (pl_get_hit_count_of_opponent(p) == 1 && p->opponent->chara != 10) {
                p->f720a = 0;
                pl_enter_state_27_28(p, 8);
                return;
            }
        }
    }
    if (p->key_flags) {
        pl_end_action_choose_state(p);
    }
}

void pl_garuda_mode13_phase1(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
    }
}

void pl_garuda_mode13_update(Fighter *p)
{
    switch (p->f721e) {
    case 0:
        pl_garuda_mode13_phase0(p);
        break;
    case 1:
        pl_garuda_mode13_phase1(p);
        break;
    }
}

void pl_garuda_mode04_enter(Fighter *p)
{
    pl_start_motion(p, 1, 53);
    p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
    p->vel.y = 40.0f;
    p->acc.y = -2.8f;
    p->timer = 18;
}

void pl_garuda_mode04_phase0(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (pl_step_motion(p)) {
        pl_start_motion(p, 1, 54);
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
        p->vel.y = -20.0f;
        p->acc.y = -1.0f;
        p->timer = 10;
        p->motion_dirty_a = p->motion_dirty_b = 1;
        snd_play_side_se(p->slot, 12);
        snd_play_char_voice(p, 4);
        p->step++;
    }
}

void pl_garuda_mode04_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (g_fighter_distance < 200.0f) {
        p->pos.x += (p->opponent->pos.x - p->pos.x) / 8.0f;
        p->pos.z += (p->opponent->pos.z - p->pos.z) / 8.0f;
    }
    if (p->hit_count && pl_get_hit_count_of_opponent(p)) {
        p->step++;
        return;
    }
    if (pl_landed(p, 0.0f)) {
        p->step++;
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_garuda_mode04_phase2(Fighter *p)
{
    pl_step_motion(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        cam_set_shake_ramp(30, 20);
        pl_start_motion(p, 1, 56);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        pl_spawn_floor_impact(p);
        p->step++;
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_garuda_mode04_phase3(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_start_motion(p, 1, 146);
        p->step++;
    }
}

void pl_garuda_mode04_phase4(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_garuda_mode04_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_garuda_mode04_phase0(p);
        break;
    case 1:
        pl_garuda_mode04_phase1(p);
        break;
    case 2:
        pl_garuda_mode04_phase2(p);
        break;
    case 3:
        pl_garuda_mode04_phase3(p);
        break;
    case 4:
        pl_garuda_mode04_phase4(p);
        break;
    }
}
