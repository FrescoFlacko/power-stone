/* @unit 0c083194-0c0834c0 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void pl_start_motion(Fighter *, char, char);

extern void fx_spawn_rouge_sparks(Fighter *, Vec3 *, int, int, float);
extern void pl_set_status_effect(Fighter *, int);

void pl_rouge_special_id0_phase0(Fighter *pl)
{
    pl_start_motion(pl, 4, 1);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl_start_motion_owner(pl->opponent, 4, 49);
    pl->opponent->motion_dirty_a = pl->opponent->motion_dirty_b = 1;
    pl->opponent->effect_flag_b = 1;
    pl->opponent->effect_flag_c = 1;
    pl->f720b = 10;
    obj_place_linked_ahead(pl, 1, 100.0f);
    pl->opponent->step2 = 0;
    pl->timer = 0;
    pl->count_a = 14;
    pl->count_b = 0;
    pl->step++;
}

void pl_rouge_special_id0_phase1(Fighter *pl)
{
    Vec3 v;

    pl->timer++;
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    pl_step_motion_owner(pl->opponent);
    pl_apply_motion_translation(pl->opponent);
    if (--pl->count_a == 0 && !pl->opponent->power_form)
        pl->opponent->effect_flag_a = 1;
    if (pl->timer < 40)
        if (pl->timer % 2 == 0) {
            thunk_math_mat_get_translate(&PLAYER(pl->slot)->body[PLAYER(pl->slot)->power_form][12],
                                         &v);
            fx_spawn_rouge_sparks(pl, &v, 15, 0, 0.049999997f);
        }
    if (pl->timer == 11) {
        obj_set_owner_hit_record(pl, 49);
        pl_set_status_effect(pl->opponent, 64);
        snd_play_hit_se(-pl->slot + 1, 2);
    }
    if (pl->timer == 41)
        fx_spawn_rouge_spark_burst_set((GameObject *)pl, 0);
    if (pl->opponent->key_flags && !pl->count_b) {
        pl->count_b = 1;
        obj_set_owner_hit_record(pl, 48);
        obj_force_owner_state27(pl, 48);
        snd_play_hit_se(-pl->slot + 1, 3);
    }
    if (pl->key_flags) {
        pl_end_action_choose_state(pl);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
    } else if (pl->timer == 1) {
        thunk_math_mat_get_translate(
            &PLAYER(pl->opponent->slot)->body[PLAYER(pl->opponent->slot)->power_form][4], &v);
        fx_spawn_hit_effect(&v, &pl->opponent->rot, pl->opponent->slot, 1);
        snd_play_hit_se(-pl->slot + 1, 0);
    }
}

void pl_rouge_special_id0(Fighter *pl)
{
    switch (pl->step) {
    case 0:
        pl_rouge_special_id0_phase0(pl);
        break;
    case 1:
        pl_rouge_special_id0_phase1(pl);
        break;
    }
}

void pl_rouge_special_id1_phase0(Fighter *pl)
{
    pl_start_motion(pl, 4, 7);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl_start_motion_owner(pl->opponent, 4, 66);
    pl->opponent->motion_dirty_a = pl->opponent->motion_dirty_b = 1;
    pl->opponent->effect_flag_b = 1;
    pl->opponent->effect_flag_c = 1;
    obj_place_linked_ahead(pl, 1, 90.0f);
    pl->opponent->step2 = 1;
    pl->opponent->f727c.x = pl->opponent->pos.x;
    pl->opponent->f727c.z = pl->opponent->pos.z;
    pl->timer = 55;
    pl->count_a = 56;
    pl->step++;
}
