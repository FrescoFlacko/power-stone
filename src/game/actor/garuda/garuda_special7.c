/* @unit 0c07d6b8-0c07d808 -macsave=1 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

void pl_garuda_special_id7_phase0(Fighter *pl)
{
    Vec3 v;

    pl->move_slot = 0;
    pl_start_motion(pl, 4, 3);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl_start_motion_owner(pl->opponent, 4, 51);
    pl->opponent->motion_dirty_a = pl->opponent->motion_dirty_b = 1;
    pl->opponent->effect_flag_b = 1;
    pl->opponent->effect_flag_c = 1;
    if (!pl->opponent->power_form)
        pl->opponent->effect_flag_a = 1;
    pl->opponent->pos.y = pl->pos.y;
    obj_place_linked_ahead(pl, 0, 150.0f);
    thunk_math_mat_get_translate(&PLAYER(pl->slot)->body[PLAYER(pl->slot)->power_form][8], &v);
    fx_spawn_hit_effect(&v, (Rot3 *)((Vec3 *)&pl->rot), pl->slot, 1);
    pl->timer = 56;
    pl->step++;
    pl->opponent->step2 = 7;
    pl->opponent->f0c = 0;
}

void pl_garuda_special_id7_phase1(Fighter *pl)
{
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    if (pl->key_flags)
        pl_end_action_choose_state(pl);
}

void pl_garuda_special_id7(Fighter *pl)
{
    switch (pl->step) {
    case 0:
        pl_garuda_special_id7_phase0(pl);
        break;
    case 1:
        pl_garuda_special_id7_phase1(pl);
        break;
    }
}
