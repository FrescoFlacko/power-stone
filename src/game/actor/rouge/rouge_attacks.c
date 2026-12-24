/* @unit 0c081130-0c0818c4 -macsave=1 -extra=a=400 */
/* Rouge: start of moves 10 to 18, the update of all normal attacks and mode 7, the leap from a wall or an object. */

#define OWN_g_players
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    int start;
    int end;
    int part;
    int step;
    int kind;
    float base;
    float inc;
} FxEntry;

typedef struct {
    signed char v[19];
} S19;

typedef struct {
    char pad0[0x840];
    float f840[16];
    char pad880[3520 - 0x880];
} PlForm;

typedef struct Player {
    char pad0[0x3 - 0x0];
    char slot;
    char pad4[0xa - 0x4];
    char step;
    char padb[0x30 - 0xb];
    int angle;
    char pad34[0x38 - 0x34];
    Vec3 vel;
    char pad44[0xec - 0x44];
    short timer;
    short count_a;
    short count_b;
    char padf2[0x108 - 0xf2];
    char hit_count;
    char pad109[0x274 - 0x109];
    float ground_contact;
    char pad278[0x2d9 - 0x278];
    char special_flag;
    char pad2da[0x300 - 0x2da];
    union {
        Joint part[2][20];
        PlForm form[2];
    } u;
    char pad1e80[0x71a8 - 0x1e80];
    char motion_dirty_a;
    char motion_dirty_b;
    char key_flags;
    char pad71ab[0x71bc - 0x71ab];
    char ground_mode;
    char pad71bd[0x71f1 - 0x71bd];
    char power_form;
    char pad71f2[0x721f - 0x71f2];
    char move_class;
    char pad7220[0x7238 - 0x7220];
    char move_slot;
    char pad7239[0x72d0 - 0x7239];
} Player;

extern Player g_players[2];
extern FxEntry k_rouge_move_trail_windows[6][2];
extern S19 k_rouge_move_part_starts;
extern S19 k_rouge_move_part_models;
extern S19 k_rouge_move_part_ids;
extern void fx_spawn_rouge_sparks(Fighter *, Vec3 *, int, int, float);
extern void pl_start_motion(void *, char, char);
extern void (*g_rouge_move_update_tab[])(Player *);

void pl_rouge_mode07_update(Player *p);

/* Moves 10 to 14 add trail sprites: timer is the row in the table of pl_rouge_move_update_trail_fx. */
void pl_rouge_move10_init(Player *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 2);
    fighter->timer = 1;
    fighter->count_a = 0;
    fighter->count_b = 0;
}

void pl_rouge_move11_init(Player *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 5);
    fighter->timer = 2;
    fighter->count_a = 0;
    fighter->count_b = 0;
}

void pl_rouge_move12_init(Player *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 0);
    fighter->timer = 3;
    fighter->count_a = 0;
    fighter->count_b = 0;
}

void pl_rouge_move13_init(Player *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 14);
    fighter->timer = 4;
    fighter->count_a = 0;
    fighter->count_b = 0;
}

void pl_rouge_move14_init(Player *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 1);
    fighter->timer = 5;
    fighter->count_a = 0;
    fighter->count_b = 0;
}

/* Moves 15 to 18 only start a motion. */
void pl_rouge_move15_init(Player *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 1);
}

void pl_rouge_move16_init(Player *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 2);
}

void pl_rouge_move17_init(Player *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 3);
}

void pl_rouge_move18_init(Player *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 5);
}

/* Runs the current attack by move class: 0 and 2 through the table of the moves, 7 is Rouge's own leap. The rest
   is shared; pl_falcon_state_update is not specific to Falcon. */
void pl_rouge_attack_update(Player *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        g_rouge_move_update_tab[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_POLE_JUMP:
        pl_rouge_mode07_update(fighter);
        break;
    default:
        pl_falcon_state_update((Fighter *)fighter);
        break;
    }
}

/* Plays the attack motion with its own movement and leaves the state when it ends. */
void pl_rouge_attack_motion_update(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Rouge moves 9 and up: spawns trail sprites on body parts from a frame table */
void pl_rouge_move_update_trail_fx(Player *fighter)
{
    Player *self;
    Vec3 pos;

    fighter->count_a++;
    if (k_rouge_move_trail_windows[fighter->timer][0].start) {
        if (k_rouge_move_trail_windows[fighter->timer][0].start <= fighter->count_a &&
            k_rouge_move_trail_windows[fighter->timer][0].end >= fighter->count_a) {
            thunk_math_mat_get_translate(
                &(self = &g_players[fighter->slot])
                     ->u.part[self->power_form][k_rouge_move_trail_windows[fighter->timer][0].part],
                &pos);
            if (fighter->count_a % k_rouge_move_trail_windows[fighter->timer][0].step == 0) {
                fx_spawn_rouge_sparks(
                    (Fighter *)fighter, &pos, k_rouge_move_trail_windows[fighter->timer][0].kind, 2,
                    k_rouge_move_trail_windows[fighter->timer][0].base +
                        fighter->count_b * k_rouge_move_trail_windows[fighter->timer][0].inc);
                fighter->count_b++;
            }
        }
    }
    if (k_rouge_move_trail_windows[fighter->timer][1].start) {
        if (k_rouge_move_trail_windows[fighter->timer][1].start <= fighter->count_a &&
            k_rouge_move_trail_windows[fighter->timer][1].end >= fighter->count_a) {
            thunk_math_mat_get_translate(
                &(self = &g_players[fighter->slot])
                     ->u.part[self->power_form][k_rouge_move_trail_windows[fighter->timer][1].part],
                &pos);
            if (fighter->count_a % k_rouge_move_trail_windows[fighter->timer][1].step == 0) {
                fx_spawn_rouge_sparks(
                    (Fighter *)fighter, &pos, k_rouge_move_trail_windows[fighter->timer][1].kind, 2,
                    k_rouge_move_trail_windows[fighter->timer][1].base +
                        fighter->count_b * k_rouge_move_trail_windows[fighter->timer][1].inc);
                fighter->count_b++;
            }
        }
    }
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Rouge moves 15 and up: spawns one body part effect at a table frame */
void pl_rouge_move_update_part_fx(Player *fighter)
{
    signed char starts_buf[19];
    signed char models_buf[19];
    signed char parts_buf[19];
    signed char *starts;
    signed char *models;
    signed char *parts;

    starts = starts_buf;
    *(S19 *)&starts_buf = k_rouge_move_part_starts;
    models = models_buf;
    *(S19 *)&models_buf = k_rouge_move_part_models;
    parts = parts_buf;
    *(S19 *)&parts_buf = k_rouge_move_part_ids;

    if (starts[fighter->move_slot] > 0) {
        if (++fighter->count_b == starts[fighter->move_slot]) {
            switch (parts[fighter->move_slot]) {
            case 0:
                fx_spawn_on_player_part(fighter->slot, 0, 8, 0, models[fighter->move_slot], 67,
                                        &k_rouge_move_update_part_fx_from_a,
                                        &k_rouge_move_update_part_fx_to_a);
                break;
            case 1:
                fx_spawn_on_player_part(fighter->slot, 0, 14, 0, models[fighter->move_slot], 67,
                                        &k_rouge_move_update_part_fx_from_b,
                                        &k_rouge_move_update_part_fx_to_b);
                break;
            case 2:
                fx_spawn_on_player_part(fighter->slot, 0, 12, 0, models[fighter->move_slot], 67,
                                        &k_rouge_move_update_part_fx_from_a,
                                        &k_rouge_move_update_part_fx_to_a);
                break;
            case 3:
                fx_spawn_on_player_part(fighter->slot, 0, 17, 0, models[fighter->move_slot], 67,
                                        &k_rouge_move_update_part_fx_from_a,
                                        &k_rouge_move_update_part_fx_to_a);
                break;
            case 4:
                fx_spawn_on_player_part(fighter->slot, 0, 8, 0, models[fighter->move_slot], 67,
                                        &k_rouge_move_update_part_fx_from_a,
                                        &k_rouge_move_update_part_fx_to_a);
                fx_spawn_on_player_part(fighter->slot, 0, 12, 0, models[fighter->move_slot], 67,
                                        &k_rouge_move_update_part_fx_from_a,
                                        &k_rouge_move_update_part_fx_to_a);
                break;
            case 5:
                fx_spawn_on_player_part(fighter->slot, 0, 14, 0, models[fighter->move_slot], 67,
                                        &k_rouge_move_update_part_fx_from_b,
                                        &k_rouge_move_update_part_fx_to_b);
                fx_spawn_on_player_part(fighter->slot, 0, 17, 0, models[fighter->move_slot], 67,
                                        &k_rouge_move_update_part_fx_from_a,
                                        &k_rouge_move_update_part_fx_to_a);
                break;
            }
        }
    }
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Rouge mode 7 phase 0: waits, then jumps at the opponent */
void pl_rouge_mode07_phase0(Player *fighter)
{
    fighter->special_flag = PUSH_OFF;
    pl_step_motion((Fighter *)fighter);
    if (--fighter->timer <= 0) {
        fighter->ground_mode = GROUND_AIR;
        fighter->angle = pl_angle_to_opponent((Fighter *)fighter);
        pl_set_jump_to_opponent(fighter, 35.0f, -3.5f);
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_JUMP);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 2;
        fighter->step++;
    }
}

/* Rouge mode 7 phase 1: flight, lands on a hit or misses */
void pl_rouge_mode07_phase1(Player *fighter)
{
    if (--fighter->timer > 0) {
        fighter->special_flag = PUSH_OFF;
    }
    if (fighter->ground_contact < 0.0f) {
        fighter->vel.y /= 2.0f;
    }
    pl_step_motion((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter)) {
            fighter->angle = pl_angle_to_opponent((Fighter *)fighter);
            fighter->timer = 20;
            fighter->count_a = 0;
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_JUMP_END);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->step++;
        } else {
            pl_change_state((Fighter *)fighter, PL_STATE_LAND, 0);
        }
        return;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Rouge mode 7 phase 2: end motion with fire sprites */
void pl_rouge_mode07_phase2(Player *fighter)
{
    Vec3 pos;

    if (fighter->timer) {
        fighter->timer--;
        thunk_math_mat_get_translate(
            (Joint *)g_players[fighter->slot].u.form[g_players[fighter->slot].power_form].f840,
            &pos);
        if (fighter->timer % 3 == 0) {
            fx_spawn_rouge_sparks((Fighter *)fighter, &pos, 15, 0,
                                  0.049999997f + 0.02f * fighter->count_a);
            fighter->count_a++;
        }
    }
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    pl_apply_motion_translation((Fighter *)fighter);
}

/* Rouge mode 7 phase dispatcher */
void pl_rouge_mode07_update(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_rouge_mode07_phase0(fighter);
        break;
    case 1:
        pl_rouge_mode07_phase1(fighter);
        break;
    case 2:
        pl_rouge_mode07_phase2(fighter);
        break;
    }
}
