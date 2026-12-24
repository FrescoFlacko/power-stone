/* @unit 0c089de8-0c08a06c -macsave=1 -extra=a=400 */
/* Valgas: throw 2, which jumps with the opponent and crashes to the ground. The functions named special_id3 to
   special_id5 are its phases 0 to 2. */
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void obj_place_linked_ahead(Fighter *p, int a, float d);
extern void pl_start_motion(Fighter *p, int a, int b);
extern void pl_start_motion_owner(Fighter *p, int a, int b);
extern signed char pl_step_motion(Fighter *p);
extern void pl_step_motion_owner(Fighter *p);
extern void pl_apply_motion_translation(Fighter *p);
extern void pl_apply_velocity(Fighter *p);
extern void pl_apply_acceleration(Fighter *p);
extern signed char pl_landed(Fighter *p, float h);
extern void pl_end_action_choose_state(Fighter *p);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void fx_spawn_hit_effect(Vec3 *pos, Rot3 *rot, int id, int k);
extern void fx_spawn_double_ring(int id, Vec3 *pos);
extern void snd_play_hit_se(char side, int k);
extern void snd_play_floor_impact_se(char side, int k);
extern void obj_set_owner_hit_record(Fighter *p, int n);
extern void obj_force_owner_state27(Fighter *p, int n);

/* Throw 2, phase 0: grabs the opponent. */
void pl_valgas_special_id3(Fighter *fighter)
{
    Vec3 pos;

    obj_place_linked_ahead(fighter, 0, 0.0f);
    pl_start_motion(fighter, MOT_BANK_POWER, 2);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 55);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->step2 = 2;
    fighter->timer = 20;
    fighter->step++;
    fighter->opponent->step3 = 0;
    thunk_math_mat_get_translate(
        &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][12], &pos);
    fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
    snd_play_hit_se(-fighter->slot + 1, 0);
}

void pl_valgas_special_id5(Fighter *p);

/* Throw 2, phase 1: jumps after 20 frames. */
void pl_valgas_special_id4(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->timer) {
        fighter->timer--;
    } else {
        fighter->vel.x = fighter->vel.z = 0.0f;
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = 22.0f;
        fighter->acc.y = -1.19999993f;
        fighter->step++;
        pl_valgas_special_id5(fighter);
    }
}

/* Throw 2, phase 2: flies with the opponent at the same height. The landing deals the damage (hit record 50). */
void pl_valgas_special_id5(Fighter *fighter)
{
    Vec3 pos;

    if (fighter->motion_frame < 60) {
        pl_step_motion(fighter);
        pl_apply_motion_translation(fighter);
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    fighter->opponent->pos.y = fighter->pos.y;
    if (pl_landed(fighter, 0.0f)) {
        fighter->step++;
        pl_step_motion(fighter);
        pl_step_motion_owner(fighter->opponent);
        obj_set_owner_hit_record(fighter, 50);
        obj_force_owner_state27(fighter, 50);
        pos = fighter->opponent->pos;
        pos.y += 16.0f;
        fx_spawn_double_ring(fighter->opponent->slot, &pos);
        snd_play_floor_impact_se(-fighter->slot + 1, fighter->surface_type);
    }
}

/* Valgas throw 2, phase 3 (table 0c338098): waits, then lands */
void pl_valgas_special_id2_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_LAND);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Valgas throw 2, phase 4 (table 0c338098): waits for the end of the motion */
void pl_valgas_special_id2_phase4(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        pl_end_action_choose_state(fighter);
}
