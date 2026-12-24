/* @unit 0c069a98-0c06cab4 -extra=a=400 -macsave=1 */
/* Ryoma: the hook that runs once per frame, normal attacks, power attacks, result pose, entrance and the choice of
   the throw. Many functions leave a trail behind the sword; the points of the blade differ in the power form. */
#include "game/game.h"
#include "../include/ps1_constants.h"

typedef struct {
    char p00[0x70];
    float len, inv; /* 0x70 */
    char p78[0xB0 - 0x78];
} MatAct;
typedef struct Obj Obj;
typedef struct {
    signed char v[13];
} CharTab;
typedef struct {
    float v[13];
} FloatTab;
typedef struct {
    int motion;
    int input_start;
    int input_end;
    int next_frame;
    int slash_frame;
    int slash_kind;
    int trail_frame;
    int trail_len;
} ComboStep;
typedef struct {
    int frame;
    int f4;
    int f8;
    int fc;
    int f10;
} AtkStep;
typedef struct {
    char c[20];
} Cmd20;
typedef void (*PlFunc)(Fighter *);
extern Fighter g_players[2];
extern float g_fighter_distance;
extern Vec3 k_ryoma_part5_trail_from, k_ryoma_part5_trail_to, k_ryoma_power_part5_trail_from,
    k_ryoma_power_part5_trail_to;
extern void fx_spawn_on_player_part(int, int, int, int, int, int, Vec3 *, Vec3 *);
extern void pl_mode10_alt_enter(Fighter *p);
extern int obj_can_interact(GameObject *, int, int);
extern int math_angle_between_points_xz(Vec3 *a, Vec3 *b);
extern void snd_play_side_se(int side, int se);
extern signed char pl_step_motion(Fighter *);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern char pl_get_hit_count_of_opponent(void *);
extern void pl_enter_state_27_28(Fighter *p, int a);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void fx_spawn_hit_effect(Vec3 *pos, Rot3 *rot, int id, int k);
extern void snd_play_hit_se(char side, int k);
extern signed char pl_landed(Fighter *, float);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_spawn_hit_effect_with_se(Fighter *);
extern void pl_ryoma_motion_sfx(Fighter *p);
extern int pl_angle_to_opponent(Fighter *);
extern int pl_snap_to_climb_obj_kind1(Fighter *, float);
extern void pl_set_jump_to_opponent(void *, float, float);
extern void pl_apply_motion_translation(Fighter *);
extern void pl_end_action_choose_state(Fighter *);
extern void pl_turn_to_opponent(Fighter *, int);
extern void pl_set_velocity_forward(void *, float, int);
extern void pl_change_state(Fighter *, int, int);
extern char hit_probe_step_two_lists(Fighter *p, float r, void *q);
extern void snd_play_floor_step_se(int side, int k);
extern void pl_mode10_alt_update(Fighter *p);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void (*g_pl_ryoma_start_action_tbl[])(Fighter *p);
extern void pl_mode05_enter(Fighter *p);
extern void pl_mode06_enter(Fighter *p);
extern void pl_mode08_enter(Fighter *p);
extern void pl_mode09_enter(Fighter *p);
extern void pl_mode11_enter(Fighter *p);
extern void pl_mode12_enter(Fighter *p);
extern void pl_mode13_enter(Fighter *p);
extern void pl_mode14_enter(Fighter *p);
extern void pl_mode15_enter(Fighter *p);
extern CharTab k_ryoma_action_motions;
extern FloatTab k_ryoma_action_speeds;
extern CharTab k_ryoma_action_frames;
extern CharTab k_ryoma_action_locks;
extern CharTab k_ryoma_action_hits;
extern float math_signed_sqrt(float v);
extern void pl_start_hit_freeze(void *, int);
extern void fx_spawn_ryoma_blade_trail(Fighter *p, int a, int b);
extern void pl_play_voice_at_frame(Fighter *p, int frame, int voice);
extern void fx_spawn_on_player_model_part(char, int, int, ResModel *, int, int, int, Vec3 *,
                                          Vec3 *);
extern void snd_play_char_voice(Fighter *, int);
extern void fx_spawn_ryoma_atk68_flash(GameObject *);
extern void cam_set_shake_ramp(int a, int b);
extern void fx_spawn_13(GameObject *);
extern void fx_spawn_eight_point_effect(int id, Vec3 *pos);
extern void fx_spawn_11(GameObject *);
extern ResModel g_spr_bank_player_fx[];
extern Vec3 k_ryoma_part5_trail_from;
extern Vec3 k_ryoma_part5_trail_to;
extern Vec3 k_ryoma_power_part5_trail_from;
extern Vec3 k_ryoma_blade_trail_from;
extern Vec3 k_ryoma_blade_trail_to;
extern Vec3 k_ryoma_power_blade_trail_from;
extern Vec3 k_ryoma_power_blade_trail_to;
extern CharTab k_ryoma_action_fx_kinds;
extern CharTab k_ryoma_action_fx_frames;
extern CharTab k_ryoma_action_fx_args;
extern ComboStep k_ryoma_combo1_steps[];
extern Vec3 k_ryoma_action_trail_right_from;
extern Vec3 k_ryoma_action_trail_right_to;
extern Vec3 k_ryoma_action_trail_left_from;
extern Vec3 k_ryoma_action_trail_left_to;
extern Vec3 k_ryoma_action_spark_from;
extern Vec3 k_ryoma_action_spark_to;
extern void (*g_pl_ryoma_update_action_tbl[])(Fighter *p);
extern char hit_probe_step_by_velocity(void *, float, void *);
extern void fx_spawn_09(GameObject *, int);
extern void pl_mode05_update(Fighter *p);
extern void pl_mode06_update(Fighter *p);
extern void pl_mode08_update(Fighter *p);
extern void pl_mode09_update(Fighter *p);
extern void pl_mode11_update(Fighter *p);
extern void pl_mode12_update(Fighter *p);
extern void pl_mode13_update(Fighter *p);
extern void pl_mode14_update(void *);
extern void pl_mode15_update(Fighter *p);
void pl_ryoma_attack_kind68_phase0(Fighter *p);
void pl_ryoma_attack_kind68_phase1(Fighter *p);
void pl_ryoma_attack_kind68_phase2(Fighter *pl);
void pl_ryoma_attack_kind68_phase3(Fighter *pl);
void pl_ryoma_wait_anim_end_b(Fighter *pl);
void pl_ryoma_attack_kind68(Fighter *p);
void pl_ryoma_attack_kind3_start_slash(Fighter *f);
void pl_ryoma_attack_kind3_phase0(Fighter *f);
void pl_ryoma_attack_kind3_phase1(Fighter *f);
void pl_ryoma_attack_kind3(Fighter *f);
void pl_ryoma_attack_kind1_phase0(Fighter *p);
void pl_ryoma_attack_kind1_phase1(Fighter *p);
void pl_ryoma_attack_kind1(Fighter *p);
void pl_ryoma_attack_kind2(Fighter *p);
void pl_ryoma_attack_kind4(Fighter *p);
void pl_ryoma_attack_kind5(Fighter *p);
void pl_ryoma_attack_kind7(Fighter *p);
extern void fx_spawn_ryoma_atk2_flash(GameObject *);
extern AtkStep k_ryoma_attack2_trail_steps[];
extern void fx_spawn_ryoma_joint_flash(GameObject *);
extern void fx_spawn_12(Fighter *, int, int, float);
extern void fx_spawn_ryoma_spin_flash(GameObject *);
extern void fx_spawn_ryoma_owner_flash(Fighter *, int);
extern void fx_spawn_ryoma_spray(GameObject *, int);
extern void fx_spawn_ryoma_state11_petals(GameObject *);
extern void fx_spawn_ryoma_st11_sparks(GameObject *);
extern void fx_spawn_ryoma_st11_rising(Fighter *);
extern void fx_spawn_ryoma_joint_trail(Fighter *, int);
extern void fx_spawn_ryoma_spinning_triplet(Fighter *);
extern void pl_timer_arm_forever(Fighter *);
extern char pl_detect_special_input(void *, void *);
extern char k_ryoma_state11_cues[3][3];
extern char k_ryoma_state12_cues[2][3];
extern char k_ryoma_state31_cues[4][3];
extern Cmd20 k_ryoma_check_special_input_commands[3];
extern unsigned char g_region_variant;
extern PlFunc g_pl_ryoma_special_tbl[];

/* Runs once per frame in every state. */
int pl_ryoma_frame_hook(Fighter *fighter)
{
    pl_ryoma_motion_sfx(fighter);
    return 0;
}

/* Mode 7, the leap from an object: faces the opponent and crouches on the object. */
void pl_ryoma_mode07_enter(Fighter *fighter)
{
    fighter->special_flag = PUSH_OFF;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_JUMP_START);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_snap_to_climb_obj_kind1(fighter, 0.099999994f);
}

/* End of the crouch: leaps at the opponent. */
void pl_ryoma_mode07_phase0(Fighter *fighter)
{
    fighter->special_flag = PUSH_OFF;
    if (pl_step_motion(fighter)) {
        fighter->ground_mode = GROUND_AIR;
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_JUMP);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->rot.y = pl_angle_to_opponent(fighter);
        pl_snap_to_climb_obj_kind1(fighter, 0.099999994f);
        pl_set_jump_to_opponent(fighter, 35.0f, -3.5f);
        fighter->step++;
        fighter->timer = 2;
    }
}

/* Flight. A clean hit on an opponent who is stunned by it or in the power form turns into throw 3, except against
   the final boss. */
void pl_ryoma_mode07_phase1(Fighter *fighter)
{
    Vec3 pos;

    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (--fighter->timer > 0) {
        fighter->special_flag = PUSH_OFF;
    }
    if (fighter->ground_contact < 0.0f) {
        fighter->vel.y /= 2.0f;
    }
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter) == 1 &&
        fighter->opponent->chara != CHARA_VALGAS_BOSS) {
        Fighter *opp = fighter->opponent;
        if (opp->power_form || opp->ctrl == PL_CTRL_HIT) {
            fighter->hit_count = 0;
            pl_enter_state_27_28(fighter, 3);
            thunk_math_mat_get_translate(
                &g_players[1 - fighter->slot].body[g_players[1 - fighter->slot].power_form][4],
                &pos);
            fx_spawn_hit_effect(&pos, &fighter->rot, fighter->slot, 2);
            snd_play_hit_se(1 - fighter->slot, 0);
            return;
        }
    }
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_JUMP_END);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
        pl_spawn_hit_effect_with_se(fighter);
    }
}

/* Waits for the end of the motion. */
void pl_ryoma_mode07_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Mode 7: phase dispatcher. */
void pl_ryoma_mode07_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_ryoma_mode07_phase0(fighter);
        break;
    case 1:
        pl_ryoma_mode07_phase1(fighter);
        break;
    case 2:
        pl_ryoma_mode07_phase2(fighter);
        break;
    }
}

/* Mode 4: a hop up before the dive. */
void pl_ryoma_mode04_enter(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_START);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->vel.y = 20.0f;
    fighter->acc.y = -2.79999995f;
    fighter->step = 0;
}

/* Turns to the opponent; at the end of the hop he drops straight down. */
void pl_ryoma_mode04_phase0(Fighter *fighter)
{
    pl_turn_to_opponent(fighter, 2548);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_step_motion(fighter)) {
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = -25.0f;
        fighter->acc.y = -1.0f;
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
        fighter->count_a = 0;
    }
}

/* Dive: drifts toward an opponent within 200 units. If the dive has hit, the landing goes on with a slash. */
void pl_ryoma_mode04_phase1(Fighter *fighter)
{
    pl_turn_to_opponent(fighter, 0x1555);
    pl_step_motion(fighter);
    if (g_fighter_distance < 200.0f) {
        fighter->pos.x += (fighter->opponent->pos.x - fighter->pos.x) / 8.0f;
        fighter->pos.z += (fighter->opponent->pos.z - fighter->pos.z) / 8.0f;
    }
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter)) {
        fighter->count_a = 1;
    }
    if (pl_landed(fighter, 0.0f)) {
        if (fighter->count_a) {
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_NEXT);
            fighter->motion_dirty_a = fighter->motion_dirty_b = (fighter->motion_dirty_a, 1);
            if (!fighter->power_form) {
                fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 21, 82, &k_ryoma_part5_trail_from,
                                        &k_ryoma_part5_trail_to);
            } else {
                fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 21, 82,
                                        &k_ryoma_power_part5_trail_from,
                                        &k_ryoma_power_part5_trail_to);
            }
            fighter->step++;
            pl_turn_to_opponent(fighter, 0x78e3);
            pl_spawn_hit_effect_with_se(fighter);
        } else {
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_END);
            fighter->motion_dirty_a = fighter->motion_dirty_b = (fighter->motion_dirty_a, 1);
            fighter->step = 3;
            pl_spawn_hit_effect_with_se(fighter);
        }
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* The slash after the landing. */
void pl_ryoma_mode04_phase2(Fighter *fighter)
{
    pl_turn_to_opponent(fighter, 0x71C);
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
    }
}

/* Waits for the end of the motion. */
void pl_ryoma_wait_anim_end(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Mode 4, the dive: phase dispatcher. */
void pl_ryoma_mode04_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_ryoma_mode04_phase0(fighter);
        break;
    case 1:
        pl_ryoma_mode04_phase1(fighter);
        break;
    case 2:
        pl_ryoma_mode04_phase2(fighter);
        break;
    case 3:
        pl_ryoma_wait_anim_end(fighter);
        break;
    }
}

/* Mode 10, the slash from a wall or pole. In the power form the common version runs instead. */
void pl_ryoma_mode10_enter(Fighter *fighter)
{
    if (fighter->power_form) {
        pl_mode10_alt_enter(fighter);
        return;
    }
    if (0U) { /* no effect: steers SHC's registers */
    }
    if (!((Fighter *)fighter->near_obj)) {
    } else if (obj_can_interact((GameObject *)(((Fighter *)fighter->near_obj)), INTERACT_CLIMB,
                                fighter->slot)) {
        fighter->rot.y =
            math_angle_between_points_xz(&fighter->pos, &((Fighter *)fighter->near_obj)->pos);
        fighter->pos.x = ((Fighter *)fighter->near_obj)->pos.x;
        fighter->pos.z = ((Fighter *)fighter->near_obj)->pos.z;
    }
    snd_play_side_se(fighter->slot, SE_GRAB);
    fighter->special_flag = PUSH_OFF;
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_START);
    fighter->timer = 20;
}

/* Turns to the opponent on the object, then jumps off at him. */
void pl_ryoma_mode10_phase0(Fighter *fighter)
{
    int turn, y;

    fighter->special_flag = PUSH_OFF;
    if (fighter->timer) {
        turn = (unsigned short)(pl_angle_to_opponent(fighter) - (y = fighter->rot.y));
        turn = turn / fighter->timer;
        y += turn;
        fighter->rot.y = (unsigned short)y;
        fighter->timer--;
    }
    if (pl_step_motion(fighter)) {
        fighter->ground_mode = GROUND_AIR;
        fighter->pos.y += 50.0f;
        fighter->rot.y = pl_angle_to_opponent(fighter);
        pl_set_velocity_forward(fighter, 30.0f, 30);
        fighter->acc.y = -3.5f;
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_SPIN);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_c = fighter->effect_flag_b = (fighter->motion_dirty_a, 1);
        snd_play_floor_step_se(fighter->slot, 0);
        fighter->step++;
    }
    pl_snap_to_climb_obj_kind1(fighter, 0.0f);
}

/* Flies forward. A hit leads to the second slash. */
void pl_ryoma_mode10_phase1(Fighter *fighter)
{
    if (fighter->timer) {
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        fighter->timer--;
    }
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter) == 1) {
        {
            char z;

            z = fighter->hit_count = 0;
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_END);
            fighter->effect_flag_b = z;
            fighter->effect_flag_c = z;
        }
        fighter->step++;
        if (!fighter->power_form)
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 48, 82, &k_ryoma_part5_trail_from,
                                    &k_ryoma_part5_trail_to);
        else
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 48, 82, &k_ryoma_power_part5_trail_from,
                                    &k_ryoma_power_part5_trail_to);
        return;
    }
    if (pl_step_motion(fighter))
        pl_end_action_choose_state(fighter);
}

/* The second slash, after a hit. */
void pl_ryoma_mode10_phase2(Fighter *fighter)
{
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter))
        pl_end_action_choose_state(fighter);
}

/* Mode 10: phase dispatcher. */
void pl_ryoma_mode10_update(Fighter *fighter)
{
    if (fighter->power_form) {
        pl_mode10_alt_update(fighter);
        return;
    }
    switch (fighter->step) {
    case 0:
        pl_ryoma_mode10_phase0(fighter);
        break;
    case 1:
        pl_ryoma_mode10_phase1(fighter);
        break;
    case 2:
        pl_ryoma_mode10_phase2(fighter);
        break;
    }
}

/* Modes 1 and 3, variant 0: a slash in the air. */
void pl_ryoma_mode01_03_enter_v0(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 10);
    fighter->count_b = 0;
}

/* Slashes while the jump goes on, until the motion or the landing ends it. */
void pl_ryoma_mode01_03_update_v0(Fighter *fighter)
{
    if (fighter->vel.y <= 0.0f && pl_landed(fighter, 0.0f)) {
        pl_change_state(fighter, PL_STATE_LAND, 0);
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (++fighter->count_b == 3) {
        if (!fighter->power_form)
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 20, 82, &k_ryoma_part5_trail_from,
                                    &k_ryoma_part5_trail_to);
        else
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 20, 82, &k_ryoma_power_part5_trail_from,
                                    &k_ryoma_power_part5_trail_to);
    }
    if (pl_step_motion(fighter))
        pl_end_action_choose_state(fighter);
}

/* Modes 1 and 3, variant 1: the dive. */
void pl_ryoma_mode01_03_enter_v1(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 12);
    fighter->timer = 8;
    fighter->effect_flag_c = 1;
}

/* Dive from a jump. After 8 frames he shoots forward and down (class 3 keeps the speed of the jump on top). A wall throws him back, and a hit count of 2 would as well; both end in a fall to the ground. */
void pl_ryoma_mode01_03_update_v1(Fighter *fighter)
{
    char hit;
    float z;

    switch (fighter->step) {
    case 0:
        pl_step_motion(fighter);
        if (--fighter->timer == 0) {
            fighter->vel.y = -17.5f;
            fighter->acc.y = 0.0f;
            if (fighter->move_class == MOVE_CLASS_AIR_2) {
                fighter->vel.x += math_cos_angle16(HEADING_BASE - fighter->rot.y) * 17.5f;
                fighter->vel.z += math_sin_angle16(HEADING_BASE - fighter->rot.y) * 17.5f;
            } else {
                fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 17.5f;
                fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 17.5f;
            }
            fighter->step++;
        }
        break;
    case 1:
        pl_step_motion(fighter);
        hit = pl_get_hit_count_of_opponent(fighter);
        if (!hit) {
            if (hit_probe_step_two_lists(fighter, 0.0f, ((char *)&fighter->move_speed))) {
                pl_start_motion(fighter, MOT_BANK_COMMON, MOT_WALL_BUMP);
                fighter->timer = 3;
                fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
                fighter->vel.x = -(math_cos_angle16(HEADING_BASE - fighter->rot.y) * 6.0f);
                fighter->vel.z = -(math_sin_angle16(HEADING_BASE - fighter->rot.y) * 6.0f);
                fighter->vel.y = 15.0f;
                fighter->acc.y = -1.2249999f;
                fighter->acc.x = fighter->acc.z = 0.0f;
                fighter->step++;
                break;
            }
        }
        if (hit == 2) {
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_FALL_AFTER_MOVE);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->vel.x = -(math_cos_angle16(HEADING_BASE - fighter->rot.y) * 4.5f);
            fighter->vel.z = -(math_sin_angle16(HEADING_BASE - fighter->rot.y) * 4.5f);
            fighter->vel.y = 14.0f;
            fighter->acc.y = -2.5f;
            fighter->acc.x = fighter->acc.z = 0.0f;
            fighter->step = 3;
            return;
        }
        if (pl_landed(fighter, 0.0f)) {
            pl_change_state(fighter, PL_STATE_LAND, 0);
            return;
        }
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        break;
    case 2:
        if (pl_step_motion(fighter) || --fighter->timer == 0)
            fighter->step++;
        break;
    case 3:
        pl_step_motion(fighter);
        if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
            pl_change_state(fighter, PL_STATE_LAND, 0);
            return;
        }
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        break;
    }
}

/* Modes 1 and 3: picks the start by variant. */
void pl_ryoma_mode01_03_enter(Fighter *fighter)
{
    switch (fighter->attack_button) {
    case ATTACK_BUTTON_X:
        pl_ryoma_mode01_03_enter_v0(fighter);
        break;
    case ATTACK_BUTTON_Y:
        pl_ryoma_mode01_03_enter_v1(fighter);
        break;
    }
}

/* Ryoma modes 1 and 3: picks the update variant */
void pl_ryoma_mode01_03_update(Fighter *fighter)
{
    switch (fighter->attack_button) {
    case ATTACK_BUTTON_X:
        pl_ryoma_mode01_03_update_v0(fighter);
        break;
    case ATTACK_BUTTON_Y:
        pl_ryoma_mode01_03_update_v1(fighter);
        break;
    }
}

/* Ryoma attack start: dispatches by move mode */
void pl_ryoma_attack_init(Fighter *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        fighter->count_b = 0;
        g_pl_ryoma_start_action_tbl[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        pl_ryoma_mode01_03_enter(fighter);
        break;
    case MOVE_CLASS_DIVE:
        pl_ryoma_mode04_enter(fighter);
        break;
    case MOVE_CLASS_THROW_OBJECT:
        pl_mode05_enter(fighter);
        break;
    case MOVE_CLASS_KICK_OBJECT:
        pl_mode06_enter(fighter);
        break;
    case MOVE_CLASS_POLE_JUMP:
        pl_ryoma_mode07_enter(fighter);
        break;
    case MOVE_CLASS_EDGE:
        pl_mode08_enter(fighter);
        break;
    case MOVE_CLASS_BAR:
        pl_mode09_enter(fighter);
        break;
    case MOVE_CLASS_POLE:
        pl_ryoma_mode10_enter(fighter);
        break;
    case MOVE_CLASS_WALL_RUN:
        pl_mode11_enter(fighter);
        break;
    case MOVE_CLASS_WALL_AIR:
        pl_mode12_enter(fighter);
        break;
    case MOVE_CLASS_BEHIND:
        pl_mode13_enter(fighter);
        break;
    case MOVE_CLASS_GET_UP:
        pl_mode14_enter(fighter);
        break;
    case MOVE_CLASS_ITEM:
        pl_mode15_enter(fighter);
        break;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* Starts one of the 13 normal attacks. Tables indexed by the move give the motion, the extra part to show, and either a
   push forward (speed and frames) or none. */
void pl_ryoma_start_action(Fighter *fighter)
{
    signed char *qframes;
    signed char motion[13];
    FloatTab speed;
    CharTab frames;
    CharTab lock;
    signed char hit[13];

    *(CharTab *)motion = k_ryoma_action_motions;
    speed = k_ryoma_action_speeds;
    qframes = (signed char *)&frames;
    frames = k_ryoma_action_frames;
    lock = k_ryoma_action_locks;
    *(CharTab *)hit = k_ryoma_action_hits;
    fighter->count_b = 0;
    pl_start_motion(fighter, 1, motion[fighter->move_slot]);
    fighter->effect_flag_c = hit[fighter->move_slot];
    if (qframes[fighter->move_slot] > 0) {
        pl_set_velocity_forward(fighter, ((float *)&speed)[fighter->move_slot],
                                qframes[fighter->move_slot]);
    } else {
        fighter->vel.x = fighter->vel.y = fighter->vel.z = fighter->acc.x = fighter->acc.y =
            fighter->acc.z = 0.0f;
    }
    if (lock.v[fighter->move_slot]) {
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Ryoma attack update: dispatches by move mode */
void pl_ryoma_attack_update(Fighter *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        g_pl_ryoma_update_action_tbl[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        pl_ryoma_mode01_03_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_DIVE:
        pl_ryoma_mode04_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_THROW_OBJECT:
        pl_mode05_update(fighter);
        break;
    case MOVE_CLASS_KICK_OBJECT:
        pl_mode06_update(fighter);
        break;
    case MOVE_CLASS_POLE_JUMP:
        pl_ryoma_mode07_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_EDGE:
        pl_mode08_update(fighter);
        break;
    case MOVE_CLASS_BAR:
        pl_mode09_update(fighter);
        break;
    case MOVE_CLASS_POLE:
        pl_ryoma_mode10_update((Fighter *)fighter);
        break;
    case MOVE_CLASS_WALL_RUN:
        pl_mode11_update(fighter);
        break;
    case MOVE_CLASS_WALL_AIR:
        pl_mode12_update(fighter);
        break;
    case MOVE_CLASS_BEHIND:
        pl_mode13_update(fighter);
        break;
    case MOVE_CLASS_GET_UP:
        pl_mode14_update(fighter);
        break;
    case MOVE_CLASS_ITEM:
        pl_mode15_update(fighter);
        break;
    }
}

/* One of the 13 normal attacks: plays the motion with its own movement and leaves the state when it ends. At the
   frame given by a table it adds a trail. The kind picks what leaves it: 0 = the sword, 1 = the second blade, 2 or
   3 = a spark on one foot, 4 = the sword and its two sides, others = both blades. */
void pl_ryoma_update_action_default(Fighter *fighter)
{
    signed char kind[13];
    signed char frame[13];
    signed char arg[13];
    signed char *kinds;
    signed char *frames;
    signed char *args;

    kinds = kind;
    *(CharTab *)&kind = k_ryoma_action_fx_kinds;
    frames = frame;
    *(CharTab *)&frame = k_ryoma_action_fx_frames;
    args = arg;
    *(CharTab *)&arg = k_ryoma_action_fx_args;
    if (frames[fighter->move_slot] > 0)
        if (++fighter->count_b == frames[fighter->move_slot]) {
            switch (kinds[fighter->move_slot]) {
            case 0:
                if (!fighter->power_form) {
                    fx_spawn_on_player_part(fighter->slot, 1, 5, 1, args[fighter->move_slot], 82,
                                            &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
                } else {
                    fx_spawn_on_player_part(fighter->slot, 1, 5, 1, args[fighter->move_slot], 82,
                                            &k_ryoma_power_part5_trail_from,
                                            &k_ryoma_power_part5_trail_to);
                }
                break;
            case 1:
                if (!fighter->power_form) {
                    fx_spawn_on_player_part(fighter->slot, 1, 7, 1, args[fighter->move_slot], 66,
                                            &k_ryoma_blade_trail_from, &k_ryoma_blade_trail_to);
                } else {
                    fx_spawn_on_player_part(fighter->slot, 1, 7, 1, args[fighter->move_slot], 66,
                                            &k_ryoma_power_blade_trail_from,
                                            &k_ryoma_power_blade_trail_to);
                }
                break;
            case 2:
                if (!fighter->power_form) {
                    fx_spawn_on_player_part(fighter->slot, 0, 14, 5, args[fighter->move_slot], 83,
                                            &k_ryoma_action_spark_from, &k_ryoma_action_spark_to);
                } else {
                    fx_spawn_on_player_part(fighter->slot, 0, 14, 6, args[fighter->move_slot], 83,
                                            &k_ryoma_action_spark_from, &k_ryoma_action_spark_to);
                }
                break;
            case 3:
                if (!fighter->power_form) {
                    fx_spawn_on_player_part(fighter->slot, 0, 17, 5, args[fighter->move_slot], 83,
                                            &k_ryoma_action_spark_from, &k_ryoma_action_spark_to);
                } else {
                    fx_spawn_on_player_part(fighter->slot, 0, 17, 6, args[fighter->move_slot], 83,
                                            &k_ryoma_action_spark_from, &k_ryoma_action_spark_to);
                }
                break;
            case 4:
                if (!fighter->power_form) {
                    fx_spawn_on_player_part(fighter->slot, 1, 5, 1, args[fighter->move_slot], 67,
                                            &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
                    fx_spawn_on_player_part(fighter->slot, 1, 5, 1, args[fighter->move_slot], 67,
                                            &k_ryoma_action_trail_right_from,
                                            &k_ryoma_action_trail_right_to);
                    fx_spawn_on_player_part(fighter->slot, 1, 5, 1, args[fighter->move_slot], 67,
                                            &k_ryoma_action_trail_left_from,
                                            &k_ryoma_action_trail_left_to);
                } else {
                    fx_spawn_on_player_part(fighter->slot, 1, 5, 1, args[fighter->move_slot], 67,
                                            &k_ryoma_power_part5_trail_from,
                                            &k_ryoma_power_part5_trail_to);
                }
                break;
            default:
                if (!fighter->power_form) {
                    fx_spawn_on_player_part(fighter->slot, 1, 5, 1, args[fighter->move_slot], 82,
                                            &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
                } else {
                    fx_spawn_on_player_part(fighter->slot, 1, 5, 1, args[fighter->move_slot], 82,
                                            &k_ryoma_power_part5_trail_from,
                                            &k_ryoma_power_part5_trail_to);
                }
                if (!fighter->power_form) {
                    fx_spawn_on_player_part(fighter->slot, 1, 7, 1, args[fighter->move_slot], 66,
                                            &k_ryoma_blade_trail_from, &k_ryoma_blade_trail_to);
                } else {
                    fx_spawn_on_player_part(fighter->slot, 1, 7, 1, args[fighter->move_slot], 66,
                                            &k_ryoma_power_blade_trail_from,
                                            &k_ryoma_power_blade_trail_to);
                }
                break;
            }
        }
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
    }
}

/* Move 9: from frame 23 on, if the opponent flinches from the first blow, a second motion follows. */
void pl_ryoma_update_action_9(Fighter *fighter)
{
    fighter->timer++;
    if (fighter->hit_count && fighter->opponent->ctrl == PL_CTRL_HIT &&
        fighter->opponent->hit_reaction_id == HITREACT_FLINCH && fighter->step == 0) {
        if (fighter->timer >= 23) {
            fighter->step++;
            pl_start_motion(fighter, MOT_BANK_ATTACK, 27);
        }
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
    }
}

/* Ryoma power form attacks: dispatches by attack kind */
void pl_ryoma_attack_dispatch(Fighter *fighter)
{
    switch (fighter->attack_kind) {
    case POWER_ATTACK_GROUND_X:
        pl_ryoma_attack_kind1(fighter);
        break;
    case POWER_ATTACK_GROUND_Y:
        pl_ryoma_attack_kind2((Fighter *)fighter);
        break;
    case POWER_ATTACK_AIR_X:
        pl_ryoma_attack_kind3(fighter);
        break;
    case POWER_ATTACK_AIR_Y:
        pl_ryoma_attack_kind4((Fighter *)fighter);
        break;
    case POWER_CHORD_GROUND_X:
        pl_ryoma_attack_kind5((Fighter *)fighter);
        break;
    case POWER_CHORD_AIR_X:
        pl_ryoma_attack_kind7((Fighter *)fighter);
        break;
    case POWER_CHORD_GROUND_Y:
    case POWER_CHORD_AIR_Y:
        pl_ryoma_attack_kind68(fighter);
        break;
    }
}

/* First slash: spends 240 gauge. */
void pl_ryoma_attack_kind1_phase0(Fighter *fighter)
{
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    fighter->timer = 0;
    fighter->count_a = 0;
    fighter->count_b = 0;
    pl_start_motion(fighter, 1, k_ryoma_combo1_steps[fighter->count_b].motion);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2++;
    if ((fighter->power_gauge -= 240.0f) < 0) {
        fighter->power_gauge = 0;
    }
}

/* One slash of the combo; count_b is its number, 0 to 4. A table gives for each slash the frames of the effects,
   the window in which X asks for the next one (count_a) and the frame at which that starts. Every slash costs
   another 240 gauge. The last one draws the long blade, which is hidden in the scabbard until then. */
void pl_ryoma_attack_kind1_phase1(Fighter *fighter)
{
    fighter->timer++;
    if (fighter->timer < 5) {
        pl_turn_to_opponent(fighter, 0x71C);
    }
    if (hit_probe_step_by_velocity(fighter, 60.0f, &fighter->move_speed) == 2) {
        if (--fighter->step_up_timer == 0) {
            fighter->pos.y += fighter->move_speed;
            fighter->step_up_timer = 2;
        }
    } else {
        fighter->step_up_timer = 2;
    }
    if (fighter->ground_contact <= 0.0f && fighter->special_flag != PUSH_OFF) {
        fighter->vel.y += fighter->gravity;
    } else {
        fighter->vel.y = 0.0f;
    }
    pl_apply_velocity(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->timer == k_ryoma_combo1_steps[fighter->count_b].slash_frame) {
        fx_spawn_09((GameObject *)fighter, k_ryoma_combo1_steps[fighter->count_b].slash_kind);
    }
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
    if (fighter->timer >= k_ryoma_combo1_steps[fighter->count_b].input_start &&
        fighter->timer <= k_ryoma_combo1_steps[fighter->count_b].input_end) {
        if (fighter->pressed & BTN_X) {
            if (fighter->power_gauge > 0) {
                if (fighter->count_a == 0) {
                    if ((fighter->power_gauge -= 240.0f) < 0) {
                        fighter->power_gauge = 0;
                    }
                    fighter->count_a = (fighter->slot, 1);
                }
            }
        }
    }
    if (fighter->timer == k_ryoma_combo1_steps[fighter->count_b].trail_frame) {
        if (!fighter->power_form) {
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1,
                                    k_ryoma_combo1_steps[fighter->count_b].trail_len, 82,
                                    &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
        } else {
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1,
                                    k_ryoma_combo1_steps[fighter->count_b].trail_len, 82,
                                    &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
        }
        if (fighter->count_b == 4) {
            if (!fighter->power_form) {
                fx_spawn_on_player_part(fighter->slot, 1, 17, 1,
                                        k_ryoma_combo1_steps[fighter->count_b].trail_len, 66,
                                        &k_ryoma_blade_trail_from, &k_ryoma_blade_trail_to);
            } else {
                fx_spawn_on_player_part(
                    fighter->slot, 1, 26, 1, k_ryoma_combo1_steps[fighter->count_b].trail_len, 66,
                    &k_ryoma_power_blade_trail_from, &k_ryoma_power_blade_trail_to);
            }
        }
    }
    if (fighter->count_b == 4) {
        if (fighter->timer == 2) {
            fighter->face[1][2].active = 0;
            fighter->effect_flag_c = 3;
        } else if (fighter->timer == 69) {
            fighter->face[1][2].active = (fighter->count_b, 1);
            fighter->effect_flag_c = 0;
        }
    }
    if (fighter->timer >= k_ryoma_combo1_steps[fighter->count_b].next_frame && fighter->count_a) {
        fighter->timer = 0;
        fighter->count_a = 0;
        fighter->count_b++;
        pl_start_motion(fighter, 1, k_ryoma_combo1_steps[fighter->count_b].motion);
        fighter->motion_dirty_a = fighter->motion_dirty_b = (fighter->slot, 1);
        pl_turn_to_opponent(fighter, 0x71C);
    }
}

/* Power attack 1, a combo of up to five slashes: phase dispatcher. */
void pl_ryoma_attack_kind1(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_ryoma_attack_kind1_phase0(fighter);
        break;
    case 1:
        pl_ryoma_attack_kind1_phase1(fighter);
        break;
    }
}

/* Leaps up with the sword raised; both fighters freeze. */
void pl_ryoma_attack_kind68_phase0(Fighter *fighter)
{
    fighter->step2++;
    fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 6.0f;
    fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 6.0f;
    fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->vel.y = 35.0f;
    fighter->acc.y = -1.0f;
    fighter->ground_mode = GROUND_AIR;
    fighter->timer = 0;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 101);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    if (fighter->power_form == 0) {
        fighter->face[0][5].scale.z = 2.0f;
    } else {
        fighter->face[1][5].scale.z = 2.0f;
    }
    pl_start_hit_freeze(fighter, 0);
    fx_spawn_ryoma_blade_trail(fighter, 36, 10);
    fx_spawn_on_player_model_part(
        fighter->slot, 1, 5,
        (ResModel *)(((char *)g_spr_bank_player_fx) + (signed char)(fighter->slot * 24)), 6, 36, 80,
        &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
    pl_play_voice_at_frame(fighter, 0, 26);
    pl_turn_to_opponent(fighter, ANGLE_180);
    pl_ryoma_attack_kind68_phase1(fighter);
    fighter->hit_on[0] = 1;
}

/* Rises for 36 frames and stays close to the opponent, then dives with the sword down. */
void pl_ryoma_attack_kind68_phase1(Fighter *fighter)
{
    float dx;
    float dz;
    float dist;

    fighter->hit_on[0] = 0;
    if (fighter->timer == 1) {
        snd_play_char_voice(fighter, 52);
    }
    if (g_fighter_distance < 300.0f) {
        pl_turn_to_opponent(fighter, ANGLE_180);
    } else {
        pl_turn_to_opponent(fighter, 0xAAA);
    }
    dx = fighter->pos.x - fighter->opponent->pos.x;
    dz = fighter->pos.z - fighter->opponent->pos.z;
    dist = math_signed_sqrt(dx * dx + dz * dz);
    if (dist > 50.0f) {
        dist = 50.0f;
    }
    dist /= (float)fighter->timer / 2.0f + 1.0f;
    fighter->vel.z = math_cos_angle16(fighter->rot.y) * dist;
    fighter->vel.x = math_sin_angle16(fighter->rot.y) * dist;
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (++fighter->timer >= 36) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 102);
        fx_spawn_on_player_model_part(
            fighter->slot, 1, 5,
            (ResModel *)(((char *)g_spr_bank_player_fx) + (signed char)(fighter->slot * 24)), 6, 17,
            0, &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 19;
        fighter->acc.y = -3.0f;
        fighter->step2++;
    }
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 101);
    }
}

/* Dives. The landing shakes the camera and sends out a shock wave. */
void pl_ryoma_attack_kind68_phase2(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 103);
        fx_spawn_on_player_model_part(
            fighter->slot, 1, 5,
            (ResModel *)(((char *)g_spr_bank_player_fx) + (signed char)(fighter->slot * 24)), 6, 16,
            66, &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
        fx_spawn_ryoma_atk68_flash((GameObject *)fighter);
        cam_set_shake_ramp(20, 20);
        fighter->ground_mode = GROUND_STAND;
        fighter->step2++;
        fx_spawn_13((GameObject *)fighter);
        pl_spawn_hit_effect_with_se(fighter);
        snd_play_char_voice(fighter, 53);
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
}

/* Waits for the end of the motion with the sword in the ground. */
void pl_ryoma_attack_kind68_phase3(Fighter *fighter)
{
    fighter->hit_on[0] = 1;
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 104);
        fighter->key_frames_left = fighter->key_length = 30;
        if (fighter->power_form == 0)
            fighter->face[0][5].scale.z = 1.0f;
        else
            fighter->face[1][5].scale.z = 1.0f;
        fighter->ground_mode = GROUND_STAND;
        fighter->step2++;
    }
}

/* Waits for the end of the motion. */
void pl_ryoma_wait_anim_end_b(Fighter *fighter)
{
    if (pl_step_motion(fighter))
        pl_end_action_choose_state(fighter);
}

/* Power attacks 6 and 8, the leap that ends with the sword in the ground: phase dispatcher. */
void pl_ryoma_attack_kind68(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_ryoma_attack_kind68_phase0(fighter);
        break;
    case 1:
        pl_ryoma_attack_kind68_phase1(fighter);
        break;
    case 2:
        pl_ryoma_attack_kind68_phase2(fighter);
        break;
    case 3:
        pl_ryoma_attack_kind68_phase3(fighter);
        break;
    case 4:
        pl_ryoma_wait_anim_end_b(fighter);
        break;
    }
}

/* Ryoma power attack 3: starts a hop slash */
void pl_ryoma_attack_kind3_start_slash(Fighter *fighter)
{
    fighter->vel.x = fighter->vel.z = 0.0f;
    fighter->vel.y = 10.0f;
    fighter->acc.y = -0.399999976f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 99);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->step2 = (fighter->slot, 1);
}

/* First slash: spends 360 gauge. */
void pl_ryoma_attack_kind3_phase0(Fighter *fighter)
{
    pl_ryoma_attack_kind3_start_slash(fighter);
    fighter->count_a = 0;
    if ((fighter->power_gauge -= 360.0f) < 0) {
        fighter->power_gauge = 0;
    }
}

/* Ryoma power attack 3, phase 1: slash effects by frame */
void pl_ryoma_attack_kind3_phase1(Fighter *fighter)
{
    fighter->timer++;
    if (fighter->timer == 1) {
        fighter->face[1][2].active = 0;
        fighter->effect_flag_c = 3;
    } else if (fighter->timer == 9) {
        if (!fighter->power_form) {
            fx_spawn_on_player_part(fighter->slot, 1, 17, 1, 18, 66, &k_ryoma_blade_trail_from,
                                    &k_ryoma_blade_trail_to);
        } else {
            fx_spawn_on_player_part(fighter->slot, 1, 26, 1, 18, 66,
                                    &k_ryoma_power_blade_trail_from, &k_ryoma_power_blade_trail_to);
        }
        if (!fighter->power_form) {
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 18, 82, &k_ryoma_part5_trail_from,
                                    &k_ryoma_part5_trail_to);
        } else {
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 18, 82, &k_ryoma_power_part5_trail_from,
                                    &k_ryoma_power_part5_trail_to);
        }
    } else if (fighter->timer == 56) {
        fighter->face[1][2].active = 1;
        fighter->effect_flag_c = 0;
    } else if (fighter->timer == 40) {
    } else if (fighter->timer > 30 && (fighter->pressed & BTN_X) && fighter->count_a < 4) {
        pl_ryoma_attack_kind3_start_slash(fighter);
        if ((fighter->power_gauge -= 360.0f) < 0) {
            fighter->power_gauge = 0;
        }
        fighter->count_a++;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    pl_apply_motion_translation(fighter);
    if (pl_landed(fighter, 0.0f) && fighter->vel.y < 0.0f) {
        fx_spawn_eight_point_effect(fighter->slot, &fighter->pos);
        pl_change_state(fighter, PL_STATE_LAND, 0);
        return;
    }
    if (fighter->timer == 15) {
        fx_spawn_11((GameObject *)fighter);
        fighter->vel.y = 10.0f;
        fighter->acc.y = fighter->gravity;
    }
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Power attack 3, up to five slashes in the air: phase dispatcher. */
void pl_ryoma_attack_kind3(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_ryoma_attack_kind3_phase0(fighter);
        break;
    case 1:
        pl_ryoma_attack_kind3_phase1(fighter);
        break;
    }
}

/* Tests held attack buttons for Ryoma specials */
int pl_ryoma_buttons_held(Fighter *fighter, int mask)
{
    if (mask & fighter->held) {
        return 1;
    }
    return 0;
}

/* Puts the hand on the sword. count_c stays 1 as long as Y is held, count_a is the number of repeats left. */
void pl_ryoma_attack_kind2_phase0(Fighter *fighter)
{
    pl_turn_to_opponent(fighter, ANGLE_180);
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 105);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->count_a = 2;
    fighter->count_b = 0;
    fighter->count_c = (fighter->count_b, 1);
    fighter->step2++;
    fighter->effect_flag_b = 2;
    fighter->effect_flag_c = 3;
    ((Joint *)fighter->body)[96].active = (fighter->count_b, 1);
    ((Joint *)fighter->body)[70].active = (fighter->count_b, 1);
    if (fighter->count_c) {
        if (!pl_ryoma_buttons_held(fighter, BTN_Y)) {
            fighter->count_c = 0;
        }
    }
}

/* Spawns blade trail effects from a frame table */
void pl_ryoma_step_blade_trail_table(Fighter *fighter, AtkStep *steps)
{
    fighter->timer++;
    if (fighter->timer == steps[fighter->count_b].frame) {
        fighter->effect_flag_b = steps[fighter->count_b].f4;
        fighter->effect_flag_c = steps[fighter->count_b].f8;
        ((Joint *)fighter->body)[96].active = steps[fighter->count_b].fc;
        ((Joint *)fighter->body)[70].active = steps[fighter->count_b].f10;
        fighter->count_b++;
    }
}

/* Waits for the end of the crouch. */
void pl_ryoma_attack_kind2_phase1(Fighter *fighter)
{
    if (fighter->count_c) {
        if (!pl_ryoma_buttons_held(fighter, BTN_Y)) {
            fighter->count_c = 0;
        }
    }
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 110);
        fighter->step2++;
        fighter->effect_flag_b = 3;
        fighter->effect_flag_c = 3;
        ((Joint *)fighter->body)[96].active = 0;
        ((Joint *)fighter->body)[70].active = 0;
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    }
}

/* Waits with the hand on the sword and turns slowly with the opponent. Letting go of Y, or an empty gauge, draws
   the sword: 240 gauge. */
void pl_ryoma_attack_kind2_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->ground_contact <= 0.0f && fighter->special_flag != PUSH_OFF) {
        fighter->vel.y += fighter->gravity;
    } else {
        fighter->vel.y = 0.0f;
    }
    pl_apply_velocity(fighter);
    if (fighter->power_gauge > 0) {
        if (fighter->count_c && !pl_ryoma_buttons_held(fighter, BTN_Y)) {
            fighter->count_c = 0;
        }
    } else {
        fighter->count_c = 0;
    }
    if (fighter->count_c) {
        pl_turn_to_opponent(fighter, 0x16C);
    } else {
        fx_spawn_ryoma_atk2_flash((GameObject *)fighter);
        pl_start_motion(fighter, MOT_BANK_ATTACK, 111);
        fighter->step2++;
        fighter->step3 = 0;
        if ((fighter->power_gauge -= 240.0f) < 0) {
            fighter->power_gauge = 0;
        }
    }
}

/* The cut: a wave leaves in frame 8 at three distances. A press of Y repeats it up to two times for 240 gauge
   each. */
void pl_ryoma_attack_kind2_phase3(Fighter *fighter)
{
    pl_ryoma_step_blade_trail_table(fighter, k_ryoma_attack2_trail_steps);
    if (fighter->timer < 7) {
        pl_turn_to_opponent(fighter, 0x16C);
    }
    if (fighter->timer == 8) {
        ((Joint *)fighter->body)[77].scale.z = 2.0f;
        fx_spawn_ryoma_joint_flash((GameObject *)fighter);
        fx_spawn_12(fighter, 9, 0, 75.0f);
        fx_spawn_12(fighter, 9, 0, 150.0f);
        fx_spawn_12(fighter, 9, 0, 225.0f);
    }
    if (fighter->timer == 10) {
        ((Joint *)fighter->body)[77].scale.z = 1.0f;
    }
    if (fighter->pressed & BTN_Y) {
        fighter->step3 = 1;
    }
    if (fighter->step3 && fighter->timer > 12 && fighter->timer < 15 && fighter->count_a) {
        fighter->step3 = 0;
        fighter->count_a--;
        fighter->timer = -10;
        fighter->count_b = 0;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 111);
        fighter->key_frames_left = fighter->key_length = 10;
        pl_turn_to_opponent(fighter, ANGLE_180);
        if ((fighter->power_gauge -= 240.0f) < 0) {
            fighter->power_gauge = 0;
        }
    } else {
        if (0U) { /* no effect: steers SHC's registers */
        }
        pl_apply_motion_translation(fighter);
        if (pl_step_motion(fighter)) {
            pl_start_motion(fighter, MOT_BANK_ATTACK, 112);
            fighter->effect_flag_b = 2;
            fighter->effect_flag_c = 3;
            fighter->step2++;
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        }
    }
}

/* Puts the sword away. */
void pl_ryoma_attack_kind2_phase4(Fighter *fighter)
{
    pl_ryoma_step_blade_trail_table(fighter, k_ryoma_attack2_trail_steps);
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Power attack 2, the drawn sword that cuts at a distance: phase dispatcher. */
void pl_ryoma_attack_kind2(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_ryoma_attack_kind2_phase0(fighter);
        break;
    case 1:
        pl_ryoma_attack_kind2_phase1(fighter);
        break;
    case 2:
        pl_ryoma_attack_kind2_phase2(fighter);
        break;
    case 3:
        pl_ryoma_attack_kind2_phase3(fighter);
        break;
    case 4:
        pl_ryoma_attack_kind2_phase4(fighter);
        break;
    }
}

/* Drops forward to the ground with the hand on the sword. */
void pl_ryoma_attack_kind4_phase0(Fighter *fighter)
{
    pl_turn_to_opponent(fighter, ANGLE_180);
    fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 15.0f;
    fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 15.0f;
    fighter->vel.y = -40.0f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 106);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2++;
    fighter->effect_flag_b = 3;
    fighter->effect_flag_c = 3;
    ((Joint *)fighter->body)[96].active = 0;
    ((Joint *)fighter->body)[70].active = 0;
    fighter->timer = 0;
    fighter->count_a = 2;
    fighter->count_b = 0;
    fighter->count_c = (fighter->count_b, 1);
    fx_spawn_ryoma_spin_flash((GameObject *)fighter);
}

/* Falls until the landing. */
void pl_ryoma_attack_kind4_phase1(Fighter *fighter)
{
    if (fighter->count_c) {
        if (!pl_ryoma_buttons_held(fighter, BTN_Y)) {
            fighter->count_c = 0;
        }
    }
    pl_apply_velocity(fighter);
    pl_apply_motion_translation(fighter);
    if (pl_landed(fighter, 0.0f) && fighter->vel.y < 0.0f) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 107);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_spawn_hit_effect_with_se(fighter);
        fighter->step2++;
        fighter->ground_mode = GROUND_STAND;
        pl_turn_to_opponent(fighter, ANGLE_180);
        return;
    }
    pl_step_motion(fighter);
}

/* Waits for the end of the landing motion. */
void pl_ryoma_attack_kind4_phase2(Fighter *fighter)
{
    if (fighter->count_c) {
        if (!pl_ryoma_buttons_held(fighter, BTN_Y)) {
            fighter->count_c = 0;
        }
    }
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 110);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_b = 3;
        fighter->effect_flag_c = 3;
        ((Joint *)fighter->body)[96].active = 0;
        ((Joint *)fighter->body)[70].active = 0;
        fighter->step2++;
        fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    }
}

/* Waits with the hand on the sword until Y is let go or the gauge is empty, then draws for 240 gauge. */
void pl_ryoma_attack_kind4_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->ground_contact <= 0.0f && fighter->special_flag != PUSH_OFF) {
        fighter->vel.y += fighter->gravity;
    } else {
        fighter->vel.y = 0.0f;
    }
    pl_apply_velocity(fighter);
    if (fighter->power_gauge > 0) {
        if (fighter->count_c && !pl_ryoma_buttons_held(fighter, BTN_Y)) {
            fighter->count_c = 0;
        }
    } else {
        fighter->count_c = 0;
    }
    if (fighter->count_c) {
        pl_turn_to_opponent(fighter, 0x16C);
    } else {
        fx_spawn_ryoma_atk2_flash((GameObject *)fighter);
        pl_start_motion(fighter, MOT_BANK_ATTACK, 111);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step2++;
        fighter->step3 = 0;
        if ((fighter->power_gauge -= 240.0f) < 0) {
            fighter->power_gauge = 0;
        }
    }
}

/* The cut, as in attack 2. */
void pl_ryoma_attack_kind4_phase4(Fighter *fighter)
{
    pl_ryoma_step_blade_trail_table(fighter, k_ryoma_attack2_trail_steps);
    if (fighter->timer <= 8) {
        pl_turn_to_opponent(fighter, 0x16C);
    }
    if (fighter->timer == 8) {
        ((Joint *)fighter->body)[77].scale.z = 2.0f;
        fx_spawn_ryoma_joint_flash((GameObject *)fighter);
        fx_spawn_12(fighter, 9, 1, 75.0f);
        fx_spawn_12(fighter, 9, 1, 150.0f);
        fx_spawn_12(fighter, 9, 1, 225.0f);
    }
    if (fighter->timer == 10) {
        ((Joint *)fighter->body)[77].scale.z = 1.0f;
    }
    if (fighter->pressed & BTN_Y) {
        fighter->step3 = 1;
    }
    if (fighter->step3 && fighter->timer > 12 && fighter->timer < 15 && fighter->count_a) {
        fighter->step3 = 0;
        fighter->count_a--;
        fighter->timer = -10;
        fighter->count_b = 0;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 111);
        fighter->key_frames_left = fighter->key_length = 10;
        pl_turn_to_opponent(fighter, ANGLE_180);
        if ((fighter->power_gauge -= 240.0f) < 0) {
            fighter->power_gauge = 0;
        }
    } else {
        if (0U) { /* no effect: steers SHC's registers */
        }
        pl_apply_motion_translation(fighter);
        if (pl_step_motion(fighter)) {
            pl_start_motion(fighter, MOT_BANK_ATTACK, 112);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->effect_flag_b = 2;
            fighter->effect_flag_c = 3;
            fighter->step2++;
        }
    }
}

/* Puts the sword away. */
void pl_ryoma_attack_kind4_phase5(Fighter *fighter)
{
    pl_ryoma_step_blade_trail_table(fighter, k_ryoma_attack2_trail_steps);
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Power attack 4: attack 2 started in the air. It drops to the ground first. */
void pl_ryoma_attack_kind4(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_ryoma_attack_kind4_phase0(fighter);
        break;
    case 1:
        pl_ryoma_attack_kind4_phase1(fighter);
        break;
    case 2:
        pl_ryoma_attack_kind4_phase2(fighter);
        break;
    case 3:
        pl_ryoma_attack_kind4_phase3(fighter);
        break;
    case 4:
        pl_ryoma_attack_kind4_phase4(fighter);
        break;
    case 5:
        pl_ryoma_attack_kind4_phase5(fighter);
        break;
    }
}

/* Starts the motion and draws the long blade. */
void pl_ryoma_attack_kind5_phase0(Fighter *fighter)
{
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 108);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->count_a = 0;
    fighter->count_b = 0;
    fighter->effect_flag_b = 2;
    fighter->effect_flag_c = 3;
    ((Joint *)fighter->body)[72].active = 0;
    fighter->step2++;
}

/* Both fighters freeze in frame 25, then a spray of blades leaves every 5 frames from 35 to 135. */
void pl_ryoma_attack_kind5_phase1(Fighter *fighter)
{
    fighter->timer++;
    if (fighter->timer == 26) {
        if (!fighter->power_form) {
            fx_spawn_on_player_part(fighter->slot, 1, 17, 1, 112, 66, &k_ryoma_blade_trail_from,
                                    &k_ryoma_blade_trail_to);
        } else {
            fx_spawn_on_player_part(fighter->slot, 1, 26, 1, 112, 66,
                                    &k_ryoma_power_blade_trail_from, &k_ryoma_power_blade_trail_to);
        }
    }
    if (fighter->timer == 25) {
        pl_start_hit_freeze(fighter, 0);
        fx_spawn_ryoma_owner_flash(fighter, 115);
    }
    if (fighter->timer > 31 && fighter->timer < 136 && fighter->timer % 5 == 0) {
        fx_spawn_ryoma_spray((GameObject *)fighter, fighter->timer & 3);
        snd_play_char_voice(fighter, 51);
    }
    if (fighter->timer == 140) {
        ((Joint *)fighter->body)[72].active = 1;
        fighter->effect_flag_b = 0;
        fighter->effect_flag_c = 0;
        fighter->step2++;
        fighter->timer = 60;
    }
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Holds the pose for 60 frames, then ends with the motion. */
void pl_ryoma_attack_kind5_phase2(Fighter *fighter)
{
    if (fighter->timer) {
        fighter->timer--;
    } else {
        pl_apply_motion_translation(fighter);
        if (pl_step_motion(fighter)) {
            pl_end_action_choose_state(fighter);
        }
    }
}

/* Power attack 5, the storm of blades on the ground: phase dispatcher. */
void pl_ryoma_attack_kind5(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_ryoma_attack_kind5_phase0(fighter);
        break;
    case 1:
        pl_ryoma_attack_kind5_phase1(fighter);
        break;
    case 2:
        pl_ryoma_attack_kind5_phase2(fighter);
        break;
    }
}

/* Starts the motion in the air and draws the long blade. */
void pl_ryoma_attack_kind7_phase0(Fighter *fighter)
{
    float zero = 0.0f;

    fighter->vel.z = zero;
    fighter->vel.x = zero;
    fighter->vel.y = zero;
    fighter->acc.y = -0.29999998f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 109);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->count_a = 0;
    fighter->count_b = 0;
    fighter->step2++;
    fighter->effect_flag_b = 2;
    fighter->effect_flag_c = 3;
    ((Joint *)fighter->body)[72].active = 0;
}

/* Same as attack 5, floating up and down in the air. */
void pl_ryoma_attack_kind7_phase1(Fighter *fighter)
{
    fighter->timer++;
    if (fighter->timer == 26) {
        if (!fighter->power_form) {
            fx_spawn_on_player_part(fighter->slot, 1, 17, 1, 112, 66, &k_ryoma_blade_trail_from,
                                    &k_ryoma_blade_trail_to);
        } else {
            fx_spawn_on_player_part(fighter->slot, 1, 26, 1, 112, 66,
                                    &k_ryoma_power_blade_trail_from, &k_ryoma_power_blade_trail_to);
        }
    }
    fighter->vel.y = fighter->timer & 32 ? 2.3f : -2.0f;
    pl_apply_velocity(fighter);
    if (fighter->timer == 25) {
        pl_start_hit_freeze(fighter, 0);
        fx_spawn_ryoma_owner_flash(fighter, 115);
    }
    if (fighter->timer > 31 && fighter->timer < 136 && fighter->timer % 5 == 0) {
        fx_spawn_ryoma_spray((GameObject *)fighter, fighter->timer & 3);
        snd_play_char_voice(fighter, 51);
    }
    if (fighter->timer == 140) {
        ((Joint *)fighter->body)[72].active = 1;
        fighter->effect_flag_b = 0;
        fighter->effect_flag_c = 0;
        fighter->step2++;
        fighter->count_a = 60;
    }
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Floats on until frame 208, then a last hop and the fall. */
void pl_ryoma_attack_kind7_phase2(Fighter *fighter)
{
    fighter->timer++;
    if (fighter->timer < 208) {
        fighter->vel.y = fighter->timer & 32 ? 2.3f : -2.0f;
        pl_apply_velocity(fighter);
    } else if (fighter->timer == 208) {
        fighter->vel.y = 19.0f;
        fighter->acc.y = -1.0f;
        if (0U) { /* no effect: steers SHC's registers */
        }
        pl_apply_velocity(fighter);
    } else {
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
    }
    if (fighter->count_a) {
        fighter->count_a--;
    } else {
        pl_apply_motion_translation(fighter);
        if (pl_step_motion(fighter)) {
            pl_end_action_choose_state(fighter);
        }
    }
}

/* Power attack 7, the storm of blades in the air: phase dispatcher. */
void pl_ryoma_attack_kind7(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_ryoma_attack_kind7_phase0(fighter);
        break;
    case 1:
        pl_ryoma_attack_kind7_phase1(fighter);
        break;
    case 2:
        pl_ryoma_attack_kind7_phase2(fighter);
        break;
    }
}

/* Sets both effect flags when the frame of the next cue in a table is reached, and goes on to the cue after it. */
void pl_ryoma_cue_table_next(Fighter *fighter, signed char *cue, short frame, short *idx)
{
    if (*cue == frame) {
        fighter->effect_flag_b = *++cue;
        cue++;
        fighter->effect_flag_c = *cue;
        ++*idx;
    }
}

/* Result pose (state 21, not 11). step2 picks the motion, 0 and 1 are the winning poses with flower petals. Pose 0 changes the left hand and the extra part by a table. In pose 1 the blade disappears at frame 159, in the losing poses the sword is
   lost at frame 34; g_region_variant 1 leaves out the blade and the effect that rises there. */
void pl_ryoma_state11_update(Fighter *fighter)
{
    int i;
    int mode;

    switch (fighter->step) {
    case 0:
        switch (fighter->step2) {
        case 0:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A);
            fighter->effect_flag_c = 1;
            fx_spawn_ryoma_st11_sparks((GameObject *)fighter);
            for (i = 0; i < 12; i++) {
                fx_spawn_ryoma_state11_petals((GameObject *)fighter);
            }
            break;
        case 1:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_B);
            fighter->effect_flag_b = 3;
            fighter->effect_flag_c = 2;
            ((Joint *)((char *)&((Joint *)fighter->body)[40] + (short)(fighter->power_form * 5280)))
                ->active = 0;
            for (i = 0; i < 12; i++) {
                fx_spawn_ryoma_state11_petals((GameObject *)fighter);
            }
            break;
        case 2:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_B_NEXT);
            fighter->effect_flag_c = 1;
            break;
        default:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A_NEXT);
            break;
        }
        ((Joint *)fighter->body)[45].active = 1;
        ((Joint *)fighter->body)[75].active = 1;
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
        fighter->count_b = 0;
        fighter->count_c = 0;
        break;
    case 1:
        pl_step_motion(fighter);
        fighter->count_b++;
        mode = g_region_variant;
        switch (fighter->step2) {
        case 0:
            pl_ryoma_cue_table_next(fighter,
                                    (signed char *)(k_ryoma_state11_cues[(char)fighter->count_c]),
                                    fighter->count_b, &fighter->count_c);
            break;
        case 1:
            if (fighter->count_b == 159) {
                if (mode != 1) {
                    if (fighter->power_form == 0) {
                        ((Joint *)fighter->body)[47].scale.z = 0.0f;
                    } else {
                        ((Joint *)fighter->body)[77].scale.z = 0.0f;
                    }
                }
            }
            break;
        case 2:
            break;
        default:
            if (fighter->count_b == 34) {
                if (mode != 1) {
                    fx_spawn_ryoma_st11_rising(fighter);
                }
                if (fighter->power_form == 0) {
                    ((Joint *)fighter->body)[45].active = 0;
                } else {
                    ((Joint *)fighter->body)[75].active = 0;
                }
            }
            break;
        }
        break;
    }
}

/* Ryoma entrance (state 22): start */
void pl_ryoma_state12_init(Fighter *fighter)
{
    if (!fighter->step2) {
        pl_start_motion(fighter, MOT_BANK_SCENE, MOT_ENTRANCE_A);
        if (!fighter->power_form) {
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 100, 82, &k_ryoma_part5_trail_from,
                                    &k_ryoma_part5_trail_to);
        } else {
            fx_spawn_on_player_part(fighter->slot, 1, 5, 1, 100, 82,
                                    &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
        }
        fighter->step2 = 0;
    } else {
        fx_spawn_ryoma_spinning_triplet(fighter);
        pl_start_motion(fighter, MOT_BANK_SCENE, MOT_ENTRANCE_B);
        fighter->step2 = 1;
        fighter->effect_flag_b = 2;
        fighter->effect_flag_c = 3;
        fighter->count_b = 0;
        fighter->count_c = 0;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step++;
}

/* Ryoma entrance (state 22): step without the transformation effects */
void pl_ryoma_state12_form0_step(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
        pl_timer_arm_forever(fighter);
    }
}

/* Ryoma entrance (state 22): step with the transformation effects */
void pl_ryoma_state12_form1_step(Fighter *fighter)
{
    fighter->count_b++;
    pl_ryoma_cue_table_next(fighter, (signed char *)(k_ryoma_state12_cues[(char)fighter->count_c]),
                            fighter->count_b, &fighter->count_c);
    if (fighter->count_b == 37) {
        if (!fighter->power_form) {
            fx_spawn_on_player_part(fighter->slot, 1, 17, 1, 28, 66, &k_ryoma_blade_trail_from,
                                    &k_ryoma_blade_trail_to);
        } else {
            fx_spawn_on_player_part(fighter->slot, 1, 26, 1, 28, 66,
                                    &k_ryoma_power_blade_trail_from, &k_ryoma_power_blade_trail_to);
        }
    }
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
        pl_timer_arm_forever(fighter);
    }
}

/* Entrance. (It is state 22, not 12.) */
void pl_ryoma_state12_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_ryoma_state12_init(fighter);
        break;
    case 1:
        switch (fighter->step2) {
        case 0:
            pl_ryoma_state12_form0_step(fighter);
            break;
        default:
            pl_ryoma_state12_form1_step(fighter);
            break;
        }
        break;
    }
}

/* Ryoma character action (state 33): start */
void pl_ryoma_state31_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_SCENE, MOT_CHAR_ACTION);
    fighter->effect_flag_b = 0;
    fighter->effect_flag_c = 1;
    fighter->count_b = 0;
    fighter->count_c = 0;
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2++;
}

/* Ryoma character action (state 33): step */
void pl_ryoma_state31_step(Fighter *fighter)
{
    fighter->count_b++;
    pl_ryoma_cue_table_next(fighter, (signed char *)(k_ryoma_state31_cues[(char)fighter->count_c]),
                            fighter->count_b, &fighter->count_c);
    if (fighter->count_b == 21) {
        fx_spawn_ryoma_joint_trail(fighter, 78);
    }
    if (pl_step_motion(fighter)) {
        fighter->step++;
    }
}

/* Character action (state 33). */
void pl_ryoma_state31_update(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_ryoma_state31_init(fighter);
        break;
    case 1:
        pl_ryoma_state31_step(fighter);
        break;
    }
}

/* Reads the throw command. The tests go from the most special one down; 99 means no throw. */
int pl_ryoma_check_special_input(Fighter *fighter)
{
    if (pl_detect_special_input(fighter, &k_ryoma_check_special_input_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(fighter, &k_ryoma_check_special_input_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(fighter, &k_ryoma_check_special_input_commands[2])) {
        return 2;
    }
    return 99;
}

/* State 28, the thrower's side: runs the throw of special_index. */
void pl_ryoma_special_move_dispatch(Fighter *fighter)
{
    g_pl_ryoma_special_tbl[fighter->special_index](fighter);
}
