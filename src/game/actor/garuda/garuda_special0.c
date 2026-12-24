/* @unit 0c07c708-0c07c8f0 -macsave=1 */
/* Garuda: throw 0. */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))


/* Garuda throw 0, phase 0: grabs the opponent */
void pl_garuda_special_id0_phase0(Fighter *fighter)
{
    Vec3 pos;

    pl_start_motion(fighter, MOT_BANK_POWER, 0);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 48);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    if (!fighter->opponent->power_form)
        fighter->opponent->effect_flag_a = 1;
    fighter->opponent->pos = fighter->pos;
    obj_place_linked_ahead(fighter, 0, 150.0f);
    thunk_math_mat_get_translate(&PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][8],
                                 &pos);
    fx_spawn_hit_effect(&pos, (Rot3 *)((Vec3 *)&fighter->rot), fighter->slot, 1);
    fighter->step++;
}

/* Garuda throw 0, phase 1: starts the slam motion */
void pl_garuda_special_id0_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_DOWN_BACK);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
    }
}

/* Garuda throw 0, phase 2: slams and deals the damage */
void pl_garuda_special_id0_phase2(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        obj_set_owner_hit_record(fighter, 48);
        obj_force_owner_state27(fighter, 48);
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GET_UP_BACK);
        pl_spawn_floor_impact(fighter);
        snd_play_char_voice(fighter->opponent, 12);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
    }
}

/* Garuda throw 0, phase 3: waits for the end of the motion */
void pl_garuda_special_id0_phase3(Fighter *fighter)
{
    if (pl_step_motion(fighter))
        pl_end_action_choose_state(fighter);
}

/* Throw 0: phase dispatcher. */
void pl_garuda_special_id0(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_garuda_special_id0_phase0(fighter);
        break;
    case 1:
        pl_garuda_special_id0_phase1(fighter);
        break;
    case 2:
        pl_garuda_special_id0_phase2(fighter);
        break;
    case 3:
        pl_garuda_special_id0_phase3(fighter);
        break;
    }
}
