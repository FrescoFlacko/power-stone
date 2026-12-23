/* @unit 0c08376c-0c083ce0 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
extern void fx_spawn_rouge_spin_burst(Fighter *p, int a);

void pl_rouge_special_id8(Fighter *p)
{
    pl_apply_motion_translation(p);
    if (pl_step_motion(p))
        pl_end_action_choose_state(p);
}

void pl_rouge_special_id2(Fighter *p)
{
    k_rouge_special_id2_handlers[p->step](p);
}

void pl_rouge_special_id3_phase0(Fighter *p)
{
    Vec3 v;

    p->hit_on[1] = -1;
    p->opponent->hit_on[1] = -1;
    pl_start_motion(p, 4, 9);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_start_motion_owner(p->opponent, 4, 57);
    p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
    p->opponent->effect_flag_b = 1;
    p->opponent->effect_flag_c = 1;
    p->visible = 1;
    p->opponent->visible = 1;
    ((Fighter *)g_players)->pos = ((Fighter *)(g_players + 0x72D0))->pos =
        k_rouge_special_id3_phase0_pos[g_game_state.stage];
    p->f720b = 0;
    p->opponent->step2 = 0;
    p->timer = 22;
    p->count_a = 0;
    p->count_b = 0;
    p->count_c = 0;
    p->step++;
    fx_spawn_rouge_spin_burst(p, 0);
    if (g_game_state.f172 || g_game_state.f171) {
        cam_request_mode_03(31, p->slot);
    } else {
        cam_reset_to_default();
        cam_request_mode_03(7, p->slot);
    }
    p->rot.y = k_rouge_special_id3_phase0_rot[g_game_state.stage] + 0x4000;
    p->rot.y &= 0xFFFF;
    obj_place_linked_ahead(p, 1, 0.0f);
}

void pl_rouge_special_id3_phase1(Fighter *p)
{
    Vec3 v;

    p->hit_on[1] = -1;
    p->opponent->hit_on[1] = -1;
    if (!p->timer) {
        p->timer = 22;
        p->count_a++;
        if (p->count_a == 9) {
            p->step++;
            pl_start_motion(p, 4, (signed char)p->count_a + 9);
            p->motion_dirty_a = p->motion_dirty_b = 1;
            snd_play_char_voice(p, 5);
            obj_set_owner_hit_record(p, 53);
            obj_force_owner_state27(p, 53);
            snd_play_hit_se(1 - p->slot, 3);
            p->hit_on[1] = 0;
            p->opponent->hit_on[1] = 0;
        } else {
            pl_start_motion(p, 4, (signed char)p->count_a + 9);
            p->motion_dirty_a = p->motion_dirty_b = 1;
            pl_start_motion_owner(p->opponent, 4, (signed char)p->count_a + 57);
            p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
            snd_play_char_voice(p, RAND(3) + 3);
            snd_play_char_voice(p->opponent, RAND(2) + 10);
            obj_set_owner_hit_record(p, 52);
            thunk_math_mat_get_translate(
                &PLAYER(p->opponent->slot)
                     ->body[PLAYER(p->opponent->slot)->power_form][k_rouge_special3_hand_parts[p->count_a]],
                &v);
            fx_spawn_hit_effect(&v, &p->rot, p->slot, 1);
            snd_play_hit_se(1 - p->slot, k_rouge_special3_hit_se[RAND(5)]);
            fx_spawn_rouge_growing_flash((GameObject *)p, &v);
        }
    }
    p->timer--;
}

void pl_rouge_special_id3_phase2(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
        p->motion_dirty_a = p->motion_dirty_b = 1;
    }
}

void pl_rouge_special_id3(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_rouge_special_id3_phase0(p);
        break;
    case 1:
        pl_rouge_special_id3_phase1(p);
        break;
    case 2:
        pl_rouge_special_id3_phase2(p);
        break;
    }
}

void pl_rouge_victim_phase0(Fighter *p)
{
    if (p->opponent->ctrl != 2)
        pl_end_action_choose_state(p);
}

void pl_rouge_victim_phase1(Fighter *p)
{
    pl_step_motion_owner(p);
    pl_apply_motion_translation(p);
    if (p->key_flags)
        pl_change_state(p, 15, 0);
}

void pl_rouge_victim_phase2(Fighter *p)
{
    switch (p->f0c) {
    case 0:
        pl_step_motion_owner(p);
        pl_apply_motion_translation(p);
        break;
    case 1:
        pl_step_motion_owner(p);
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        if (pl_landed(p, 0.0f)) {
            pl_start_motion_owner(p, 2, 99);
            p->motion_dirty_a = p->motion_dirty_b = 1;
            obj_set_owner_hit_record(p->opponent, 50);
            obj_force_owner_state27(p->opponent, 50);
            pl_spawn_floor_impact(p);
            cam_set_shake_ramp(10, 10);
            p->f0c++;
        }
        break;
    case 2:
        pl_step_motion_owner(p);
        pl_apply_motion_translation(p);
        if (p->key_flags)
            pl_change_state(p, 15, 0);
        break;
    }
}

void pl_rouge_victim_phase3(Fighter *p)
{
    if (p->opponent->ctrl != 2)
        pl_end_action_choose_state(p);
}

void pl_rouge_victim_dispatch(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_rouge_victim_phase0(p);
        break;
    case 1:
        pl_rouge_victim_phase1(p);
        break;
    case 2:
        pl_rouge_victim_phase2(p);
        break;
    case 3:
        pl_rouge_victim_phase3(p);
        break;
    }
}
