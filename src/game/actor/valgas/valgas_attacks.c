/* @unit 0c088290-0c089de8 @fill 00 -macsave=1 -extra=a=400 */
/* Valgas: the power attacks (typeN is attack_kind N), result pose, entrance, character action, the change into the
   final boss, and the first throws. */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern signed char pl_step_motion(Fighter *);
extern void pl_step_motion_owner(Fighter *);
extern void pl_start_motion(Fighter *, char, char);
extern void pl_start_motion_owner(Fighter *, int, int);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_apply_motion_translation(Fighter *);
extern void pl_end_action_choose_state(Fighter *);
extern signed char pl_landed(Fighter *, float);
extern int pl_angle_to_opponent(Fighter *);
extern void pl_turn_to_opponent(Fighter *, int);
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
extern void fx_spawn_valgas_debris(GameObject *, short);
extern void fx_spawn_valgas_ground_flash(Fighter *, int);
extern void fx_spawn_valgas_impact_ring(Fighter *, int);
extern void fx_spawn_valgas_spark_sequence(GameObject *, unsigned char);
extern void fx_spawn_trail_chain(GameObject *, unsigned char);
extern void pl_start_hit_freeze(void *, int);
extern int game_is_battle_active(void);
extern void pl_valgas_steer_by_stick(Fighter *);
extern void fx_thrown_object_create(GameObject *, unsigned char);
extern void fx_burst_create(GameObject *, unsigned char);
extern float _builtin_fabsf(float);
extern void fx_homing_shell_create(GameObject *, unsigned char);
extern void fx_spawn_valgas_muzzle_flash(Fighter *, int);
extern void fx_spawn_35(GameObject *, unsigned char);
extern void fx_spawn_eight_point_effect(int, Vec3 *);
extern void pl_set_hand_face_by_char(Fighter *, char *);
typedef struct {
    char p0[0x18];
    float f18;
    char p1c[76 - 0x1C];
} CharSubParam;
typedef struct {
    short timer;
    signed char flag;
} Work;
extern ResModel g_spr_bank_player_fx[4];
extern CharSubParam g_pl_char_param_tbl[][2];
extern void fx_spawn_on_player_model_part(char, int, int, ResModel *, int, int, int, Vec3 *,
                                          Vec3 *);
typedef struct {
    char b[20];
} Cmd20;
extern Cmd20 k_valgas_get_state28_action_commands[];
extern void pl_timer_arm_forever(Fighter *);
extern void pl_reset_model_parts(Fighter *);
extern char pl_detect_special_input(void *, void *);
extern void fx_spawn_double_ring(int, Vec3 *);
extern void fx_spawn_valgas_sp(GameObject *);
extern void fx_spawn_valgas_shrinkring(Fighter *);
extern void snd_play_floor_impact_se(char, int);
extern void snd_play_boss_event_se(int);
void pl_valgas_attack_type6_phase0(Fighter *pl);
void pl_valgas_attack_type6_phase1(Fighter *pl);
void pl_valgas_attack_type6_phase2(Fighter *pl);
void pl_valgas_attack_type6_phase3(Fighter *pl);
void pl_valgas_attack_type7_phase0(Fighter *pl);
void pl_valgas_attack_type7_phase1(Fighter *pl);
void pl_valgas_attack_type7_phase2(Fighter *pl);
void pl_valgas_attack_type7_phase3(Fighter *pl);
void pl_valgas_attack_type7_phase4(Fighter *pl);
void pl_valgas_attack_type8_phase0(Fighter *pl);
void pl_valgas_attack_type8_phase1(Fighter *pl);
void pl_valgas_attack_type8_phase2(Fighter *pl);
void pl_valgas_attack_type8_phase3(Fighter *pl);
void pl_valgas_attack_type1(Fighter *pl);
void pl_valgas_attack_type2(Fighter *pl);
void pl_valgas_attack_type3(Fighter *pl);
void pl_valgas_attack_type4(Fighter *pl);
void pl_valgas_attack_type5(Fighter *pl);
void pl_valgas_attack_type6(Fighter *pl);
void pl_valgas_attack_type7(Fighter *pl);
void pl_valgas_attack_type8(Fighter *pl);
void pl_valgas_attack_type1_phase0(Fighter *pl);
void pl_valgas_attack_type1_phase1(Fighter *pl);
void pl_valgas_attack_type1_phase2(Fighter *pl);
void pl_valgas_attack_type1_phase3(Fighter *pl);
void pl_valgas_attack_type1_phase4(Fighter *pl);
static void pl_valgas_attack_type2_phase0(Fighter *pl);
static void pl_valgas_attack_type2_phase1(Fighter *pl);
static void pl_valgas_attack_type2_phase2(Fighter *pl);
static void pl_valgas_attack_type2_phase3(Fighter *pl);
static void pl_valgas_attack_type2_phase4(Fighter *pl);
static void pl_valgas_attack_type2_phase5(Fighter *pl);
static void pl_valgas_attack_type2_phase6(Fighter *pl);
static void pl_valgas_attack_type2_phase7(Fighter *pl);
static void pl_valgas_attack_type2_phase8(Fighter *pl);
static void pl_valgas_attack_type3_phase0(Fighter *pl);
static void pl_valgas_attack_type3_phase1(Fighter *pl);
static void pl_valgas_attack_type3_phase2(Fighter *pl);
static void pl_valgas_attack_type3_phase3(Fighter *pl);
static void pl_valgas_attack_type3_phase4(Fighter *pl);
static void pl_valgas_attack_type4_phase0(Fighter *pl);
static void pl_valgas_attack_type4_phase1(Fighter *pl);
static void pl_valgas_attack_type4_phase2(Fighter *pl);
void pl_valgas_attack_type5_phase0(Fighter *pl);
void pl_valgas_attack_type5_phase1(Fighter *pl);
void pl_valgas_attack_type5_phase2(Fighter *pl);
void pl_valgas_attack_type5_phase3(Fighter *pl);
void pl_valgas_attack_type5_phase4(Fighter *pl);

/* Runs the step machine of the attack kind. 1 and 3 are the beam on the ground and in the air, 2 the row of homing
   shells, 4 the three shells in the air, 5 and 7 the big beam that can be steered, 6 and 8 the barrage. */
void pl_valgas_attack_dispatch(Fighter *fighter)
{
    switch (fighter->attack_kind) {
    case POWER_ATTACK_GROUND_X:
        pl_valgas_attack_type1(fighter);
        break;
    case POWER_ATTACK_GROUND_Y:
        pl_valgas_attack_type2(fighter);
        break;
    case POWER_ATTACK_AIR_X:
        pl_valgas_attack_type3(fighter);
        break;
    case POWER_ATTACK_AIR_Y:
        pl_valgas_attack_type4(fighter);
        break;
    case POWER_CHORD_GROUND_X:
        pl_valgas_attack_type5(fighter);
        break;
    case POWER_CHORD_GROUND_Y:
        pl_valgas_attack_type6(fighter);
        break;
    case POWER_CHORD_AIR_X:
        pl_valgas_attack_type7(fighter);
        break;
    case POWER_CHORD_AIR_Y:
        pl_valgas_attack_type8(fighter);
        break;
    }
}

/* Power attack 1, the beam from the ground: phase dispatcher. */
void pl_valgas_attack_type1(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_valgas_attack_type1_phase0(fighter);
        break;
    case 1:
        pl_valgas_attack_type1_phase1(fighter);
        break;
    case 2:
        pl_valgas_attack_type1_phase2(fighter);
        break;
    case 3:
        pl_valgas_attack_type1_phase3(fighter);
        break;
    case 4:
        pl_valgas_attack_type1_phase4(fighter);
        break;
    }
}

/* Valgas power attack 1, phase 0: spends gauge and starts */
void pl_valgas_attack_type1_phase0(Fighter *fighter)
{
    if ((fighter->power_gauge -= 240.0f) < 0)
        fighter->power_gauge = 0;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->step2++;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 96);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 18;
    fighter->count_b = 0;
    fighter->count_a = 0;
    fx_spawn_valgas_ground_flash(fighter, 0);
    fx_spawn_valgas_impact_ring(fighter, 0);
}

/* Valgas power attack 1, phase 1: waits, then spawns the trail chain */
void pl_valgas_attack_type1_phase1(Fighter *fighter)
{
    if (--fighter->timer == 0) {
        fighter->step2++;
        fx_spawn_trail_chain((GameObject *)fighter, 0);
        fighter->timer = 47;
        fighter->count_a = 0;
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        fighter->step2++;
}

/* Valgas power attack 1, phase 2: chain active */
void pl_valgas_attack_type1_phase2(Fighter *fighter)
{
    if (--fighter->timer == 0) {
        fighter->step2++;
        fighter->count_a = 1;
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        fighter->step2++;
}

/* Valgas power attack 1, phase 3: waits for the end of the motion */
void pl_valgas_attack_type1_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        fighter->step2++;
}

/* Valgas power attack 1, phase 4: ends the action */
void pl_valgas_attack_type1_phase4(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state(fighter);
}

/* Power attack 2, the homing shells: phase dispatcher. */
void pl_valgas_attack_type2(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_valgas_attack_type2_phase0(fighter);
        break;
    case 1:
        pl_valgas_attack_type2_phase1(fighter);
        break;
    case 2:
        pl_valgas_attack_type2_phase2(fighter);
        break;
    case 3:
        pl_valgas_attack_type2_phase3(fighter);
        break;
    case 4:
        pl_valgas_attack_type2_phase4(fighter);
        break;
    case 5:
        pl_valgas_attack_type2_phase5(fighter);
        break;
    case 6:
        pl_valgas_attack_type2_phase6(fighter);
        break;
    case 7:
        pl_valgas_attack_type2_phase7(fighter);
        break;
    case 8:
        pl_valgas_attack_type2_phase8(fighter);
        break;
    }
}

/* Spends 240 gauge and turns to the opponent. The work area holds the window for the next button press (see
   valgas_frame_hook.c). */
static void pl_valgas_attack_type2_phase0(Fighter *fighter)
{
    if ((fighter->power_gauge -= 240.0f) < 0)
        fighter->power_gauge = 0;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->step2++;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 98);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 8;
    fighter->count_a = 19;
    fighter->count_c = 0;
    {
        Work *work = (Work *)fighter->work;
        work->flag = 0;
        work->timer = 0;
    }
}

/* After 8 frames he slides forward. count_b is the number of frames until the slide has died down. */
static void pl_valgas_attack_type2_phase1(Fighter *fighter)
{
    if (--fighter->timer == 0) {
        fighter->step2++;
        fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 10.0f;
        fighter->acc.x = -(math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 0.39999998f);
        fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 10.0f;
        fighter->acc.z = -(math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 0.39999998f);
        fighter->timer = 10;
        fighter->count_b = _builtin_fabsf(10.0f) / _builtin_fabsf(-0.39999998f);
    }
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_motion_translation(fighter);
}

/* Lifts off for the first shell. */
static void pl_valgas_attack_type2_phase2(Fighter *fighter)
{
    if (--fighter->timer == 0) {
        fighter->step2++;
        fighter->ground_mode = GROUND_AIR;
        fighter->vel.y = 10.0f;
        fighter->acc.y = -1.0f;
        fx_spawn_valgas_muzzle_flash(fighter, 0);
    }
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        fighter->step2++;
}

/* First shell in frame 20. From frame 19 a press within 14 frames asks for the second one; without it the attack
   ends with this motion. */
static void pl_valgas_attack_type2_phase3(Fighter *fighter)
{
    Work *work = (Work *)fighter->work;

    if (fighter->motion_frame == 20) {
        fx_homing_shell_create((GameObject *)fighter, fighter->count_c);
        snd_play_char_voice(fighter, 50);
        fighter->count_c++;
    }
    if (fighter->motion_frame == 19 && !work->timer)
        work->timer = 14;
    if (fighter->count_b) {
        if (--fighter->count_b == 0) {
            fighter->acc.x = fighter->acc.z = fighter->vel.x = fighter->vel.z = 0.0f;
        }
    }
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (work->flag) {
        work->timer = work->flag = 0;
        fighter->step2 = 4;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 99);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 10.0f;
        fighter->acc.x = -(math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 0.39999998f);
        fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 10.0f;
        fighter->acc.z = -(math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 0.39999998f);
        fighter->count_b = _builtin_fabsf(10.0f) / _builtin_fabsf(-0.39999998f);
        fighter->vel.y = 10.0f;
        fighter->acc.y = -1.0f;
        fx_spawn_valgas_muzzle_flash(fighter, 0);
        return;
    }
    if (fighter->vel.y < 0.0f) {
        if (pl_landed(fighter, 0.0f))
            fighter->step2 = 6;
    }
}

/* Second shell in frame 7. A press within 12 frames from frame 5 on asks for the last part. */
static void pl_valgas_attack_type2_phase4(Fighter *fighter)
{
    Work *work = (Work *)fighter->work;

    if (fighter->motion_frame == 7) {
        fx_homing_shell_create((GameObject *)fighter, fighter->count_c);
        snd_play_char_voice(fighter, 50);
        fighter->count_c++;
    }
    if (fighter->motion_frame == 5 && !work->timer)
        work->timer = 12;
    if (fighter->count_b) {
        if (--fighter->count_b == 0) {
            fighter->acc.x = fighter->acc.z = fighter->vel.x = fighter->vel.z = 0.0f;
        }
    }
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->motion_frame == 17 && work->flag) {
        work->flag = 0;
        work->timer = 0;
        fighter->step2 = 5;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 100);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 10.0f;
        fighter->acc.x = -(math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 0.39999998f);
        fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 10.0f;
        fighter->acc.z = -(math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 0.39999998f);
        fighter->count_b = _builtin_fabsf(10.0f) / _builtin_fabsf(-0.39999998f);
        fighter->vel.y = 10.0f;
        fighter->acc.y = -1.0f;
        return;
    }
    if (fighter->vel.y < 0.0f) {
        if (pl_landed(fighter, 0.0f))
            fighter->step2 = 6;
    }
}

/* Last part: six shells between frames 7 and 14. */
static void pl_valgas_attack_type2_phase5(Fighter *fighter)
{
    char id;

    if (fighter->count_b) {
        if (--fighter->count_b == 0) {
            fighter->acc.x = fighter->acc.z = fighter->vel.x = fighter->vel.z = 0.0f;
        }
    }
    if (fighter->motion_frame == 7) {
        fx_spawn_on_player_model_part(id, 0, 14, &g_spr_bank_player_fx[id = fighter->slot], 2, 30,
                                      114, &k_valgas_trail_from, &k_valgas_trail_to);
    }
    switch (fighter->motion_frame) {
    case 7:
        snd_play_char_voice(fighter, 50);
    case 8:
    case 9:
    case 11:
    case 12:
    case 14:
        fx_homing_shell_create((GameObject *)fighter, fighter->count_c);
        fighter->count_c++;
    }
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->vel.y < 0.0f) {
        if (pl_landed(fighter, 0.0f))
            fighter->step2 = 6;
    }
}

/* Lands. */
static void pl_valgas_attack_type2_phase6(Fighter *fighter)
{
    fighter->step2++;
    pl_start_motion(fighter, MOT_BANK_BASIC, MOT_LAND);
    pl_set_hand_face_by_char(fighter, k_valgas_attacks_hand_faces);
    fx_spawn_eight_point_effect(fighter->slot, &fighter->pos);
}

/* Waits for the end of the landing motion. */
static void pl_valgas_attack_type2_phase7(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->key_flags)
        fighter->step2++;
}

/* Ends the attack. */
static void pl_valgas_attack_type2_phase8(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state(fighter);
}

/* Power attack 3, the beam from the air: phase dispatcher. */
void pl_valgas_attack_type3(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_valgas_attack_type3_phase0(fighter);
        break;
    case 1:
        pl_valgas_attack_type3_phase1(fighter);
        break;
    case 2:
        pl_valgas_attack_type3_phase2(fighter);
        break;
    case 3:
        pl_valgas_attack_type3_phase3(fighter);
        break;
    case 4:
        pl_valgas_attack_type3_phase4(fighter);
        break;
    }
}

/* Less than 100 units above the ground it becomes attack 1. Otherwise stops in the air, spends 240 gauge and turns
   to the opponent. */
static void pl_valgas_attack_type3_phase0(Fighter *fighter)
{
    if (!(fighter->pos.y + -100.0f > fighter->ground_height)) {
        fighter->attack_kind = 1;
        fighter->power_attack_cmd = 1;
        fighter->pos.y = fighter->ground_height + -1.0f;
        pl_valgas_attack_type1_phase0(fighter);
        return;
    }
    if ((fighter->power_gauge -= 240.0f) < 0)
        fighter->power_gauge = 0;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->step2++;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 97);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 16;
    fighter->count_b = 1;
    if (fighter->held & BTN_DIRS)
        fighter->count_b++;
    fighter->count_a = 0;
    fx_spawn_valgas_ground_flash(fighter, fighter->count_b);
    fx_spawn_valgas_impact_ring(fighter, fighter->count_b);
}

/* Fires the beam. */
static void pl_valgas_attack_type3_phase1(Fighter *fighter)
{
    if (--fighter->timer == 0) {
        fighter->step2++;
        fx_spawn_trail_chain((GameObject *)fighter, fighter->count_b);
        fighter->timer = 40;
        fighter->count_a = 0;
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
}

/* Holds the beam for 40 frames. count_a = 1 tells it to stop. */
static void pl_valgas_attack_type3_phase2(Fighter *fighter)
{
    if (--fighter->timer == 0) {
        fighter->step2++;
        fighter->count_a = 1;
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
}

/* Waits for the end of the motion. */
static void pl_valgas_attack_type3_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        fighter->step2++;
}

/* Ends the attack. */
static void pl_valgas_attack_type3_phase4(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state(fighter);
}

/* Power attack 4, three shells from the air: phase dispatcher. */
void pl_valgas_attack_type4(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_valgas_attack_type4_phase0(fighter);
        break;
    case 1:
        pl_valgas_attack_type4_phase1(fighter);
        break;
    case 2:
        pl_valgas_attack_type4_phase2(fighter);
        break;
    }
}

/* Spends 240 gauge, turns to the opponent and slows the jump down until he almost floats. */
static void pl_valgas_attack_type4_phase0(Fighter *fighter)
{
    if ((fighter->power_gauge -= 240.0f) < 0)
        fighter->power_gauge = 0;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->step2++;
    fighter->vel.x = fighter->vel.x / 16.0f;
    fighter->vel.z = fighter->vel.z / 16.0f;
    fighter->vel.y = fighter->vel.y / 8.0f;
    fighter->acc.y = fighter->acc.y / 64.0f;
    fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 101);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->count_a = 0;
}

/* One shell each in frames 23, 25 and 27. */
static void pl_valgas_attack_type4_phase1(Fighter *fighter)
{
    char id;

    fighter->timer++;
    if (fighter->timer == 9) {
    }
    if (fighter->motion_frame == 11) {
        fx_spawn_on_player_model_part(id, 0, 14, &g_spr_bank_player_fx[id = fighter->slot], 2, 26,
                                      82, &k_valgas_trail_from, &k_valgas_trail_to);
    }
    if (fighter->timer == 23)
        snd_play_char_voice(fighter, 50);
    if (fighter->timer == 23 || fighter->timer == 25 || fighter->timer == 27) {
        fx_spawn_35((GameObject *)fighter, *(char *)&fighter->count_a);
        ++*(char *)&fighter->count_a;
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->key_flags || fighter->ground_contact > 0.0f)
        fighter->step2++;
}

/* Ends the attack and gives back the normal gravity. */
static void pl_valgas_attack_type4_phase2(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state(fighter);
    fighter->acc.y = g_pl_char_param_tbl[fighter->chara][fighter->power_form].f18;
}

/* Power attack 5, the big beam from the ground: phase dispatcher. */
void pl_valgas_attack_type5(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_valgas_attack_type5_phase0(fighter);
        break;
    case 1:
        pl_valgas_attack_type5_phase1(fighter);
        break;
    case 2:
        pl_valgas_attack_type5_phase2(fighter);
        break;
    case 3:
        pl_valgas_attack_type5_phase3(fighter);
        break;
    case 4:
        pl_valgas_attack_type5_phase4(fighter);
        break;
    }
}

/* Valgas power attack 5, phase 0: starts the charge */
void pl_valgas_attack_type5_phase0(Fighter *fighter)
{
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->step2++;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 102);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 37;
    fx_spawn_valgas_debris((GameObject *)fighter, 57);
    fighter->count_a = 0;
    fx_spawn_valgas_ground_flash(fighter, 3);
    fx_spawn_valgas_impact_ring(fighter, 3);
    snd_play_char_voice(fighter, 52);
}

/* Valgas power attack 5, phase 1: charge, then spawns the beam chain */
void pl_valgas_attack_type5_phase1(Fighter *fighter)
{
    if (fighter->motion_frame == 31)
        pl_start_hit_freeze(fighter, 0);
    if (--fighter->timer == 0) {
        fx_spawn_trail_chain((GameObject *)fighter, 3);
        fx_spawn_valgas_spark_sequence((GameObject *)fighter, 3);
        fighter->step2++;
        fighter->timer = 60;
        fighter->count_a = 0;
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
}

/* Valgas power attack 5, phase 2: beam steered by the stick */
void pl_valgas_attack_type5_phase2(Fighter *fighter)
{
    if (fighter->motion_frame == 39) {
        fighter->effect_flag_b = 1;
        fighter->effect_flag_c = 1;
    }
    if (--fighter->timer == 0 || !game_is_battle_active()) {
        fighter->step2++;
        fighter->count_a = 1;
        fighter->count_b = 16;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 103);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_b = 0;
        fighter->effect_flag_c = 0;
    }
    pl_valgas_steer_by_stick(fighter);
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
}

/* Valgas power attack 5, phase 3: end wait */
void pl_valgas_attack_type5_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->count_b == 0)
        fighter->step2++;
}

/* Valgas power attack 5, phase 4: ends the action */
void pl_valgas_attack_type5_phase4(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state(fighter);
}

/* Power attack 6, the barrage from the ground: phase dispatcher. */
void pl_valgas_attack_type6(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_valgas_attack_type6_phase0(fighter);
        break;
    case 1:
        pl_valgas_attack_type6_phase1(fighter);
        break;
    case 2:
        pl_valgas_attack_type6_phase2(fighter);
        break;
    case 3:
        pl_valgas_attack_type6_phase3(fighter);
        break;
    }
}

/* Turns to the opponent and sets the counters of the barrage. */
void pl_valgas_attack_type6_phase0(Fighter *fighter)
{
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->step2++;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 106);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 29;
    fighter->count_a = 34;
    fighter->count_b = 39;
    fighter->count_c = 120;
}

/* Both fighters freeze in frame 18. From frame 29 a shot leaves every 2 frames, with a burst every 4. It lasts 120
   frames or until the round is decided. */
void pl_valgas_attack_type6_phase1(Fighter *fighter)
{
    if (fighter->motion_frame == 18)
        pl_start_hit_freeze(fighter, 0);
    if (fighter->motion_frame == 24) {
        fighter->effect_flag_b = 1;
        fighter->effect_flag_c = 1;
    }
    if (--fighter->timer == 0) {
        fighter->timer = 2;
        fx_thrown_object_create((GameObject *)fighter, 0);
    }
    if (--fighter->count_b == 0) {
        fighter->count_b = 4;
        fx_burst_create((GameObject *)fighter, 0);
    }
    if (--fighter->count_a == 0)
        snd_play_char_voice(fighter, 51);
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->count_c == 0 || !game_is_battle_active()) {
        fighter->step2++;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 108);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_b = 0;
        fighter->effect_flag_c = 0;
    }
}

/* Waits for the end of the motion. */
void pl_valgas_attack_type6_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        fighter->step2++;
}

/* Ends the attack. */
void pl_valgas_attack_type6_phase3(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state(fighter);
}

/* Power attack 7, the big beam from the air: phase dispatcher. */
void pl_valgas_attack_type7(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_valgas_attack_type7_phase0(fighter);
        break;
    case 1:
        pl_valgas_attack_type7_phase1(fighter);
        break;
    case 2:
        pl_valgas_attack_type7_phase2(fighter);
        break;
    case 3:
        pl_valgas_attack_type7_phase3(fighter);
        break;
    case 4:
        pl_valgas_attack_type7_phase4(fighter);
        break;
    }
}

/* Less than 100 units above the ground it becomes attack 5. Otherwise stops in the air and turns to the opponent. */
void pl_valgas_attack_type7_phase0(Fighter *fighter)
{
    if (!(fighter->pos.y + -100.0f > fighter->ground_height)) {
        fighter->attack_kind = 5;
        fighter->power_attack_cmd = 5;
        fighter->pos.y = fighter->ground_height + -1.0f;
        pl_valgas_attack_type5_phase0(fighter);
        return;
    }
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->step2++;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 104);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 21;
    fighter->count_a = 0;
    fx_spawn_valgas_debris((GameObject *)fighter, 41);
    fighter->count_b = 4;
    if (fighter->held & BTN_DIRS)
        fighter->count_b++;
    fx_spawn_valgas_ground_flash(fighter, fighter->count_b);
    fx_spawn_valgas_impact_ring(fighter, fighter->count_b);
    snd_play_char_voice(fighter, 52);
}

/* Both fighters freeze, then the beam starts with sparks around it. */
void pl_valgas_attack_type7_phase1(Fighter *fighter)
{
    if (fighter->motion_frame == 10)
        pl_start_hit_freeze(fighter, 0);
    if (--fighter->timer == 0) {
        fighter->step2++;
        fx_spawn_trail_chain((GameObject *)fighter, fighter->count_b);
        fx_spawn_valgas_spark_sequence((GameObject *)fighter, fighter->count_b);
        fighter->timer = 49;
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
}

/* The beam burns for 49 frames and the stick turns it. count_a = 1 tells it to stop. */
void pl_valgas_attack_type7_phase2(Fighter *fighter)
{
    if (fighter->motion_frame == 21) {
        fighter->effect_flag_b = 1;
        fighter->effect_flag_c = 1;
    }
    if (--fighter->timer == 0 || !game_is_battle_active()) {
        fighter->step2++;
        fighter->count_a = 1;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 105);
        fighter->count_b = 16;
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_b = 0;
        fighter->effect_flag_c = 0;
    }
    pl_valgas_steer_by_stick(fighter);
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
}

/* Recovers for 16 frames. */
void pl_valgas_attack_type7_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->count_b == 0)
        fighter->step2++;
}

/* Ends the attack. */
void pl_valgas_attack_type7_phase4(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state(fighter);
}

/* Power attack 8, the barrage from the air: phase dispatcher. */
void pl_valgas_attack_type8(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_valgas_attack_type8_phase0(fighter);
        break;
    case 1:
        pl_valgas_attack_type8_phase1(fighter);
        break;
    case 2:
        pl_valgas_attack_type8_phase2(fighter);
        break;
    case 3:
        pl_valgas_attack_type8_phase3(fighter);
        break;
    }
}

/* Stops in the air, turns to the opponent and sets the counters of the barrage. */
void pl_valgas_attack_type8_phase0(Fighter *fighter)
{
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->step2++;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 107);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 28;
    fighter->count_a = 33;
    fighter->count_b = 38;
    fighter->count_c = 120;
}

/* Same barrage as in attack 6, starting one frame earlier. */
void pl_valgas_attack_type8_phase1(Fighter *fighter)
{
    if (fighter->motion_frame == 16)
        pl_start_hit_freeze(fighter, 0);
    if (fighter->motion_frame == 22) {
        fighter->effect_flag_b = 1;
        fighter->effect_flag_c = 1;
    }
    if (--fighter->timer == 0) {
        fighter->timer = 2;
        fx_thrown_object_create((GameObject *)fighter, 1);
    }
    if (--fighter->count_b == 0) {
        fighter->count_b = 4;
        fx_burst_create((GameObject *)fighter, 1);
    }
    if (--fighter->count_a == 0)
        snd_play_char_voice(fighter, 51);
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->count_c == 0 || !game_is_battle_active()) {
        fighter->step2++;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 109);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_b = 0;
        fighter->effect_flag_c = 0;
    }
}

/* Waits for the end of the motion. */
void pl_valgas_attack_type8_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        fighter->step2++;
}

/* Ends the attack. */
void pl_valgas_attack_type8_phase3(Fighter *fighter)
{
    fighter->attack_kind = 0;
    pl_end_action_choose_state(fighter);
}

/* Result pose: starts one of four motions of bank 3 by step2 and holds it. In pose 1 one hand changes until frame
   74. */
void pl_valgas_state21_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        switch (fighter->step2) {
        case 0:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A);
            break;
        case 1:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_B);
            fighter->effect_flag_b = 1;
            break;
        case 2:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A_NEXT);
            break;
        case 3:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_B_NEXT);
            break;
        }
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
        break;
    case 1:
        if (fighter->step2 == 1 && fighter->motion_frame == 74)
            fighter->effect_flag_b = 0;
        pl_step_motion(fighter);
        break;
    }
}

/* Valgas state 22: starts motion bank 3 */
void pl_valgas_state22_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, 3, fighter->step2 == 0 ? 1 : 0);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step++;
}

/* Valgas state 22: impact sound and end of the motion */
void pl_valgas_state22_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
        pl_timer_arm_forever(fighter);
    }
    if (fighter->step2 && fighter->motion_frame == 51)
        snd_play_floor_impact_se(fighter->slot, fighter->surface_type);
}

/* Entrance. */
void pl_valgas_state22_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_valgas_state22_phase0(fighter);
        break;
    case 1:
        pl_valgas_state22_phase1(fighter);
        break;
    }
}

/* Valgas character action (state 33): starts motion 7 of bank 3 */
void pl_valgas_state31_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_SCENE, MOT_CHAR_ACTION);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2++;
}

/* Waits for the end of the motion. */
void pl_valgas_state31_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter))
        fighter->step++;
}

/* Character action (state 33). */
void pl_valgas_state31_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_valgas_state31_phase0(fighter);
        break;
    case 1:
        pl_valgas_state31_phase1(fighter);
        break;
    }
}

/* Valgas boss transformation, phase 0: starts motion 13 */
void pl_valgas_transform_phase0(Fighter *fighter)
{
    fighter->step++;
    fighter->timer = 60;
    pl_start_motion(fighter, MOT_BANK_SCENE, MOT_TRANSFORM_A);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->effect_flag_c = fighter->effect_flag_b = 1;
}

/* Valgas boss transformation, phase 1: starts the effects and sound */
void pl_valgas_transform_phase1(Fighter *fighter)
{
    if (--fighter->timer == 0) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_SCENE, MOT_TRANSFORM_B);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fx_spawn_valgas_sp((GameObject *)fighter);
        snd_play_boss_event_se(0);
    }
}

/* Valgas boss transformation, phase 2: waits for the pose */
void pl_valgas_transform_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->key_flags) {
        fighter->step++;
        fighter->timer = 240;
        fighter->step2 = 0;
        pl_start_motion(fighter, MOT_BANK_SCENE, MOT_TRANSFORM_C);
        fighter->key_frames_left = fighter->key_length = 30;
    }
}

/* Valgas boss transformation, phase 3: flickers between both models */
void pl_valgas_transform_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (!fighter->power_active) {
        switch (fighter->step2) {
        case 0:
            fighter->step2++;
            fighter->count_a = 30;
        case 1:
            if (--fighter->count_a == 0) {
                fx_spawn_valgas_shrinkring(fighter);
                snd_play_boss_event_se(2);
                fighter->step2++;
                fighter->count_a = 30;
            }
            break;
        case 2:
            if (--fighter->count_a == 0) {
                fighter->step2++;
                fighter->count_a = 8;
                fighter->count_b = k_valgas_transform_wait_steps[8 - fighter->count_a][0];
                fighter->power_form = 0;
                pl_reset_model_parts(fighter);
            }
            break;
        case 3:
            if (--fighter->count_b == 0) {
                fighter->power_form ^= 1;
                pl_reset_model_parts(fighter);
                fighter->count_b =
                    k_valgas_transform_wait_steps[8 - fighter->count_a][fighter->power_form];
                pl_reset_model_parts(fighter);
                if (fighter->power_form) {
                    if (--fighter->count_a <= 0) {
                        fighter->step2++;
                        fighter->power_active = 1;
                    }
                }
            }
            break;
        }
    }
    if (--fighter->timer == 0) {
        fighter->step++;
        pl_start_motion(fighter, MOT_BANK_SCENE, MOT_TRANSFORM_D);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Valgas boss transformation, phase 4: holds the last motion */
void pl_valgas_transform_phase4(Fighter *fighter)
{
    pl_step_motion(fighter);
}

/* Valgas boss transformation: phase dispatcher (state 42) */
void pl_valgas_transform_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_valgas_transform_phase0(fighter);
        break;
    case 1:
        pl_valgas_transform_phase1(fighter);
        break;
    case 2:
        pl_valgas_transform_phase2(fighter);
        break;
    case 3:
        pl_valgas_transform_phase3(fighter);
        break;
    case 4:
        pl_valgas_transform_phase4(fighter);
        break;
    }
}

/* Reads the throw command. The tests go from the most special one down; 99 means no throw. */
int pl_valgas_get_state28_action(Fighter *fighter)
{
    if (pl_detect_special_input(fighter, &k_valgas_get_state28_action_commands[1]))
        return 1;
    if (pl_detect_special_input(fighter, &k_valgas_get_state28_action_commands[0]))
        return 0;
    if (pl_detect_special_input(fighter, &k_valgas_get_state28_action_commands[2]))
        return 2;
    return 99;
}

/* State 28, the thrower's side: runs the throw of special_index. */
void pl_valgas_special_move_dispatch(Fighter *fighter)
{
    k_valgas_special_move_dispatch_handlers[fighter->special_index](fighter);
}

/* Valgas throw 0, phase 0: grabs the opponent */
void pl_valgas_special_id0_phase0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_POWER, 0);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_start_motion_owner(fighter->opponent, MOT_BANK_POWER, 48);
    fighter->opponent->motion_dirty_a = fighter->opponent->motion_dirty_b = 1;
    fighter->opponent->effect_flag_b = 1;
    fighter->opponent->effect_flag_c = 1;
    fighter->throw_escape_timer = 10;
    obj_place_linked_ahead(fighter, 0, 150.0f);
    fighter->opponent->step2 = 0;
    fighter->timer = 0;
    fighter->count_a = 14;
    fighter->step++;
}

/* Valgas throw 0, phase 1: hits, damage and end */
void pl_valgas_special_id0_phase1(Fighter *fighter)
{
    Vec3 pos;

    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    pl_step_motion_owner(fighter->opponent);
    pl_apply_motion_translation(fighter->opponent);
    if (--fighter->count_a == 0 && !fighter->opponent->power_form)
        fighter->opponent->effect_flag_a = 1;
    switch (fighter->motion_frame) {
    case 3:
        thunk_math_mat_get_translate(
            &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][12], &pos);
        fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 1);
        snd_play_hit_se(-fighter->slot + 1, 0);
        break;
    case 55:
        fx_spawn_double_ring(fighter->opponent->slot, &fighter->opponent->pos);
        snd_play_floor_impact_se(-fighter->slot + 1, fighter->surface_type);
        obj_set_owner_hit_record(fighter, 52);
        break;
    }
    if (fighter->opponent->key_flags && fighter->timer == 0) {
        fighter->timer = 1;
        obj_set_owner_hit_record(fighter, 48);
        obj_force_owner_state27(fighter, 48);
    }
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Throw 0: phase dispatcher. */
void pl_valgas_special_id0(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_valgas_special_id0_phase0(fighter);
        break;
    case 1:
        pl_valgas_special_id0_phase1(fighter);
        break;
    }
}

/* Throw 2: runs the handler of the phase. The first ones are named special_id3 to special_id5. */
void pl_valgas_special_id2(Fighter *fighter)
{
    k_valgas_special_id2_handlers[fighter->step](fighter);
}
