/* @unit 0c06734c-0c067870 -macsave=1 -extra=a=400 */
/* Three throws that look alike: a, b and c differ in the frame at which the victim is let go and in the direction
   the thrower faces at the end. The thrower drives both fighters: the victim plays a motion of the thrower's file
   (pl_start_motion_owner), then gets record 51 as damage and flies off. */
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern char g_players[];
extern void pl_start_motion(Fighter *p, int a, int b);
extern void pl_start_motion_owner(Fighter *p, int a, int b);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void fx_spawn_hit_effect(Vec3 *pos, Rot3 *rot, int id, int kind);
extern void obj_place_linked_ahead(Fighter *p, int a, float dist);
extern signed char pl_step_motion(Fighter *p);
extern void pl_end_action_choose_state(Fighter *p);
extern void pl_apply_motion_translation(Fighter *p);
extern void pl_step_motion_owner(Fighter *p);
extern void obj_set_owner_hit_record(Fighter *p, int id);
extern void obj_force_owner_state27(Fighter *p, int id);

/* Throw a: takes hold of the opponent and starts both motions. */
void pl_special_a_start(Fighter *fighter)
{
    Vec3 pos;

    pl_start_motion(fighter, MOT_BANK_POWER, 7);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 66);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    thunk_math_mat_get_translate(
        &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][12], &pos);
    fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
    obj_place_linked_ahead(fighter, 1, 150.0f);
    fighter->opponent->step = 1;
    fighter->count_a = 10;
    fighter->step_up_timer = 0;
    fighter->step++;
}

/* Throw a: lets go at frame 76. */
void pl_special_a_update(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
        return;
    }
    pl_apply_motion_translation(fighter);
    if (fighter->motion_frame < 76) {
        pl_step_motion_owner(fighter->opponent);
        pl_apply_motion_translation(fighter->opponent);
    }
    if (fighter->motion_frame == 76) {
        obj_set_owner_hit_record(fighter, 51);
        obj_force_owner_state27(fighter, 51);
    }
    if (--fighter->count_a == 0 && !fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
}

/* Throw a: phase dispatcher. */
void pl_special_a_dispatch(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_special_a_start(fighter);
        break;
    case 1:
        pl_special_a_update(fighter);
        break;
    }
}

/* Throw b: takes hold of the opponent and starts both motions. */
void pl_special_b_start(Fighter *fighter)
{
    Vec3 pos;

    pl_start_motion(fighter, MOT_BANK_POWER, 7);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 66);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    thunk_math_mat_get_translate(
        &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][12], &pos);
    fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
    obj_place_linked_ahead(fighter, 1, 150.0f);
    fighter->opponent->step = 1;
    fighter->count_a = 10;
    fighter->step_up_timer = 0;
    fighter->step++;
}

/* Throw b: lets go at frame 32 and ends turned around. */
void pl_special_b_update(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->rot.y = (fighter->rot.y + ANGLE_180) & ANGLE_MASK;
        pl_end_action_choose_state(fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        return;
    }
    pl_apply_motion_translation(fighter);
    if (fighter->motion_frame < 32) {
        pl_step_motion_owner(fighter->opponent);
        pl_apply_motion_translation(fighter->opponent);
    }
    if (fighter->motion_frame == 32) {
        obj_set_owner_hit_record(fighter, 51);
        obj_force_owner_state27(fighter, 51);
    }
    if (--fighter->count_a == 0 && !fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
}

/* Throw b: phase dispatcher. */
void pl_special_b_dispatch(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_special_b_start(fighter);
        break;
    case 1:
        pl_special_b_update(fighter);
        break;
    }
}

/* Throw c: takes hold; tall opponents have their own motion and distance. */
void pl_special_c_start(Fighter *fighter)
{
    Vec3 pos;

    pl_start_motion(fighter, MOT_BANK_POWER, 7);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if (fighter->opponent->chara == CHARA_JACK || fighter->opponent->chara == CHARA_GUNROCK ||
        fighter->opponent->chara == CHARA_GARUDA) {
        pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 66);
        obj_place_linked_ahead(fighter, 1, 170.0f);
    } else {
        pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 67);
        obj_place_linked_ahead(fighter, 1, 192.0f);
    }
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    thunk_math_mat_get_translate(
        &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][12], &pos);
    fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
    fighter->opponent->step = 1;
    fighter->count_a = 10;
    fighter->step_up_timer = 0;
    fighter->step++;
}

/* Throw c: lifts the opponent from frame 7, lets go at frame 40 and ends turned around. */
void pl_special_c_update(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->rot.y = (fighter->rot.y + ANGLE_180) & ANGLE_MASK;
        pl_end_action_choose_state(fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        return;
    }
    pl_apply_motion_translation(fighter);
    if (fighter->motion_frame >= 7 && fighter->motion_frame <= 40) {
        pl_step_motion_owner(fighter->opponent);
        pl_apply_motion_translation(fighter->opponent);
    }
    if (fighter->motion_frame == 40) {
        obj_set_owner_hit_record(fighter, 51);
        obj_force_owner_state27(fighter, 51);
    }
    if (--fighter->count_a == 0 && !fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
}

/* Throw c: phase dispatcher. */
void pl_special_c_dispatch(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_special_c_start(fighter);
        break;
    case 1:
        pl_special_c_update(fighter);
        break;
    }
}
