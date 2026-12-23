/* @unit 0c06f8a8-0c070598 -extra=a=400 -macsave=1 */
#include "game/globals.h"

#define PLAYER(n) ((Pl_3 *)(g_players + (unsigned short)((n)*0x72D0)))
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
#define DEG(d) ((int)((float)(d)*65536.0f / 360.0f))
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

void pl_wangtang_ground_shot_start(Fighter *p)
{
    p->vel.y = 0.0f;
    p->vel.z = 0.0f;
    p->vel.x = 0.0f;
    p->acc.y = 0.0f;
    p->acc.z = 0.0f;
    p->acc.x = 0.0f;
    p->ground_mode = 0;
    pl_start_motion(p, 1, 96);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->timer = 0;
    p->count_a = 0;
    p->step2++;
}

void pl_wangtang_ground_shot_first(Fighter *p)
{
    p->timer++;
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
    if (p->timer >= 2 && p->timer <= 22) {
        if (p->pressed & 0x400) {
            p->count_a = 1;
        }
    }
    if (p->timer >= 20 && p->count_a) {
        pl_start_motion(p, 1, 97);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->timer = 0;
        p->count_a = 0;
        p->step2++;
    }
}

void pl_wangtang_ground_shot_second(Fighter *p)
{
    p->timer++;
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
    if (p->timer >= 2 && p->timer <= 22) {
        if (p->pressed & 0x400) {
            p->count_a = 1;
        }
    }
    if (p->timer >= 20 && p->count_a) {
        pl_start_motion(p, 1, 96);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->timer = 0;
        p->count_a = 0;
        p->step2++;
    }
}

void pl_wangtang_wait_anim_end_d(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
    }
}

void pl_wangtang_attack_kind68_phase0(Fighter *p)
{
    pl_start_hit_freeze(p, 0);
    p->ground_mode = 0;
    p->rot.y = pl_angle_to_opponent(p);
    pl_start_motion(p, 1, 106);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    obj_spawn_wt_joint_hit_ring(p, 0);
    p->timer = 6;
    p->count_c = 0;
    p->step2 = 1;
}

void pl_wangtang_attack_kind68_phase1(Fighter *p)
{
    pl_step_motion(p);
    if (!--p->timer) {
        p->ground_mode = 2;
        p->vel.x = math_cos_angle16(0x14000 - p->rot.y) * 40.0f;
        p->acc.x = 0.0f;
        p->vel.y = 10.0f;
        p->acc.y = -1.0f;
        p->vel.z = math_sin_angle16(0x14000 - p->rot.y) * 40.0f;
        p->acc.z = 0.0f;
        p->hit_count = 0;
        p->timer = 30;
        p->count_a = 3;
        p->step2 = 2;
    }
}

void pl_wangtang_attack_kind68_phase2(Fighter *p)
{
    if (p->hit_count && pl_get_hit_count_of_opponent(p) == 1) {
        p->hit_count = 0;
        if (!--p->count_a && p->opponent->chara != 10) {
            p->hit_count = 0;
            p->timer = 10;
            p->count_a = 9;
            p->count_c = 1;
            p->step2 = 3;
            if (((signed char *)&g_game_state)[0x27])
                goto end;
            return;
        }
        if (p->opponent->chara != 10)
            cam_request_mode_03(3, p->slot);
        pl_start_motion(p, 1, 108);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->vel.x = 0.0f;
        p->acc.x = 0.0f;
        p->vel.y = 36.0f;
        p->acc.y = -2.0f;
        p->vel.z = 0.0f;
        p->acc.z = 0.0f;
        p->timer = 30;
        p->count_c = 1;
        return;
    }
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    p->vel.x -= p->vel.x / 20.0f;
    p->vel.z -= p->vel.z / 20.0f;
    if (!--p->timer) {
    end:
        p->acc.y = -1.0f;
        p->step2 = 8;
    }
}

void pl_wangtang_attack_kind68_phase3(Fighter *pl)
{
    float dx, dy, dz, r;
    int a;

    pl->special_flag = 2;
    pl->hit_on[2] = 1;
    pl->rot.x = DEG(RAND(180) - 90);
    pl->rot.y = DEG(RAND(90) - 45) + pl->rot.y;
    r = RAND(100) + 200.0f;
    pl->pos.x = pl->opponent->pos.x +
                r * math_sin_angle16(0x14000 - pl->rot.x) * math_cos_angle16(0x14000 - pl->rot.y);
    pl->pos.y = pl->opponent->pos.y + r * math_cos_angle16(0x14000 - pl->rot.x);
    pl->pos.z = pl->opponent->pos.z +
                r * math_sin_angle16(0x14000 - pl->rot.x) * math_sin_angle16(0x14000 - pl->rot.y);
    if (pl->count_a == 9) {
        dx = pl->opponent->pos.x - pl->pos.x;
        dy = pl->opponent->pos.y - pl->pos.y;
        dz = pl->opponent->pos.z - pl->pos.z;
    } else {
        dx = pl->opponent->pos.x - pl->pos.x;
        dy = pl->opponent->pos.y - pl->pos.y + RAND(150) + -75.0f;
        dz = pl->opponent->pos.z - pl->pos.z;
    }
    if (dx == 0.0f)
        dx = 0.000001f;
    if (dy == 0.0f)
        dy = 0.000001f;
    if (dz == 0.0f)
        dz = 0.000001f;
    a = math_atan_angle16(-dz / dx);
    if (dx < 0.0f)
        a += 0x8000;
    pl->rot.y = (unsigned short)(a + 0x4000);
    a = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f)
        a += 0x8000;
    pl->rot.x = -(unsigned short)(a + 0x4000);
    pl->vel.x =
        math_sin_angle16(0x14000 - pl->rot.x) * math_cos_angle16(0x14000 - pl->rot.y) * 50.0f;
    pl->vel.y = math_cos_angle16(0x14000 - pl->rot.x) * 50.0f;
    pl->vel.z =
        math_sin_angle16(0x14000 - pl->rot.x) * math_sin_angle16(0x14000 - pl->rot.y) * 50.0f;
    pl->acc.x = 0.0f;
    pl->acc.y = 0.0f;
    pl->acc.z = 0.0f;
    pl_start_motion(pl, 1, 109);
    pl->motion_dirty_a = pl->motion_dirty_b = 1;
    pl->step2 = 4;
}

void pl_wangtang_attack_kind68_phase4(Fighter *p)
{
    if (g_last_match_result[0]) {
        pl_start_motion(p, 0, 8);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->rot.x = 0;
        p->vel.x = p->vel.x / 5.0f;
        p->vel.z = p->vel.z / 5.0f;
        p->vel.y = 0.0f;
        p->acc.y = -1.0f;
        p->step2 = 8;
        return;
    }
    p->special_flag = 2;
    p->hit_on[2] = 1;
    pl_step_motion(p);
    p->pos.x += p->vel.x;
    p->pos.y -= p->vel.y;
    p->pos.z += p->vel.z;
    if (p->hit_count && pl_get_hit_count_of_opponent(p) == 1) {
        p->hit_count = 0;
        fx_spawn_wangtang_drift_flash(p, 0);
        snd_play_char_voice(p, 51);
        if (p->opponent->chara != 10) {
            cam_request_mode_03(4, p->slot);
        }
    }
    if (--p->timer == 0) {
        p->timer = 10;
        p->step2 = --p->count_a ? 3 : 5;
    }
}

void pl_wangtang_attack_kind68_phase5(Fighter *p)
{
    CamView *w;
    Vec3 *eye;
    float ox;
    float dx, dy, dz;
    int a, b;

    p->special_flag = 2;
    p->hit_on[2] = 1;
    ox = -0.0f;
    w = &(*(CamView *)g_cam_records[0].eye);
    eye = &w->eye;
    dx = eye->x - p->opponent->pos.x + ox;
    dy = eye->y - p->opponent->pos.y - 120.0f;
    dz = eye->z - p->opponent->pos.z + ox;
    if (dx == 0.0f) {
        dx = 1e-6f;
    }
    if (dy == 0.0f) {
        dy = 1e-6f;
    }
    if (dz == 0.0f) {
        dz = 1e-6f;
    }
    if (0U) {
        dx = dx;
        dx = dx;
        dz = dz;
    }
    a = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        a += 0x8000;
    }
    p->rot.y = (a + 0x4000) & 0xffff;
    b = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f) {
        b += 0x8000;
    }
    p->rot.x = -((b + 0x4000) & 0xffff);
    switch ((unsigned int)(math_rand_float() * 255.0f) % 5) {
    case 0:
        break;
    case 1:
        p->rot.y += 0x2000;
        break;
    case 2:
        p->rot.y += -0x2000;
        break;
    case 3:
        p->rot.y += 0x6000;
        break;
    case 4:
        p->rot.y += -0x6000;
        break;
    }
    p->vel.x = math_sin_angle16(0x14000 - p->rot.x) * math_cos_angle16(0x14000 - p->rot.y) * 30.0f;
    p->vel.y = math_cos_angle16(0x14000 - p->rot.x) * 30.0f;
    p->vel.z = math_sin_angle16(0x14000 - p->rot.x) * math_sin_angle16(0x14000 - p->rot.y) * 30.0f;
    p->pos.x = p->opponent->pos.x - p->vel.x * 5.0f;
    p->pos.y = p->opponent->pos.y + p->vel.y * 5.0f;
    p->pos.z = p->opponent->pos.z - p->vel.z * 5.0f;
    p->acc.x = 0.0f;
    p->acc.y = 0.0f;
    p->acc.z = 0.0f;
    obj_spawn_wt_joint_rings(p, 0);
    fx_spawn_wangtang_moving_flash((GameObject *)p, 0);
    fx_spawn_wangtang_moving_flash((GameObject *)p, 1);
    fx_spawn_wangtang_moving_flash((GameObject *)p, 2);
    fx_spawn_wangtang_moving_flash((GameObject *)p, 3);
    if (p->opponent->chara != 10) {
        cam_request_mode_03(30, p->slot);
    }
    pl_start_motion(p, 1, 110);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->step2 = 6;
}

void pl_wangtang_attack_kind68_phase6(Fighter *p)
{
    if (((signed char *)&g_game_state)[0x27]) {
        pl_start_motion(p, 0, 8);
        p->motion_dirty_a = p->motion_dirty_b = 1;
        p->rot.x = 0;
        p->vel.x = p->vel.x / 5.0f;
        p->vel.z = p->vel.z / 5.0f;
        p->vel.y = 0.0f;
        p->acc.y = -1.0f;
        p->step2 = 8;
        return;
    }
    p->special_flag = 2;
    p->hit_on[2] = 1;
    pl_step_motion(p);
    p->pos.x += p->vel.x;
    p->pos.y -= p->vel.y;
    p->pos.z += p->vel.z;
    if (p->hit_count && pl_get_hit_count_of_opponent(p) == 1) {
        p->hit_count = 0;
        pl_force_hit_by_record(p->opponent, 123);
        snd_play_char_voice(p, 53);
        p->vel.y = 0.0f;
        p->acc.y = -1.0f;
        p->timer = 2;
        p->step2 = 7;
    }
}

void pl_wangtang_attack_kind68_phase7(Fighter *p)
{
    p->special_flag = 2;
    p->hit_on[2] = 1;
    pl_step_motion(p);
    if (--p->timer == 0) {
        if (p->opponent->chara != 10) {
            cam_force_mode(0, 0, 64);
        }
        p->special_flag = 0;
        p->hit_on[2] = 0;
        p->step2 = 8;
    }
}

void pl_wangtang_attack_kind68_phase8(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    p->vel.x -= p->vel.x / 10.0f;
    p->vel.z -= p->vel.z / 10.0f;
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        if (p->opponent->chara != 10) {
            cam_force_mode(0, 0, 64);
        }
        pl_end_action_choose_state(p);
    }
}

void pl_wangtang_attack_kind68_phase9(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        pl_end_action_choose_state(p);
    }
}

void pl_wangtang_attack_kind68(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_wangtang_attack_kind68_phase0(p);
        break;
    case 1:
        pl_wangtang_attack_kind68_phase1(p);
        break;
    case 2:
        pl_wangtang_attack_kind68_phase2(p);
        break;
    case 3:
        pl_wangtang_attack_kind68_phase3(p);
        break;
    case 4:
        pl_wangtang_attack_kind68_phase4(p);
        break;
    case 5:
        pl_wangtang_attack_kind68_phase5(p);
        break;
    case 6:
        pl_wangtang_attack_kind68_phase6(p);
        break;
    case 7:
        pl_wangtang_attack_kind68_phase7(p);
        break;
    case 8:
        pl_wangtang_attack_kind68_phase8(p);
        break;
    case 9:
        pl_wangtang_attack_kind68_phase9(p);
        break;
    }
}
