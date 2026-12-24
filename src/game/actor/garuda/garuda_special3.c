/* @unit 0c07cba8-0c07cf8e -macsave=1 */
/* Garuda: throws 3 and 4, started from power attacks 2 and 4. Both lift the opponent and blast him. */
#define OWN_snd_play_floor_impact_se
#define OWN_fx_spawn_hit_effect
#define OWN_g_players
#define OWN_obj_force_owner_state27
#define OWN_obj_place_linked_ahead
#define OWN_obj_set_owner_hit_record
#define OWN_pl_landed
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char pad0[0x580];
    char f580[0xdc0 - 0x580];
} Form;
typedef struct Player {
    char pad0[0x3 - 0x0];
    char slot;
    char pad4[0xa - 0x4];
    char step;
    char step2;
    char sub;
    char padd[0x1c - 0xd];
    struct Player *opponent;
    Vec3 pos;
    int rx;
    int angle;
    char pad34[0x38 - 0x34];
    Vec3 vel;
    Vec3 acc;
    char pad50[0xec - 0x50];
    short timer;
    short count_a;
    char padf0[0x27c - 0xf0];
    char surface_type;
    char pad27d[0x300 - 0x27d];
    Form forms[2];
    char pad1e80[0x710a - 0x1e80];
    char effect_flag_a;
    char effect_flag_b;
    char effect_flag_c;
    char pad710d[0x71a8 - 0x710d];
    char motion_dirty_a;
    char motion_dirty_b;
    char pad71aa[0x71f1 - 0x71aa];
    char power_form;
    char pad71f2[0x72d0 - 0x71f2];
} Player;

extern Fighter g_players[2];
extern void obj_place_linked_ahead(Fighter *, int, float);
extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_motion_owner(Fighter *, int, int);
extern signed char pl_landed(Fighter *, float);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);
extern void fx_spawn_garuda_throw_fx(void *, int);
extern void snd_play_floor_impact_se(int, int);

/* Garuda throw 3, phase 0: grabs the opponent */
void pl_garuda_special_id3_phase0(Player *fighter)
{
    Player *self;
    Vec3 pos;

    obj_place_linked_ahead((Fighter *)fighter, 0, 150.0f);
    pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 17);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 57);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    thunk_math_mat_get_translate(
        (Joint *)((self = (Player *)&g_players[fighter->slot])->forms[self->power_form].f580),
        &pos);
    fx_spawn_hit_effect(&pos, (Rot3 *)&fighter->rx, fighter->slot, 1);
    fighter->step++;
    fighter->opponent->step2 = 3;
    fighter->opponent->sub = 0;
}

/* Garuda throws 3 and 4: starts the lift motions */
void pl_garuda_special_id3_start_lift(Player *fighter)
{
    pl_apply_motion_translation((Fighter *)fighter);
    if (pl_step_motion((Fighter *)fighter)) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 21);
        pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 65);
        fighter->timer = 38;
        fighter->step++;
    }
}

/* Garuda throws 3 and 4: starts the blast motions */
void pl_garuda_special_id3_start_blast(Player *fighter)
{
    fighter->opponent->pos = fighter->pos;
    pl_apply_motion_translation((Fighter *)fighter);
    if (pl_step_motion((Fighter *)fighter)) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 23);
        pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 64);
        fighter->timer = 25;
        fighter->count_a = 64;
        fighter->step++;
        fighter->opponent->sub++;
    }
}

/* Garuda throws 3 and 4: blast effects, damage and end */
void pl_garuda_special_id3_blast(Player *fighter)
{
    if (--fighter->timer == 0) {
        obj_set_owner_hit_record((Fighter *)fighter, 54);
        fx_spawn_garuda_throw_fx(fighter, 4);
        fx_spawn_garuda_throw_fx(fighter, 5);
        fx_spawn_garuda_throw_fx(fighter, 6);
        cam_set_shake_ramp(30, 30);
        snd_play_floor_impact_se(fighter->slot, fighter->surface_type);
    }
    if (--fighter->count_a == 0) {
        obj_force_owner_state27((Fighter *)fighter, 54);
    }
    pl_apply_motion_translation((Fighter *)fighter);
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Throw 3: phase dispatcher. */
void pl_garuda_special_id3(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_garuda_special_id3_phase0(fighter);
        break;
    case 1:
        pl_garuda_special_id3_start_lift(fighter);
        break;
    case 2:
        pl_garuda_special_id3_start_blast(fighter);
        break;
    case 3:
        pl_garuda_special_id3_blast(fighter);
        break;
    }
}

/* Garuda throw 4, phase 0: grabs the opponent in the air */
void pl_garuda_special_id4_phase0(Player *fighter)
{
    Player *self;
    Vec3 pos;

    fighter->opponent->pos = fighter->pos;
    fighter->opponent->angle = (fighter->angle + ANGLE_180) & ANGLE_MASK;
    pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 8);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 55);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    thunk_math_mat_get_translate(
        (Joint *)((self = (Player *)&g_players[fighter->slot])->forms[self->power_form].f580),
        &pos);
    fx_spawn_hit_effect(&pos, (Rot3 *)&fighter->rx, fighter->slot, 1);
    fighter->step++;
    fighter->opponent->step2 = 4;
    fighter->opponent->sub = 0;
}

/* Garuda throw 4, phase 1: falls to the ground */
void pl_garuda_special_id4_phase1(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    fighter->opponent->pos = fighter->pos;
    if (pl_landed((Fighter *)fighter, 0.0f)) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 9);
        pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 56);
        cam_set_shake_ramp(30, 20);
        fighter->timer = 40;
        fighter->step++;
    }
}

/* Garuda throw 4: phase dispatcher */
void pl_garuda_special_id4(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_garuda_special_id4_phase0(fighter);
        break;
    case 1:
        pl_garuda_special_id4_phase1(fighter);
        break;
    case 2:
        pl_garuda_special_id3_start_lift(fighter);
        break;
    case 3:
        pl_garuda_special_id3_start_blast(fighter);
        break;
    case 4:
        pl_garuda_special_id3_blast(fighter);
        break;
    }
}
