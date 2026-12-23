/* @unit 0c0a11f4-0c0a16bc -extra=a=400 */
#include "game/globals.h"

typedef struct {
    char p0[6];
    unsigned char f06;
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
#define RND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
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

void pl_enter_state_17(Fighter *pl)
{
    Vec3 d;

    pl->state_id = 17;
    pl->ground_mode = 0;
    pl_start_motion(pl, 0, 48);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    d.x = pl->vel.x;
    d.z = pl->vel.z;
    d.y = 0.0f;
    math_vec3_normalize(&d);
    pl->vel.x = d.x;
    pl->vel.z = d.z;
    pl->vel.y = 0.0f;
    pl->acc.x = pl->acc.y = pl->acc.z = 0.0f;
    if (d.x == 0.0f)
        d.x = 1e-6f;
    pl->rot.y = math_atan_angle16(-d.z / d.x);
    if (d.x < 0.0f)
        pl->rot.y += 0x8000;
    pl->rot.y = (unsigned short)(pl->rot.y + 0x4000);
    snd_play_jump_se(pl->slot, 1);
    if (RND(2))
        snd_play_high_jump_se(pl->slot, 0);
}

void pl_enter_state_18(Fighter *pl)
{
    pl->state_id = 18;
    pl->ground_mode = 0;
    if (RND(2))
        pl_start_motion(pl, 3, 2);
    else
        pl_start_motion(pl, 3, 3);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->timer = 60;
}

void pl_enter_state_19(Fighter *pl)
{
    pl->state_id = 19;
    pl->ground_mode = 0;
    pl_start_motion(pl, 1, 82);
}

void pl_enter_state_21(Fighter *pl, char step)
{
    pl->state_id = 21;
    pl->ground_mode = 0;
    pl_reset_combo_counter(pl);
    pl->f7228 = 0;
    pl->f7226 = 0;
    pl_clear_tint_flag(pl);
    pl->f7225 = 0;
    pl_reset_pose(pl);
    pl->effect_flag_a = 0;
    pl->effect_flag_b = 0;
    pl->effect_flag_c = 0;
    pl->held_kind = 0;
    pl->held_obj = 0;
    pl->step2 = step;
}

void pl_enter_state_22(Fighter *pl, char step)
{
    pl->state_id = 22;
    pl->ground_mode = 0;
    pl->step2 = step;
}

void pl_enter_state_23(Fighter *pl)
{
    pl->state_id = 23;
    pl->vel.x = pl->vel.y = pl->vel.z = 0.0f;
    pl->acc.x = pl->acc.y = pl->acc.z = 0.0f;
    pl->f7225 = 0;
    pl_reset_pose(pl);
    pl->effect_flag_a = 0;
    pl->effect_flag_b = 0;
    pl->effect_flag_c = 0;
    if (((int)pl->held_obj))
        ((Fighter *)((int)pl->held_obj))->visible = 0;
    if (!pl->power_form) {
        pl_vib_start_preset(pl, 12);
        fx_spawn_state23_ring_group((GameObject *)pl);
        cam_request_mode(21, pl->slot, 112);
        snd_play_side_se(pl->slot, 19);
        pl->rot.y = ((Cams *)g_cam_records)->rec[1].f64;
        snd_play_char_voice(pl, pl->slot == 0 ? 22 : 23);
        switch (pl->chara) {
        case 1:
            if (pl->ground_mode != 2) {
                pl_start_motion(pl, 3, 8);
                pl->count_a = 34;
            } else {
                pl_start_motion(pl, 3, 11);
                pl->motion_dirty_a = 0;
                pl->motion_dirty_b = 5;
                pl->count_a = 30;
            }
            break;
        case 2:
            pl_start_motion(pl, 3, 8);
            pl->count_a = 70;
            break;
        case 3:
            pl_start_motion(pl, 3, 8);
            pl->count_a = 49;
            break;
        case 5:
            if (pl->ground_mode != 2) {
                pl_start_motion(pl, 3, 8);
                pl->count_a = 61;
            } else {
                pl_start_motion(pl, 3, 11);
                pl->count_a = 58;
            }
            break;
        case 6:
            if (pl->ground_mode != 2) {
                pl_start_motion(pl, 3, 8);
                pl->count_a = 61;
            } else {
                pl_start_motion(pl, 3, 11);
                pl->count_a = 61;
            }
            break;
        case 7:
            if (pl->ground_mode != 2) {
                pl_start_motion(pl, 3, 8);
                pl->count_a = 41;
            } else {
                pl_start_motion(pl, 3, 11);
                pl->count_a = 39;
            }
            break;
        case 0:
        case 4:
        default:
            if (pl->ground_mode != 2) {
                pl_start_motion(pl, 3, 8);
                if (pl->chara == 4)
                    pl->count_a = 70;
                else
                    pl->count_a = 60;
            } else {
                pl_start_motion(pl, 3, 11);
                pl->count_a = 60;
            }
            break;
        case 9:
            if (pl->ground_mode != 2) {
                pl_start_motion(pl, 3, 8);
                pl->count_a = 60;
            } else {
                pl_start_motion(pl, 3, 11);
                pl->count_a = 60;
            }
            break;
        }
        pl->timer = 130;
        pl->f720c = 60;
        pl->step = 0;
        pl->opponent->f7232 = 1;
        g_pl_hit_freeze_timer.v = pl->timer;
        fxslot_start_dim(g_pl_hit_freeze_timer.v);
    } else {
        if (pl->chara == 1)
            pl->effect_flag_c = 1;
        pl->count_a = 1;
        pl->count_b = 1;
        pl_start_motion(pl, 3, 9);
        pl->held_kind = 0;
        pl->held_obj = 0;
        pl->timer = 120;
        pl->f720c = 40;
        pl->step = 1;
    }
}

void pl_set_power_form_on(Fighter *pl)
{
    pl->power_form = 1;
    pl_reset_model_parts(pl);
    pl->power_gauge = 2400;
}

void pl_set_power_form_off(Fighter *pl)
{
    pl->power_form = 0;
    pl_reset_model_parts(pl);
    pl->power_gauge = 0;
}
