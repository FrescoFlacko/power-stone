/* @unit 0c07cf8e-0c07d56c @fill 00 -extra=a=400 -macsave=1 */
/* Garuda: throws 5 and 9, which carry the opponent up and dive to the ground. */
#define OWN_snd_play_hit_se
#define OWN_snd_play_floor_impact_se
#define OWN_fx_spawn_hit_effect
#define OWN_fx_spawn_spark_rings
#define OWN_g_game_state
#define OWN_g_players
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_force_owner_state27
#define OWN_obj_place_linked_ahead
#define OWN_obj_set_owner_hit_record
#define OWN_pl_change_state
#define OWN_pl_landed
#define OWN_pl_start_hit_freeze
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_pl_step_motion_owner
#define OWN_snd_play_char_voice
#define OWN_snd_play_side_se
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    float x, z;
} PosXZ;
extern Fighter g_players[2];
extern signed char pl_step_motion(Fighter *);
extern void pl_step_motion_owner(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_motion_owner(Fighter *, int, int);
extern signed char pl_landed(Fighter *, float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void pl_change_state(Fighter *, int, int);
extern void obj_place_linked_ahead(Fighter *, int, float);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);
extern void snd_play_hit_se(char, int);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);
extern void snd_play_char_voice(Fighter *, int);
extern void snd_play_side_se(int, int);
extern void snd_play_floor_impact_se(int, int);
extern void fx_spawn_garuda_throw_fx(void *, int);
extern GameState g_game_state;
extern void pl_start_hit_freeze(void *, int);
extern void fx_spawn_spark_rings(int id, Vec3 *pos, float a, float b);

/* Garuda throw 5, phase 0: grabs and flies up */
void pl_garuda_special_id5_phase0(Fighter *fighter)
{
    Vec3 pos;

    obj_place_linked_ahead(fighter, 0, 0.0f);
    pl_start_motion(fighter, MOT_BANK_POWER, 5);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 53);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    if (!fighter->opponent->power_form)
        fighter->opponent->effect_flag_a = 1;
    thunk_math_mat_get_translate(
        &g_players[fighter->slot].body[g_players[fighter->slot].power_form][8], &pos);
    fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
    fx_spawn_garuda_throw_fx(fighter, 8);
    cam_request_mode_03(28, fighter->slot);
    fighter->vel.x = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->vel.y = 60.0f;
    fighter->acc.y = 0.0f;
    fighter->timer = 40;
    fighter->count_a = 1;
    fighter->count_b = 2;
    fighter->step++;
    fighter->opponent->step2 = 5;
    fighter->opponent->step3 = 0;
}

/* Garuda throw 5, phase 1: rises, then moves over the stage centre */
void pl_garuda_special_id5_phase1(Fighter *fighter)
{
    if (--fighter->count_a == 0) {
        pl_start_hit_freeze(fighter, 0);
    }
    if (--fighter->count_b == 0) {
        snd_play_char_voice(fighter, 28);
    }
    fighter->hit_on[2] = 2;
    fighter->opponent->hit_on[2] = 2;
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    fighter->opponent->pos = fighter->pos;
    if (--fighter->timer == 0) {
        pl_start_motion(fighter, MOT_BANK_POWER, 6);
        pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 54);
        fighter->vel.x = fighter->vel.z = 0.0f;
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = -20.0f;
        fighter->acc.y = -1.0f;
        fx_spawn_garuda_throw_fx(fighter, 0);
        cam_request_mode_03(29, fighter->slot);
        fighter->work_d++;
        fighter->pos.x = k_garuda_special_id5_phase1_pos[g_game_state.stage * 2];
        fighter->pos.z = (k_garuda_special_id5_phase1_pos + g_game_state.stage * 2)[1];
        fighter->opponent->pos = fighter->pos;
        fighter->timer = 1;
        fighter->step++;
    }
}

/* Garuda throws 5 and 9: dives and crashes with the opponent */
void pl_garuda_special_id5_dive(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    fighter->opponent->pos = fighter->pos;
    if (fighter->pos.y <= 200.0f) {
        fighter->hit_on[2] = 0;
        fighter->opponent->hit_on[2] = 0;
    } else {
        fighter->hit_on[2] = 2;
        fighter->opponent->hit_on[2] = 2;
    }
    if (--fighter->timer == 0) {
        fighter->timer = (unsigned int)(math_rand_float() * RAND_SPAN) % 2 + 1;
        fx_spawn_garuda_throw_fx(fighter, 1);
    }
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        obj_set_owner_hit_record(fighter, 56);
        cam_set_shake_ramp(60, 60);
        fx_spawn_garuda_throw_fx(fighter, 2);
        fx_spawn_garuda_throw_fx(fighter, 3);
        fx_spawn_garuda_throw_fx(fighter, 7);
        fx_spawn_spark_rings(fighter->slot, &fighter->pos, 1.0f, 200.0f);
        snd_play_floor_impact_se(fighter->slot, fighter->surface_type);
        snd_play_char_voice(fighter, 52);
        fighter->step++;
        fighter->opponent->step3++;
    }
}

/* Garuda throws 5 and 9: deals the damage and ends */
void pl_garuda_special_id5_finish(Fighter *fighter)
{
    if (fighter->motion_frame == 37) {
        obj_force_owner_state27(fighter, 56);
    }
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Garuda throw 5: phase dispatcher */
void pl_garuda_special_id5(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_garuda_special_id5_phase0(fighter);
        break;
    case 1:
        pl_garuda_special_id5_phase1(fighter);
        break;
    case 2:
        pl_garuda_special_id5_dive(fighter);
        break;
    case 3:
        pl_garuda_special_id5_finish(fighter);
        break;
    }
}

/* Garuda throw 9, phase 0: grabs the opponent in the air */
void pl_garuda_special_id9_phase0(Fighter *fighter)
{
    Vec3 pos;

    fighter->opponent->pos = fighter->pos;
    fighter->opponent->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
    pl_start_motion(fighter, MOT_BANK_POWER, 8);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 55);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    if (!fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
    thunk_math_mat_get_translate(
        (Joint *)&g_players[fighter->slot].body[g_players[fighter->slot].power_form][8], &pos);
    fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
    cam_request_mode_03(5, fighter->slot);
    fighter->step++;
    fighter->opponent->step2 = 9;
    fighter->opponent->step3 = 0;
}

/* Garuda throw 9, phase 1: lands and starts the crash */
void pl_garuda_special_id9_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    fighter->opponent->pos = fighter->pos;
    if (pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, MOT_BANK_POWER, 5);
        pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 53);
        cam_set_shake_ramp(30, 20);
        fighter->timer = 182;
        fighter->step++;
        fighter->opponent->step3++;
    }
}

/* Throw 9: phase dispatcher. It shares the crash and the end with throw 5. */
void pl_garuda_special_id9(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_garuda_special_id9_phase0(fighter);
        break;
    case 1:
        pl_garuda_special_id9_phase1(fighter);
        break;
    case 2:
        pl_garuda_special_id5_dive(fighter);
        break;
    case 3:
        pl_garuda_special_id5_finish(fighter);
        break;
    }
}
