/* @unit 0c07c8f0-0c07cba8 @fill 00 -macsave=1 */
/* Garuda: throw 2. */
#define OWN_pl_spawn_floor_impact
#define OWN_fx_spawn_hit_effect
#define OWN_g_players
#define OWN_obj_force_owner_state27
#define OWN_obj_set_owner_hit_record
#define OWN_pl_landed
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_snd_play_char_voice
#define OWN_snd_play_side_se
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
    char padf0[0x300 - 0xf0];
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
extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_motion_owner(Fighter *, int, int);
extern signed char pl_landed(Fighter *, float);
extern void snd_play_side_se(int, int);
extern void snd_play_char_voice(Fighter *, int);
extern void pl_spawn_floor_impact(void *);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);

/* Garuda throw 2, phase 0: grabs the opponent */
void pl_garuda_special_id2_phase0(Player *fighter)
{
    Player *self;
    Vec3 pos;

    fighter->opponent->pos = fighter->pos;
    fighter->opponent->angle = (fighter->angle + ANGLE_180) & ANGLE_MASK;
    pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 2);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 50);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    if (!fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
    thunk_math_mat_get_translate(
        (Joint *)((self = (Player *)&g_players[fighter->slot])->forms[self->power_form].f580),
        &pos);
    fx_spawn_hit_effect(&pos, (Rot3 *)&fighter->rx, fighter->slot, 1);
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    fighter->timer = 65;
    fighter->step++;
    fighter->opponent->step2 = 2;
    fighter->opponent->sub = 0;
}

/* Garuda throw 2, phase 1: hangs, then drops */
void pl_garuda_special_id2_phase1(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->timer-- <= 0) {
        fighter->vel.y = -10.0f;
        fighter->acc.y = -6.3999996f;
        fighter->vel.x = fighter->vel.z = 0.0f;
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->step++;
        fighter->opponent->sub++;
    }
    fighter->count_a--;
}

/* Garuda throw 2, phase 2: lands on the opponent */
void pl_garuda_special_id2_phase2(Player *fighter)
{
    Vec3 pos;

    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    fighter->opponent->pos = fighter->pos;
    if (pl_landed((Fighter *)fighter, 0.0f)) {
        obj_set_owner_hit_record((Fighter *)fighter, 50);
        obj_force_owner_state27((Fighter *)fighter, 50);
        pos = fighter->pos;
        pos.y += 30.0f;
        pl_spawn_floor_impact(fighter);
        snd_play_char_voice((Fighter *)fighter, 7);
        cam_set_shake_ramp(20, 20);
        pl_start_motion((Fighter *)fighter, MOT_BANK_BASIC, MOT_LAND);
        snd_play_side_se(fighter->opponent->slot, 16);
        snd_play_char_voice((Fighter *)fighter->opponent, 12);
        fighter->step++;
        fighter->opponent->sub++;
    }
}

/* Garuda throw 2, phase 3: waits for the end of the motion */
void pl_garuda_special_id2_phase3(Player *fighter)
{
    pl_apply_motion_translation((Fighter *)fighter);
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Throw 2: phase dispatcher. */
void pl_garuda_special_id2(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_garuda_special_id2_phase0(fighter);
        break;
    case 1:
        pl_garuda_special_id2_phase1(fighter);
        break;
    case 2:
        pl_garuda_special_id2_phase2(fighter);
        break;
    case 3:
        pl_garuda_special_id2_phase3(fighter);
        break;
    }
}
