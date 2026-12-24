/* @unit 0c086a04-0c086d98 -extra=a=400 -macsave=1 */
/* Kraken: throw 2. */

#define OWN_pl_spawn_floor_impact
#define OWN_snd_play_hit_se
#define OWN_fx_spawn_hit_effect
#define OWN_g_players
#define OWN_obj_force_owner_state27
#define OWN_obj_place_linked_ahead
#define OWN_obj_set_owner_hit_record
#define OWN_pl_landed
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_pl_step_motion_owner
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern Fighter g_players[2];

extern void pl_start_motion(Fighter *p, int bank, int motion);
extern void pl_start_motion_owner(Fighter *p, int bank, int motion);
extern void obj_place_linked_ahead(Fighter *p, int flag, float dist);
extern signed char pl_step_motion(Fighter *p);
extern void pl_step_motion_owner(Fighter *);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void fx_spawn_hit_effect(Vec3 *pos, Rot3 *rot, int id, int kind);
extern void snd_play_hit_se(char id, int kind);
extern signed char pl_landed(Fighter *p, float y);
extern void obj_set_owner_hit_record(Fighter *p, int id);
extern void pl_spawn_floor_impact(void *);
extern void obj_force_owner_state27(Fighter *p, int id);

/* Kraken throw 2, phase 0: grabs the opponent */
void pl_kraken_special_id2_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_POWER, 2);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    switch (fighter->opponent->chara) {
    case CHARA_GUNROCK:
    case CHARA_GARUDA:
    case CHARA_KRAKEN:
    case CHARA_VALGAS:
        pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 54);
        break;
    default:
        pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 53);
        break;
    }
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    if (!fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
    obj_place_linked_ahead(fighter, 0, 70.0f);
    fighter->opponent->step = 1;
    fighter->vel.x = fighter->vel.y = fighter->vel.z = fighter->acc.x = fighter->acc.y =
        fighter->acc.z = 0.0f;
    fighter->timer = 0;
    fighter->count_a = 0;
    fighter->step++;
}

/* Kraken throw 2, phase 1: lifts the opponent */
void pl_kraken_special_id2_phase1(Fighter *fighter)
{
    Vec3 pos;

    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_step_motion_owner(fighter->opponent);
    pl_apply_motion_translation(fighter->opponent);
    if (fighter->motion_frame == 20) {
        fighter->vel.y = 0.0f;
        fighter->acc.y = -1.5f;
        fighter->step++;
        return;
    }
    if (!fighter->count_a) {
        fighter->count_a++;
        thunk_math_mat_get_translate(&g_players[fighter->opponent->slot]
                                          .body[g_players[fighter->opponent->slot].power_form][1],
                                     &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
        snd_play_hit_se(-fighter->slot + 1, 0);
    }
}

/* Kraken throw 2, phase 2: falls with the opponent */
void pl_kraken_special_id2_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_step_motion_owner(fighter->opponent);
    pl_apply_motion_translation(fighter->opponent);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    obj_place_linked_ahead(fighter, 0, 70.0f);
    fighter->opponent->pos.y = fighter->pos.y;
    if (pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, MOT_BANK_POWER, 6);
        pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 52);
        fighter->step++;
    }
}

/* Kraken throw 2, phase 3: impact and damage */
void pl_kraken_special_id2_phase3(Fighter *fighter)
{
    Vec3 pos;

    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_step_motion_owner(fighter->opponent);
    pl_apply_motion_translation(fighter->opponent);
    if (fighter->motion_frame == 4) {
        obj_set_owner_hit_record(fighter, 50);
        pl_spawn_floor_impact(fighter);
        fx_spawn_falling_sprite_kind85(&fighter->pos, fighter->rot.y);
        fx_spawn_falling_sprite_kind85(&fighter->opponent->pos, fighter->opponent->rot.y);
        thunk_math_mat_get_translate(&g_players[fighter->opponent->slot]
                                          .body[g_players[fighter->opponent->slot].power_form][1],
                                     &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
        snd_play_hit_se(-fighter->slot + 1, 3);
    }
    if (fighter->motion_frame == 10) {
        obj_force_owner_state27(fighter, 50);
        fighter->step++;
    }
}

/* Kraken throw 2, phase 4: waits for the end of the motion */
void pl_kraken_special_id2_phase4(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Throw 2: phase dispatcher. */
void pl_kraken_special_id2(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_kraken_special_id2_phase0(fighter);
        break;
    case 1:
        pl_kraken_special_id2_phase1(fighter);
        break;
    case 2:
        pl_kraken_special_id2_phase2(fighter);
        break;
    case 3:
        pl_kraken_special_id2_phase3(fighter);
        break;
    case 4:
        pl_kraken_special_id2_phase4(fighter);
        break;
    }
}
