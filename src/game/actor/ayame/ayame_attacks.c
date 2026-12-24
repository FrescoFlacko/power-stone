/* @unit 0c07eaa4-0c080804 -macsave=1 -extra=a=400 */
/* Ayame: action mode dispatch, the power attacks (state 11) (six moves, each a small step machine), states 21, 22 and 31,
   the special throws and the scripted moves of their victims. */
#include "game/game.h"
#include "../include/ps1_constants.h"

typedef struct {
    Joint bone[20];
} Form;
typedef struct {
    char w[20];
} Command;
typedef struct {
    int frame, bone;
} HitKey;
typedef struct {
    unsigned char frame, bone;
    signed char hit;
} HitKey3;
typedef struct FighterView FighterView;
struct FighterView {
    signed char active;
    signed char visible; /* 0x0001 */
    signed char cls;
    signed char slot; /* 0x0003 */
    signed char chara; /* 0x0004 */
    char p0005[0x0A - 5];
    signed char step; /* 0x000A */
    signed char step2; /* 0x000B */
    signed char step3; /* 0x000C */
    char p000d[0x1C - 0x0D];
    FighterView *opponent; /* 0x001C */
    Vec3 pos; /* 0x0020 */
    Rot3 rot; /* 0x002C */
    Vec3 vel; /* 0x0038 */
    Vec3 acc; /* 0x0044 */
    char p0050[0xEC - 0x50];
    short timer; /* 0x00EC */
    short count_a; /* 0x00EE */
    short count_b; /* 0x00F0 */
    short count_c; /* 0x00F2 */
    char p00f4[0x108 - 0xF4];
    signed char hit_count; /* 0x0108 */
    char p0109[0x2D4 - 0x109];
    float ground_height; /* 0x02D4 */
    char p02d8[0x300 - 0x2D8];
    Form forms[2]; /* 0x0300 */
    char p1e80[0x38E0 - 0x1E80];
    signed char f38e0; /* 0x38E0 */
    char p38e1[0x710A - 0x38E1];
    signed char effect_flag_a; /* 0x710A */
    char p710b[0x719E - 0x710B];
    unsigned short motion_frame; /* 0x719E */
    char p71a0[0x71A8 - 0x71A0];
    signed char motion_dirty_a; /* 0x71A8 */
    signed char motion_dirty_b; /* 0x71A9 */
    signed char key_flags; /* 0x71AA */
    char p71ab[0x71BC - 0x71AB];
    signed char ground_mode; /* 0x71BC */
    char p71bd[0x71E4 - 0x71BD];
    float gravity; /* 0x71E4 */
    char p71e8[0x71F1 - 0x71E8];
    signed char power_form; /* 0x71F1 */
    char p71f2[0x71F4 - 0x71F2];
    short power_gauge; /* 0x71F4 */
    char p71f6[0x7209 - 0x71F6];
    signed char special_index; /* 0x7209 */
    signed char throw_kind; /* 0x720A */
    char p720b[0x721F - 0x720B];
    signed char move_class; /* 0x721F */
    char p7220[0x7223 - 0x7220];
    signed char attack_kind; /* 0x7223 */
    char p7224[0x7238 - 0x7224];
    signed char move_slot; /* 0x7238 */
    char p7239[0x7243 - 0x7239];
    signed char turn_frames; /* 0x7243 */
    char p7244[0x7254 - 0x7244];
    float move_speed; /* 0x7254 */
    char p7258[0x72D0 - 0x7258];
};
extern ResModel g_spr_bank_player_fx[4];
extern void (*g_ayame_move_update_tab[])(FighterView *p);
extern Vec3 k_ayame_move2_step2_vel;
extern Vec3 k_ayame_petal_trail_from;
extern Vec3 k_ayame_petal_trail_to;
extern Command k_ayame_get_state28_action_commands[3];
extern int k_ayame_throw1_hit_frames[4];
extern int k_ayame_throw2_start_frame[];
extern HitKey k_ayame_throw2_hits[7];
extern HitKey3 k_ayame_throw3_hits[9];
extern int k_ayame_throw3_trail_cues[9][3];
extern float k_ayame_throw3_trail_heights[9];
extern int k_ayame_throw3_cam_frames[6];
extern signed char k_ayame_throw3_cam_shots_by_stage[16][6];
extern Vec3 k_ayame_throw3_trail_from;
extern Vec3 g_ayame_throw3_trail_to;
extern signed char g_stage_id;
extern FighterView g_players[2];
extern void pl_end_action_choose_state(Fighter *);
extern int pl_angle_to_opponent(Fighter *);
extern void pl_start_motion(FighterView *p, char bank, int motion);
extern signed char pl_step_motion(Fighter *);
extern void pl_apply_motion_translation(Fighter *);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_start_hit_freeze(void *, int);
extern void pl_enter_state_27_28(Fighter *, int);
extern char pl_get_hit_count_of_opponent(void *);
extern void pl_timer_arm_forever(Fighter *);
extern signed char hit_probe_step_max(Fighter *, float, float *);
extern signed char pl_is_attack_button_pressed(FighterView *p, int mask);
extern int game_should_end_effects(void);
extern void fx_spawn_ayame_spin_burst(FighterView *p);
extern void fx_spawn_ayame_state22_petals(GameObject *);
extern void fx_spawn_on_player_model_part(char id, int a, int b, ResModel *bank, int c, int d,
                                          int e, Vec3 *f, Vec3 *g);
extern void fx_spawn_ayame_blade_step(FighterView *p, int kind);
extern void fx_spawn_state11_pulse(GameObject *, signed char, signed char);
extern void fx_spawn_ayame_move2_petal_spin(Vec3 *, char);
extern void fx_spawn_22(GameObject *);
extern void fx_spawn_ayame_chain(GameObject *);
extern void fx_spawn_ayame_state22_glint(Fighter *);
extern void fx_spawn_ayame_atk_flash(Fighter *);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern char pl_detect_special_input(void *, void *);
extern void pl_special_a_dispatch(Fighter *);
extern void pl_start_motion_owner(Fighter *, int, int);
extern void pl_step_motion_owner(Fighter *);
extern signed char pl_landed(Fighter *, float);
extern void obj_place_linked_ahead(Fighter *, int, float);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void fx_spawn_hit_effect(Vec3 *pos, Rot3 *rot, int id, int kind);
extern void fx_spawn_ayame_throw3_flash(GameObject *, Vec3 *);
extern void fx_spawn_ayame_throw3_spin_pair(Vec3 *pos, char id);
extern void fx_spawn_ayame_throw3_sparks_default(Vec3 *pos, Rot3 *rot, signed char id);
extern void snd_play_side_se(char side, int id);
extern void cam_request_mode_03(int a, int id);
extern void cam_force_mode(int a, int id, int c);
extern void pl_mode01_03_update(Fighter *);
extern void pl_mode04_update(Fighter *);
extern void pl_mode05_update(Fighter *);
extern void pl_mode06_update(Fighter *);
extern void pl_mode07_update(Fighter *);
extern void pl_mode08_update(Fighter *);
extern void pl_mode09_update(Fighter *);
extern void pl_mode10_update(Fighter *);
extern void pl_mode11_update(Fighter *);
extern void pl_mode12_update(Fighter *);
extern void pl_mode13_update(Fighter *);
extern void pl_mode14_update(void *);
extern void pl_mode15_update(Fighter *);

#define DEG(d) ((int)((float)(d)*ANGLE_TURN / DEGREES_TURN + 0.5f) & 0xFFFF)
#define MOTION_FLAGS(p) (p)->motion_dirty_a = (p)->motion_dirty_b = 1
#define USE_GAUGE(p, n)                \
    if (((p)->power_gauge -= (n)) < 0) \
    (p)->power_gauge = 0
#define SPAWN_AURA(p)                                                                          \
    fx_spawn_on_player_model_part(id, 0, 7, &g_spr_bank_player_fx[id = (p)->slot], 22, 30, 82, \
                                  &k_ayame_petal_trail_from, &k_ayame_petal_trail_to)

#define RIVAL(p) (&g_players[1 - (p)->slot])
#define BONE_POS(f, n, v) \
    thunk_math_mat_get_translate(&(target = (f))->forms[target->power_form].bone[n], v)

static void ayame_move1(FighterView *p);
static void ayame_move1_step0(FighterView *p);
static void ayame_move1_step1(FighterView *p);
static void ayame_move1_step2(FighterView *p);
static void ayame_move1_step3(FighterView *p);
static void ayame_move1_step4(FighterView *p);
static void ayame_move1_step5(FighterView *p);
static void ayame_move2(FighterView *p);
static void ayame_move2_step0(FighterView *p);
static void ayame_move2_step1(FighterView *p);
static void ayame_move2_step2(FighterView *p);
static void ayame_move2_step3(FighterView *p);
static void ayame_move2_step4(FighterView *p);
static void ayame_move2_step5(FighterView *p);
static void ayame_move3(FighterView *p);
static void ayame_move3_step0(FighterView *p);
static void ayame_move3_step1(FighterView *p);
static void ayame_move3_step2(FighterView *p);
static void ayame_move3_step3(FighterView *p);
static void ayame_move3_step4(FighterView *p);
static void ayame_move3_step5(FighterView *p);
static void ayame_move5(FighterView *p);
static void ayame_move5_step0(FighterView *p);
static void ayame_move5_step1(FighterView *p);
static void ayame_move5_step2(FighterView *p);
static void ayame_move5_step3(FighterView *p);
static void ayame_move5_step4(FighterView *p);
static void ayame_move5_step5(FighterView *p);
static void ayame_move6(FighterView *p);
static void ayame_move6_step0(FighterView *p);
static void ayame_move6_step1(FighterView *p);
static void ayame_move6_step2(FighterView *p);
static void ayame_move6_step3(FighterView *p);
static void ayame_move6_step4(FighterView *p);
static void ayame_move6_step5(FighterView *p);
static void ayame_move7(FighterView *p);
static void ayame_move7_step0(FighterView *p);
static void ayame_move7_step1(FighterView *p);
static void ayame_move7_step2(FighterView *p);
static void ayame_move7_step3(FighterView *p);
static void ayame_move7_step4(FighterView *p);
static void ayame_move7_step5(FighterView *p);
static void ayame_throw1(FighterView *p);
static void ayame_throw1_step0(FighterView *p);
static void ayame_throw1_step1(FighterView *p);
static void ayame_throw2(FighterView *p);
static void ayame_throw2_step0(FighterView *p);
static void ayame_throw2_step1(FighterView *p);
static void ayame_throw2_step2(FighterView *p);
static void ayame_throw2_step3(FighterView *p);
static void ayame_throw2_step4(FighterView *p);
static void ayame_throw3(FighterView *p);
static void ayame_throw3_step0(FighterView *p);
static void ayame_throw3_step1(FighterView *p);
static void ayame_victim2(FighterView *p);
static void ayame_victim3(FighterView *p);

/* Ayame attack update: dispatches by move mode */
void pl_ayame_attack_update(FighterView *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        g_ayame_move_update_tab[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        pl_mode01_03_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_DIVE:
        pl_mode04_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_THROW_OBJECT:
        pl_mode05_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_KICK_OBJECT:
        pl_mode06_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_POLE_JUMP:
        pl_mode07_update((Fighter *)fighter);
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
        pl_mode13_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_GET_UP:
        pl_mode14_update(fighter);
        break;
    case MOVE_CLASS_ITEM:
        pl_mode15_update((Fighter *)fighter);
        break;
    default:
        pl_end_action_choose_state((Fighter *)fighter);
        break;
    }
}

/* State 11, the power attacks: runs the step machine of the attack kind. Kinds 1 and 3 are the volleys on the
   ground and in the air, 2 and 4 the vanish, 5 and 7 the two power drives, 6 and 8 the chain dash. */
void pl_ayame_state11_update(FighterView *fighter)
{
    switch (fighter->attack_kind) {
    case POWER_ATTACK_GROUND_X:
        ayame_move1(fighter);
        break;
    case POWER_ATTACK_AIR_X:
        ayame_move3(fighter);
        break;
    case POWER_ATTACK_GROUND_Y:
    case POWER_ATTACK_AIR_Y:
        ayame_move2(fighter);
        break;
    case POWER_CHORD_GROUND_X:
        ayame_move5(fighter);
        break;
    case POWER_CHORD_AIR_X:
        ayame_move7(fighter);
        break;
    case POWER_CHORD_GROUND_Y:
    case POWER_CHORD_AIR_Y:
        ayame_move6(fighter);
        break;
    default:
        pl_end_action_choose_state((Fighter *)fighter);
        break;
    }
}

/* Ground volley: three pulses, and a second round when X is pressed while the gauge lasts. */
static void ayame_move1(FighterView *fighter)
{
    switch (fighter->step) {
    case 0:
        ayame_move1_step0(fighter);
        break;
    case 1:
        ayame_move1_step1(fighter);
        break;
    case 2:
        ayame_move1_step2(fighter);
        break;
    case 3:
        ayame_move1_step3(fighter);
        break;
    case 4:
        ayame_move1_step4(fighter);
        break;
    case 5:
        ayame_move1_step5(fighter);
        break;
    }
}

/* Turns to the opponent, pays 288 gauge and starts the first throw motion. */
static void ayame_move1_step0(FighterView *fighter)
{
    char id;

    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    pl_start_motion(fighter, MOT_BANK_ATTACK, 99);
    MOTION_FLAGS(fighter);
    fighter->step++;
    fighter->step2 = 0;
    fighter->timer = 0;
    USE_GAUGE(fighter, 288.0f);
    SPAWN_AURA(fighter);
}

/* First round: blade glint, then a pulse every 5 frames, each aimed again. After frame 30 X jumps to the second
   round. */
static void ayame_move1_step1(FighterView *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    fighter->timer++;
    if (fighter->motion_frame > 30 && fighter->power_gauge > 0) {
        if (pl_is_attack_button_pressed(fighter, BTN_X)) {
            fighter->step++;
            return;
        }
    }
    switch (fighter->step2) {
    case 0:
        if (fighter->timer >= 3) {
            fighter->step2++;
            fighter->timer = 0;
            fighter->f38e0 = 0;
            fx_spawn_ayame_blade_step(fighter, 11);
        }
        break;
    case 1:
        if (fighter->timer >= 10) {
            fighter->step2++;
            fighter->timer = 0;
            fighter->count_a = 0;
            fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
            fx_spawn_state11_pulse((GameObject *)fighter, fighter->count_a, 0);
        }
        break;
    case 2:
        if (fighter->timer >= 5) {
            fighter->timer = 0;
            fighter->count_a++;
            fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
            fx_spawn_state11_pulse((GameObject *)fighter, fighter->count_a, 0);
            if (fighter->count_a >= 2) {
                fighter->f38e0 = 1;
                fighter->step2++;
                fighter->timer = 0;
            }
        }
        break;
    default:
        if (fighter->key_flags) {
            pl_end_action_choose_state((Fighter *)fighter);
        }
        break;
    }
}

/* Pays again and restarts the motion for the second round. */
static void ayame_move1_step2(FighterView *fighter)
{
    char id;

    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    pl_start_motion(fighter, MOT_BANK_ATTACK, 99);
    MOTION_FLAGS(fighter);
    fighter->step++;
    fighter->step2 = 0;
    fighter->timer = 0;
    USE_GAUGE(fighter, 288.0f);
    SPAWN_AURA(fighter);
}

/* Second round: same timing, but no third round can follow. */
static void ayame_move1_step3(FighterView *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    fighter->timer++;
    switch (fighter->step2) {
    case 0:
        if (fighter->timer >= 3) {
            fighter->step2++;
            fighter->timer = 0;
            fighter->f38e0 = 0;
            fx_spawn_ayame_blade_step(fighter, 11);
        }
        break;
    case 1:
        if (fighter->timer >= 10) {
            fighter->step2++;
            fighter->timer = 0;
            fighter->count_a = 0;
            fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
            fx_spawn_state11_pulse((GameObject *)fighter, fighter->count_a, 0);
        }
        break;
    case 2:
        if (fighter->timer >= 5) {
            fighter->timer = 0;
            fighter->count_a++;
            fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
            fx_spawn_state11_pulse((GameObject *)fighter, fighter->count_a, 1);
            if (fighter->count_a >= 2) {
                fighter->f38e0 = 1;
                fighter->step2++;
                fighter->timer = 0;
            }
        }
        break;
    default:
        if (fighter->key_flags) {
            pl_end_action_choose_state((Fighter *)fighter);
        }
        break;
    }
}

static void ayame_move1_step4(FighterView *fighter)
{
}

static void ayame_move1_step5(FighterView *fighter)
{
}

/* Vanish: she spins, dissolves into petals and returns at the other height. */
static void ayame_move2(FighterView *fighter)
{
    switch (fighter->step) {
    case 0:
        ayame_move2_step0(fighter);
        break;
    case 1:
        ayame_move2_step1(fighter);
        break;
    case 2:
        ayame_move2_step2(fighter);
        break;
    case 3:
        ayame_move2_step3(fighter);
        break;
    case 4:
        ayame_move2_step4(fighter);
        break;
    case 5:
        ayame_move2_step5(fighter);
        break;
    }
}

static void ayame_move2_step0(FighterView *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 97);
    MOTION_FLAGS(fighter);
    fighter->step++;
    USE_GAUGE(fighter, 240.0f);
    fx_spawn_ayame_spin_burst(fighter);
}

/* Waits for the end of the start motion; acc.x keeps the heading for the spin. */
static void ayame_move2_step1(FighterView *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        fighter->step++;
        fighter->timer = 0;
        fighter->acc.x = (float)fighter->rot.y;
    }
}

/* Spins faster and faster for 10 frames, then hides the model and leaves six petals. */
static void ayame_move2_step2(FighterView *fighter)
{
    int i;

    fighter->rot.y = (int)fighter->acc.x + DEG(fighter->timer * fighter->timer) * 4;
    if (fighter->timer++ >= 10) {
        for (i = 0; i < 6; i++) {
            fx_spawn_ayame_move2_petal_spin(&fighter->pos, fighter->slot);
        }
        fighter->visible = 0;
        fighter->timer = 0;
        fighter->step++;
        fighter->vel = k_ayame_move2_step2_vel;
        fighter->acc = k_ayame_move2_step2_vel;
    }
}

/* Stays hidden for 15 frames, then changes the height: from the ground to 250 units up, from the air to the
   ground. */
static void ayame_move2_step3(FighterView *fighter)
{
    if (fighter->timer++ >= 15) {
        fighter->visible = 1;
        fighter->timer = 10;
        fighter->step++;
        if (fighter->ground_mode == GROUND_STAND) {
            fighter->pos.y += 250.0f;
            fighter->ground_mode = GROUND_AIR;
        } else {
            fighter->pos.y = fighter->ground_height + -1.0f;
            fighter->ground_mode = GROUND_STAND;
        }
    }
}

/* The same spin run backwards, back to the saved heading. */
static void ayame_move2_step4(FighterView *fighter)
{
    fighter->rot.y = (int)fighter->acc.x - DEG(fighter->timer * fighter->timer) * 4;
    if (--fighter->timer < 0) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

static void ayame_move2_step5(FighterView *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Air volley: the ground volley with its own motion; it clears the fall speed at the end. */
static void ayame_move3(FighterView *fighter)
{
    switch (fighter->step) {
    case 0:
        ayame_move3_step0(fighter);
        break;
    case 1:
        ayame_move3_step1(fighter);
        break;
    case 2:
        ayame_move3_step2(fighter);
        break;
    case 3:
        ayame_move3_step3(fighter);
        break;
    case 4:
        ayame_move3_step4(fighter);
        break;
    case 5:
        ayame_move3_step5(fighter);
        break;
    }
}

static void ayame_move3_step0(FighterView *fighter)
{
    char id;

    pl_start_motion(fighter, MOT_BANK_ATTACK, 101);
    MOTION_FLAGS(fighter);
    fighter->step++;
    fighter->step2 = 0;
    fighter->timer = 0;
    USE_GAUGE(fighter, 288.0f);
    SPAWN_AURA(fighter);
}

/* First round in the air; X after frame 30 asks for the second one. */
static void ayame_move3_step1(FighterView *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    fighter->timer++;
    if (fighter->motion_frame > 30 && fighter->power_gauge > 0) {
        if (pl_is_attack_button_pressed(fighter, BTN_X)) {
            fighter->step++;
            return;
        }
    }
    switch (fighter->step2) {
    case 0:
        if (fighter->timer >= 3) {
            fighter->step2++;
            fighter->timer = 0;
            fighter->f38e0 = 0;
            fx_spawn_ayame_blade_step(fighter, 15);
        }
        break;
    case 1:
        if (fighter->timer >= 14) {
            fighter->step2++;
            fighter->timer = 0;
            fighter->count_a = 0;
            fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
            fx_spawn_state11_pulse((GameObject *)fighter, fighter->count_a, 0);
        }
        break;
    case 2:
        if (fighter->timer >= 5) {
            fighter->timer = 0;
            fighter->count_a++;
            fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
            fx_spawn_state11_pulse((GameObject *)fighter, fighter->count_a, 0);
            if (fighter->count_a >= 2) {
                fighter->f38e0 = 1;
                fighter->step2++;
                fighter->timer = 0;
            }
        }
        break;
    default:
        if (fighter->key_flags) {
            fighter->vel.y = 0.0f;
            pl_end_action_choose_state((Fighter *)fighter);
        }
        break;
    }
}

static void ayame_move3_step2(FighterView *fighter)
{
    char id;

    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    pl_start_motion(fighter, MOT_BANK_ATTACK, 101);
    MOTION_FLAGS(fighter);
    fighter->step++;
    fighter->step2 = 0;
    fighter->timer = 0;
    USE_GAUGE(fighter, 288.0f);
    SPAWN_AURA(fighter);
}

/* Second round in the air, always the last. */
static void ayame_move3_step3(FighterView *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    fighter->timer++;
    switch (fighter->step2) {
    case 0:
        if (fighter->timer >= 3) {
            fighter->step2++;
            fighter->timer = 0;
            fighter->f38e0 = 0;
            fx_spawn_ayame_blade_step(fighter, 15);
        }
        break;
    case 1:
        if (fighter->timer >= 10) {
            fighter->step2++;
            fighter->timer = 0;
            fighter->count_a = 0;
            fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
            fx_spawn_state11_pulse((GameObject *)fighter, fighter->count_a, 0);
        }
        break;
    case 2:
        if (fighter->timer >= 5) {
            fighter->timer = 0;
            fighter->count_a++;
            fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
            fx_spawn_state11_pulse((GameObject *)fighter, fighter->count_a, 1);
            if (fighter->count_a >= 2) {
                fighter->f38e0 = 1;
                fighter->step2++;
                fighter->timer = 0;
            }
        }
        break;
    default:
        if (fighter->key_flags) {
            fighter->vel.y = 0.0f;
            pl_end_action_choose_state((Fighter *)fighter);
        }
        break;
    }
}

static void ayame_move3_step4(FighterView *fighter)
{
}

static void ayame_move3_step5(FighterView *fighter)
{
}

/* Power drive on the ground: freezes the game for its start, then strikes once. */
static void ayame_move5(FighterView *fighter)
{
    switch (fighter->step) {
    case 0:
        ayame_move5_step0(fighter);
        break;
    case 1:
        ayame_move5_step1(fighter);
        break;
    case 2:
        ayame_move5_step2(fighter);
        break;
    case 3:
        ayame_move5_step3(fighter);
        break;
    case 4:
        ayame_move5_step4(fighter);
        break;
    case 5:
        ayame_move5_step5(fighter);
        break;
    }
}

/* Turns to the opponent, starts the motion and the freeze. */
static void ayame_move5_step0(FighterView *fighter)
{
    char id;

    pl_start_motion(fighter, MOT_BANK_ATTACK, 103);
    MOTION_FLAGS(fighter);
    fighter->step++;
    fighter->timer = fighter->step2 = 0;
    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    SPAWN_AURA(fighter);
    pl_start_hit_freeze(fighter, 0);
}

/* Blade glint after 3 frames, the attack effect 28 frames later, over after 90. */
static void ayame_move5_step1(FighterView *fighter)
{
    fighter->timer++;
    switch (fighter->step2) {
    case 0:
        if (fighter->timer >= 3) {
            fighter->step2++;
            fighter->timer = 0;
            fighter->f38e0 = 0;
            fx_spawn_ayame_blade_step(fighter, 29);
        }
        break;
    case 1:
        if (fighter->timer == 28) {
            fx_spawn_22((GameObject *)fighter);
        }
        break;
    }
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->timer >= 90) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

static void ayame_move5_step2(FighterView *fighter)
{
}

static void ayame_move5_step3(FighterView *fighter)
{
}

static void ayame_move5_step4(FighterView *fighter)
{
}

static void ayame_move5_step5(FighterView *fighter)
{
}

/* Chain dash: runs at the opponent and grabs on contact. */
static void ayame_move6(FighterView *fighter)
{
    switch (fighter->step) {
    case 0:
        ayame_move6_step0(fighter);
        break;
    case 1:
        ayame_move6_step1(fighter);
        break;
    case 2:
        ayame_move6_step2(fighter);
        break;
    case 3:
        ayame_move6_step3(fighter);
        break;
    case 4:
        ayame_move6_step4(fighter);
        break;
    case 5:
        ayame_move6_step5(fighter);
        break;
    }
}

/* Turns to the opponent, sets the dash speed (30 per frame) and spawns the chain. */
static void ayame_move6_step0(FighterView *fighter)
{
    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    pl_start_motion(fighter, MOT_BANK_ATTACK, 105);
    MOTION_FLAGS(fighter);
    fighter->step++;
    fighter->timer = fighter->step2 = 0;
    fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 30.0f;
    fighter->vel.y = 0.0f;
    fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 30.0f;
    fighter->acc.x = fighter->vel.x / 30.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.z = fighter->vel.z / 30.0f;
    fighter->turn_frames = 4;
    fx_spawn_ayame_chain((GameObject *)fighter);
    pl_start_hit_freeze(fighter, 0);
}

/* Dashes for up to 20 frames. A hit goes on to the grab, unless the round is over or the opponent is the last
   boss. A low edge is climbed after 4 frames against it; a miss brakes to a stop. */
static void ayame_move6_step1(FighterView *fighter)
{
    fighter->timer++;
    switch (fighter->step2) {
    case 0:
        pl_step_motion((Fighter *)fighter);
        if (!game_should_end_effects() && fighter->opponent->chara != CHARA_VALGAS_BOSS &&
            fighter->hit_count && pl_get_hit_count_of_opponent(fighter)) {
            fighter->step++;
            return;
        }
        if (hit_probe_step_max((Fighter *)fighter, 60.0f, &fighter->move_speed) == 2) {
            if (--fighter->turn_frames == 0) {
                fighter->pos.y += fighter->move_speed;
                fighter->turn_frames = 4;
            }
        } else {
            fighter->turn_frames = 4;
        }
        if (fighter->timer >= 20) {
            fighter->step2++;
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_RUN_STOP);
            fighter->acc.x = -fighter->vel.x / 40.0f;
            fighter->acc.y = fighter->gravity;
            fighter->acc.z = -fighter->vel.z / 40.0f;
        }
        break;
    default:
        pl_apply_acceleration((Fighter *)fighter);
        if (pl_step_motion((Fighter *)fighter)) {
            pl_end_action_choose_state((Fighter *)fighter);
        }
        break;
    }
    pl_apply_velocity((Fighter *)fighter);
}

/* The dash hit: continues as throw 3 (state 28). */
static void ayame_move6_step2(FighterView *fighter)
{
    fighter->throw_kind = THROW_KIND_MOVE;
    pl_enter_state_27_28((Fighter *)fighter, 3);
}

static void ayame_move6_step3(FighterView *fighter)
{
}

static void ayame_move6_step4(FighterView *fighter)
{
}

static void ayame_move6_step5(FighterView *fighter)
{
}

/* Power drive in the air: like move 5 with its own motion and blade effect. */
static void ayame_move7(FighterView *fighter)
{
    switch (fighter->step) {
    case 0:
        ayame_move7_step0(fighter);
        break;
    case 1:
        ayame_move7_step1(fighter);
        break;
    case 2:
        ayame_move7_step2(fighter);
        break;
    case 3:
        ayame_move7_step3(fighter);
        break;
    case 4:
        ayame_move7_step4(fighter);
        break;
    case 5:
        ayame_move7_step5(fighter);
        break;
    }
}

static void ayame_move7_step0(FighterView *fighter)
{
    char id;

    pl_start_motion(fighter, MOT_BANK_ATTACK, 104);
    MOTION_FLAGS(fighter);
    fighter->step++;
    fighter->timer = fighter->step2 = 0;
    fighter->rot.y = pl_angle_to_opponent((Fighter *)fighter);
    SPAWN_AURA(fighter);
    pl_start_hit_freeze(fighter, 0);
}

/* Blade glint after 3 frames, the attack effect 27 frames later, over after 90. */
static void ayame_move7_step1(FighterView *fighter)
{
    fighter->timer++;
    switch (fighter->step2) {
    case 0:
        if (fighter->timer >= 3) {
            fighter->step2++;
            fighter->timer = 0;
            fighter->f38e0 = 0;
            fx_spawn_ayame_blade_step(fighter, 28);
        }
        break;
    case 1:
        if (fighter->timer == 27) {
            fx_spawn_22((GameObject *)fighter);
        }
        break;
    }
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->timer >= 90) {
        fighter->vel.y = 0.0f;
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

static void ayame_move7_step2(FighterView *fighter)
{
}

static void ayame_move7_step3(FighterView *fighter)
{
}

static void ayame_move7_step4(FighterView *fighter)
{
}

static void ayame_move7_step5(FighterView *fighter)
{
}

/* Result pose: starts one of four motions of bank 3 by step2 and holds it. */
void pl_ayame_state21_update(FighterView *fighter)
{
    switch (fighter->step) {
    case 0:
        switch (fighter->step2) {
        case 0:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A);
            break;
        case 1:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_B);
            break;
        case 2:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A_NEXT);
            break;
        case 3:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_B_NEXT);
            break;
        }
        MOTION_FLAGS(fighter);
        fighter->step++;
        break;
    case 1:
        pl_step_motion((Fighter *)fighter);
        break;
    }
}

/* Entrance: step2 chooses between the petals and the glint version. */
void pl_ayame_state22_phase0(FighterView *fighter)
{
    if (fighter->step2) {
        fx_spawn_ayame_state22_petals((GameObject *)fighter);
        pl_start_motion(fighter, MOT_BANK_SCENE, MOT_ENTRANCE_A);
    } else {
        fx_spawn_ayame_state22_glint((Fighter *)fighter);
        pl_start_motion(fighter, MOT_BANK_SCENE, MOT_ENTRANCE_B);
    }
    MOTION_FLAGS(fighter);
    fighter->step++;
}

/* Entrance: waits for the end of the motion. */
void pl_ayame_state22_phase1(FighterView *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Entrance (state 22). */
void pl_ayame_state22_update(FighterView *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_ayame_state22_phase0(fighter);
        break;
    case 1:
        pl_ayame_state22_phase1(fighter);
        break;
    }
}

/* Ayame character action (state 33): starts motion 7 of bank 3 */
void pl_ayame_state31_phase0(FighterView *fighter)
{
    pl_timer_arm_forever((Fighter *)fighter);
    pl_start_motion(fighter, MOT_BANK_SCENE, MOT_CHAR_ACTION);
    fx_spawn_ayame_atk_flash((Fighter *)fighter);
    MOTION_FLAGS(fighter);
    fighter->step2++;
}

/* Ayame character action (state 33): waits for the end of the motion */
void pl_ayame_state31_phase1(FighterView *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        fighter->step++;
    }
}

/* Character action (state 33): motion 7 of bank 3, once. */
void pl_ayame_state31_update(FighterView *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_ayame_state31_phase0(fighter);
        break;
    case 1:
        pl_ayame_state31_phase1(fighter);
        break;
    }
}

/* Reads the throw command. The tests go from the most special one down; 99 means no throw. */
int pl_ayame_get_state28_action(FighterView *fighter)
{
    if (pl_detect_special_input(fighter, &k_ayame_get_state28_action_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(fighter, &k_ayame_get_state28_action_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(fighter, &k_ayame_get_state28_action_commands[2])) {
        return 2;
    }
    return 99;
}

/* State 28, the thrower's side: runs the throw of special_index. 1 is shared by all fighters. */
void pl_ayame_special_move_dispatch(FighterView *fighter)
{
    switch (fighter->special_index) {
    case 0:
        ayame_throw1(fighter);
        break;
    case 1:
        pl_special_a_dispatch((Fighter *)fighter);
        break;
    case 2:
        ayame_throw2(fighter);
        break;
    case 3:
        ayame_throw3(fighter);
        break;
    }
}

/* Throw 0: four hits, then lets the opponent go. */
static void ayame_throw1(FighterView *fighter)
{
    switch (fighter->step) {
    case 0:
        ayame_throw1_step0(fighter);
        break;
    case 1:
        ayame_throw1_step1(fighter);
        break;
    }
}

/* Starts both motions and puts the opponent 150 units ahead. */
static void ayame_throw1_step0(FighterView *fighter)
{
    pl_start_motion(fighter, MOT_BANK_POWER, 1);
    MOTION_FLAGS(fighter);
    pl_start_motion_owner((Fighter *)fighter->opponent, MOT_BANK_POWER, 49);
    MOTION_FLAGS(fighter->opponent);
    if (!fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
    obj_place_linked_ahead((Fighter *)fighter, 0, 150.0f);
    fighter->opponent->step = 1;
    fighter->timer = 0;
    fighter->count_a = 0;
    fighter->count_b = 0;
    fighter->step++;
}

/* Plays both sides. Four small hits at the frames of a table, then record 48 throws the opponent off. */
static void ayame_throw1_step1(FighterView *fighter)
{
    Vec3 pos;
    FighterView *target;

    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->count_b == 0) {
        pl_step_motion_owner((Fighter *)fighter->opponent);
        pl_apply_motion_translation((Fighter *)fighter->opponent);
    }
    fighter->timer++;
    if (fighter->count_a < 4 && fighter->timer == k_ayame_throw1_hit_frames[fighter->count_a]) {
        fighter->count_a++;
        BONE_POS(RIVAL(fighter), 0, &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
        obj_set_owner_hit_record((Fighter *)fighter, 49);
        snd_play_side_se(1 - fighter->slot, 3);
    }
    if (fighter->timer == k_ayame_throw2_start_frame[0] && fighter->count_b == 0) {
        fighter->count_b = 1;
        obj_set_owner_hit_record((Fighter *)fighter, 48);
        obj_force_owner_state27((Fighter *)fighter, 48);
    }
    if (fighter->key_flags) {
        pl_end_action_choose_state((Fighter *)fighter);
        MOTION_FLAGS(fighter);
    }
}

/* Throw 2: juggles the opponent from the air and lands. */
static void ayame_throw2(FighterView *fighter)
{
    switch (fighter->step) {
    case 0:
        ayame_throw2_step0(fighter);
        break;
    case 1:
        ayame_throw2_step1(fighter);
        break;
    case 2:
        ayame_throw2_step2(fighter);
        break;
    case 3:
        ayame_throw2_step3(fighter);
        break;
    case 4:
        ayame_throw2_step4(fighter);
        break;
    }
}

/* Takes the place of the opponent and starts the kicks; the victim side starts its own steps. */
static void ayame_throw2_step0(FighterView *fighter)
{
    obj_place_linked_ahead((Fighter *)fighter, 0, 0.0f);
    fighter->opponent->pos.y = fighter->pos.y;
    pl_start_motion(fighter, MOT_BANK_POWER, 3);
    MOTION_FLAGS(fighter);
    if (!fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
    fighter->step++;
    fighter->timer = 0;
    fighter->count_a = 0;
    fighter->count_c = 0;
    fighter->opponent->step = 0;
    fighter->opponent->step2 = 2;
    fighter->opponent->step3 = 0;
    fighter->opponent->timer = 0;
    fighter->opponent->count_a = 0;
}

/* Six hits at the frames and joints of a table. The last one uses the final record and tells the victim to fall. */
static void ayame_throw2_step1(FighterView *fighter)
{
    Vec3 pos;
    FighterView *target;

    fighter->timer++;
    if (fighter->count_a < 6 && fighter->timer == k_ayame_throw2_hits[fighter->count_a].frame) {
        fighter->count_a++;
        BONE_POS(RIVAL(fighter), k_ayame_throw2_hits[fighter->count_a].bone, &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
        if (fighter->count_a != 0) {
            if (fighter->count_a == 6) {
                obj_set_owner_hit_record((Fighter *)fighter, 52);
                fighter->count_c = 1;
            } else {
                obj_set_owner_hit_record((Fighter *)fighter, 50);
            }
        }
        snd_play_side_se(1 - fighter->slot, 3);
    }
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->step++;
    }
}

/* Starts the fall after the last kick. */
static void ayame_throw2_step2(FighterView *fighter)
{
    fighter->step++;
    pl_start_motion(fighter, MOT_BANK_POWER, 4);
    MOTION_FLAGS(fighter);
    fighter->vel = k_ayame_move2_step2_vel;
    fighter->vel.y = -7.0f;
    fighter->acc = k_ayame_move2_step2_vel;
    fighter->acc.y = -1.0f;
}

/* Falls until the ground is reached. */
static void ayame_throw2_step3(FighterView *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (pl_landed((Fighter *)fighter, 0.0f)) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 146);
        MOTION_FLAGS(fighter);
        return;
    }
    fighter->vel.y += fighter->acc.y;
    fighter->pos.y += fighter->vel.y;
}

/* Landing motion. */
static void ayame_throw2_step4(FighterView *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Throw 3, after the chain dash: nine hits with their own camera cuts. */
static void ayame_throw3(FighterView *fighter)
{
    switch (fighter->step) {
    case 0:
        ayame_throw3_step0(fighter);
        break;
    case 1:
        ayame_throw3_step1(fighter);
        break;
    }
}

/* Puts the opponent 142 units ahead and starts the long motion. */
static void ayame_throw3_step0(FighterView *fighter)
{
    obj_place_linked_ahead((Fighter *)fighter, 0, 142.0f);
    fighter->opponent->pos.y = fighter->pos.y;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 112);
    MOTION_FLAGS(fighter);
    if (!fighter->opponent->power_form) {
        fighter->opponent->effect_flag_a = 1;
    }
    fighter->step++;
    fighter->opponent->step = 0;
    fighter->opponent->step2 = 3;
    fighter->opponent->step3 = 0;
    fighter->timer = 0;
    fighter->count_a = 0;
    fighter->count_b = 0;
    fighter->count_c = 0;
}

/* One timeline of 200 odd frames, driven by three tables: hits (frame, joint, record), camera shots of the stage,
   and blade trails with a flash one frame before each. Ends with sparks and hands the camera back. */
static void ayame_throw3_step1(FighterView *fighter)
{
    Vec3 pos;
    FighterView *target;
    int *k;
    char id;

    if (fighter->count_a < 9 && fighter->timer == k_ayame_throw3_hits[fighter->count_a].frame) {
        BONE_POS(RIVAL(fighter), k_ayame_throw3_hits[fighter->count_a].bone, &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 3);
        if (fighter->count_a < 6) {
            snd_play_side_se(1 - fighter->slot, 3);
        } else {
            snd_play_side_se(1 - fighter->slot, 20);
        }
        obj_set_owner_hit_record((Fighter *)fighter, k_ayame_throw3_hits[fighter->count_a].hit);
        fighter->count_a++;
    }
    if (fighter->count_b < 6 && fighter->timer == k_ayame_throw3_cam_frames[fighter->count_b]) {
        cam_request_mode_03(k_ayame_throw3_cam_shots_by_stage[g_stage_id][fighter->count_b],
                            fighter->slot);
        fighter->count_b++;
    }
    if (fighter->count_c < 7) {
        if (fighter->count_c > 0) {
            if (fighter->timer == k_ayame_throw3_trail_cues[fighter->count_c][0] - 1) {
                BONE_POS(&g_players[fighter->slot], 0, &pos);
                fx_spawn_ayame_throw3_flash((GameObject *)fighter, &pos);
            }
        }
    }
    if (fighter->count_c < 9 && fighter->timer == k_ayame_throw3_trail_cues[fighter->count_c][0]) {
        g_ayame_throw3_trail_to.y = k_ayame_throw3_trail_heights[fighter->count_c];
        fx_spawn_on_player_model_part(
            id, 0, k[1], &g_spr_bank_player_fx[id = fighter->slot], 22,
            (signed char)(k = k_ayame_throw3_trail_cues[fighter->count_c])[2], 82,
            &k_ayame_throw3_trail_from, &g_ayame_throw3_trail_to);
        fighter->count_c++;
    }
    if (fighter->timer == 196) {
        BONE_POS(&g_players[fighter->slot], 8, &pos);
        fx_spawn_ayame_throw3_spin_pair(&pos, fighter->slot);
    }
    if (fighter->timer == 195) {
        fx_spawn_ayame_throw3_sparks_default(&fighter->pos, &fighter->rot, fighter->slot);
    }
    if (fighter->timer == 205) {
        fx_spawn_ayame_throw3_sparks_default(&fighter->pos, &fighter->rot, fighter->slot);
    }
    fighter->timer++;
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->key_flags) {
        fighter->vel = k_ayame_move2_step2_vel;
        fighter->acc = k_ayame_move2_step2_vel;
        pl_end_action_choose_state((Fighter *)fighter);
        MOTION_FLAGS(fighter);
        cam_force_mode(0, fighter->slot, 64);
    }
}

/* State 29, the thrown fighter's side of Ayame's throws. */
void pl_ayame_victim_dispatch(FighterView *fighter)
{
    switch (fighter->step2) {
    case 0:
    case 1:
    case 2:
        ayame_victim2(fighter);
        break;
    case 3:
        ayame_victim3(fighter);
        break;
    }
}

/* Victim of throw 2: held up by the hits, falls from frame 103 on and is thrown off where it lands. */
static void ayame_victim2(FighterView *fighter)
{
    if (++fighter->timer > 102) {
        fighter->vel.y += fighter->acc.y;
        fighter->pos.y += fighter->vel.y;
    }
    if (fighter->opponent->count_c && pl_landed((Fighter *)fighter, 0.0f)) {
        obj_force_owner_state27((Fighter *)fighter->opponent, 50);
        return;
    }
    switch (fighter->step3) {
    case 0:
        pl_start_motion_owner((Fighter *)fighter, MOT_BANK_POWER, 55);
        MOTION_FLAGS(fighter);
        fighter->vel.y = -15.0f;
        fighter->acc.y = -2.0f;
        fighter->step3++;
        break;
    case 1:
        pl_step_motion_owner((Fighter *)fighter);
        pl_apply_motion_translation((Fighter *)fighter);
        if (fighter->key_flags) {
            fighter->step3++;
        }
        break;
    case 2:
        pl_start_motion_owner((Fighter *)fighter, MOT_BANK_POWER, 56);
        fighter->step3++;
        break;
    case 3:
        pl_step_motion_owner((Fighter *)fighter);
        break;
    }
}

/* Victim of throw 3: follows the long motion, then drops to the ground at 20 units per frame. */
static void ayame_victim3(FighterView *fighter)
{
    switch (fighter->step3) {
    case 0:
        pl_start_motion_owner((Fighter *)fighter, MOT_BANK_ATTACK, 113);
        MOTION_FLAGS(fighter);
        fighter->step3++;
        break;
    case 1:
        pl_step_motion_owner((Fighter *)fighter);
        pl_apply_motion_translation((Fighter *)fighter);
        if (fighter->key_flags) {
            fighter->step3++;
            fighter->vel = k_ayame_move2_step2_vel;
            fighter->acc = k_ayame_move2_step2_vel;
            fighter->vel.y = -20.0f;
        }
        break;
    case 2:
        pl_apply_velocity((Fighter *)fighter);
        if (pl_landed((Fighter *)fighter, 0.0f)) {
            obj_force_owner_state27((Fighter *)fighter->opponent, 124);
        }
        break;
    default:
        pl_step_motion((Fighter *)fighter);
        pl_apply_motion_translation((Fighter *)fighter);
        if (fighter->key_flags) {
            pl_end_action_choose_state((Fighter *)fighter);
        }
        break;
    }
}
