/* @unit 0c08c074-0c08c5c0 -macsave=1 -extra=a=400 */
/* Final boss: entrance (state 22), character action (state 33), choice of the throw, throw 0 and the start of
   throw 2. */

#define OWN_snd_play_hit_se
#define OWN_fx_spawn_hit_effect
#define OWN_g_players
#define OWN_obj_force_owner_state27
#define OWN_obj_place_linked_ahead
#define OWN_obj_set_owner_hit_record
#define OWN_pl_change_state
#define OWN_pl_detect_special_input
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_pl_step_motion_owner
#define OWN_snd_play_char_voice
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef float Mat[16];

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
    char pad34[0xec - 0x34];
    short timer;
    short count_a;
    char padf0[0x300 - 0xf0];
    Mat forms[2][55];
    char pad1e80[0x710a - 0x1e80];
    char effect_flag_a;
    char effect_flag_b;
    char effect_flag_c;
    char pad710d[0x719e - 0x710d];
    unsigned short motion_frame;
    char pad71a0[0x71a8 - 0x71a0];
    char motion_dirty_a;
    char motion_dirty_b;
    char key_flags;
    char pad71ab[0x71ed - 0x71ab];
    char cpu_controlled;
    char pad71ee[0x71f1 - 0x71ee];
    char power_form;
    char pad71f2[0x7209 - 0x71f2];
    char special_index;
    char pad720a[0x720b - 0x720a];
    char throw_escape_frames;
    char pad720c[0x7222 - 0x720c];
    char next_attack_kind;
    char pad7223[0x72d0 - 0x7223];
} Player;

typedef void (*PlFunc)(Player *);

extern Fighter g_players[2];
extern PlFunc k_boss_special_move_dispatch_handlers[];
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_motion_owner(Fighter *, int, int);
extern signed char pl_step_motion(Fighter *);
extern void pl_step_motion_owner(Fighter *);
extern void pl_change_state(Fighter *, int, int);
extern char pl_detect_special_input(void *, void *);
extern void obj_place_linked_ahead(Fighter *, int, float);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);
extern void snd_play_char_voice(Fighter *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);
extern void snd_play_hit_se(char, int);

/* Boss state 22: starts the entry pose */
void pl_boss_state22_phase0(Player *fighter)
{
    if (fighter->cpu_controlled) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_BASIC, MOT_IDLE);
    } else {
        pl_start_motion((Fighter *)fighter, MOT_BANK_SCENE, MOT_ENTRANCE_A);
        snd_play_char_voice((Fighter *)fighter, 0);
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step++;
    fighter->timer = 200;
}

/* Boss state 22: waits; a CPU boss then attacks */
void pl_boss_state22_phase1(Player *fighter)
{
    if (fighter->cpu_controlled) {
        pl_step_motion((Fighter *)fighter);
        if (--fighter->timer == 0) {
            fighter->next_attack_kind = 11;
            pl_change_state((Fighter *)fighter, PL_STATE_SPECIAL, 0);
        }
    } else {
        if (pl_step_motion((Fighter *)fighter)) {
            pl_end_action_reset((Fighter *)fighter);
        }
    }
}

/* Boss state 22: phase dispatcher */
void pl_boss_state22_run(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_boss_state22_phase0(fighter);
        break;
    case 1:
        pl_boss_state22_phase1(fighter);
        break;
    }
}

/* Boss state 33: starts motion 0 of bank 3 with a voice */
void pl_boss_state33_phase0(Player *fighter)
{
    pl_start_motion((Fighter *)fighter, MOT_BANK_SCENE, MOT_ENTRANCE_A);
    snd_play_char_voice((Fighter *)fighter, 1);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2++;
}

/* Boss state 33: waits for the end of the motion */
void pl_boss_state33_phase1(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        fighter->step++;
    }
}

/* Boss state 33: motion dispatcher */
void pl_boss_state33_run(Player *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_boss_state33_phase0(fighter);
        break;
    case 1:
        pl_boss_state33_phase1(fighter);
        break;
    }
}

/* Reads the throw command. The tests go from the most special one down; 99 means no throw. */
int pl_boss_check_special_input(Player *fighter)
{
    if (pl_detect_special_input(fighter, k_boss_check_special_input_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(fighter, k_boss_check_special_input_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(fighter, k_boss_check_special_input_commands[2])) {
        return 2;
    }
    return 99;
}

/* State 28, the thrower's side: runs the throw of special_index. */
void pl_boss_special_move_dispatch(Player *fighter)
{
    k_boss_special_move_dispatch_handlers[fighter->special_index](fighter);
}

/* Boss throw 0, phase 0: grabs the opponent */
void pl_boss_special_id0_phase0(Player *fighter)
{
    Player *self;
    Vec3 pos;

    pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 0);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 49);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    thunk_math_mat_get_translate(
        (Joint *)((self = (Player *)&g_players[fighter->slot])->forms[self->power_form][33]), &pos);
    fx_spawn_hit_effect(&pos, (Rot3 *)&fighter->rx, fighter->slot, 1);
    fighter->throw_escape_frames = 10;
    obj_place_linked_ahead((Fighter *)fighter, 0, 150.0f);
    fighter->timer = fighter->opponent->step2 = 0;
    fighter->count_a = 14;
    fighter->step++;
}

/* Boss throw 0, phase 1: hits, damage and end */
void pl_boss_special_id0_phase1(Player *fighter)
{
    Vec3 pos;

    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_reset((Fighter *)fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        return;
    }
    if (fighter->timer == 0) {
        pl_step_motion_owner((Fighter *)fighter->opponent);
        pl_apply_motion_translation((Fighter *)fighter->opponent);
    }
    if (--fighter->count_a == 0 && !fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
    if (fighter->opponent->key_flags && fighter->timer == 0) {
        fighter->timer = 1;
        obj_set_owner_hit_record((Fighter *)fighter, 48);
        obj_force_owner_state27((Fighter *)fighter, 48);
    }
    pl_apply_motion_translation((Fighter *)fighter);
    switch (fighter->motion_frame) {
    case 14: {
        Player *self;
        snd_play_char_voice((Fighter *)fighter, 4);
        obj_set_owner_hit_record((Fighter *)fighter, 49);
        thunk_math_mat_get_translate(
            (Joint *)((self = (Player *)&g_players[fighter->slot])->forms[self->power_form][33]),
            &pos);
        fx_spawn_hit_effect(&pos, (Rot3 *)&fighter->rx, fighter->slot, 1);
        snd_play_hit_se(1 - fighter->slot, 0);
        break;
    }
    case 41: {
        Player *self;
        snd_play_char_voice((Fighter *)fighter, 4);
        obj_set_owner_hit_record((Fighter *)fighter, 49);
        thunk_math_mat_get_translate(
            (Joint *)((self = (Player *)&g_players[fighter->slot])->forms[self->power_form][33]),
            &pos);
        fx_spawn_hit_effect(&pos, (Rot3 *)&fighter->rx, fighter->slot, 1);
        snd_play_hit_se(1 - fighter->slot, 0);
        break;
    }
    case 71: {
        Player *self;
        snd_play_char_voice((Fighter *)fighter, 5);
        thunk_math_mat_get_translate(
            (Joint *)((self = (Player *)&g_players[fighter->slot])->forms[self->power_form][33]),
            &pos);
        fx_spawn_hit_effect(&pos, (Rot3 *)&fighter->rx, fighter->slot, 1);
        snd_play_hit_se(1 - fighter->slot, 0);
        break;
    }
    }
}

/* Boss throw 0: phase dispatcher */
void pl_boss_special_id0(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_boss_special_id0_phase0(fighter);
        break;
    case 1:
        pl_boss_special_id0_phase1(fighter);
        break;
    }
}

/* Boss throw 2, phase 0: grabs the opponent */
void pl_boss_special_id2_phase0(Player *fighter)
{
    Player *self;
    Vec3 pos;

    pl_start_motion((Fighter *)fighter, MOT_BANK_POWER, 2);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->opponent->pos = fighter->pos;
    fighter->opponent->angle = (fighter->angle + ANGLE_180) & ANGLE_MASK;
    thunk_math_mat_get_translate(
        (Joint *)((self = (Player *)&g_players[fighter->slot])->forms[self->power_form][33]), &pos);
    fx_spawn_hit_effect(&pos, (Rot3 *)&fighter->rx, fighter->slot, 1);
    pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 55);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    fighter->opponent->step2 = 2;
    fighter->opponent->sub = 0;
    fighter->timer = 12;
    fighter->count_a = 35;
    fighter->step++;
}
