/* @unit 0c084310-0c084b1c @fill 00 -macsave=1 */
/* Kraken: update of the normal attacks, the dive of mode 4, the spinning leap of mode 7 and one variant of mode
   13. */
#define OWN_pl_set_jump_to_opponent
#define OWN_g_players
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_set_record_char
#define OWN_pl_get_hit_count_of_opponent
#define OWN_pl_landed
#define OWN_pl_mode10_update
#define OWN_pl_mode15_update
#define OWN_pl_start_motion
#define OWN_pl_step_motion
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char pad0[0x840];
    char f840[0xdc0 - 0x840];
} Form;
typedef struct {
    char pad0[0x268];
    int f268;
    char pad26c[0x6e0 - 0x26c];
} Sub5580;
typedef struct Player {
    char pad0[0x3 - 0x0];
    char slot;
    char pad4[0xa - 0x4];
    char step;
    char padb[0x1c - 0xb];
    struct Player *opponent;
    Vec3 pos;
    int rot_x;
    int angle;
    int rot_z;
    Vec3 vel;
    Vec3 acc;
    char pad50[0xec - 0x50];
    short timer;
    short count_a;
    short count_b;
    char padf2[0x101 - 0xf2];
    char hit_a;
    char pad102[0x108 - 0x102];
    char hit_count;
    char pad109[0x274 - 0x109];
    float ground_contact;
    char pad278[0x2d9 - 0x278];
    char special_flag;
    char pad2da[0x300 - 0x2da];
    Form forms[2];
    char pad1e80[0x5580 - 0x1e80];
    Sub5580 f5580[2];
    char pad6340[0x710b - 0x6340];
    char effect_flag_b;
    char effect_flag_c;
    char pad710d[0x719e - 0x710d];
    unsigned short motion_frame;
    char pad71a0[0x71a8 - 0x71a0];
    char motion_dirty_a;
    char motion_dirty_b;
    char key_flags;
    char pad71ab[0x71bc - 0x71ab];
    char ground_mode;
    char pad71bd[0x71f1 - 0x71bd];
    char power_form;
    char pad71f2[0x721e - 0x71f2];
    char attack_button;
    char move_class;
    char pad7220[0x7238 - 0x7220];
    char move_slot;
    char pad7239[0x72d0 - 0x7239];
} Player;
typedef void (*PlFunc)(Player *);
extern Fighter g_players[2];
extern PlFunc g_kraken_move_update_tab[];
extern void pl_mode10_update(Fighter *);
extern void pl_mode15_update(Fighter *);
extern signed char pl_step_motion(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern signed char pl_landed(Fighter *, float);
extern char pl_get_hit_count_of_opponent(void *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void pl_set_jump_to_opponent(void *, float, float);
extern void obj_set_record_char(GameObject *, int);

void pl_kraken_mode13_update_v1(Player *p);
void pl_kraken_mode04_update(Player *p);
void pl_kraken_mode07_update(Player *p);

/* Runs the current attack by move class: 0 through the table of the moves, 4 and 7 are Kraken's own, most others
   are shared. */
void pl_kraken_attack_update(Player *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    default:
        g_kraken_move_update_tab[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        pl_mode01_03_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_DIVE:
        pl_kraken_mode04_update(fighter);
        break;
    case MOVE_CLASS_THROW_OBJECT:
        pl_mode05_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_KICK_OBJECT:
        pl_mode06_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_POLE_JUMP:
        pl_kraken_mode07_update(fighter);
        break;
    case MOVE_CLASS_EDGE:
        pl_mode08_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_BAR:
        pl_mode09_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_POLE:
        pl_mode10_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_WALL_RUN:
        pl_mode11_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_WALL_AIR:
        pl_mode12_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_BEHIND:
        switch (fighter->attack_button) {
        case ATTACK_BUTTON_X:
            pl_mode13_update((Fighter *)fighter);
            break;
        case ATTACK_BUTTON_Y:
            pl_kraken_mode13_update_v1(fighter);
            break;
        }
        break;
    case MOVE_CLASS_GET_UP:
        pl_mode14_update(fighter);
        break;
    case MOVE_CLASS_ITEM:
        pl_mode15_update((Fighter *)fighter);
        break;
    }
}

/* Plays the attack motion with its own movement and leaves the state when it ends. */
void pl_kraken_move_update_default(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Same, with a burst in front of the weapon in frame 14. */
void pl_kraken_mode13_update_v1(Player *fighter)
{
    Player *self;
    Vec3 pos;

    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->motion_frame == 14) {
        thunk_math_mat_get_translate(
            (Joint *)((self = (Player *)&g_players[fighter->slot])->forms[self->power_form].f840),
            &pos);
        pos.x += math_sin_angle16(fighter->angle) * 40.0f;
        pos.z += math_cos_angle16(fighter->angle) * 40.0f;
        pos.y += 30.0f;
        fx_spawn_table_burst(&pos, 0, 2.0f);
    }
    if (fighter->key_flags) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* End of the hop: drops straight down. */
void pl_kraken_mode04_phase0(Player *fighter)
{
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (pl_step_motion((Fighter *)fighter)) {
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = -15.0f;
        fighter->acc.y = -1.0f;
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, MOT_DIVE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
    }
}

/* Dive: drifts toward an opponent within 200 units who stands below. A hit goes on to phase 2, the ground to phase
   4. */
void pl_kraken_mode04_phase1(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (fighter->opponent->ground_mode != GROUND_AIR && fighter->pos.y > fighter->opponent->pos.y &&
        g_fighter_distance < 200.0f) {
        fighter->pos.x += (fighter->opponent->pos.x - fighter->pos.x) / 6.0f;
        fighter->pos.z += (fighter->opponent->pos.z - fighter->pos.z) / 6.0f;
    }
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter)) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, MOT_DIVE_NEXT);
        fighter->step++;
        return;
    }
    if (pl_landed((Fighter *)fighter, 0.0f)) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, MOT_DIVE_LAND);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_c = fighter->effect_flag_b = (fighter->motion_dirty_a, 1);
        pl_spawn_hit_effect_with_se((Fighter *)fighter);
        fighter->step = 4;
        return;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Stands on the opponent. If the second blow hits as well he bounces off, up and forward. */
void pl_kraken_mode04_phase2(Player *fighter)
{
    if (fighter->opponent->ground_mode != GROUND_AIR && fighter->pos.y > fighter->opponent->pos.y &&
        g_fighter_distance < 200.0f) {
        fighter->pos.x += (fighter->opponent->pos.x - fighter->pos.x) / 6.0f;
        fighter->pos.z += (fighter->opponent->pos.z - fighter->pos.z) / 6.0f;
    }
    if (pl_step_motion((Fighter *)fighter)) {
        if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter)) {
            fighter->ground_mode = GROUND_AIR;
            fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->angle) * 1.0f;
            fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->angle) * 1.0f;
            fighter->acc.x = fighter->acc.z = 0.0f;
            fighter->vel.y = 20.0f;
            fighter->acc.y = -1.5f;
            pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, MOT_DIVE_END);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->effect_flag_c = fighter->effect_flag_b = (fighter->motion_dirty_a, 1);
            fighter->step++;
            return;
        }
        fighter->step = 4;
        fighter->hit_a = 0;
        return;
    }
    pl_apply_motion_translation((Fighter *)fighter);
}

/* Falls and lands. */
void pl_kraken_mode04_phase3(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, MOT_DIVE_LAND);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_spawn_hit_effect_with_se((Fighter *)fighter);
        fighter->step++;
        return;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Waits for the end of the motion. */
void pl_kraken_mode04_phase4(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Mode 4, the dive: phase dispatcher. */
void pl_kraken_mode04_update(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_kraken_mode04_phase0(fighter);
        break;
    case 1:
        pl_kraken_mode04_phase1(fighter);
        break;
    case 2:
        pl_kraken_mode04_phase2(fighter);
        break;
    case 3:
        pl_kraken_mode04_phase3(fighter);
        break;
    case 4:
        pl_kraken_mode04_phase4(fighter);
        break;
    }
}

/* Kraken mode 7 phase 0: waits, then jumps at the opponent */
void pl_kraken_mode07_phase0(Player *fighter)
{
    fighter->special_flag = PUSH_OFF;
    pl_step_motion((Fighter *)fighter);
    if (--fighter->timer <= 0) {
        fighter->ground_mode = GROUND_AIR;
        fighter->angle = pl_angle_to_opponent((Fighter *)fighter);
        pl_set_jump_to_opponent(fighter, 8.0f, -0.75f);
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, MOT_POLE_JUMP);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 8;
        fighter->count_a = 3;
        fighter->count_b = 2;
        obj_set_record_char((GameObject *)fighter, 66);
        fighter->step++;
    }
}

/* Kraken mode 7 phase 1: spinning flight with repeated hits */
void pl_kraken_mode07_phase1(Player *fighter)
{
    if (--fighter->timer > 0) {
        fighter->special_flag = PUSH_OFF;
    }
    pl_step_motion((Fighter *)fighter);
    if (fighter->ground_contact < 0.0f) {
        fighter->vel.y /= 2.0f;
    }
    if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        fighter->rot_x = 0;
        fighter->effect_flag_b = 0;
        pl_spawn_hit_effect_with_se((Fighter *)fighter);
        pl_start_motion((Fighter *)fighter, MOT_BANK_ATTACK, MOT_POLE_JUMP_END);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
        return;
    }
    if (fighter->motion_frame >= 3) {
        fighter->effect_flag_b = 3;
        fighter->f5580[fighter->power_form].f268 += ANGLE_45;
    }
    if (fighter->hit_count) {
        if (--fighter->count_b == 0 && fighter->count_a) {
            obj_set_record_char((GameObject *)fighter, 82);
            fighter->count_a--;
            fighter->count_b = 2;
        }
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    fighter->rot_x =
        math_atan2_angle16(-fighter->vel.y, _builtin_sqrtf(math_pow_float(fighter->vel.x, 2.0f) +
                                                           math_pow_float(fighter->vel.z, 2.0f)));
}

/* Kraken mode 7 phase 2: waits for the end of the motion */
void pl_kraken_mode07_phase2(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    pl_apply_motion_translation((Fighter *)fighter);
}

/* Mode 7, the spinning leap: phase dispatcher. */
void pl_kraken_mode07_update(Player *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_kraken_mode07_phase0(fighter);
        break;
    case 1:
        pl_kraken_mode07_phase1(fighter);
        break;
    case 2:
        pl_kraken_mode07_phase2(fighter);
        break;
    }
}
