/* @unit 0c06cab4-0c06cf4c -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define PLAYER(n) ((Fighter *)(((char *)g_players) + (unsigned short)((n)*0x72D0)))

typedef struct {
    int time;
    int kind;
} HitCue;
extern HitCue k_ryoma_action21_hit_cues[];

void pl_ryoma_action21_phase0(Fighter *pl)
{
    pl_start_motion(pl, 4, 0);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl_start_motion_owner(pl->opponent, 4, 48);
    pl->opponent->motion_dirty_a = pl->opponent->motion_dirty_b = 1;
    if (!pl->opponent->power_form)
        pl->opponent->effect_flag_a = 1;
    pl->opponent->effect_flag_b = 1;
    pl->opponent->effect_flag_c = 1;
    pl->effect_flag_c = 1;
    pl->f720b = 10;
    obj_place_linked_ahead(pl, 0, 120.0f);
    pl->timer = 0;
    pl->count_a = 0;
    pl->opponent->step2 = 0;
    pl->opponent->f0c = 0;
    pl->step++;
}

void pl_ryoma_action21_phase1(Fighter *pl)
{
    Fighter *p;
    Vec3 v;

    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    pl->timer++;
    if (pl->timer == k_ryoma_action21_hit_cues[pl->count_a].time) {
        switch (k_ryoma_action21_hit_cues[pl->count_a].kind) {
        case 0:
            thunk_math_mat_get_translate(&(p = PLAYER(pl->opponent->slot))->body[p->power_form][4],
                                         &v);
            snd_play_hit_se(-pl->slot + 1, 7);
            snd_play_side_se(pl->slot, 7);
            snd_play_char_voice(pl, 3);
            break;
        case 1:
            thunk_math_mat_get_translate(&(p = PLAYER(pl->opponent->slot))->body[p->power_form][0],
                                         &v);
            snd_play_hit_se(-pl->slot + 1, 7);
            snd_play_side_se(pl->slot, 7);
            snd_play_char_voice(pl, 3);
            break;
        case 2:
            thunk_math_mat_get_translate(&(p = PLAYER(pl->opponent->slot))->body[p->power_form][2],
                                         &v);
            snd_play_hit_se(-pl->slot + 1, 7);
            snd_play_side_se(pl->slot, 7);
            snd_play_char_voice(pl, 3);
            break;
        }
        fx_spawn_hit_effect(&v, &pl->rot, pl->slot, 5);
        obj_set_owner_hit_record(pl, 52);
        pl->count_a++;
    }
    if (pl->timer == 41)
        snd_play_char_voice(pl->opponent, 10);
    else if (pl->timer == 69)
        snd_play_char_voice(pl->opponent, 11);
    else if (pl->timer == 96)
        snd_play_char_voice(pl->opponent, 10);
    if (pl->timer == 138) {
        obj_set_owner_hit_record(pl, 53);
        obj_force_owner_state27(pl, 53);
        thunk_math_mat_get_translate(&(p = PLAYER(pl->opponent->slot))->body[p->power_form][2], &v);
        fx_spawn_hit_effect(&v, &pl->rot, pl->slot, 5);
        if (!pl->opponent->power_form)
            pl->opponent->effect_flag_a = 1;
        snd_play_hit_se(-pl->slot + 1, 10);
    }
    if (pl->timer == 1) {
        thunk_math_mat_get_translate(&(p = PLAYER(pl->slot))->body[p->power_form][12], &v);
        fx_spawn_hit_effect(&v, &pl->rot, pl->slot, 1);
        snd_play_hit_se(-pl->slot + 1, 0);
    }
    if (pl->timer == 36) {
        if (!pl->power_form)
            fx_spawn_on_player_part(pl->slot, 1, 5, 1, 124, 66, (Vec3 *)(&(*(int *)&k_ryoma_part5_trail_from)),
                                    (Vec3 *)(&(*(int *)&k_ryoma_part5_trail_to)));
        else
            fx_spawn_on_player_part(pl->slot, 1, 5, 1, 124, 66, (Vec3 *)(&(*(int *)&k_ryoma_power_part5_trail_from)),
                                    (Vec3 *)(&(*(int *)&k_ryoma_power_part5_trail_to)));
    }
    if (pl->timer == 10)
        fx_spawn_ryoma_mode21((GameObject *)pl);
    if (pl->key_flags) {
        pl_end_action_choose_state(pl);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
    }
}

void pl_ryoma_update_action_21(Fighter *pl)
{
    switch (pl->step) {
    case 0:
        pl_ryoma_action21_phase0(pl);
        break;
    case 1:
        pl_ryoma_action21_phase1(pl);
        break;
    }
}

void pl_ryoma_special2_phase0(Fighter *pl)
{
    obj_place_linked_ahead(pl, 0, 140.0f);
    pl_start_motion(pl, 4, 3);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl_start_motion_owner(pl->opponent, 4, 52);
    pl->opponent->motion_dirty_a = pl->opponent->motion_dirty_b = 1;
    pl->vel.x = pl->vel.z = 0.0f;
    pl->acc.x = pl->acc.z = 0.0f;
    pl->vel.y = 14.0f;
    pl->acc.y = -1.0f;
    pl->effect_flag_c = 1;
    if (!pl->opponent->power_form)
        pl->opponent->effect_flag_a = 1;
    pl->opponent->effect_flag_b = 1;
    pl->opponent->effect_flag_c = 1;
    pl->timer = 12;
    pl->step++;
    pl->opponent->step2 = 2;
    pl->opponent->f0c = 0;
    pl->count_b = 0;
}
