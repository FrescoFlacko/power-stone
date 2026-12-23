/* @unit 0c07d808-0c07dd0c -macsave=1 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))


void pl_garuda_special_id8_phase0(Fighter *pl)
{
    Vec3 v;

    pl_start_motion(pl, 4, 4);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl_start_motion_owner(pl->opponent, 4, 52);
    pl->opponent->motion_dirty_a = pl->opponent->motion_dirty_b = 1;
    pl->opponent->effect_flag_b = 1;
    pl->opponent->effect_flag_c = 1;
    if (!pl->opponent->power_form)
        pl->opponent->effect_flag_a = 1;
    pl->opponent->pos.y = pl->pos.y;
    obj_place_linked_ahead(pl, 0, 150.0f);
    thunk_math_mat_get_translate(&PLAYER(pl->slot)->body[PLAYER(pl->slot)->power_form][8], &v);
    fx_spawn_hit_effect(&v, &pl->rot, pl->slot, 1);
    pl->step++;
    pl->opponent->step2 = 8;
    pl->opponent->f0c = 0;
}

void pl_garuda_special_id8_phase1(Fighter *pl)
{
    if (pl->motion_frame == 76)
        snd_play_floor_impact_se(pl->opponent->slot, pl->surface_type);
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    if (pl->key_flags)
        pl_end_action_choose_state(pl);
}

void pl_garuda_special_id8(Fighter *pl)
{
    switch (pl->step) {
    case 0:
        pl_garuda_special_id8_phase0(pl);
        break;
    case 1:
        pl_garuda_special_id8_phase1(pl);
        break;
    }
}

void pl_garuda_victim_phase0(Fighter *pl)
{
    pl_step_motion_owner(pl);
    pl_apply_motion_translation(pl);
}

void pl_garuda_victim_phase1(Fighter *pl)
{
    pl_step_motion_owner(pl);
    pl_apply_motion_translation(pl);
    if (pl->key_flags)
        pl_change_state(pl, 15, 0);
}

void pl_garuda_victim_phase2(Fighter *pl)
{
    switch (pl->f0c) {
    case 0:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        break;
    case 1:
        break;
    case 2:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        if (pl->key_flags)
            pl_change_state(pl, 15, 0);
        break;
    }
}

void pl_garuda_victim_phase3(Fighter *pl)
{
    switch (pl->f0c) {
    case 0:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        break;
    case 1:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        if (pl->key_flags)
            pl_change_state(pl, 15, 0);
        break;
    }
}

void pl_garuda_victim_phase4(Fighter *pl)
{
    switch (pl->f0c) {
    case 0:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        break;
    case 1:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        if (pl->key_flags)
            pl_change_state(pl, 15, 0);
        break;
    }
}

void pl_garuda_victim_phase5(Fighter *pl)
{
    switch (pl->f0c) {
    case 0:
        break;
    case 1:
        snd_play_side_se(pl->slot, 3);
        snd_play_char_voice(pl, 12);
        pl->f0c++;
    case 2:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        if (pl->key_flags) {
            pl_start_motion_owner(pl, 2, 99);
            pl->motion_dirty_a = pl->motion_dirty_b = 1;
            pl->f0c++;
        }
        break;
    case 3:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        if (pl->key_flags)
            pl_change_state(pl, 15, 0);
        break;
    }
}

void pl_garuda_victim_phase6(Fighter *pl)
{
    switch (pl->f0c) {
    case 0:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        if (pl->key_flags)
            pl_change_state(pl, 15, 1);
        break;
    }
}

void pl_garuda_victim_phase7(Fighter *pl)
{
    switch (pl->f0c) {
    case 0:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        if (pl->key_flags)
            pl->f0c++;
        break;
    case 1:
        pl_change_state(pl, 15, 1);
        break;
    }
}

void pl_garuda_victim_phase8(Fighter *pl)
{
    switch (pl->f0c) {
    case 0:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        if (pl->key_flags)
            pl_change_state(pl, 15, 1);
        break;
    }
}

void pl_garuda_victim_phase9(Fighter *pl)
{
    switch (pl->f0c) {
    case 0:
    case 1:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        break;
    case 2:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        if (pl->key_flags) {
            pl_start_motion_owner(pl, 2, 99);
            pl->motion_dirty_a = pl->motion_dirty_b = 1;
            pl->f0c++;
        }
        break;
    case 3:
        pl_step_motion_owner(pl);
        pl_apply_motion_translation(pl);
        if (pl->key_flags) {
            pl->timer = 60;
            pl->f0c++;
        }
        break;
    case 4:
        if (--pl->timer == 0)
            pl_change_state(pl, 15, 0);
        break;
    }
}

void pl_garuda_victim_dispatch(Fighter *pl)
{
    switch (pl->step2) {
    case 0:
        pl_garuda_victim_phase0(pl);
        break;
    case 1:
        pl_garuda_victim_phase1(pl);
        break;
    case 2:
        pl_garuda_victim_phase2(pl);
        break;
    case 3:
        pl_garuda_victim_phase3(pl);
        break;
    case 4:
        pl_garuda_victim_phase4(pl);
        break;
    case 5:
        pl_garuda_victim_phase5(pl);
        break;
    case 6:
        pl_garuda_victim_phase6(pl);
        break;
    case 7:
        pl_garuda_victim_phase7(pl);
        break;
    case 8:
        pl_garuda_victim_phase8(pl);
        break;
    case 9:
        pl_garuda_victim_phase9(pl);
        break;
    }
}
