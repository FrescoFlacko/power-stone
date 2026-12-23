/* @unit 0c07b3cc-0c07c1e4 @fill 00 -macsave=1 */
/* Garuda: power-drive state 11 dispatch and the step machines of its moves. */
#include "game/globals.h"

extern void pl_end_action_choose_state(Fighter *p);
extern int pl_angle_to_opponent(Fighter *p);
extern void pl_start_motion(Fighter *p, int bank, int motion);
extern signed char pl_step_motion(Fighter *p);
extern void pl_apply_motion_translation(Fighter *p);
extern void pl_apply_velocity(Fighter *p);
extern void pl_apply_acceleration(Fighter *p);
extern void pl_start_hit_freeze(void *, int);
extern void pl_enter_state_27_28(Fighter *p, int kind);
extern void pl_change_state(Fighter *p, int state, char sub);
extern char pl_get_hit_count_of_opponent(void *);
extern signed char pl_landed(Fighter *p, float limit);
extern void pl_spawn_hit_effect_with_se(Fighter *p);
extern void snd_play_char_voice(Fighter *p, int voice);
extern void fx_spawn_garuda_debris(GameObject *, char);
extern void fx_spawn_garuda_fan_shot(GameObject *, char);
extern void fx_spawn_state11_aura(Fighter *p, int kind);
extern signed char pl_try_cancel_into_special(Fighter *p, int kind);
extern void pl_garuda_attack_kind7(Fighter *p);
extern void fx_spawn_garuda_falling_shot(Fighter *, signed char);
extern void fx_spawn_garuda_spin_aura(Fighter *p, int kind);
extern void fx_spawn_garuda_hand_shot(GameObject *, char);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);

#define MOTION_FLAGS(p) (p)->motion_dirty_a = (p)->motion_dirty_b = 1
#define USE_GAUGE(p, n)                \
    if (((p)->power_gauge -= (n)) < 0) \
    (p)->power_gauge = 0
#define COS_YAW(p) math_cos_angle16(-(p)->rot.y + 0x14000)
#define SIN_YAW(p) math_sin_angle16(-(p)->rot.y + 0x14000)

static void garuda_move1_step0(Fighter *p);
static void garuda_move1_step1(Fighter *p);
static void garuda_move1_step2(Fighter *p);
static void garuda_move1(Fighter *p);
static void garuda_move5_step0(Fighter *p);
static void garuda_move5_step1(Fighter *p);
static void garuda_move5_step2(Fighter *p);
static void garuda_move5_step3(Fighter *p);
static void garuda_move5_step4(Fighter *p);
static void garuda_move5_step5(Fighter *p);
static void garuda_move5(Fighter *p);
static void garuda_move2_step0(Fighter *p);
static void garuda_move2_step1(Fighter *p);
static void garuda_move2_step2(Fighter *p);
static void garuda_move2_step3(Fighter *p);
static void garuda_move2_step4(Fighter *p);
static void garuda_move2_step5(Fighter *p);
static void garuda_move2(Fighter *p);
static void garuda_move4_step0(Fighter *p);
static void garuda_move4_step1(Fighter *p);
static void garuda_move4_step2(Fighter *p);
static void garuda_move4_step3(Fighter *p);
static void garuda_move4_step4(Fighter *p);
static void garuda_move4(Fighter *p);
static void garuda_move6_step0(Fighter *p);
static void garuda_move6_step1(Fighter *p);
static void garuda_move6_step2(Fighter *p);
static void garuda_move6_step3(Fighter *p);
static void garuda_move6_step4(Fighter *p);
static void garuda_move6_step5(Fighter *p);
static void garuda_move6(Fighter *p);
static void garuda_move8_step0(Fighter *p);
static void garuda_move8(Fighter *p);
static void garuda_move3_step0(Fighter *p);
static void garuda_move3_step1(Fighter *p);
static void garuda_move3_step2(Fighter *p);
static void garuda_move3(Fighter *p);

void pl_garuda_attack_dispatch(Fighter *p)
{
    switch (p->attack_kind) {
    case 1:
        garuda_move1(p);
        break;
    case 2:
        garuda_move2(p);
        break;
    case 3:
        garuda_move3(p);
        break;
    case 4:
        garuda_move4(p);
        break;
    case 5:
        garuda_move5(p);
        break;
    case 6:
        garuda_move6(p);
        break;
    case 7:
        pl_garuda_attack_kind7(p);
        break;
    case 8:
        garuda_move8(p);
        break;
    }
}

static void garuda_move1_step0(Fighter *p)
{
    p->step2++;
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    p->ground_mode = 0;
    pl_start_motion(p, 1, 96);
    MOTION_FLAGS(p);
    USE_GAUGE(p, 360.0f);
    p->rot.y = pl_angle_to_opponent(p);
    p->timer = 17;
    fx_spawn_garuda_debris((GameObject *)p, 0);
}

static void garuda_move1_step1(Fighter *p)
{
    if (--p->timer == 0) {
        fx_spawn_garuda_fan_shot((GameObject *)p, 0);
        fx_spawn_garuda_fan_shot((GameObject *)p, 1);
        fx_spawn_garuda_fan_shot((GameObject *)p, 2);
        snd_play_char_voice(p, 24);
        snd_play_char_voice(p, 49);
    }
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        p->step2++;
    }
}

static void garuda_move1_step2(Fighter *p)
{
    p->attack_kind = 0;
    pl_end_action_choose_state(p);
}

static void garuda_move1(Fighter *p)
{
    switch (p->step2) {
    case 0:
        garuda_move1_step0(p);
        break;
    case 1:
        garuda_move1_step1(p);
        break;
    case 2:
        garuda_move1_step2(p);
        break;
    }
}

static void garuda_move5_step0(Fighter *p)
{
    p->step2++;
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    p->ground_mode = 0;
    pl_start_motion(p, 1, 98);
    MOTION_FLAGS(p);
    p->rot.y = pl_angle_to_opponent(p);
    fx_spawn_garuda_debris((GameObject *)p, 1);
    fx_spawn_garuda_hand_shot((GameObject *)p, 0);
    fx_spawn_state11_aura(p, 0);
    p->timer = 64;
    p->count_a = 10;
    p->count_b = 60;
}

static void garuda_move5_step1(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (--p->count_a != 0) {
        p->step2++;
    }
}

static void garuda_move5_step2(Fighter *p)
{
    int i;

    if (--p->count_b == 0) {
        pl_start_hit_freeze(p, 0);
        snd_play_char_voice(p, 29);
    }
    if (--p->timer == 0) {
        for (i = 0; i < 10; i++) {
            fx_spawn_garuda_falling_shot(p, i);
        }
        snd_play_char_voice(p, 49);
    }
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        p->timer = 30;
        p->step2++;
    }
}

static void garuda_move5_step3(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (--p->timer == 0) {
        pl_start_motion(p, 1, 105);
        p->step2++;
    }
}

static void garuda_move5_step4(Fighter *p)
{
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        p->step2++;
    }
}

static void garuda_move5_step5(Fighter *p)
{
    p->attack_kind = 0;
    pl_end_action_choose_state(p);
}

static void garuda_move5(Fighter *p)
{
    switch (p->step2) {
    case 0:
        garuda_move5_step0(p);
        break;
    case 1:
        garuda_move5_step1(p);
        break;
    case 2:
        garuda_move5_step2(p);
        break;
    case 3:
        garuda_move5_step3(p);
        break;
    case 4:
        garuda_move5_step4(p);
        break;
    case 5:
        garuda_move5_step5(p);
        break;
    }
}

static void garuda_move2_step0(Fighter *p)
{
    p->vel.x = p->vel.z = p->vel.y = 0.0f;
    p->acc.x = p->acc.z = p->acc.y = 0.0f;
    p->ground_mode = 0;
    p->rot.y = pl_angle_to_opponent(p);
    pl_start_motion(p, 1, 107);
    MOTION_FLAGS(p);
    USE_GAUGE(p, 480.0f);
    fx_spawn_garuda_spin_aura(p, 0);
    p->f0f = (p->f0f, 0);
    p->step2++;
}

static void garuda_move2_step1(Fighter *p)
{
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        p->ground_mode = 2;
        pl_start_motion(p, 1, 108);
        snd_play_char_voice(p, 25);
        p->vel.x = COS_YAW(p) * 30.0f;
        p->vel.y = 40.0f;
        p->acc.y = -2.0f;
        p->vel.z = SIN_YAW(p) * 30.0f;
        p->timer = 12;
        p->step2++;
        p->f0f++;
    }
}

static void garuda_move2_step2(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (--p->timer == 0) {
        pl_start_motion(p, 1, 109);
        p->vel.x = COS_YAW(p) * 5.0f;
        p->vel.y = 1.0f;
        p->acc.y = 0.0f;
        p->vel.z = SIN_YAW(p) * 5.0f;
        p->step2++;
        p->f0f++;
    }
}

static void garuda_move2_step3(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (pl_step_motion(p)) {
        p->vel.x = COS_YAW(p) * 3.0f;
        p->vel.z = SIN_YAW(p) * 3.0f;
        p->vel.y = -3.0f;
        p->acc.y = -1.0f;
        p->step2++;
    }
}

static void garuda_move2_step4(Fighter *p)
{
    if (!pl_try_cancel_into_special(p, 0)) {
        pl_step_motion(p);
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
            pl_spawn_hit_effect_with_se(p);
            p->vel.y = 0.0f;
            p->acc.y = 0.0f;
            p->ground_mode = 0;
            p->step2++;
        }
    }
}

static void garuda_move2_step5(Fighter *p)
{
    p->attack_kind = 0;
    pl_change_state(p, 6, 0);
}

static void garuda_move2(Fighter *p)
{
    switch (p->step2) {
    case 0:
        garuda_move2_step0(p);
        break;
    case 1:
        garuda_move2_step1(p);
        break;
    case 2:
        garuda_move2_step2(p);
        break;
    case 3:
        garuda_move2_step3(p);
        break;
    case 4:
        garuda_move2_step4(p);
        break;
    case 5:
        garuda_move2_step5(p);
        break;
    }
}

static void garuda_move4_step0(Fighter *p)
{
    p->vel.x = p->vel.z = p->vel.y = 0.0f;
    p->acc.x = p->acc.z = p->acc.y = 0.0f;
    p->ground_mode = 2;
    p->rot.y = pl_angle_to_opponent(p);
    pl_start_motion(p, 1, 110);
    MOTION_FLAGS(p);
    USE_GAUGE(p, 480.0f);
    fx_spawn_garuda_spin_aura(p, 0);
    p->f0f = 0;
    p->step2++;
}

static void garuda_move4_step1(Fighter *p)
{
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        pl_start_motion(p, 1, 111);
        snd_play_char_voice(p, 25);
        p->vel.x = COS_YAW(p) * 20.0f;
        p->vel.y = -20.0f;
        p->acc.y = -0.0f;
        p->vel.z = SIN_YAW(p) * 20.0f;
        p->step2++;
        p->f0f++;
    }
}

static void garuda_move4_step2(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_start_motion(p, 1, 112);
        p->vel.x = p->vel.y = p->vel.z = 0.0f;
        p->acc.x = p->acc.y = p->acc.z = 0.0f;
        p->ground_mode = 0;
        p->step2++;
        p->f0f++;
    }
}

static void garuda_move4_step3(Fighter *p)
{
    if (!pl_try_cancel_into_special(p, 0)) {
        pl_apply_motion_translation(p);
        if (pl_step_motion(p)) {
            p->step2++;
        }
    }
}

static void garuda_move4_step4(Fighter *p)
{
    p->attack_kind = 0;
    pl_end_action_choose_state(p);
}

static void garuda_move4(Fighter *p)
{
    switch (p->step2) {
    case 0:
        garuda_move4_step0(p);
        break;
    case 1:
        garuda_move4_step1(p);
        break;
    case 2:
        garuda_move4_step2(p);
        break;
    case 3:
        garuda_move4_step3(p);
        break;
    case 4:
        garuda_move4_step4(p);
        break;
    }
}

static void garuda_move6_step0(Fighter *p)
{
    p->vel.x = p->vel.z = p->vel.y = 0.0f;
    p->acc.x = p->acc.z = p->acc.y = 0.0f;
    p->ground_mode = 0;
    p->rot.y = pl_angle_to_opponent(p);
    pl_start_motion(p, 1, 101);
    MOTION_FLAGS(p);
    fx_spawn_garuda_spin_aura(p, 1);
    p->f0f = 0;
    p->timer = 10;
    p->step2++;
}

static void garuda_move6_step1(Fighter *p)
{
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        pl_start_hit_freeze(p, 0);
        p->ground_mode = 2;
        pl_start_motion(p, 1, 113);
        snd_play_char_voice(p, 25);
        p->vel.x = COS_YAW(p) * 30.0f;
        p->vel.y = 40.0f;
        p->acc.y = -1.0f;
        p->vel.z = SIN_YAW(p) * 30.0f;
        p->timer = 15;
        p->step2++;
        p->f0f++;
    }
}

static void garuda_move6_step2(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (p->opponent->chara != 10 && pl_get_hit_count_of_opponent(p) == 1) {
        p->f720a = 0;
        pl_enter_state_27_28(p, 5);
        return;
    }
    if (--p->timer == 0) {
        pl_start_motion(p, 1, 102);
        p->vel.x = COS_YAW(p) * 5.0f;
        p->vel.y = 1.0f;
        p->acc.y = 0.0f;
        p->vel.z = SIN_YAW(p) * 5.0f;
        p->step2++;
        p->f0f++;
    }
}

static void garuda_move6_step3(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (pl_step_motion(p)) {
        p->vel.x = COS_YAW(p) * 3.0f;
        p->vel.z = SIN_YAW(p) * 3.0f;
        p->vel.y = -5.0f;
        p->acc.y = -1.0f;
        p->step2++;
    }
}

static void garuda_move6_step4(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_spawn_hit_effect_with_se(p);
        p->vel.y = 0.0f;
        p->acc.y = 0.0f;
        p->ground_mode = 0;
        p->step2++;
    }
}

static void garuda_move6_step5(Fighter *p)
{
    p->attack_kind = 0;
    pl_change_state(p, 6, 0);
}

static void garuda_move6(Fighter *p)
{
    switch (p->step2) {
    case 0:
        garuda_move6_step0(p);
        break;
    case 1:
        garuda_move6_step1(p);
        break;
    case 2:
        garuda_move6_step2(p);
        break;
    case 3:
        garuda_move6_step3(p);
        break;
    case 4:
        garuda_move6_step4(p);
        break;
    case 5:
        garuda_move6_step5(p);
        break;
    }
}

static void garuda_move8_step0(Fighter *p)
{
    p->ground_mode = 2;
    pl_start_motion(p, 1, 103);
    MOTION_FLAGS(p);
    p->rot.y = pl_angle_to_opponent(p);
    p->vel.x = p->vel.z = p->vel.y = 0.0f;
    p->acc.x = p->acc.z = p->acc.y = 0.0f;
    fx_spawn_garuda_spin_aura(p, 1);
    p->f0f = 0;
    p->timer = 10;
    p->step2++;
}

static void garuda_move8(Fighter *p)
{
    switch (p->step2) {
    case 0:
        garuda_move8_step0(p);
        break;
    case 1:
        garuda_move6_step1(p);
        break;
    case 2:
        garuda_move6_step2(p);
        break;
    case 3:
        garuda_move6_step3(p);
        break;
    case 4:
        garuda_move6_step4(p);
        break;
    case 5:
        garuda_move6_step5(p);
        break;
    }
}

static void garuda_move3_step0(Fighter *p)
{
    p->step2++;
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->acc.x = p->acc.y = p->acc.z = 0.0f;
    p->ground_mode = 2;
    pl_start_motion(p, 1, 97);
    MOTION_FLAGS(p);
    USE_GAUGE(p, 360.0f);
    p->rot.y = pl_angle_to_opponent(p);
    p->timer = 16;
    fx_spawn_garuda_debris((GameObject *)p, 0);
}

static void garuda_move3_step1(Fighter *p)
{
    if (--p->timer == 0) {
        fx_spawn_garuda_fan_shot((GameObject *)p, 0);
        fx_spawn_garuda_fan_shot((GameObject *)p, 1);
        fx_spawn_garuda_fan_shot((GameObject *)p, 2);
        snd_play_char_voice(p, 24);
        snd_play_char_voice(p, 49);
    }
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->key_flags) {
        p->vel.y = -1.0f;
        p->acc.y = -1.1999999f;
        p->step2++;
    }
}

static void garuda_move3_step2(Fighter *p)
{
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        pl_spawn_hit_effect_with_se(p);
        p->vel.y = 0.0f;
        p->acc.y = 0.0f;
        p->ground_mode = 0;
        p->attack_kind = 0;
        pl_change_state(p, 6, 0);
    }
}

static void garuda_move3(Fighter *p)
{
    switch (p->step2) {
    case 0:
        garuda_move3_step0(p);
        break;
    case 1:
        garuda_move3_step1(p);
        break;
    case 2:
        garuda_move3_step2(p);
        break;
    }
}
