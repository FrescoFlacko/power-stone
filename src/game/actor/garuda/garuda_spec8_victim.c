/* @unit 0c07d808-0c07dd0c -macsave=1 */
/* Garuda: throw 8 and the victim side of all throws. A phase of the victim is the step of the thrower that step3
   counts. */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))


/* Garuda throw 8, phase 0: grabs the opponent */
void pl_garuda_special_id8_phase0(Fighter *fighter)
{
    Vec3 pos;

    pl_start_motion(fighter, MOT_BANK_POWER, 4);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 52);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    if (!fighter->opponent->power_form)
        fighter->opponent->effect_flag_a = 1;
    fighter->opponent->pos.y = fighter->pos.y;
    obj_place_linked_ahead(fighter, 0, 150.0f);
    thunk_math_mat_get_translate(&PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][8],
                                 &pos);
    fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
    fighter->step++;
    fighter->opponent->step2 = 8;
    fighter->opponent->step3 = 0;
}

/* Garuda throw 8, phase 1: impact sound and end of the motion */
void pl_garuda_special_id8_phase1(Fighter *fighter)
{
    if (fighter->motion_frame == 76)
        snd_play_floor_impact_se(fighter->opponent->slot, fighter->surface_type);
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        pl_end_action_choose_state(fighter);
}

/* Throw 8: phase dispatcher. */
void pl_garuda_special_id8(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_garuda_special_id8_phase0(fighter);
        break;
    case 1:
        pl_garuda_special_id8_phase1(fighter);
        break;
    }
}

/* Only follows the throw motion. */
void pl_garuda_victim_phase0(Fighter *fighter)
{
    pl_step_motion_owner(fighter);
    pl_apply_motion_translation(fighter);
}

/* Follows the throw motion, then lies down. */
void pl_garuda_victim_phase1(Fighter *fighter)
{
    pl_step_motion_owner(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        pl_change_state(fighter, PL_STATE_DOWN, 0);
}

/* Held until the thrower moves on, then follows the motion and lies down. */
void pl_garuda_victim_phase2(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        break;
    case 1:
        break;
    case 2:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags)
            pl_change_state(fighter, PL_STATE_DOWN, 0);
        break;
    }
}

/* Held until the thrower moves on, then follows the motion and lies down. */
void pl_garuda_victim_phase3(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        break;
    case 1:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags)
            pl_change_state(fighter, PL_STATE_DOWN, 0);
        break;
    }
}

/* Held until the thrower moves on, then follows the motion and lies down. */
void pl_garuda_victim_phase4(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        break;
    case 1:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags)
            pl_change_state(fighter, PL_STATE_DOWN, 0);
        break;
    }
}

/* Held for the first two steps; then a cry, a fall and a second motion on the ground. */
void pl_garuda_victim_phase5(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        break;
    case 1:
        snd_play_side_se(fighter->slot, 3);
        snd_play_char_voice(fighter, 12);
        fighter->step3++;
    case 2:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags) {
            pl_start_motion_owner(fighter, MOT_BANK_COMMON, MOT_BOUNCE_BACK);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->step3++;
        }
        break;
    case 3:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags)
            pl_change_state(fighter, PL_STATE_DOWN, 0);
        break;
    }
}

/* Follows the throw motion, then lies down the other way up. */
void pl_garuda_victim_phase6(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags)
            pl_change_state(fighter, PL_STATE_DOWN, 1);
        break;
    }
}

/* Follows the throw motion, then lies down the other way up, one frame later. */
void pl_garuda_victim_phase7(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags)
            fighter->step3++;
        break;
    case 1:
        pl_change_state(fighter, PL_STATE_DOWN, 1);
        break;
    }
}

/* Follows the throw motion, then lies down the other way up. */
void pl_garuda_victim_phase8(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags)
            pl_change_state(fighter, PL_STATE_DOWN, 1);
        break;
    }
}

/* Held for the first two steps, then falls and stays on the ground for 60 frames. */
void pl_garuda_victim_phase9(Fighter *fighter)
{
    switch (fighter->step3) {
    case 0:
    case 1:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        break;
    case 2:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags) {
            pl_start_motion_owner(fighter, MOT_BANK_COMMON, MOT_BOUNCE_BACK);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->step3++;
        }
        break;
    case 3:
        pl_step_motion_owner(fighter);
        pl_apply_motion_translation(fighter);
        if (fighter->key_flags) {
            fighter->timer = 60;
            fighter->step3++;
        }
        break;
    case 4:
        if (--fighter->timer == 0)
            pl_change_state(fighter, PL_STATE_DOWN, 0);
        break;
    }
}

/* Runs the victim side of the throw that step2 names. */
void pl_garuda_victim_dispatch(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_garuda_victim_phase0(fighter);
        break;
    case 1:
        pl_garuda_victim_phase1(fighter);
        break;
    case 2:
        pl_garuda_victim_phase2(fighter);
        break;
    case 3:
        pl_garuda_victim_phase3(fighter);
        break;
    case 4:
        pl_garuda_victim_phase4(fighter);
        break;
    case 5:
        pl_garuda_victim_phase5(fighter);
        break;
    case 6:
        pl_garuda_victim_phase6(fighter);
        break;
    case 7:
        pl_garuda_victim_phase7(fighter);
        break;
    case 8:
        pl_garuda_victim_phase8(fighter);
        break;
    case 9:
        pl_garuda_victim_phase9(fighter);
        break;
    }
}
