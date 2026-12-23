/* @unit 0c069a98-0c06cab4 -extra=a=400 -macsave=1 */
#include "game/game.h"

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
extern Vec3 k_ryoma_part5_trail_from, k_ryoma_part5_trail_to, k_ryoma_power_part5_trail_from, k_ryoma_power_part5_trail_to;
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
extern void fx_spawn_on_player_model_part(char, int, int, ResModel *, int, int, int, Vec3 *, Vec3 *);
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

int pl_ryoma_frame_hook(Fighter *p)
{
    pl_ryoma_motion_sfx(p);
    return 0;
}

void pl_ryoma_mode07_enter(Fighter *p)
{
    p->special_flag = 2;
    p->rot.y = pl_angle_to_opponent(p);
    pl_start_motion(p, 1, 150);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    pl_snap_to_climb_obj_kind1(p, 0.099999994f);
}

void pl_ryoma_mode07_phase0(Fighter *p)
{
    p->special_flag = 2;
    if (pl_step_motion(p)) {
        p->ground_mode = 2;
        pl_start_motion(p, 1, 151);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->rot.y = pl_angle_to_opponent(p);
        pl_snap_to_climb_obj_kind1(p, 0.099999994f);
        pl_set_jump_to_opponent(p, 35.0f, -3.5f);
        p->step++;
        p->timer = 2;
    }
}

void pl_ryoma_mode07_phase1(Fighter *p)
{
    Vec3 pos;

    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (--p->timer > 0) {
        p->special_flag = 2;
    }
    if (p->ground_contact < 0.0f) {
        p->vel.y /= 2.0f;
    }
    if (p->hit_count && pl_get_hit_count_of_opponent(p) == 1 && p->opponent->chara != 10) {
        Fighter *opp = p->opponent;
        if (opp->power_form || opp->ctrl == 1) {
            p->hit_count = 0;
            pl_enter_state_27_28(p, 3);
            thunk_math_mat_get_translate(
                &g_players[1 - p->slot].body[g_players[1 - p->slot].power_form][4], &pos);
            fx_spawn_hit_effect(&pos, &p->rot, p->slot, 2);
            snd_play_hit_se(1 - p->slot, 0);
            return;
        }
    }
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_start_motion(p, 1, 152);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step++;
        pl_spawn_hit_effect_with_se(p);
    }
}

void pl_ryoma_mode07_phase2(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
        p->motion_dirty_a = p->motion_dirty_b = 1;
    }
}

void pl_ryoma_mode07_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_ryoma_mode07_phase0(p);
        break;
    case 1:
        pl_ryoma_mode07_phase1(p);
        break;
    case 2:
        pl_ryoma_mode07_phase2(p);
        break;
    }
}

void pl_ryoma_mode04_enter(Fighter *p)
{
    pl_start_motion(p, 1, 53);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
    p->vel.y = 20.0f;
    p->acc.y = -2.79999995f;
    p->step = 0;
}

void pl_ryoma_mode04_phase0(Fighter *p)
{
    pl_turn_to_opponent(p, 2548);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (pl_step_motion(p)) {
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
        p->vel.y = -25.0f;
        p->acc.y = -1.0f;
        pl_start_motion(p, 1, 54);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step++;
        p->count_a = 0;
    }
}

void pl_ryoma_mode04_phase1(Fighter *p)
{
    pl_turn_to_opponent(p, 0x1555);
    pl_step_motion(p);
    if (g_fighter_distance < 200.0f) {
        p->pos.x += (p->opponent->pos.x - p->pos.x) / 8.0f;
        p->pos.z += (p->opponent->pos.z - p->pos.z) / 8.0f;
    }
    if (p->hit_count && pl_get_hit_count_of_opponent(p)) {
        p->count_a = 1;
    }
    if (pl_landed(p, 0.0f)) {
        if (p->count_a) {
            pl_start_motion(p, 1, 55);
            p->motion_dirty_a = p->motion_dirty_b = (p->motion_dirty_a, 1);
            if (!p->power_form) {
                fx_spawn_on_player_part(p->slot, 1, 5, 1, 21, 82, &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
            } else {
                fx_spawn_on_player_part(p->slot, 1, 5, 1, 21, 82, &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
            }
            p->step++;
            pl_turn_to_opponent(p, 0x78e3);
            pl_spawn_hit_effect_with_se(p);
        } else {
            pl_start_motion(p, 1, 56);
            p->motion_dirty_a = p->motion_dirty_b = (p->motion_dirty_a, 1);
            p->step = 3;
            pl_spawn_hit_effect_with_se(p);
        }
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
}

void pl_ryoma_mode04_phase2(Fighter *p)
{
    pl_turn_to_opponent(p, 0x71C);
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
    }
}

void pl_ryoma_wait_anim_end(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_ryoma_mode04_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_ryoma_mode04_phase0(p);
        break;
    case 1:
        pl_ryoma_mode04_phase1(p);
        break;
    case 2:
        pl_ryoma_mode04_phase2(p);
        break;
    case 3:
        pl_ryoma_wait_anim_end(p);
        break;
    }
}

void pl_ryoma_mode10_enter(Fighter *p)
{
    if (p->power_form) {
        pl_mode10_alt_enter(p);
        return;
    }
    if (0U) {
    }
    if (!((Fighter *)p->near_obj)) {
    } else if (obj_can_interact((GameObject *)(((Fighter *)p->near_obj)), 1, p->slot)) {
        p->rot.y = math_angle_between_points_xz(&p->pos, &((Fighter *)p->near_obj)->pos);
        p->pos.x = ((Fighter *)p->near_obj)->pos.x;
        p->pos.z = ((Fighter *)p->near_obj)->pos.z;
    }
    snd_play_side_se(p->slot, 14);
    p->special_flag = 2;
    pl_start_motion(p, 1, 147);
    p->timer = 20;
}

void pl_ryoma_mode10_phase0(Fighter *p)
{
    int a, y;

    p->special_flag = 2;
    if (p->timer) {
        a = (unsigned short)(pl_angle_to_opponent(p) - (y = p->rot.y));
        a = a / p->timer;
        y += a;
        p->rot.y = (unsigned short)y;
        p->timer--;
    }
    if (pl_step_motion(p)) {
        p->ground_mode = 2;
        p->pos.y += 50.0f;
        p->rot.y = pl_angle_to_opponent(p);
        pl_set_velocity_forward(p, 30.0f, 30);
        p->acc.y = -3.5f;
        pl_start_motion(p, 1, 148);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->effect_flag_c = p->effect_flag_b = (p->motion_dirty_a, 1);
        snd_play_floor_step_se(p->slot, 0);
        p->step++;
    }
    pl_snap_to_climb_obj_kind1(p, 0.0f);
}

void pl_ryoma_mode10_phase1(Fighter *p)
{
    if (p->timer) {
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        p->timer--;
    }
    if (p->hit_count && pl_get_hit_count_of_opponent(p) == 1) {
        {
            char z;

            z = p->hit_count = 0;
            pl_start_motion(p, 1, 149);
            p->effect_flag_b = z;
            p->effect_flag_c = z;
        }
        p->step++;
        if (!p->power_form)
            fx_spawn_on_player_part(p->slot, 1, 5, 1, 48, 82, &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
        else
            fx_spawn_on_player_part(p->slot, 1, 5, 1, 48, 82, &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
        return;
    }
    if (pl_step_motion(p))
        pl_end_action_choose_state(p);
}

void pl_ryoma_mode10_phase2(Fighter *p)
{
    pl_apply_motion_translation(p);
    if (pl_step_motion(p))
        pl_end_action_choose_state(p);
}

void pl_ryoma_mode10_update(Fighter *p)
{
    if (p->power_form) {
        pl_mode10_alt_update(p);
        return;
    }
    switch (p->step) {
    case 0:
        pl_ryoma_mode10_phase0(p);
        break;
    case 1:
        pl_ryoma_mode10_phase1(p);
        break;
    case 2:
        pl_ryoma_mode10_phase2(p);
        break;
    }
}

void pl_ryoma_mode01_03_enter_v0(Fighter *p)
{
    pl_start_motion(p, 1, 10);
    p->count_b = 0;
}

void pl_ryoma_mode01_03_update_v0(Fighter *p)
{
    if (p->vel.y <= 0.0f && pl_landed(p, 0.0f)) {
        pl_change_state(p, 6, 0);
        return;
    }
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (++p->count_b == 3) {
        if (!p->power_form)
            fx_spawn_on_player_part(p->slot, 1, 5, 1, 20, 82, &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
        else
            fx_spawn_on_player_part(p->slot, 1, 5, 1, 20, 82, &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
    }
    if (pl_step_motion(p))
        pl_end_action_choose_state(p);
}

void pl_ryoma_mode01_03_enter_v1(Fighter *p)
{
    pl_start_motion(p, 1, 12);
    p->timer = 8;
    p->effect_flag_c = 1;
}

void pl_ryoma_mode01_03_update_v1(Fighter *p)
{
    char hit;
    float z;

    switch (p->step) {
    case 0:
        pl_step_motion(p);
        if (--p->timer == 0) {
            p->vel.y = -17.5f;
            p->acc.y = 0.0f;
            if (p->move_class == 3) {
                p->vel.x += math_cos_angle16(0x14000 - p->rot.y) * 17.5f;
                p->vel.z += math_sin_angle16(0x14000 - p->rot.y) * 17.5f;
            } else {
                p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * 17.5f;
                p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * 17.5f;
            }
            p->step++;
        }
        break;
    case 1:
        pl_step_motion(p);
        hit = pl_get_hit_count_of_opponent(p);
        if (!hit) {
            if (hit_probe_step_two_lists(p, 0.0f, ((char *)&p->move_speed))) {
                pl_start_motion(p, 2, 205);
                p->timer = 3;
                p->motion_dirty_a = p->motion_dirty_b = 1;
                p->vel.x = -(math_cos_angle16(0x14000 - p->rot.y) * 6.0f);
                p->vel.z = -(math_sin_angle16(0x14000 - p->rot.y) * 6.0f);
                p->vel.y = 15.0f;
                p->acc.y = -1.2249999f;
                p->acc.x = p->acc.z = 0.0f;
                p->step++;
                break;
            }
        }
        if (hit == 2) {
            pl_start_motion(p, 0, 8);
            p->motion_dirty_a = p->motion_dirty_b = 1;
            p->vel.x = -(math_cos_angle16(0x14000 - p->rot.y) * 4.5f);
            p->vel.z = -(math_sin_angle16(0x14000 - p->rot.y) * 4.5f);
            p->vel.y = 14.0f;
            p->acc.y = -2.5f;
            p->acc.x = p->acc.z = 0.0f;
            p->step = 3;
            return;
        }
        if (pl_landed(p, 0.0f)) {
            pl_change_state(p, 6, 0);
            return;
        }
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        break;
    case 2:
        if (pl_step_motion(p) || --p->timer == 0)
            p->step++;
        break;
    case 3:
        pl_step_motion(p);
        if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
            pl_change_state(p, 6, 0);
            return;
        }
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        break;
    }
}

void pl_ryoma_mode01_03_enter(Fighter *p)
{
    switch (p->f721e) {
    case 0:
        pl_ryoma_mode01_03_enter_v0(p);
        break;
    case 1:
        pl_ryoma_mode01_03_enter_v1(p);
        break;
    }
}

void pl_ryoma_mode01_03_update(Fighter *p)
{
    switch (p->f721e) {
    case 0:
        pl_ryoma_mode01_03_update_v0(p);
        break;
    case 1:
        pl_ryoma_mode01_03_update_v1(p);
        break;
    }
}

void pl_ryoma_attack_init(Fighter *p)
{
    switch (p->move_class) {
    case 0:
    case 2:
        p->count_b = 0;
        g_pl_ryoma_start_action_tbl[p->move_slot](p);
        break;
    case 1:
    case 3:
        pl_ryoma_mode01_03_enter(p);
        break;
    case 4:
        pl_ryoma_mode04_enter(p);
        break;
    case 5:
        pl_mode05_enter(p);
        break;
    case 6:
        pl_mode06_enter(p);
        break;
    case 7:
        pl_ryoma_mode07_enter(p);
        break;
    case 8:
        pl_mode08_enter(p);
        break;
    case 9:
        pl_mode09_enter(p);
        break;
    case 10:
        pl_ryoma_mode10_enter(p);
        break;
    case 11:
        pl_mode11_enter(p);
        break;
    case 12:
        pl_mode12_enter(p);
        break;
    case 13:
        pl_mode13_enter(p);
        break;
    case 14:
        pl_mode14_enter(p);
        break;
    case 15:
        pl_mode15_enter(p);
        break;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
}

void pl_ryoma_start_action(Fighter *p)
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
    p->count_b = 0;
    pl_start_motion(p, 1, motion[p->move_slot]);
    p->effect_flag_c = hit[p->move_slot];
    if (qframes[p->move_slot] > 0) {
        pl_set_velocity_forward(p, ((float *)&speed)[p->move_slot], qframes[p->move_slot]);
    } else {
        p->vel.x = p->vel.y = p->vel.z = p->acc.x = p->acc.y = p->acc.z = 0.0f;
    }
    if (lock.v[p->move_slot]) {
        p->motion_dirty_a = p->motion_dirty_b = 1;
    }
}

void pl_ryoma_attack_update(Fighter *p)
{
    switch (p->move_class) {
    case 0:
    case 2:
        g_pl_ryoma_update_action_tbl[p->move_slot](p);
        break;
    case 1:
    case 3:
        pl_ryoma_mode01_03_update((Fighter *)p);
        break;
    case 4:
        pl_ryoma_mode04_update((Fighter *)p);
        break;
    case 5:
        pl_mode05_update(p);
        break;
    case 6:
        pl_mode06_update(p);
        break;
    case 7:
        pl_ryoma_mode07_update((Fighter *)p);
        break;
    case 8:
        pl_mode08_update(p);
        break;
    case 9:
        pl_mode09_update(p);
        break;
    case 10:
        pl_ryoma_mode10_update((Fighter *)p);
        break;
    case 11:
        pl_mode11_update(p);
        break;
    case 12:
        pl_mode12_update(p);
        break;
    case 13:
        pl_mode13_update(p);
        break;
    case 14:
        pl_mode14_update(p);
        break;
    case 15:
        pl_mode15_update(p);
        break;
    }
}

void pl_ryoma_update_action_default(Fighter *p)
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
    if (frames[p->move_slot] > 0)
        if (++p->count_b == frames[p->move_slot]) {
            switch (kinds[p->move_slot]) {
            case 0:
                if (!p->power_form) {
                    fx_spawn_on_player_part(p->slot, 1, 5, 1, args[p->move_slot], 82,
                                            &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
                } else {
                    fx_spawn_on_player_part(p->slot, 1, 5, 1, args[p->move_slot], 82,
                                            &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
                }
                break;
            case 1:
                if (!p->power_form) {
                    fx_spawn_on_player_part(p->slot, 1, 7, 1, args[p->move_slot], 66,
                                            &k_ryoma_blade_trail_from, &k_ryoma_blade_trail_to);
                } else {
                    fx_spawn_on_player_part(p->slot, 1, 7, 1, args[p->move_slot], 66,
                                            &k_ryoma_power_blade_trail_from, &k_ryoma_power_blade_trail_to);
                }
                break;
            case 2:
                if (!p->power_form) {
                    fx_spawn_on_player_part(p->slot, 0, 14, 5, args[p->move_slot], 83,
                                            &k_ryoma_action_spark_from, &k_ryoma_action_spark_to);
                } else {
                    fx_spawn_on_player_part(p->slot, 0, 14, 6, args[p->move_slot], 83,
                                            &k_ryoma_action_spark_from, &k_ryoma_action_spark_to);
                }
                break;
            case 3:
                if (!p->power_form) {
                    fx_spawn_on_player_part(p->slot, 0, 17, 5, args[p->move_slot], 83,
                                            &k_ryoma_action_spark_from, &k_ryoma_action_spark_to);
                } else {
                    fx_spawn_on_player_part(p->slot, 0, 17, 6, args[p->move_slot], 83,
                                            &k_ryoma_action_spark_from, &k_ryoma_action_spark_to);
                }
                break;
            case 4:
                if (!p->power_form) {
                    fx_spawn_on_player_part(p->slot, 1, 5, 1, args[p->move_slot], 67,
                                            &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
                    fx_spawn_on_player_part(p->slot, 1, 5, 1, args[p->move_slot], 67,
                                            &k_ryoma_action_trail_right_from, &k_ryoma_action_trail_right_to);
                    fx_spawn_on_player_part(p->slot, 1, 5, 1, args[p->move_slot], 67,
                                            &k_ryoma_action_trail_left_from, &k_ryoma_action_trail_left_to);
                } else {
                    fx_spawn_on_player_part(p->slot, 1, 5, 1, args[p->move_slot], 67,
                                            &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
                }
                break;
            default:
                if (!p->power_form) {
                    fx_spawn_on_player_part(p->slot, 1, 5, 1, args[p->move_slot], 82,
                                            &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
                } else {
                    fx_spawn_on_player_part(p->slot, 1, 5, 1, args[p->move_slot], 82,
                                            &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
                }
                if (!p->power_form) {
                    fx_spawn_on_player_part(p->slot, 1, 7, 1, args[p->move_slot], 66,
                                            &k_ryoma_blade_trail_from, &k_ryoma_blade_trail_to);
                } else {
                    fx_spawn_on_player_part(p->slot, 1, 7, 1, args[p->move_slot], 66,
                                            &k_ryoma_power_blade_trail_from, &k_ryoma_power_blade_trail_to);
                }
                break;
            }
        }
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
    }
}

void pl_ryoma_update_action_9(Fighter *p)
{
    p->timer++;
    if (p->hit_count && p->opponent->ctrl == 1 && p->opponent->hit_reaction_id == 0 &&
        p->step == 0) {
        if (p->timer >= 23) {
            p->step++;
            pl_start_motion(p, 1, 27);
        }
    }
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
    }
}

void pl_ryoma_attack_dispatch(Fighter *p)
{
    switch (p->attack_kind) {
    case 1:
        pl_ryoma_attack_kind1(p);
        break;
    case 2:
        pl_ryoma_attack_kind2((Fighter *)p);
        break;
    case 3:
        pl_ryoma_attack_kind3(p);
        break;
    case 4:
        pl_ryoma_attack_kind4((Fighter *)p);
        break;
    case 5:
        pl_ryoma_attack_kind5((Fighter *)p);
        break;
    case 7:
        pl_ryoma_attack_kind7((Fighter *)p);
        break;
    case 6:
    case 8:
        pl_ryoma_attack_kind68(p);
        break;
    }
}

void pl_ryoma_attack_kind1_phase0(Fighter *p)
{
    p->vel.x = p->vel.z = p->vel.y = 0.0f;
    p->acc.x = p->acc.z = 0.0f;
    p->ground_mode = 0;
    p->timer = 0;
    p->count_a = 0;
    p->count_b = 0;
    pl_start_motion(p, 1, k_ryoma_combo1_steps[p->count_b].motion);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step2++;
    if ((p->power_gauge -= 240.0f) < 0) {
        p->power_gauge = 0;
    }
}

void pl_ryoma_attack_kind1_phase1(Fighter *p)
{
    p->timer++;
    if (p->timer < 5) {
        pl_turn_to_opponent(p, 0x71C);
    }
    if (hit_probe_step_by_velocity(p, 60.0f, &p->move_speed) == 2) {
        if (--p->f7243 == 0) {
            p->pos.y += p->move_speed;
            p->f7243 = 2;
        }
    } else {
        p->f7243 = 2;
    }
    if (p->ground_contact <= 0.0f && p->special_flag != 2) {
        p->vel.y += p->gravity;
    } else {
        p->vel.y = 0.0f;
    }
    pl_apply_velocity(p);
    pl_apply_motion_translation(p);
    if (p->timer == k_ryoma_combo1_steps[p->count_b].slash_frame) {
        fx_spawn_09((GameObject *)p, k_ryoma_combo1_steps[p->count_b].slash_kind);
    }
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
    if (p->timer >= k_ryoma_combo1_steps[p->count_b].input_start &&
        p->timer <= k_ryoma_combo1_steps[p->count_b].input_end) {
        if (p->pressed & 0x400) {
            if (p->power_gauge > 0) {
                if (p->count_a == 0) {
                    if ((p->power_gauge -= 240.0f) < 0) {
                        p->power_gauge = 0;
                    }
                    p->count_a = (p->slot, 1);
                }
            }
        }
    }
    if (p->timer == k_ryoma_combo1_steps[p->count_b].trail_frame) {
        if (!p->power_form) {
            fx_spawn_on_player_part(p->slot, 1, 5, 1, k_ryoma_combo1_steps[p->count_b].trail_len, 82,
                                    &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
        } else {
            fx_spawn_on_player_part(p->slot, 1, 5, 1, k_ryoma_combo1_steps[p->count_b].trail_len, 82,
                                    &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
        }
        if (p->count_b == 4) {
            if (!p->power_form) {
                fx_spawn_on_player_part(p->slot, 1, 17, 1, k_ryoma_combo1_steps[p->count_b].trail_len, 66,
                                        &k_ryoma_blade_trail_from, &k_ryoma_blade_trail_to);
            } else {
                fx_spawn_on_player_part(p->slot, 1, 26, 1, k_ryoma_combo1_steps[p->count_b].trail_len, 66,
                                        &k_ryoma_power_blade_trail_from, &k_ryoma_power_blade_trail_to);
            }
        }
    }
    if (p->count_b == 4) {
        if (p->timer == 2) {
            p->face[1][2].active = 0;
            p->effect_flag_c = 3;
        } else if (p->timer == 69) {
            p->face[1][2].active = (p->count_b, 1);
            p->effect_flag_c = 0;
        }
    }
    if (p->timer >= k_ryoma_combo1_steps[p->count_b].next_frame && p->count_a) {
        p->timer = 0;
        p->count_a = 0;
        p->count_b++;
        pl_start_motion(p, 1, k_ryoma_combo1_steps[p->count_b].motion);
        p->motion_dirty_a = p->motion_dirty_b = (p->slot, 1);
        pl_turn_to_opponent(p, 0x71C);
    }
}

void pl_ryoma_attack_kind1(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_ryoma_attack_kind1_phase0(p);
        break;
    case 1:
        pl_ryoma_attack_kind1_phase1(p);
        break;
    }
}

void pl_ryoma_attack_kind68_phase0(Fighter *p)
{
    p->step2++;
    p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * 6.0f;
    p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * 6.0f;
    p->acc.x = p->acc.z = 0.0f;
    p->vel.y = 35.0f;
    p->acc.y = -1.0f;
    p->ground_mode = 2;
    p->timer = 0;
    pl_start_motion(p, 1, 101);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    if (p->power_form == 0) {
        p->face[0][5].scale.z = 2.0f;
    } else {
        p->face[1][5].scale.z = 2.0f;
    }
    pl_start_hit_freeze(p, 0);
    fx_spawn_ryoma_blade_trail(p, 36, 10);
    fx_spawn_on_player_model_part(p->slot, 1, 5,
                 (ResModel *)(((char *)g_spr_bank_player_fx) + (signed char)(p->slot * 24)), 6, 36,
                 80, &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
    pl_play_voice_at_frame(p, 0, 26);
    pl_turn_to_opponent(p, 0x8000);
    pl_ryoma_attack_kind68_phase1(p);
    p->hit_on[0] = 1;
}

void pl_ryoma_attack_kind68_phase1(Fighter *p)
{
    float dx;
    float dz;
    float dist;

    p->hit_on[0] = 0;
    if (p->timer == 1) {
        snd_play_char_voice(p, 52);
    }
    if (g_fighter_distance < 300.0f) {
        pl_turn_to_opponent(p, 0x8000);
    } else {
        pl_turn_to_opponent(p, 0xAAA);
    }
    dx = p->pos.x - p->opponent->pos.x;
    dz = p->pos.z - p->opponent->pos.z;
    dist = math_signed_sqrt(dx * dx + dz * dz);
    if (dist > 50.0f) {
        dist = 50.0f;
    }
    dist /= (float)p->timer / 2.0f + 1.0f;
    p->vel.z = math_cos_angle16(p->rot.y) * dist;
    p->vel.x = math_sin_angle16(p->rot.y) * dist;
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (++p->timer >= 36) {
        pl_start_motion(p, 1, 102);
        fx_spawn_on_player_model_part(p->slot, 1, 5,
                     (ResModel *)(((char *)g_spr_bank_player_fx) + (signed char)(p->slot * 24)), 6,
                     17, 0, &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->timer = 19;
        p->acc.y = -3.0f;
        p->step2++;
    }
    if (pl_step_motion(p)) {
        pl_start_motion(p, 1, 101);
    }
}

void pl_ryoma_attack_kind68_phase2(Fighter *pl)
{
    pl_apply_velocity(pl);
    pl_apply_acceleration(pl);
    if (pl_landed(pl, 0.0f)) {
        pl_start_motion(pl, 1, 103);
        fx_spawn_on_player_model_part(pl->slot, 1, 5,
                     (ResModel *)(((char *)g_spr_bank_player_fx) + (signed char)(pl->slot * 24)), 6,
                     16, 66, &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
        fx_spawn_ryoma_atk68_flash((GameObject *)pl);
        cam_set_shake_ramp(20, 20);
        pl->ground_mode = 0;
        pl->step2++;
        fx_spawn_13((GameObject *)pl);
        pl_spawn_hit_effect_with_se(pl);
        snd_play_char_voice(pl, 53);
    }
    pl_step_motion(pl);
    pl_apply_motion_translation(pl);
}

void pl_ryoma_attack_kind68_phase3(Fighter *pl)
{
    pl->hit_on[0] = 1;
    if (pl_step_motion(pl)) {
        pl_start_motion(pl, 1, 104);
        pl->key_frames_left = pl->key_length = 30;
        if (pl->power_form == 0)
            pl->face[0][5].scale.z = 1.0f;
        else
            pl->face[1][5].scale.z = 1.0f;
        pl->ground_mode = 0;
        pl->step2++;
    }
}

void pl_ryoma_wait_anim_end_b(Fighter *pl)
{
    if (pl_step_motion(pl))
        pl_end_action_choose_state(pl);
}

void pl_ryoma_attack_kind68(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_ryoma_attack_kind68_phase0(p);
        break;
    case 1:
        pl_ryoma_attack_kind68_phase1(p);
        break;
    case 2:
        pl_ryoma_attack_kind68_phase2(p);
        break;
    case 3:
        pl_ryoma_attack_kind68_phase3(p);
        break;
    case 4:
        pl_ryoma_wait_anim_end_b(p);
        break;
    }
}

void pl_ryoma_attack_kind3_start_slash(Fighter *f)
{
    f->vel.x = f->vel.z = 0.0f;
    f->vel.y = 10.0f;
    f->acc.y = -0.399999976f;
    f->ground_mode = 2;
    pl_start_motion(f, 1, 99);
    f->motion_dirty_a = f->motion_dirty_b = 1;
    f->timer = 0;
    f->step2 = (f->slot, 1);
}

void pl_ryoma_attack_kind3_phase0(Fighter *f)
{
    pl_ryoma_attack_kind3_start_slash(f);
    f->count_a = 0;
    if ((f->power_gauge -= 360.0f) < 0) {
        f->power_gauge = 0;
    }
}

void pl_ryoma_attack_kind3_phase1(Fighter *f)
{
    f->timer++;
    if (f->timer == 1) {
        f->face[1][2].active = 0;
        f->effect_flag_c = 3;
    } else if (f->timer == 9) {
        if (!f->power_form) {
            fx_spawn_on_player_part(f->slot, 1, 17, 1, 18, 66, &k_ryoma_blade_trail_from, &k_ryoma_blade_trail_to);
        } else {
            fx_spawn_on_player_part(f->slot, 1, 26, 1, 18, 66, &k_ryoma_power_blade_trail_from, &k_ryoma_power_blade_trail_to);
        }
        if (!f->power_form) {
            fx_spawn_on_player_part(f->slot, 1, 5, 1, 18, 82, &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
        } else {
            fx_spawn_on_player_part(f->slot, 1, 5, 1, 18, 82, &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
        }
    } else if (f->timer == 56) {
        f->face[1][2].active = 1;
        f->effect_flag_c = 0;
    } else if (f->timer == 40) {
    } else if (f->timer > 30 && (f->pressed & 0x400) && f->count_a < 4) {
        pl_ryoma_attack_kind3_start_slash(f);
        if ((f->power_gauge -= 360.0f) < 0) {
            f->power_gauge = 0;
        }
        f->count_a++;
    }
    pl_apply_velocity(f);
    pl_apply_acceleration(f);
    pl_apply_motion_translation(f);
    if (pl_landed(f, 0.0f) && f->vel.y < 0.0f) {
        fx_spawn_eight_point_effect(f->slot, &f->pos);
        pl_change_state(f, 6, 0);
        return;
    }
    if (f->timer == 15) {
        fx_spawn_11((GameObject *)f);
        f->vel.y = 10.0f;
        f->acc.y = f->gravity;
    }
    if (pl_step_motion(f)) {
        pl_end_action_choose_state(f);
    }
}

void pl_ryoma_attack_kind3(Fighter *f)
{
    switch (f->step2) {
    case 0:
        pl_ryoma_attack_kind3_phase0(f);
        break;
    case 1:
        pl_ryoma_attack_kind3_phase1(f);
        break;
    }
}

int pl_ryoma_buttons_held(Fighter *p, int mask)
{
    if (mask & p->held) {
        return 1;
    }
    return 0;
}

void pl_ryoma_attack_kind2_phase0(Fighter *p)
{
    pl_turn_to_opponent(p, 0x8000);
    p->ground_mode = 0;
    pl_start_motion(p, 1, 105);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 0;
    p->count_a = 2;
    p->count_b = 0;
    p->count_c = (p->count_b, 1);
    p->step2++;
    p->effect_flag_b = 2;
    p->effect_flag_c = 3;
    ((Joint *)p->body)[96].active = (p->count_b, 1);
    ((Joint *)p->body)[70].active = (p->count_b, 1);
    if (p->count_c) {
        if (!pl_ryoma_buttons_held(p, 0x200)) {
            p->count_c = 0;
        }
    }
}

void pl_ryoma_step_blade_trail_table(Fighter *p, AtkStep *tbl)
{
    p->timer++;
    if (p->timer == tbl[p->count_b].frame) {
        p->effect_flag_b = tbl[p->count_b].f4;
        p->effect_flag_c = tbl[p->count_b].f8;
        ((Joint *)p->body)[96].active = tbl[p->count_b].fc;
        ((Joint *)p->body)[70].active = tbl[p->count_b].f10;
        p->count_b++;
    }
}

void pl_ryoma_attack_kind2_phase1(Fighter *p)
{
    if (p->count_c) {
        if (!pl_ryoma_buttons_held(p, 0x200)) {
            p->count_c = 0;
        }
    }
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        pl_start_motion(p, 1, 110);
        p->step2++;
        p->effect_flag_b = 3;
        p->effect_flag_c = 3;
        ((Joint *)p->body)[96].active = 0;
        ((Joint *)p->body)[70].active = 0;
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->vel.x = p->vel.y = p->vel.z = 0.0f;
    }
}

void pl_ryoma_attack_kind2_phase2(Fighter *p)
{
    pl_step_motion(p);
    if (p->ground_contact <= 0.0f && p->special_flag != 2) {
        p->vel.y += p->gravity;
    } else {
        p->vel.y = 0.0f;
    }
    pl_apply_velocity(p);
    if (p->power_gauge > 0) {
        if (p->count_c && !pl_ryoma_buttons_held(p, 0x200)) {
            p->count_c = 0;
        }
    } else {
        p->count_c = 0;
    }
    if (p->count_c) {
        pl_turn_to_opponent(p, 0x16C);
    } else {
        fx_spawn_ryoma_atk2_flash((GameObject *)p);
        pl_start_motion(p, 1, 111);
        p->step2++;
        p->f0c = 0;
        if ((p->power_gauge -= 240.0f) < 0) {
            p->power_gauge = 0;
        }
    }
}

void pl_ryoma_attack_kind2_phase3(Fighter *p)
{
    pl_ryoma_step_blade_trail_table(p, k_ryoma_attack2_trail_steps);
    if (p->timer < 7) {
        pl_turn_to_opponent(p, 0x16C);
    }
    if (p->timer == 8) {
        ((Joint *)p->body)[77].scale.z = 2.0f;
        fx_spawn_ryoma_joint_flash((GameObject *)p);
        fx_spawn_12(p, 9, 0, 75.0f);
        fx_spawn_12(p, 9, 0, 150.0f);
        fx_spawn_12(p, 9, 0, 225.0f);
    }
    if (p->timer == 10) {
        ((Joint *)p->body)[77].scale.z = 1.0f;
    }
    if (p->pressed & 0x200) {
        p->f0c = 1;
    }
    if (p->f0c && p->timer > 12 && p->timer < 15 && p->count_a) {
        p->f0c = 0;
        p->count_a--;
        p->timer = -10;
        p->count_b = 0;
        pl_start_motion(p, 1, 111);
        p->key_frames_left = p->key_length = 10;
        pl_turn_to_opponent(p, 0x8000);
        if ((p->power_gauge -= 240.0f) < 0) {
            p->power_gauge = 0;
        }
    } else {
        if (0U) {
        }
        pl_apply_motion_translation(p);
        if (pl_step_motion(p)) {
            pl_start_motion(p, 1, 112);
            p->effect_flag_b = 2;
            p->effect_flag_c = 3;
            p->step2++;
            p->motion_dirty_a = p->motion_dirty_b = 1;
        }
    }
}

void pl_ryoma_attack_kind2_phase4(Fighter *p)
{
    pl_ryoma_step_blade_trail_table(p, k_ryoma_attack2_trail_steps);
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_ryoma_attack_kind2(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_ryoma_attack_kind2_phase0(p);
        break;
    case 1:
        pl_ryoma_attack_kind2_phase1(p);
        break;
    case 2:
        pl_ryoma_attack_kind2_phase2(p);
        break;
    case 3:
        pl_ryoma_attack_kind2_phase3(p);
        break;
    case 4:
        pl_ryoma_attack_kind2_phase4(p);
        break;
    }
}

void pl_ryoma_attack_kind4_phase0(Fighter *p)
{
    pl_turn_to_opponent(p, 0x8000);
    p->vel.x = math_cos_angle16(-p->rot.y + 0x14000) * 15.0f;
    p->vel.z = math_sin_angle16(-p->rot.y + 0x14000) * 15.0f;
    p->vel.y = -40.0f;
    p->ground_mode = 2;
    pl_start_motion(p, 1, 106);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step2++;
    p->effect_flag_b = 3;
    p->effect_flag_c = 3;
    ((Joint *)p->body)[96].active = 0;
    ((Joint *)p->body)[70].active = 0;
    p->timer = 0;
    p->count_a = 2;
    p->count_b = 0;
    p->count_c = (p->count_b, 1);
    fx_spawn_ryoma_spin_flash((GameObject *)p);
}

void pl_ryoma_attack_kind4_phase1(Fighter *p)
{
    if (p->count_c) {
        if (!pl_ryoma_buttons_held(p, 0x200)) {
            p->count_c = 0;
        }
    }
    pl_apply_velocity(p);
    pl_apply_motion_translation(p);
    if (pl_landed(p, 0.0f) && p->vel.y < 0.0f) {
        pl_start_motion(p, 1, 107);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        pl_spawn_hit_effect_with_se(p);
        p->step2++;
        p->ground_mode = 0;
        pl_turn_to_opponent(p, 0x8000);
        return;
    }
    pl_step_motion(p);
}

void pl_ryoma_attack_kind4_phase2(Fighter *p)
{
    if (p->count_c) {
        if (!pl_ryoma_buttons_held(p, 0x200)) {
            p->count_c = 0;
        }
    }
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        pl_start_motion(p, 1, 110);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->effect_flag_b = 3;
        p->effect_flag_c = 3;
        ((Joint *)p->body)[96].active = 0;
        ((Joint *)p->body)[70].active = 0;
        p->step2++;
        p->vel.x = p->vel.y = p->vel.z = 0.0f;
    }
}

void pl_ryoma_attack_kind4_phase3(Fighter *p)
{
    pl_step_motion(p);
    if (p->ground_contact <= 0.0f && p->special_flag != 2) {
        p->vel.y += p->gravity;
    } else {
        p->vel.y = 0.0f;
    }
    pl_apply_velocity(p);
    if (p->power_gauge > 0) {
        if (p->count_c && !pl_ryoma_buttons_held(p, 0x200)) {
            p->count_c = 0;
        }
    } else {
        p->count_c = 0;
    }
    if (p->count_c) {
        pl_turn_to_opponent(p, 0x16C);
    } else {
        fx_spawn_ryoma_atk2_flash((GameObject *)p);
        pl_start_motion(p, 1, 111);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step2++;
        p->f0c = 0;
        if ((p->power_gauge -= 240.0f) < 0) {
            p->power_gauge = 0;
        }
    }
}

void pl_ryoma_attack_kind4_phase4(Fighter *p)
{
    pl_ryoma_step_blade_trail_table(p, k_ryoma_attack2_trail_steps);
    if (p->timer <= 8) {
        pl_turn_to_opponent(p, 0x16C);
    }
    if (p->timer == 8) {
        ((Joint *)p->body)[77].scale.z = 2.0f;
        fx_spawn_ryoma_joint_flash((GameObject *)p);
        fx_spawn_12(p, 9, 1, 75.0f);
        fx_spawn_12(p, 9, 1, 150.0f);
        fx_spawn_12(p, 9, 1, 225.0f);
    }
    if (p->timer == 10) {
        ((Joint *)p->body)[77].scale.z = 1.0f;
    }
    if (p->pressed & 0x200) {
        p->f0c = 1;
    }
    if (p->f0c && p->timer > 12 && p->timer < 15 && p->count_a) {
        p->f0c = 0;
        p->count_a--;
        p->timer = -10;
        p->count_b = 0;
        pl_start_motion(p, 1, 111);
        p->key_frames_left = p->key_length = 10;
        pl_turn_to_opponent(p, 0x8000);
        if ((p->power_gauge -= 240.0f) < 0) {
            p->power_gauge = 0;
        }
    } else {
        if (0U) {
        }
        pl_apply_motion_translation(p);
        if (pl_step_motion(p)) {
            pl_start_motion(p, 1, 112);
            p->motion_dirty_a = p->motion_dirty_b = 1;
            p->effect_flag_b = 2;
            p->effect_flag_c = 3;
            p->step2++;
        }
    }
}

void pl_ryoma_attack_kind4_phase5(Fighter *p)
{
    pl_ryoma_step_blade_trail_table(p, k_ryoma_attack2_trail_steps);
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_ryoma_attack_kind4(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_ryoma_attack_kind4_phase0(p);
        break;
    case 1:
        pl_ryoma_attack_kind4_phase1(p);
        break;
    case 2:
        pl_ryoma_attack_kind4_phase2(p);
        break;
    case 3:
        pl_ryoma_attack_kind4_phase3(p);
        break;
    case 4:
        pl_ryoma_attack_kind4_phase4(p);
        break;
    case 5:
        pl_ryoma_attack_kind4_phase5(p);
        break;
    }
}

void pl_ryoma_attack_kind5_phase0(Fighter *p)
{
    p->ground_mode = 0;
    pl_start_motion(p, 1, 108);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 0;
    p->count_a = 0;
    p->count_b = 0;
    p->effect_flag_b = 2;
    p->effect_flag_c = 3;
    ((Joint *)p->body)[72].active = 0;
    p->step2++;
}

void pl_ryoma_attack_kind5_phase1(Fighter *p)
{
    p->timer++;
    if (p->timer == 26) {
        if (!p->power_form) {
            fx_spawn_on_player_part(p->slot, 1, 17, 1, 112, 66, &k_ryoma_blade_trail_from, &k_ryoma_blade_trail_to);
        } else {
            fx_spawn_on_player_part(p->slot, 1, 26, 1, 112, 66, &k_ryoma_power_blade_trail_from, &k_ryoma_power_blade_trail_to);
        }
    }
    if (p->timer == 25) {
        pl_start_hit_freeze(p, 0);
        fx_spawn_ryoma_owner_flash(p, 115);
    }
    if (p->timer > 31 && p->timer < 136 && p->timer % 5 == 0) {
        fx_spawn_ryoma_spray((GameObject *)p, p->timer & 3);
        snd_play_char_voice(p, 51);
    }
    if (p->timer == 140) {
        ((Joint *)p->body)[72].active = 1;
        p->effect_flag_b = 0;
        p->effect_flag_c = 0;
        p->step2++;
        p->timer = 60;
    }
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_ryoma_attack_kind5_phase2(Fighter *p)
{
    if (p->timer) {
        p->timer--;
    } else {
        pl_apply_motion_translation(p);
        if (pl_step_motion(p)) {
            pl_end_action_choose_state(p);
        }
    }
}

void pl_ryoma_attack_kind5(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_ryoma_attack_kind5_phase0(p);
        break;
    case 1:
        pl_ryoma_attack_kind5_phase1(p);
        break;
    case 2:
        pl_ryoma_attack_kind5_phase2(p);
        break;
    }
}

void pl_ryoma_attack_kind7_phase0(Fighter *p)
{
    float zero = 0.0f;

    p->vel.z = zero;
    p->vel.x = zero;
    p->vel.y = zero;
    p->acc.y = -0.29999998f;
    p->ground_mode = 2;
    pl_start_motion(p, 1, 109);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 0;
    p->count_a = 0;
    p->count_b = 0;
    p->step2++;
    p->effect_flag_b = 2;
    p->effect_flag_c = 3;
    ((Joint *)p->body)[72].active = 0;
}

void pl_ryoma_attack_kind7_phase1(Fighter *p)
{
    p->timer++;
    if (p->timer == 26) {
        if (!p->power_form) {
            fx_spawn_on_player_part(p->slot, 1, 17, 1, 112, 66, &k_ryoma_blade_trail_from, &k_ryoma_blade_trail_to);
        } else {
            fx_spawn_on_player_part(p->slot, 1, 26, 1, 112, 66, &k_ryoma_power_blade_trail_from, &k_ryoma_power_blade_trail_to);
        }
    }
    p->vel.y = p->timer & 32 ? 2.3f : -2.0f;
    pl_apply_velocity(p);
    if (p->timer == 25) {
        pl_start_hit_freeze(p, 0);
        fx_spawn_ryoma_owner_flash(p, 115);
    }
    if (p->timer > 31 && p->timer < 136 && p->timer % 5 == 0) {
        fx_spawn_ryoma_spray((GameObject *)p, p->timer & 3);
        snd_play_char_voice(p, 51);
    }
    if (p->timer == 140) {
        ((Joint *)p->body)[72].active = 1;
        p->effect_flag_b = 0;
        p->effect_flag_c = 0;
        p->step2++;
        p->count_a = 60;
    }
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_ryoma_attack_kind7_phase2(Fighter *p)
{
    p->timer++;
    if (p->timer < 208) {
        p->vel.y = p->timer & 32 ? 2.3f : -2.0f;
        pl_apply_velocity(p);
    } else if (p->timer == 208) {
        p->vel.y = 19.0f;
        p->acc.y = -1.0f;
        if (0U) {
        }
        pl_apply_velocity(p);
    } else {
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
    }
    if (p->count_a) {
        p->count_a--;
    } else {
        pl_apply_motion_translation(p);
        if (pl_step_motion(p)) {
            pl_end_action_choose_state(p);
        }
    }
}

void pl_ryoma_attack_kind7(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_ryoma_attack_kind7_phase0(p);
        break;
    case 1:
        pl_ryoma_attack_kind7_phase1(p);
        break;
    case 2:
        pl_ryoma_attack_kind7_phase2(p);
        break;
    }
}

void pl_ryoma_cue_table_next(Fighter *p, signed char *cue, short frame, short *idx)
{
    if (*cue == frame) {
        p->effect_flag_b = *++cue;
        cue++;
        p->effect_flag_c = *cue;
        ++*idx;
    }
}

void pl_ryoma_state11_update(Fighter *p)
{
    int i;
    int mode;

    switch (p->step) {
    case 0:
        switch (p->step2) {
        case 0:
            pl_start_motion(p, 3, 2);
            p->effect_flag_c = 1;
            fx_spawn_ryoma_st11_sparks((GameObject *)p);
            for (i = 0; i < 12; i++) {
                fx_spawn_ryoma_state11_petals((GameObject *)p);
            }
            break;
        case 1:
            pl_start_motion(p, 3, 3);
            p->effect_flag_b = 3;
            p->effect_flag_c = 2;
            ((Joint *)((char *)&((Joint *)p->body)[40] + (short)(p->power_form * 5280)))->active =
                0;
            for (i = 0; i < 12; i++) {
                fx_spawn_ryoma_state11_petals((GameObject *)p);
            }
            break;
        case 2:
            pl_start_motion(p, 3, 6);
            p->effect_flag_c = 1;
            break;
        default:
            pl_start_motion(p, 3, 5);
            break;
        }
        ((Joint *)p->body)[45].active = 1;
        ((Joint *)p->body)[75].active = 1;
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->step++;
        p->count_b = 0;
        p->count_c = 0;
        break;
    case 1:
        pl_step_motion(p);
        p->count_b++;
        mode = g_region_variant;
        switch (p->step2) {
        case 0:
            pl_ryoma_cue_table_next(p, (signed char *)(k_ryoma_state11_cues[(char)p->count_c]), p->count_b,
                                    &p->count_c);
            break;
        case 1:
            if (p->count_b == 159) {
                if (mode != 1) {
                    if (p->power_form == 0) {
                        ((Joint *)p->body)[47].scale.z = 0.0f;
                    } else {
                        ((Joint *)p->body)[77].scale.z = 0.0f;
                    }
                }
            }
            break;
        case 2:
            break;
        default:
            if (p->count_b == 34) {
                if (mode != 1) {
                    fx_spawn_ryoma_st11_rising(p);
                }
                if (p->power_form == 0) {
                    ((Joint *)p->body)[45].active = 0;
                } else {
                    ((Joint *)p->body)[75].active = 0;
                }
            }
            break;
        }
        break;
    }
}

void pl_ryoma_state12_init(Fighter *p)
{
    if (!p->step2) {
        pl_start_motion(p, 3, 0);
        if (!p->power_form) {
            fx_spawn_on_player_part(p->slot, 1, 5, 1, 100, 82, &k_ryoma_part5_trail_from, &k_ryoma_part5_trail_to);
        } else {
            fx_spawn_on_player_part(p->slot, 1, 5, 1, 100, 82, &k_ryoma_power_part5_trail_from, &k_ryoma_power_part5_trail_to);
        }
        p->step2 = 0;
    } else {
        fx_spawn_ryoma_spinning_triplet(p);
        pl_start_motion(p, 3, 1);
        p->step2 = 1;
        p->effect_flag_b = 2;
        p->effect_flag_c = 3;
        p->count_b = 0;
        p->count_c = 0;
    }
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step++;
}

void pl_ryoma_state12_form0_step(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
        pl_timer_arm_forever(p);
    }
}

void pl_ryoma_state12_form1_step(Fighter *p)
{
    p->count_b++;
    pl_ryoma_cue_table_next(p, (signed char *)(k_ryoma_state12_cues[(char)p->count_c]), p->count_b,
                            &p->count_c);
    if (p->count_b == 37) {
        if (!p->power_form) {
            fx_spawn_on_player_part(p->slot, 1, 17, 1, 28, 66, &k_ryoma_blade_trail_from, &k_ryoma_blade_trail_to);
        } else {
            fx_spawn_on_player_part(p->slot, 1, 26, 1, 28, 66, &k_ryoma_power_blade_trail_from, &k_ryoma_power_blade_trail_to);
        }
    }
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
        pl_timer_arm_forever(p);
    }
}

void pl_ryoma_state12_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_ryoma_state12_init(p);
        break;
    case 1:
        switch (p->step2) {
        case 0:
            pl_ryoma_state12_form0_step(p);
            break;
        default:
            pl_ryoma_state12_form1_step(p);
            break;
        }
        break;
    }
}

void pl_ryoma_state31_init(Fighter *p)
{
    pl_start_motion(p, 3, 7);
    p->effect_flag_b = 0;
    p->effect_flag_c = 1;
    p->count_b = 0;
    p->count_c = 0;
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step2++;
}

void pl_ryoma_state31_step(Fighter *p)
{
    p->count_b++;
    pl_ryoma_cue_table_next(p, (signed char *)(k_ryoma_state31_cues[(char)p->count_c]), p->count_b,
                            &p->count_c);
    if (p->count_b == 21) {
        fx_spawn_ryoma_joint_trail(p, 78);
    }
    if (pl_step_motion(p)) {
        p->step++;
    }
}

void pl_ryoma_state31_update(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_ryoma_state31_init(p);
        break;
    case 1:
        pl_ryoma_state31_step(p);
        break;
    }
}

int pl_ryoma_check_special_input(Fighter *p)
{
    if (pl_detect_special_input(p, &k_ryoma_check_special_input_commands[1])) {
        return 1;
    }
    if (pl_detect_special_input(p, &k_ryoma_check_special_input_commands[0])) {
        return 0;
    }
    if (pl_detect_special_input(p, &k_ryoma_check_special_input_commands[2])) {
        return 2;
    }
    return 99;
}

void pl_ryoma_special_move_dispatch(Fighter *p)
{
    g_pl_ryoma_special_tbl[p->special_index](p);
}
