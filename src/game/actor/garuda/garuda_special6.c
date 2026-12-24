/* @unit 0c07d56c-0c07d6b8 -macsave=1 */
/* Garuda: throw 6, from a hit with move 12. */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

/* Garuda throw 6, phase 0: grabs the opponent */
void pl_garuda_special_id6_phase0(Fighter *fighter)
{
    Vec3 pos;

    fighter->move_slot = 0;
    pl_start_motion(fighter, MOT_BANK_POWER, 1);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 49);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    if (!fighter->opponent->power_form)
        fighter->opponent->effect_flag_a = 1;
    fighter->opponent->pos.y = fighter->pos.y;
    obj_place_linked_ahead(fighter, 0, 0.0f);
    thunk_math_mat_get_translate(&PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][8],
                                 &pos);
    fx_spawn_hit_effect(&pos, (Rot3 *)((Vec3 *)&fighter->rot), fighter->slot, 1);
    fighter->timer = 89;
    fighter->step++;
    fighter->opponent->step2 = 6;
    fighter->opponent->step3 = 0;
}

/* Garuda throw 6, phase 1: waits for the end of the motion */
void pl_garuda_special_id6_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        pl_end_action_choose_state(fighter);
}

/* Throw 6: phase dispatcher. */
void pl_garuda_special_id6(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_garuda_special_id6_phase0(fighter);
        break;
    case 1:
        pl_garuda_special_id6_phase1(fighter);
        break;
    }
}
