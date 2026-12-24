/* @unit 0c0a11f4-0c0a16bc -extra=a=400 */
/* Start of the states 17 to 23, and the switch between normal and power form. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    char p0[6];
    unsigned char reaction;
    char p7[3];
    unsigned char f0a;
    unsigned char f0b;
    char pc[3];
    signed char f0f;
} Hit;
#define PLAYER(n) ((Pl *)(g_players + (unsigned short)((n)*0x72D0)))
extern signed char pl_step_motion(Fighter *);
extern void pl_step_motion_owner(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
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
#define RND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
extern float math_rand_float(void);
typedef struct {
    char p0[0x64];
    int f64;
    char p68[0xB0 - 0x68];
} Cam;
typedef struct {
    Cam rec[2];
} Cams;
typedef struct {
    short v;
} SW;
extern SW g_pl_hit_freeze_timer;
extern void math_vec3_normalize(Vec3 *v);
extern int math_atan_angle16(float t);
extern void snd_play_jump_se(int id, int n);
extern void snd_play_high_jump_se(int id, int n);
extern void pl_reset_combo_counter(Fighter *pl);
extern void pl_clear_tint_flag(Fighter *pl);
extern void pl_reset_pose(Fighter *pl);
extern void pl_vib_start_preset(void *, int);
extern void fx_spawn_state23_ring_group(GameObject *);
extern void cam_request_mode(int mode, int id, int n);
extern void fxslot_start_dim(int n);
extern void pl_reset_model_parts(Fighter *pl);

/* Vault: turns into the direction of the run. */
void pl_enter_state_17(Fighter *fighter)
{
    Vec3 dir;

    fighter->state_id = PL_STATE_VAULT;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_BASIC, MOT_VAULT_START);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    dir.x = fighter->vel.x;
    dir.z = fighter->vel.z;
    dir.y = 0.0f;
    math_vec3_normalize(&dir);
    fighter->vel.x = dir.x;
    fighter->vel.z = dir.z;
    fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    if (dir.x == 0.0f)
        dir.x = 1e-6f;
    fighter->rot.y = math_atan_angle16(-dir.z / dir.x);
    if (dir.x < 0.0f)
        fighter->rot.y += ANGLE_180;
    fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_90);
    snd_play_jump_se(fighter->slot, 1);
    if (RND(2))
        snd_play_high_jump_se(fighter->slot, 0);
}

/* State 18: one of two poses by chance. */
void pl_enter_state_18(Fighter *fighter)
{
    fighter->state_id = 18;
    fighter->ground_mode = GROUND_STAND;
    if (RND(2))
        pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_A);
    else
        pl_start_motion(fighter, MOT_BANK_SCENE, MOT_RESULT_B);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 60;
}

/* State 19: breaks free of a hold. */
void pl_enter_state_19(Fighter *fighter)
{
    fighter->state_id = 19;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_BREAK_FREE);
}

/* Pose at the end of the round. */
void pl_enter_state_21(Fighter *fighter, char step)
{
    fighter->state_id = PL_STATE_RESULT_POSE;
    fighter->ground_mode = GROUND_STAND;
    pl_reset_combo_counter(fighter);
    fighter->status_timer = 0;
    fighter->status_effect = 0;
    pl_clear_tint_flag(fighter);
    fighter->push_frame = 0;
    pl_reset_pose(fighter);
    fighter->effect_flag_a = 0;
    fighter->effect_flag_b = 0;
    fighter->effect_flag_c = 0;
    fighter->held_kind = 0;
    fighter->held_obj = 0;
    fighter->step2 = step;
}

/* Pose at the start of the match. */
void pl_enter_state_22(Fighter *fighter, char step)
{
    fighter->state_id = PL_STATE_ENTRANCE;
    fighter->ground_mode = GROUND_STAND;
    fighter->step2 = step;
}

/* Change of form. To the power form: the opponent and the clock stand still for 130 frames, the screen dims, the
   camera takes over and the fighter turns to it. Each character has a motion for the ground and one for the air,
   and count_a is the frame at which the model changes. Back to the normal form: 120 frames without any of that. */
void pl_enter_state_23(Fighter *fighter)
{
    fighter->state_id = PL_STATE_POWER_CHANGE;
    fighter->vel.x = fighter->vel.y = fighter->vel.z = 0.0f;
    fighter->acc.x = fighter->acc.y = fighter->acc.z = 0.0f;
    fighter->push_frame = 0;
    pl_reset_pose(fighter);
    fighter->effect_flag_a = 0;
    fighter->effect_flag_b = 0;
    fighter->effect_flag_c = 0;
    if (((int)fighter->held_obj))
        ((Fighter *)((int)fighter->held_obj))->visible = 0;
    if (!fighter->power_form) {
        pl_vib_start_preset(fighter, 12);
        fx_spawn_state23_ring_group((GameObject *)fighter);
        cam_request_mode(21, fighter->slot, 112);
        snd_play_side_se(fighter->slot, SE_POWER_CHANGE);
        fighter->rot.y = ((Cams *)g_cam_records)->rec[1].f64;
        snd_play_char_voice(fighter, fighter->slot == 0 ? 22 : 23);
        switch (fighter->chara) {
        case CHARA_RYOMA:
            if (fighter->ground_mode != GROUND_AIR) {
                pl_start_motion(fighter, MOT_BANK_SCENE, MOT_POWER_ON);
                fighter->count_a = 34;
            } else {
                pl_start_motion(fighter, MOT_BANK_SCENE, 11);
                fighter->motion_dirty_a = 0;
                fighter->motion_dirty_b = 5;
                fighter->count_a = 30;
            }
            break;
        case CHARA_WANGTANG:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_POWER_ON);
            fighter->count_a = 70;
            break;
        case CHARA_JACK:
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_POWER_ON);
            fighter->count_a = 49;
            break;
        case CHARA_GARUDA:
            if (fighter->ground_mode != GROUND_AIR) {
                pl_start_motion(fighter, MOT_BANK_SCENE, MOT_POWER_ON);
                fighter->count_a = 61;
            } else {
                pl_start_motion(fighter, MOT_BANK_SCENE, 11);
                fighter->count_a = 58;
            }
            break;
        case CHARA_AYAME:
            if (fighter->ground_mode != GROUND_AIR) {
                pl_start_motion(fighter, MOT_BANK_SCENE, MOT_POWER_ON);
                fighter->count_a = 61;
            } else {
                pl_start_motion(fighter, MOT_BANK_SCENE, 11);
                fighter->count_a = 61;
            }
            break;
        case CHARA_ROUGE:
            if (fighter->ground_mode != GROUND_AIR) {
                pl_start_motion(fighter, MOT_BANK_SCENE, MOT_POWER_ON);
                fighter->count_a = 41;
            } else {
                pl_start_motion(fighter, MOT_BANK_SCENE, 11);
                fighter->count_a = 39;
            }
            break;
        case CHARA_FALCON:
        case CHARA_GUNROCK:
        default:
            if (fighter->ground_mode != GROUND_AIR) {
                pl_start_motion(fighter, MOT_BANK_SCENE, MOT_POWER_ON);
                if (fighter->chara == CHARA_GUNROCK)
                    fighter->count_a = 70;
                else
                    fighter->count_a = 60;
            } else {
                pl_start_motion(fighter, MOT_BANK_SCENE, 11);
                fighter->count_a = 60;
            }
            break;
        case CHARA_VALGAS:
            if (fighter->ground_mode != GROUND_AIR) {
                pl_start_motion(fighter, MOT_BANK_SCENE, MOT_POWER_ON);
                fighter->count_a = 60;
            } else {
                pl_start_motion(fighter, MOT_BANK_SCENE, 11);
                fighter->count_a = 60;
            }
            break;
        }
        fighter->timer = 130;
        fighter->throw_protect_timer = 60;
        fighter->step = 0;
        fighter->opponent->world_freeze = 1;
        g_pl_hit_freeze_timer.v = fighter->timer;
        fxslot_start_dim(g_pl_hit_freeze_timer.v);
    } else {
        if (fighter->chara == CHARA_RYOMA)
            fighter->effect_flag_c = 1;
        fighter->count_a = 1;
        fighter->count_b = 1;
        pl_start_motion(fighter, MOT_BANK_SCENE, MOT_POWER_OFF);
        fighter->held_kind = 0;
        fighter->held_obj = 0;
        fighter->timer = 120;
        fighter->throw_protect_timer = 40;
        fighter->step = 1;
    }
}

/* Switches to the model of the power form and fills the gauge (2400 frames). */
void pl_set_power_form_on(Fighter *fighter)
{
    fighter->power_form = 1;
    pl_reset_model_parts(fighter);
    fighter->power_gauge = 2400;
}

/* Switches to the normal model and empties the gauge. */
void pl_set_power_form_off(Fighter *fighter)
{
    fighter->power_form = 0;
    pl_reset_model_parts(fighter);
    fighter->power_gauge = 0;
}
