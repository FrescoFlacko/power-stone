/* @unit 0c06f8a8-0c070598 -extra=a=400 -macsave=1 */
/* Wang Tang: power attacks 6 and 8, a rush that ends in blows from all sides, and a pair of shots that the game
   never uses. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

#define PLAYER(n) ((Pl_3 *)(g_players + (unsigned short)((n)*0x72D0)))
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
#define DEG(d) ((int)((float)(d)*ANGLE_TURN / DEGREES_TURN))
typedef struct {
    short count;
    signed char used;
} Work;
typedef struct {
    Vec3 at;
    Vec3 eye;
} CamView;
extern signed char pl_step_motion(Fighter *);
extern void pl_end_action_choose_state(Fighter *);
extern void pl_start_motion(void *p, char bank, char motion);
extern void pl_start_hit_freeze(void *, int);
extern int pl_angle_to_opponent(Fighter *);
extern void obj_spawn_wt_joint_hit_ring(void *, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern char pl_get_hit_count_of_opponent(void *);
extern void cam_request_mode_03(int, int);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_step_motion_owner(Fighter *);
extern void pl_start_motion_owner(Fighter *, int, int);
extern void pl_apply_motion_translation(Fighter *);
extern signed char pl_landed(Fighter *, float);
extern void pl_turn_to_opponent(Fighter *, int);
extern void pl_change_state(Fighter *, int, int);
extern void obj_place_linked_ahead(Fighter *, int, float);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void fx_spawn_hit_effect(Vec3 *, Rot3 *, int, int);
extern void snd_play_hit_se(char, int);
extern void obj_set_owner_hit_record(Fighter *, int);
extern void obj_force_owner_state27(Fighter *, int);
extern void snd_play_char_voice(Fighter *, int);
extern void snd_play_side_se(int, int);
extern float math_rand_float(void);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern void cam_set_shake_ramp(int a, int b);
extern void fx_spawn_wangtang_drift_flash(Fighter *p, int k);
extern void obj_spawn_wt_joint_rings(void *, int);
extern void fx_spawn_wangtang_moving_flash(GameObject *, unsigned char);
extern void pl_force_hit_by_record(void *, int);
extern void cam_force_mode(int, int, int);

/* Unused Wang Tang shot: stops and starts motion 96 */
void pl_wangtang_ground_shot_start(Fighter *fighter)
{
    fighter->vel.y = 0.0f;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->ground_mode = GROUND_STAND;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 96);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->timer = 0;
    fighter->count_a = 0;
    fighter->step2++;
}

/* Unused shots: from frame 20 on, a press of X between frames 2 and 22 leads to the second one. */
void pl_wangtang_ground_shot_first(Fighter *fighter)
{
    fighter->timer++;
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
    if (fighter->timer >= 2 && fighter->timer <= 22) {
        if (fighter->pressed & BTN_X) {
            fighter->count_a = 1;
        }
    }
    if (fighter->timer >= 20 && fighter->count_a) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 97);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 0;
        fighter->count_a = 0;
        fighter->step2++;
    }
}

/* Unused shots: same as the first, back to motion 96. */
void pl_wangtang_ground_shot_second(Fighter *fighter)
{
    fighter->timer++;
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
    if (fighter->timer >= 2 && fighter->timer <= 22) {
        if (fighter->pressed & BTN_X) {
            fighter->count_a = 1;
        }
    }
    if (fighter->timer >= 20 && fighter->count_a) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 96);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->timer = 0;
        fighter->count_a = 0;
        fighter->step2++;
    }
}

/* Waits for the end of the motion. */
void pl_wangtang_wait_anim_end_d(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Both fighters freeze; turns to the opponent. */
void pl_wangtang_attack_kind68_phase0(Fighter *fighter)
{
    pl_start_hit_freeze(fighter, 0);
    fighter->ground_mode = GROUND_STAND;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    pl_start_motion(fighter, MOT_BANK_ATTACK, 106);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    obj_spawn_wt_joint_hit_ring(fighter, 0);
    fighter->timer = 6;
    fighter->count_c = 0;
    fighter->step2 = 1;
}

/* Rushes forward after 6 frames. */
void pl_wangtang_attack_kind68_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (!--fighter->timer) {
        fighter->ground_mode = GROUND_AIR;
        fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 40.0f;
        fighter->acc.x = 0.0f;
        fighter->vel.y = 10.0f;
        fighter->acc.y = -1.0f;
        fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 40.0f;
        fighter->acc.z = 0.0f;
        fighter->hit_count = 0;
        fighter->timer = 30;
        fighter->count_a = 3;
        fighter->step2 = 2;
    }
}

/* The rush. The first two hits throw the opponent up and Wang Tang follows; the third starts the blows from all
   sides. The final boss is never thrown. */
void pl_wangtang_attack_kind68_phase2(Fighter *fighter)
{
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter) == 1) {
        fighter->hit_count = 0;
        if (!--fighter->count_a && fighter->opponent->chara != CHARA_VALGAS_BOSS) {
            fighter->hit_count = 0;
            fighter->timer = 10;
            fighter->count_a = 9;
            fighter->count_c = 1;
            fighter->step2 = 3;
            if (((signed char *)&g_game_state)[0x27])
                goto end;
            return;
        }
        if (fighter->opponent->chara != CHARA_VALGAS_BOSS)
            cam_request_mode_03(3, fighter->slot);
        pl_start_motion(fighter, MOT_BANK_ATTACK, 108);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->vel.x = 0.0f;
        fighter->acc.x = 0.0f;
        fighter->vel.y = 36.0f;
        fighter->acc.y = -2.0f;
        fighter->vel.z = 0.0f;
        fighter->acc.z = 0.0f;
        fighter->timer = 30;
        fighter->count_c = 1;
        return;
    }
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    fighter->vel.x -= fighter->vel.x / 20.0f;
    fighter->vel.z -= fighter->vel.z / 20.0f;
    if (!--fighter->timer) {
    end:
        fighter->acc.y = -1.0f;
        fighter->step2 = 8;
    }
}

/* Appears at a random place 200 to 300 units from the opponent and flies at him. Repeated nine times. */
void pl_wangtang_attack_kind68_phase3(Fighter *fighter)
{
    float dx, dy, dz, radius;
    int angle;

    fighter->special_flag = PUSH_OFF;
    fighter->hit_on[2] = 1;
    fighter->rot.x = DEG(RAND(180) - 90);
    fighter->rot.y = DEG(RAND(90) - 45) + fighter->rot.y;
    radius = RAND(100) + 200.0f;
    fighter->pos.x =
        fighter->opponent->pos.x + radius * math_sin_angle16(HEADING_BASE - fighter->rot.x) *
                                       math_cos_angle16(HEADING_BASE - fighter->rot.y);
    fighter->pos.y =
        fighter->opponent->pos.y + radius * math_cos_angle16(HEADING_BASE - fighter->rot.x);
    fighter->pos.z =
        fighter->opponent->pos.z + radius * math_sin_angle16(HEADING_BASE - fighter->rot.x) *
                                       math_sin_angle16(HEADING_BASE - fighter->rot.y);
    if (fighter->count_a == 9) {
        dx = fighter->opponent->pos.x - fighter->pos.x;
        dy = fighter->opponent->pos.y - fighter->pos.y;
        dz = fighter->opponent->pos.z - fighter->pos.z;
    } else {
        dx = fighter->opponent->pos.x - fighter->pos.x;
        dy = fighter->opponent->pos.y - fighter->pos.y + RAND(150) + -75.0f;
        dz = fighter->opponent->pos.z - fighter->pos.z;
    }
    if (dx == 0.0f)
        dx = 0.000001f;
    if (dy == 0.0f)
        dy = 0.000001f;
    if (dz == 0.0f)
        dz = 0.000001f;
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f)
        angle += ANGLE_180;
    fighter->rot.y = (unsigned short)(angle + ANGLE_90);
    angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f)
        angle += ANGLE_180;
    fighter->rot.x = -(unsigned short)(angle + ANGLE_90);
    fighter->vel.x = math_sin_angle16(HEADING_BASE - fighter->rot.x) *
                     math_cos_angle16(HEADING_BASE - fighter->rot.y) * 50.0f;
    fighter->vel.y = math_cos_angle16(HEADING_BASE - fighter->rot.x) * 50.0f;
    fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.x) *
                     math_sin_angle16(HEADING_BASE - fighter->rot.y) * 50.0f;
    fighter->acc.x = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.z = 0.0f;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 109);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2 = 4;
}

/* One flight of 10 frames through the opponent, with a flash and a voice at a hit. Stops at once when the round is
   decided. */
void pl_wangtang_attack_kind68_phase4(Fighter *fighter)
{
    if (g_last_match_result[0]) {
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_FALL_AFTER_MOVE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->rot.x = 0;
        fighter->vel.x = fighter->vel.x / 5.0f;
        fighter->vel.z = fighter->vel.z / 5.0f;
        fighter->vel.y = 0.0f;
        fighter->acc.y = -1.0f;
        fighter->step2 = 8;
        return;
    }
    fighter->special_flag = PUSH_OFF;
    fighter->hit_on[2] = 1;
    pl_step_motion(fighter);
    fighter->pos.x += fighter->vel.x;
    fighter->pos.y -= fighter->vel.y;
    fighter->pos.z += fighter->vel.z;
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter) == 1) {
        fighter->hit_count = 0;
        fx_spawn_wangtang_drift_flash(fighter, 0);
        snd_play_char_voice(fighter, 51);
        if (fighter->opponent->chara != CHARA_VALGAS_BOSS) {
            cam_request_mode_03(4, fighter->slot);
        }
    }
    if (--fighter->timer == 0) {
        fighter->timer = 10;
        fighter->step2 = --fighter->count_a ? 3 : 5;
    }
}

/* Last blow: flies through the opponent on a line chosen by the place of the camera, turned by 45 or 135 degrees
   at random. */
void pl_wangtang_attack_kind68_phase5(Fighter *fighter)
{
    CamView *view;
    Vec3 *eye;
    float offset;
    float dx, dy, dz;
    int yaw, pitch;

    fighter->special_flag = PUSH_OFF;
    fighter->hit_on[2] = 1;
    offset = -0.0f;
    view = &(*(CamView *)g_cam_records[0].eye);
    eye = &view->eye;
    dx = eye->x - fighter->opponent->pos.x + offset;
    dy = eye->y - fighter->opponent->pos.y - 120.0f;
    dz = eye->z - fighter->opponent->pos.z + offset;
    if (dx == 0.0f) {
        dx = 1e-6f;
    }
    if (dy == 0.0f) {
        dy = 1e-6f;
    }
    if (dz == 0.0f) {
        dz = 1e-6f;
    }
    if (0U) { /* no effect: steers SHC's registers */
        dx = dx;
        dx = dx;
        dz = dz;
    }
    yaw = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        yaw += ANGLE_180;
    }
    fighter->rot.y = (yaw + ANGLE_90) & ANGLE_MASK;
    pitch = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f) {
        pitch += ANGLE_180;
    }
    fighter->rot.x = -((pitch + ANGLE_90) & ANGLE_MASK);
    switch ((unsigned int)(math_rand_float() * RAND_SPAN) % 5) {
    case 0:
        break;
    case 1:
        fighter->rot.y += ANGLE_45;
        break;
    case 2:
        fighter->rot.y += -ANGLE_45;
        break;
    case 3:
        fighter->rot.y += ANGLE_135;
        break;
    case 4:
        fighter->rot.y += -ANGLE_135;
        break;
    }
    fighter->vel.x = math_sin_angle16(HEADING_BASE - fighter->rot.x) *
                     math_cos_angle16(HEADING_BASE - fighter->rot.y) * 30.0f;
    fighter->vel.y = math_cos_angle16(HEADING_BASE - fighter->rot.x) * 30.0f;
    fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.x) *
                     math_sin_angle16(HEADING_BASE - fighter->rot.y) * 30.0f;
    fighter->pos.x = fighter->opponent->pos.x - fighter->vel.x * 5.0f;
    fighter->pos.y = fighter->opponent->pos.y + fighter->vel.y * 5.0f;
    fighter->pos.z = fighter->opponent->pos.z - fighter->vel.z * 5.0f;
    fighter->acc.x = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.z = 0.0f;
    obj_spawn_wt_joint_rings(fighter, 0);
    fx_spawn_wangtang_moving_flash((GameObject *)fighter, 0);
    fx_spawn_wangtang_moving_flash((GameObject *)fighter, 1);
    fx_spawn_wangtang_moving_flash((GameObject *)fighter, 2);
    fx_spawn_wangtang_moving_flash((GameObject *)fighter, 3);
    if (fighter->opponent->chara != CHARA_VALGAS_BOSS) {
        cam_request_mode_03(30, fighter->slot);
    }
    pl_start_motion(fighter, MOT_BANK_ATTACK, 110);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->step2 = 6;
}

/* The last blow hits with record 123. */
void pl_wangtang_attack_kind68_phase6(Fighter *fighter)
{
    if (((signed char *)&g_game_state)[0x27]) {
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_FALL_AFTER_MOVE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->rot.x = 0;
        fighter->vel.x = fighter->vel.x / 5.0f;
        fighter->vel.z = fighter->vel.z / 5.0f;
        fighter->vel.y = 0.0f;
        fighter->acc.y = -1.0f;
        fighter->step2 = 8;
        return;
    }
    fighter->special_flag = PUSH_OFF;
    fighter->hit_on[2] = 1;
    pl_step_motion(fighter);
    fighter->pos.x += fighter->vel.x;
    fighter->pos.y -= fighter->vel.y;
    fighter->pos.z += fighter->vel.z;
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter) == 1) {
        fighter->hit_count = 0;
        pl_force_hit_by_record(fighter->opponent, 123);
        snd_play_char_voice(fighter, 53);
        fighter->vel.y = 0.0f;
        fighter->acc.y = -1.0f;
        fighter->timer = 2;
        fighter->step2 = 7;
    }
}

/* Two frames later the camera is free again. */
void pl_wangtang_attack_kind68_phase7(Fighter *fighter)
{
    fighter->special_flag = PUSH_OFF;
    fighter->hit_on[2] = 1;
    pl_step_motion(fighter);
    if (--fighter->timer == 0) {
        if (fighter->opponent->chara != CHARA_VALGAS_BOSS) {
            cam_force_mode(0, 0, 64);
        }
        fighter->special_flag = PUSH_NORMAL;
        fighter->hit_on[2] = 0;
        fighter->step2 = 8;
    }
}

/* Falls and lands. */
void pl_wangtang_attack_kind68_phase8(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    fighter->vel.x -= fighter->vel.x / 10.0f;
    fighter->vel.z -= fighter->vel.z / 10.0f;
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        if (fighter->opponent->chara != CHARA_VALGAS_BOSS) {
            cam_force_mode(0, 0, 64);
        }
        pl_end_action_choose_state(fighter);
    }
}

/* Wang Tang power attacks 6 and 8, phase 9: ends the action */
void pl_wangtang_attack_kind68_phase9(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
    }
}

/* Phase dispatcher. */
void pl_wangtang_attack_kind68(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_wangtang_attack_kind68_phase0(fighter);
        break;
    case 1:
        pl_wangtang_attack_kind68_phase1(fighter);
        break;
    case 2:
        pl_wangtang_attack_kind68_phase2(fighter);
        break;
    case 3:
        pl_wangtang_attack_kind68_phase3(fighter);
        break;
    case 4:
        pl_wangtang_attack_kind68_phase4(fighter);
        break;
    case 5:
        pl_wangtang_attack_kind68_phase5(fighter);
        break;
    case 6:
        pl_wangtang_attack_kind68_phase6(fighter);
        break;
    case 7:
        pl_wangtang_attack_kind68_phase7(fighter);
        break;
    case 8:
        pl_wangtang_attack_kind68_phase8(fighter);
        break;
    case 9:
        pl_wangtang_attack_kind68_phase9(fighter);
        break;
    }
}
