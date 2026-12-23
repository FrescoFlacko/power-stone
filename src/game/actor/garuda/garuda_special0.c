/* @unit 0c07c708-0c07c8f0 -macsave=1 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))


void pl_garuda_special_id0_phase0(Fighter *pl)
{
    Vec3 v;

    pl_start_motion(pl, 4, 0);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl_start_motion_owner(pl->opponent, 4, 48);
    pl->opponent->motion_dirty_a = pl->opponent->motion_dirty_b = 1;
    pl->opponent->effect_flag_b = 1;
    pl->opponent->effect_flag_c = 1;
    if (!pl->opponent->power_form)
        pl->opponent->effect_flag_a = 1;
    pl->opponent->pos = pl->pos;
    obj_place_linked_ahead(pl, 0, 150.0f);
    thunk_math_mat_get_translate(&PLAYER(pl->slot)->body[PLAYER(pl->slot)->power_form][8], &v);
    fx_spawn_hit_effect(&v, (Rot3 *)((Vec3 *)&pl->rot), pl->slot, 1);
    pl->step++;
}

void pl_garuda_special_id0_phase1(Fighter *pl)
{
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    if (pl->key_flags) {
        pl_start_motion(pl, 2, 144);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->step++;
    }
}

void pl_garuda_special_id0_phase2(Fighter *pl)
{
    if (pl_step_motion(pl)) {
        obj_set_owner_hit_record(pl, 48);
        obj_force_owner_state27(pl, 48);
        pl_start_motion(pl, 2, 146);
        pl_spawn_floor_impact(pl);
        snd_play_char_voice(pl->opponent, 12);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->step++;
    }
}

void pl_garuda_special_id0_phase3(Fighter *pl)
{
    if (pl_step_motion(pl))
        pl_end_action_choose_state(pl);
}

void pl_garuda_special_id0(Fighter *pl)
{
    switch (pl->step) {
    case 0:
        pl_garuda_special_id0_phase0(pl);
        break;
    case 1:
        pl_garuda_special_id0_phase1(pl);
        break;
    case 2:
        pl_garuda_special_id0_phase2(pl);
        break;
    case 3:
        pl_garuda_special_id0_phase3(pl);
        break;
    }
}
