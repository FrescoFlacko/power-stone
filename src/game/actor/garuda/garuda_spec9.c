/* @unit 0c07cf8e-0c07d56c @fill 00 -extra=a=400 -macsave=1 */
#define OWN_snd_play_hit_se
#define OWN_snd_play_floor_impact_se
#define OWN_fx_spawn_hit_effect
#define OWN_fx_spawn_spark_rings
#define OWN_g_game_state
#define OWN_g_players
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_force_owner_state27
#define OWN_obj_place_linked_ahead
#define OWN_obj_set_owner_hit_record
#define OWN_pl_change_state
#define OWN_pl_landed
#define OWN_pl_start_hit_freeze
#define OWN_pl_start_motion
#define OWN_pl_start_motion_owner
#define OWN_pl_step_motion
#define OWN_pl_step_motion_owner
#define OWN_snd_play_char_voice
#define OWN_snd_play_side_se
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    float x, z;
} PosXZ;
extern Fighter g_players[2];
extern signed char pl_step_motion(Fighter *);
extern void pl_step_motion_owner(Fighter *);
extern void pl_start_motion(Fighter *, int, int);
extern void pl_start_motion_owner(Fighter *, int, int);
extern signed char pl_landed(Fighter *, float);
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
extern void snd_play_floor_impact_se(int, int);
extern void fx_spawn_garuda_throw_fx(void *, int);
extern GameState g_game_state;
extern void pl_start_hit_freeze(void *, int);
extern void fx_spawn_spark_rings(int id, Vec3 *pos, float a, float b);

void pl_garuda_special_id5_phase0(Fighter *pl)
{
    Vec3 v;

    obj_place_linked_ahead(pl, 0, 0.0f);
    pl_start_motion(pl, 4, 5);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl_start_motion_owner(pl->opponent, 4, 53);
    pl->opponent->motion_dirty_a = pl->opponent->motion_dirty_b = 1;
    pl->opponent->effect_flag_b = 1;
    pl->opponent->effect_flag_c = 1;
    if (!pl->opponent->power_form)
        pl->opponent->effect_flag_a = 1;
    thunk_math_mat_get_translate(&g_players[pl->slot].body[g_players[pl->slot].power_form][8], &v);
    fx_spawn_hit_effect(&v, &pl->rot, pl->slot, 1);
    fx_spawn_garuda_throw_fx(pl, 8);
    cam_request_mode_03(28, pl->slot);
    pl->vel.x = pl->vel.z = 0.0f;
    pl->acc.x = pl->acc.z = 0.0f;
    pl->vel.y = 60.0f;
    pl->acc.y = 0.0f;
    pl->timer = 40;
    pl->count_a = 1;
    pl->count_b = 2;
    pl->step++;
    pl->opponent->step2 = 5;
    pl->opponent->f0c = 0;
}

void pl_garuda_special_id5_phase1(Fighter *p)
{
    if (--p->count_a == 0) {
        pl_start_hit_freeze(p, 0);
    }
    if (--p->count_b == 0) {
        snd_play_char_voice(p, 28);
    }
    p->hit_on[2] = 2;
    p->opponent->hit_on[2] = 2;
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    p->opponent->pos = p->pos;
    if (--p->timer == 0) {
        pl_start_motion(p, 4, 6);
        pl_start_motion_owner(p->opponent, 4, 54);
        p->vel.x = p->vel.z = 0.0f;
        p->acc.x = p->acc.z = 0.0f;
        p->vel.y = -20.0f;
        p->acc.y = -1.0f;
        fx_spawn_garuda_throw_fx(p, 0);
        cam_request_mode_03(29, p->slot);
        p->f0f++;
        p->pos.x = k_garuda_special_id5_phase1_pos[g_game_state.stage * 2];
        p->pos.z = (k_garuda_special_id5_phase1_pos + g_game_state.stage * 2)[1];
        p->opponent->pos = p->pos;
        p->timer = 1;
        p->step++;
    }
}

void pl_garuda_special_id5_dive(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    p->opponent->pos = p->pos;
    if (p->pos.y <= 200.0f) {
        p->hit_on[2] = 0;
        p->opponent->hit_on[2] = 0;
    } else {
        p->hit_on[2] = 2;
        p->opponent->hit_on[2] = 2;
    }
    if (--p->timer == 0) {
        p->timer = (unsigned int)(math_rand_float() * 255.0f) % 2 + 1;
        fx_spawn_garuda_throw_fx(p, 1);
    }
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        obj_set_owner_hit_record(p, 56);
        cam_set_shake_ramp(60, 60);
        fx_spawn_garuda_throw_fx(p, 2);
        fx_spawn_garuda_throw_fx(p, 3);
        fx_spawn_garuda_throw_fx(p, 7);
        fx_spawn_spark_rings(p->slot, &p->pos, 1.0f, 200.0f);
        snd_play_floor_impact_se(p->slot, p->surface_type);
        snd_play_char_voice(p, 52);
        p->step++;
        p->opponent->f0c++;
    }
}

void pl_garuda_special_id5_finish(Fighter *p)
{
    if (p->motion_frame == 37) {
        obj_force_owner_state27(p, 56);
    }
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_garuda_special_id5(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_garuda_special_id5_phase0(p);
        break;
    case 1:
        pl_garuda_special_id5_phase1(p);
        break;
    case 2:
        pl_garuda_special_id5_dive(p);
        break;
    case 3:
        pl_garuda_special_id5_finish(p);
        break;
    }
}

void pl_garuda_special_id9_phase0(Fighter *p)
{
    Vec3 pos;

    p->opponent->pos = p->pos;
    p->opponent->rot.y = (unsigned short)(p->rot.y + 0x8000);
    pl_start_motion(p, 4, 8);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_start_motion_owner(p->opponent, 4, 55);
    p->opponent->motion_dirty_a = p->opponent->motion_dirty_b = 1;
    p->opponent->effect_flag_b = 1;
    p->opponent->effect_flag_c = 1;
    if (!p->opponent->power_form) {
        p->opponent->effect_flag_a = 1;
    }
    thunk_math_mat_get_translate(
        (Joint *)&g_players[p->slot].body[g_players[p->slot].power_form][8], &pos);
    fx_spawn_hit_effect(&pos, &p->rot, p->slot, 1);
    cam_request_mode_03(5, p->slot);
    p->step++;
    p->opponent->step2 = 9;
    p->opponent->f0c = 0;
}

void pl_garuda_special_id9_phase1(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    p->opponent->pos = p->pos;
    if (pl_landed(p, 0.0f)) {
        pl_start_motion(p, 4, 5);
        pl_start_motion_owner(p->opponent, 4, 53);
        cam_set_shake_ramp(30, 20);
        p->timer = 182;
        p->step++;
        p->opponent->f0c++;
    }
}

void pl_garuda_special_id9(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_garuda_special_id9_phase0(p);
        break;
    case 1:
        pl_garuda_special_id9_phase1(p);
        break;
    case 2:
        pl_garuda_special_id5_dive(p);
        break;
    case 3:
        pl_garuda_special_id5_finish(p);
        break;
    }
}
