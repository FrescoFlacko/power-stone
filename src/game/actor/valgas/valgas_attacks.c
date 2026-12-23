/* @unit 0c088290-0c089de8 @fill 00 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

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
extern void fx_spawn_on_player_model_part(char, int, int, ResModel *, int, int, int, Vec3 *, Vec3 *);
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

void pl_valgas_attack_dispatch(Fighter *pl)
{
    switch (pl->attack_kind) {
    case 1:
        pl_valgas_attack_type1(pl);
        break;
    case 2:
        pl_valgas_attack_type2(pl);
        break;
    case 3:
        pl_valgas_attack_type3(pl);
        break;
    case 4:
        pl_valgas_attack_type4(pl);
        break;
    case 5:
        pl_valgas_attack_type5(pl);
        break;
    case 6:
        pl_valgas_attack_type6(pl);
        break;
    case 7:
        pl_valgas_attack_type7(pl);
        break;
    case 8:
        pl_valgas_attack_type8(pl);
        break;
    }
}

void pl_valgas_attack_type1(Fighter *pl)
{
    switch (pl->step2) {
    case 0:
        pl_valgas_attack_type1_phase0(pl);
        break;
    case 1:
        pl_valgas_attack_type1_phase1(pl);
        break;
    case 2:
        pl_valgas_attack_type1_phase2(pl);
        break;
    case 3:
        pl_valgas_attack_type1_phase3(pl);
        break;
    case 4:
        pl_valgas_attack_type1_phase4(pl);
        break;
    }
}

void pl_valgas_attack_type1_phase0(Fighter *pl)
{
    if ((pl->power_gauge -= 240.0f) < 0)
        pl->power_gauge = 0;
    pl->rot.y = pl_angle_to_opponent(pl);
    pl->step2++;
    pl->vel.z = 0.0f;
    pl->vel.x = 0.0f;
    pl->acc.z = 0.0f;
    pl->acc.x = 0.0f;
    pl->vel.y = 0.0f;
    pl->ground_mode = 0;
    pl_start_motion(pl, 1, 96);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->timer = 18;
    pl->count_b = 0;
    pl->count_a = 0;
    fx_spawn_valgas_ground_flash(pl, 0);
    fx_spawn_valgas_impact_ring(pl, 0);
}

void pl_valgas_attack_type1_phase1(Fighter *pl)
{
    if (--pl->timer == 0) {
        pl->step2++;
        fx_spawn_trail_chain((GameObject *)pl, 0);
        pl->timer = 47;
        pl->count_a = 0;
    }
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    if (pl->key_flags)
        pl->step2++;
}

void pl_valgas_attack_type1_phase2(Fighter *pl)
{
    if (--pl->timer == 0) {
        pl->step2++;
        pl->count_a = 1;
    }
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    if (pl->key_flags)
        pl->step2++;
}

void pl_valgas_attack_type1_phase3(Fighter *pl)
{
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    if (pl->key_flags)
        pl->step2++;
}

void pl_valgas_attack_type1_phase4(Fighter *pl)
{
    pl->attack_kind = 0;
    pl_end_action_choose_state(pl);
}

void pl_valgas_attack_type2(Fighter *pl)
{
    switch (pl->step2) {
    case 0:
        pl_valgas_attack_type2_phase0(pl);
        break;
    case 1:
        pl_valgas_attack_type2_phase1(pl);
        break;
    case 2:
        pl_valgas_attack_type2_phase2(pl);
        break;
    case 3:
        pl_valgas_attack_type2_phase3(pl);
        break;
    case 4:
        pl_valgas_attack_type2_phase4(pl);
        break;
    case 5:
        pl_valgas_attack_type2_phase5(pl);
        break;
    case 6:
        pl_valgas_attack_type2_phase6(pl);
        break;
    case 7:
        pl_valgas_attack_type2_phase7(pl);
        break;
    case 8:
        pl_valgas_attack_type2_phase8(pl);
        break;
    }
}

static void pl_valgas_attack_type2_phase0(Fighter *pl)
{
    if ((pl->power_gauge -= 240.0f) < 0)
        pl->power_gauge = 0;
    pl->rot.y = pl_angle_to_opponent(pl);
    pl->step2++;
    pl->vel.z = 0.0f;
    pl->vel.x = 0.0f;
    pl->acc.z = 0.0f;
    pl->acc.x = 0.0f;
    pl->vel.y = 0.0f;
    pl->ground_mode = 0;
    pl_start_motion(pl, 1, 98);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->timer = 8;
    pl->count_a = 19;
    pl->count_c = 0;
    {
        Work *work = (Work *)pl->work;
        work->flag = 0;
        work->timer = 0;
    }
}

static void pl_valgas_attack_type2_phase1(Fighter *pl)
{
    if (--pl->timer == 0) {
        pl->step2++;
        pl->vel.x = math_cos_angle16(-pl->rot.y + 0x14000) * 10.0f;
        pl->acc.x = -(math_cos_angle16(-pl->rot.y + 0x14000) * 0.39999998f);
        pl->vel.z = math_sin_angle16(-pl->rot.y + 0x14000) * 10.0f;
        pl->acc.z = -(math_sin_angle16(-pl->rot.y + 0x14000) * 0.39999998f);
        pl->timer = 10;
        pl->count_b = _builtin_fabsf(10.0f) / _builtin_fabsf(-0.39999998f);
    }
    pl_step_motion(pl);
    pl_apply_velocity(pl);
    pl_apply_motion_translation(pl);
}

static void pl_valgas_attack_type2_phase2(Fighter *pl)
{
    if (--pl->timer == 0) {
        pl->step2++;
        pl->ground_mode = 2;
        pl->vel.y = 10.0f;
        pl->acc.y = -1.0f;
        fx_spawn_valgas_muzzle_flash(pl, 0);
    }
    pl_step_motion(pl);
    pl_apply_velocity(pl);
    pl_apply_motion_translation(pl);
    if (pl->key_flags)
        pl->step2++;
}

static void pl_valgas_attack_type2_phase3(Fighter *pl)
{
    Work *work = (Work *)pl->work;

    if (pl->motion_frame == 20) {
        fx_homing_shell_create((GameObject *)pl, pl->count_c);
        snd_play_char_voice(pl, 50);
        pl->count_c++;
    }
    if (pl->motion_frame == 19 && !work->timer)
        work->timer = 14;
    if (pl->count_b) {
        if (--pl->count_b == 0) {
            pl->acc.x = pl->acc.z = pl->vel.x = pl->vel.z = 0.0f;
        }
    }
    pl_step_motion(pl);
    pl_apply_velocity(pl);
    pl_apply_acceleration(pl);
    if (work->flag) {
        work->timer = work->flag = 0;
        pl->step2 = 4;
        pl_start_motion(pl, 1, 99);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->vel.x = math_cos_angle16(-pl->rot.y + 0x14000) * 10.0f;
        pl->acc.x = -(math_cos_angle16(-pl->rot.y + 0x14000) * 0.39999998f);
        pl->vel.z = math_sin_angle16(-pl->rot.y + 0x14000) * 10.0f;
        pl->acc.z = -(math_sin_angle16(-pl->rot.y + 0x14000) * 0.39999998f);
        pl->count_b = _builtin_fabsf(10.0f) / _builtin_fabsf(-0.39999998f);
        pl->vel.y = 10.0f;
        pl->acc.y = -1.0f;
        fx_spawn_valgas_muzzle_flash(pl, 0);
        return;
    }
    if (pl->vel.y < 0.0f) {
        if (pl_landed(pl, 0.0f))
            pl->step2 = 6;
    }
}

static void pl_valgas_attack_type2_phase4(Fighter *pl)
{
    Work *work = (Work *)pl->work;

    if (pl->motion_frame == 7) {
        fx_homing_shell_create((GameObject *)pl, pl->count_c);
        snd_play_char_voice(pl, 50);
        pl->count_c++;
    }
    if (pl->motion_frame == 5 && !work->timer)
        work->timer = 12;
    if (pl->count_b) {
        if (--pl->count_b == 0) {
            pl->acc.x = pl->acc.z = pl->vel.x = pl->vel.z = 0.0f;
        }
    }
    pl_step_motion(pl);
    pl_apply_velocity(pl);
    pl_apply_acceleration(pl);
    if (pl->motion_frame == 17 && work->flag) {
        work->flag = 0;
        work->timer = 0;
        pl->step2 = 5;
        pl_start_motion(pl, 1, 100);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->vel.x = math_cos_angle16(-pl->rot.y + 0x14000) * 10.0f;
        pl->acc.x = -(math_cos_angle16(-pl->rot.y + 0x14000) * 0.39999998f);
        pl->vel.z = math_sin_angle16(-pl->rot.y + 0x14000) * 10.0f;
        pl->acc.z = -(math_sin_angle16(-pl->rot.y + 0x14000) * 0.39999998f);
        pl->count_b = _builtin_fabsf(10.0f) / _builtin_fabsf(-0.39999998f);
        pl->vel.y = 10.0f;
        pl->acc.y = -1.0f;
        return;
    }
    if (pl->vel.y < 0.0f) {
        if (pl_landed(pl, 0.0f))
            pl->step2 = 6;
    }
}

static void pl_valgas_attack_type2_phase5(Fighter *pl)
{
    char id;

    if (pl->count_b) {
        if (--pl->count_b == 0) {
            pl->acc.x = pl->acc.z = pl->vel.x = pl->vel.z = 0.0f;
        }
    }
    if (pl->motion_frame == 7) {
        fx_spawn_on_player_model_part(id, 0, 14, &g_spr_bank_player_fx[id = pl->slot], 2, 30, 114, &k_valgas_trail_from,
                     &k_valgas_trail_to);
    }
    switch (pl->motion_frame) {
    case 7:
        snd_play_char_voice(pl, 50);
    case 8:
    case 9:
    case 11:
    case 12:
    case 14:
        fx_homing_shell_create((GameObject *)pl, pl->count_c);
        pl->count_c++;
    }
    pl_step_motion(pl);
    pl_apply_velocity(pl);
    pl_apply_acceleration(pl);
    if (pl->vel.y < 0.0f) {
        if (pl_landed(pl, 0.0f))
            pl->step2 = 6;
    }
}

static void pl_valgas_attack_type2_phase6(Fighter *pl)
{
    pl->step2++;
    pl_start_motion(pl, 0, 9);
    pl_set_hand_face_by_char(pl, k_valgas_attacks_hand_faces);
    fx_spawn_eight_point_effect(pl->slot, &pl->pos);
}

static void pl_valgas_attack_type2_phase7(Fighter *pl)
{
    pl_step_motion(pl);
    if (pl->key_flags)
        pl->step2++;
}

static void pl_valgas_attack_type2_phase8(Fighter *pl)
{
    pl->attack_kind = 0;
    pl_end_action_choose_state(pl);
}

void pl_valgas_attack_type3(Fighter *pl)
{
    switch (pl->step2) {
    case 0:
        pl_valgas_attack_type3_phase0(pl);
        break;
    case 1:
        pl_valgas_attack_type3_phase1(pl);
        break;
    case 2:
        pl_valgas_attack_type3_phase2(pl);
        break;
    case 3:
        pl_valgas_attack_type3_phase3(pl);
        break;
    case 4:
        pl_valgas_attack_type3_phase4(pl);
        break;
    }
}

static void pl_valgas_attack_type3_phase0(Fighter *pl)
{
    if (!(pl->pos.y + -100.0f > pl->ground_height)) {
        pl->attack_kind = 1;
        pl->f7222 = 1;
        pl->pos.y = pl->ground_height + -1.0f;
        pl_valgas_attack_type1_phase0(pl);
        return;
    }
    if ((pl->power_gauge -= 240.0f) < 0)
        pl->power_gauge = 0;
    pl->rot.y = pl_angle_to_opponent(pl);
    pl->step2++;
    pl->vel.z = 0.0f;
    pl->vel.x = 0.0f;
    pl->acc.z = 0.0f;
    pl->acc.x = 0.0f;
    pl->vel.y = 0.0f;
    pl->ground_mode = 2;
    pl_start_motion(pl, 1, 97);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->timer = 16;
    pl->count_b = 1;
    if (pl->held & 0xF0)
        pl->count_b++;
    pl->count_a = 0;
    fx_spawn_valgas_ground_flash(pl, pl->count_b);
    fx_spawn_valgas_impact_ring(pl, pl->count_b);
}

static void pl_valgas_attack_type3_phase1(Fighter *pl)
{
    if (--pl->timer == 0) {
        pl->step2++;
        fx_spawn_trail_chain((GameObject *)pl, pl->count_b);
        pl->timer = 40;
        pl->count_a = 0;
    }
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
}

static void pl_valgas_attack_type3_phase2(Fighter *pl)
{
    if (--pl->timer == 0) {
        pl->step2++;
        pl->count_a = 1;
    }
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
}

static void pl_valgas_attack_type3_phase3(Fighter *pl)
{
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    if (pl->key_flags)
        pl->step2++;
}

static void pl_valgas_attack_type3_phase4(Fighter *pl)
{
    pl->attack_kind = 0;
    pl_end_action_choose_state(pl);
}

void pl_valgas_attack_type4(Fighter *pl)
{
    switch (pl->step2) {
    case 0:
        pl_valgas_attack_type4_phase0(pl);
        break;
    case 1:
        pl_valgas_attack_type4_phase1(pl);
        break;
    case 2:
        pl_valgas_attack_type4_phase2(pl);
        break;
    }
}

static void pl_valgas_attack_type4_phase0(Fighter *pl)
{
    if ((pl->power_gauge -= 240.0f) < 0)
        pl->power_gauge = 0;
    pl->rot.y = pl_angle_to_opponent(pl);
    pl->step2++;
    pl->vel.x = pl->vel.x / 16.0f;
    pl->vel.z = pl->vel.z / 16.0f;
    pl->vel.y = pl->vel.y / 8.0f;
    pl->acc.y = pl->acc.y / 64.0f;
    pl->acc.x = pl->acc.z = 0.0f;
    pl->ground_mode = 2;
    pl_start_motion(pl, 1, 101);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->timer = 0;
    pl->count_a = 0;
}

static void pl_valgas_attack_type4_phase1(Fighter *pl)
{
    char id;

    pl->timer++;
    if (pl->timer == 9) {
    }
    if (pl->motion_frame == 11) {
        fx_spawn_on_player_model_part(id, 0, 14, &g_spr_bank_player_fx[id = pl->slot], 2, 26, 82, &k_valgas_trail_from,
                     &k_valgas_trail_to);
    }
    if (pl->timer == 23)
        snd_play_char_voice(pl, 50);
    if (pl->timer == 23 || pl->timer == 25 || pl->timer == 27) {
        fx_spawn_35((GameObject *)pl, *(char *)&pl->count_a);
        ++*(char *)&pl->count_a;
    }
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    pl_apply_velocity(pl);
    pl_apply_acceleration(pl);
    if (pl->key_flags || pl->ground_contact > 0.0f)
        pl->step2++;
}

static void pl_valgas_attack_type4_phase2(Fighter *pl)
{
    pl->attack_kind = 0;
    pl_end_action_choose_state(pl);
    pl->acc.y = g_pl_char_param_tbl[pl->chara][pl->power_form].f18;
}

void pl_valgas_attack_type5(Fighter *pl)
{
    switch (pl->step2) {
    case 0:
        pl_valgas_attack_type5_phase0(pl);
        break;
    case 1:
        pl_valgas_attack_type5_phase1(pl);
        break;
    case 2:
        pl_valgas_attack_type5_phase2(pl);
        break;
    case 3:
        pl_valgas_attack_type5_phase3(pl);
        break;
    case 4:
        pl_valgas_attack_type5_phase4(pl);
        break;
    }
}

void pl_valgas_attack_type5_phase0(Fighter *pl)
{
    pl->rot.y = pl_angle_to_opponent(pl);
    pl->step2++;
    pl->vel.z = 0.0f;
    pl->vel.x = 0.0f;
    pl->vel.y = 0.0f;
    pl->acc.z = 0.0f;
    pl->acc.x = 0.0f;
    pl->ground_mode = 0;
    pl_start_motion(pl, 1, 102);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->timer = 37;
    fx_spawn_valgas_debris((GameObject *)pl, 57);
    pl->count_a = 0;
    fx_spawn_valgas_ground_flash(pl, 3);
    fx_spawn_valgas_impact_ring(pl, 3);
    snd_play_char_voice(pl, 52);
}

void pl_valgas_attack_type5_phase1(Fighter *pl)
{
    if (pl->motion_frame == 31)
        pl_start_hit_freeze(pl, 0);
    if (--pl->timer == 0) {
        fx_spawn_trail_chain((GameObject *)pl, 3);
        fx_spawn_valgas_spark_sequence((GameObject *)pl, 3);
        pl->step2++;
        pl->timer = 60;
        pl->count_a = 0;
    }
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
}

void pl_valgas_attack_type5_phase2(Fighter *pl)
{
    if (pl->motion_frame == 39) {
        pl->effect_flag_b = 1;
        pl->effect_flag_c = 1;
    }
    if (--pl->timer == 0 || !game_is_battle_active()) {
        pl->step2++;
        pl->count_a = 1;
        pl->count_b = 16;
        pl_start_motion(pl, 1, 103);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->effect_flag_b = 0;
        pl->effect_flag_c = 0;
    }
    pl_valgas_steer_by_stick(pl);
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
}

void pl_valgas_attack_type5_phase3(Fighter *pl)
{
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    if (--pl->count_b == 0)
        pl->step2++;
}

void pl_valgas_attack_type5_phase4(Fighter *pl)
{
    pl->attack_kind = 0;
    pl_end_action_choose_state(pl);
}

void pl_valgas_attack_type6(Fighter *pl)
{
    switch (pl->step2) {
    case 0:
        pl_valgas_attack_type6_phase0(pl);
        break;
    case 1:
        pl_valgas_attack_type6_phase1(pl);
        break;
    case 2:
        pl_valgas_attack_type6_phase2(pl);
        break;
    case 3:
        pl_valgas_attack_type6_phase3(pl);
        break;
    }
}

void pl_valgas_attack_type6_phase0(Fighter *pl)
{
    pl->rot.y = pl_angle_to_opponent(pl);
    pl->step2++;
    pl->vel.z = 0.0f;
    pl->vel.x = 0.0f;
    pl->vel.y = 0.0f;
    pl->acc.z = 0.0f;
    pl->acc.x = 0.0f;
    pl->ground_mode = 0;
    pl_start_motion(pl, 1, 106);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->timer = 29;
    pl->count_a = 34;
    pl->count_b = 39;
    pl->count_c = 120;
}

void pl_valgas_attack_type6_phase1(Fighter *pl)
{
    if (pl->motion_frame == 18)
        pl_start_hit_freeze(pl, 0);
    if (pl->motion_frame == 24) {
        pl->effect_flag_b = 1;
        pl->effect_flag_c = 1;
    }
    if (--pl->timer == 0) {
        pl->timer = 2;
        fx_thrown_object_create((GameObject *)pl, 0);
    }
    if (--pl->count_b == 0) {
        pl->count_b = 4;
        fx_burst_create((GameObject *)pl, 0);
    }
    if (--pl->count_a == 0)
        snd_play_char_voice(pl, 51);
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    if (--pl->count_c == 0 || !game_is_battle_active()) {
        pl->step2++;
        pl_start_motion(pl, 1, 108);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->effect_flag_b = 0;
        pl->effect_flag_c = 0;
    }
}

void pl_valgas_attack_type6_phase2(Fighter *pl)
{
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    if (pl->key_flags)
        pl->step2++;
}

void pl_valgas_attack_type6_phase3(Fighter *pl)
{
    pl->attack_kind = 0;
    pl_end_action_choose_state(pl);
}

void pl_valgas_attack_type7(Fighter *pl)
{
    switch (pl->step2) {
    case 0:
        pl_valgas_attack_type7_phase0(pl);
        break;
    case 1:
        pl_valgas_attack_type7_phase1(pl);
        break;
    case 2:
        pl_valgas_attack_type7_phase2(pl);
        break;
    case 3:
        pl_valgas_attack_type7_phase3(pl);
        break;
    case 4:
        pl_valgas_attack_type7_phase4(pl);
        break;
    }
}

void pl_valgas_attack_type7_phase0(Fighter *pl)
{
    if (!(pl->pos.y + -100.0f > pl->ground_height)) {
        pl->attack_kind = 5;
        pl->f7222 = 5;
        pl->pos.y = pl->ground_height + -1.0f;
        pl_valgas_attack_type5_phase0(pl);
        return;
    }
    pl->rot.y = pl_angle_to_opponent(pl);
    pl->step2++;
    pl->vel.z = 0.0f;
    pl->vel.x = 0.0f;
    pl->acc.z = 0.0f;
    pl->acc.x = 0.0f;
    pl->vel.y = 0.0f;
    pl->ground_mode = 2;
    pl_start_motion(pl, 1, 104);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->timer = 21;
    pl->count_a = 0;
    fx_spawn_valgas_debris((GameObject *)pl, 41);
    pl->count_b = 4;
    if (pl->held & 0xF0)
        pl->count_b++;
    fx_spawn_valgas_ground_flash(pl, pl->count_b);
    fx_spawn_valgas_impact_ring(pl, pl->count_b);
    snd_play_char_voice(pl, 52);
}

void pl_valgas_attack_type7_phase1(Fighter *pl)
{
    if (pl->motion_frame == 10)
        pl_start_hit_freeze(pl, 0);
    if (--pl->timer == 0) {
        pl->step2++;
        fx_spawn_trail_chain((GameObject *)pl, pl->count_b);
        fx_spawn_valgas_spark_sequence((GameObject *)pl, pl->count_b);
        pl->timer = 49;
    }
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
}

void pl_valgas_attack_type7_phase2(Fighter *pl)
{
    if (pl->motion_frame == 21) {
        pl->effect_flag_b = 1;
        pl->effect_flag_c = 1;
    }
    if (--pl->timer == 0 || !game_is_battle_active()) {
        pl->step2++;
        pl->count_a = 1;
        pl_start_motion(pl, 1, 105);
        pl->count_b = 16;
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->effect_flag_b = 0;
        pl->effect_flag_c = 0;
    }
    pl_valgas_steer_by_stick(pl);
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
}

void pl_valgas_attack_type7_phase3(Fighter *pl)
{
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    if (--pl->count_b == 0)
        pl->step2++;
}

void pl_valgas_attack_type7_phase4(Fighter *pl)
{
    pl->attack_kind = 0;
    pl_end_action_choose_state(pl);
}

void pl_valgas_attack_type8(Fighter *pl)
{
    switch (pl->step2) {
    case 0:
        pl_valgas_attack_type8_phase0(pl);
        break;
    case 1:
        pl_valgas_attack_type8_phase1(pl);
        break;
    case 2:
        pl_valgas_attack_type8_phase2(pl);
        break;
    case 3:
        pl_valgas_attack_type8_phase3(pl);
        break;
    }
}

void pl_valgas_attack_type8_phase0(Fighter *pl)
{
    pl->rot.y = pl_angle_to_opponent(pl);
    pl->step2++;
    pl->vel.z = 0.0f;
    pl->vel.x = 0.0f;
    pl->vel.y = 0.0f;
    pl->acc.z = 0.0f;
    pl->acc.x = 0.0f;
    pl->ground_mode = 2;
    pl_start_motion(pl, 1, 107);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->timer = 28;
    pl->count_a = 33;
    pl->count_b = 38;
    pl->count_c = 120;
}

void pl_valgas_attack_type8_phase1(Fighter *pl)
{
    if (pl->motion_frame == 16)
        pl_start_hit_freeze(pl, 0);
    if (pl->motion_frame == 22) {
        pl->effect_flag_b = 1;
        pl->effect_flag_c = 1;
    }
    if (--pl->timer == 0) {
        pl->timer = 2;
        fx_thrown_object_create((GameObject *)pl, 1);
    }
    if (--pl->count_b == 0) {
        pl->count_b = 4;
        fx_burst_create((GameObject *)pl, 1);
    }
    if (--pl->count_a == 0)
        snd_play_char_voice(pl, 51);
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    if (--pl->count_c == 0 || !game_is_battle_active()) {
        pl->step2++;
        pl_start_motion(pl, 1, 109);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->effect_flag_b = 0;
        pl->effect_flag_c = 0;
    }
}

void pl_valgas_attack_type8_phase2(Fighter *pl)
{
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    if (pl->key_flags)
        pl->step2++;
}

void pl_valgas_attack_type8_phase3(Fighter *pl)
{
    pl->attack_kind = 0;
    pl_end_action_choose_state(pl);
}

void pl_valgas_state21_update(Fighter *pl)
{
    switch (pl->step) {
    case 0:
        switch (pl->step2) {
        case 0:
            pl_start_motion(pl, 3, 2);
            break;
        case 1:
            pl_start_motion(pl, 3, 3);
            pl->effect_flag_b = 1;
            break;
        case 2:
            pl_start_motion(pl, 3, 5);
            break;
        case 3:
            pl_start_motion(pl, 3, 6);
            break;
        }
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        pl->step++;
        break;
    case 1:
        if (pl->step2 == 1 && pl->motion_frame == 74)
            pl->effect_flag_b = 0;
        pl_step_motion(pl);
        break;
    }
}

void pl_valgas_state22_phase0(Fighter *pl)
{
    pl_start_motion(pl, 3, pl->step2 == 0 ? 1 : 0);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->step++;
}

void pl_valgas_state22_phase1(Fighter *pl)
{
    if (pl_step_motion(pl)) {
        pl_end_action_choose_state(pl);
        pl_timer_arm_forever(pl);
    }
    if (pl->step2 && pl->motion_frame == 51)
        snd_play_floor_impact_se(pl->slot, pl->surface_type);
}

void pl_valgas_state22_update(Fighter *pl)
{
    switch (pl->step) {
    case 0:
        pl_valgas_state22_phase0(pl);
        break;
    case 1:
        pl_valgas_state22_phase1(pl);
        break;
    }
}

void pl_valgas_state31_phase0(Fighter *pl)
{
    pl_start_motion(pl, 3, 7);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->step2++;
}

void pl_valgas_state31_phase1(Fighter *pl)
{
    if (pl_step_motion(pl))
        pl->step++;
}

void pl_valgas_state31_update(Fighter *pl)
{
    switch (pl->step2) {
    case 0:
        pl_valgas_state31_phase0(pl);
        break;
    case 1:
        pl_valgas_state31_phase1(pl);
        break;
    }
}

void pl_valgas_transform_phase0(Fighter *pl)
{
    pl->step++;
    pl->timer = 60;
    pl_start_motion(pl, 3, 13);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->effect_flag_c = pl->effect_flag_b = 1;
}

void pl_valgas_transform_phase1(Fighter *pl)
{
    if (--pl->timer == 0) {
        pl->step++;
        pl_start_motion(pl, 3, 14);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
        fx_spawn_valgas_sp((GameObject *)pl);
        snd_play_boss_event_se(0);
    }
}

void pl_valgas_transform_phase2(Fighter *pl)
{
    pl_step_motion(pl);
    if (pl->key_flags) {
        pl->step++;
        pl->timer = 240;
        pl->step2 = 0;
        pl_start_motion(pl, 3, 15);
        pl->key_frames_left = pl->key_length = 30;
    }
}

void pl_valgas_transform_phase3(Fighter *pl)
{
    pl_step_motion(pl);
    if (!pl->f71f3) {
        switch (pl->step2) {
        case 0:
            pl->step2++;
            pl->count_a = 30;
        case 1:
            if (--pl->count_a == 0) {
                fx_spawn_valgas_shrinkring(pl);
                snd_play_boss_event_se(2);
                pl->step2++;
                pl->count_a = 30;
            }
            break;
        case 2:
            if (--pl->count_a == 0) {
                pl->step2++;
                pl->count_a = 8;
                pl->count_b = k_valgas_transform_wait_steps[8 - pl->count_a][0];
                pl->power_form = 0;
                pl_reset_model_parts(pl);
            }
            break;
        case 3:
            if (--pl->count_b == 0) {
                pl->power_form ^= 1;
                pl_reset_model_parts(pl);
                pl->count_b = k_valgas_transform_wait_steps[8 - pl->count_a][pl->power_form];
                pl_reset_model_parts(pl);
                if (pl->power_form) {
                    if (--pl->count_a <= 0) {
                        pl->step2++;
                        pl->f71f3 = 1;
                    }
                }
            }
            break;
        }
    }
    if (--pl->timer == 0) {
        pl->step++;
        pl_start_motion(pl, 3, 16);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
    }
}

void pl_valgas_transform_phase4(Fighter *pl)
{
    pl_step_motion(pl);
}

void pl_valgas_transform_update(Fighter *pl)
{
    switch (pl->step) {
    case 0:
        pl_valgas_transform_phase0(pl);
        break;
    case 1:
        pl_valgas_transform_phase1(pl);
        break;
    case 2:
        pl_valgas_transform_phase2(pl);
        break;
    case 3:
        pl_valgas_transform_phase3(pl);
        break;
    case 4:
        pl_valgas_transform_phase4(pl);
        break;
    }
}

int pl_valgas_get_state28_action(Fighter *pl)
{
    if (pl_detect_special_input(pl, &k_valgas_get_state28_action_commands[1]))
        return 1;
    if (pl_detect_special_input(pl, &k_valgas_get_state28_action_commands[0]))
        return 0;
    if (pl_detect_special_input(pl, &k_valgas_get_state28_action_commands[2]))
        return 2;
    return 99;
}

void pl_valgas_special_move_dispatch(Fighter *pl)
{
    k_valgas_special_move_dispatch_handlers[pl->special_index](pl);
}

void pl_valgas_special_id0_phase0(Fighter *pl)
{
    pl_start_motion(pl, 4, 0);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl_start_motion_owner(pl->opponent, 4, 48);
    pl->opponent->motion_dirty_a = pl->opponent->motion_dirty_b = 1;
    pl->opponent->effect_flag_b = 1;
    pl->opponent->effect_flag_c = 1;
    pl->f720b = 10;
    obj_place_linked_ahead(pl, 0, 150.0f);
    pl->opponent->step2 = 0;
    pl->timer = 0;
    pl->count_a = 14;
    pl->step++;
}

void pl_valgas_special_id0_phase1(Fighter *pl)
{
    Vec3 v;

    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
    pl_step_motion_owner(pl->opponent);
    pl_apply_motion_translation(pl->opponent);
    if (--pl->count_a == 0 && !pl->opponent->power_form)
        pl->opponent->effect_flag_a = 1;
    switch (pl->motion_frame) {
    case 3:
        thunk_math_mat_get_translate(&PLAYER(pl->slot)->body[PLAYER(pl->slot)->power_form][12], &v);
        fx_spawn_hit_effect(&v, &pl->rot, pl->slot, 1);
        snd_play_hit_se(-pl->slot + 1, 0);
        break;
    case 55:
        fx_spawn_double_ring(pl->opponent->slot, &pl->opponent->pos);
        snd_play_floor_impact_se(-pl->slot + 1, pl->surface_type);
        obj_set_owner_hit_record(pl, 52);
        break;
    }
    if (pl->opponent->key_flags && pl->timer == 0) {
        pl->timer = 1;
        obj_set_owner_hit_record(pl, 48);
        obj_force_owner_state27(pl, 48);
    }
    if (pl->key_flags) {
        pl_end_action_choose_state(pl);
        pl->motion_dirty_a = pl->motion_dirty_b = 1;
    }
}

void pl_valgas_special_id0(Fighter *pl)
{
    switch (pl->step) {
    case 0:
        pl_valgas_special_id0_phase0(pl);
        break;
    case 1:
        pl_valgas_special_id0_phase1(pl);
        break;
    }
}

void pl_valgas_special_id2(Fighter *pl)
{
    k_valgas_special_id2_handlers[pl->step](pl);
}
