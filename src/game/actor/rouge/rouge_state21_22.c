/* @unit 0c081bd8-0c0830b4 -extra=a=400 */
/* Rouge special moves: rising and diving kicks, spin grab, hover and their landings. */

#define OWN_g_cam_yaw16
#include "game/globals.h"
#include "game/protos.h"

extern int g_cam_yaw16;
extern signed char hit_calc_step_up_height(Fighter *, float, float *);
extern void fx_spawn_30(Fighter *, int);
extern void fx_spawn_rouge_joint_flame_set(Fighter *, int);

#define RANDOM(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
#define FABS(v) ((v) < 0.0f ? -(v) : (v))

void pl_rouge_attack_kind2_phase0(Fighter *p)
{
    int i;
    Vec3 pos;
    p->step++;
    if ((p->power_gauge -= 240.0f) < 0)
        p->power_gauge = 0;
    p->rot.y = pl_angle_to_opponent(p);
    p->vel.x = math_sin_angle16(p->rot.y) * 17.0f;
    p->vel.z = math_cos_angle16(p->rot.y) * 17.0f;
    p->acc.x = p->acc.z = 0.0f;
    p->pos.y += 100.0f;
    p->vel.y = -10.0f;
    p->acc.y = 1.0f;
    p->ground_mode = 0;
    pl_start_motion(p, 1, 100);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    snd_play_char_voice(p, 25);
    snd_play_char_voice(p, 53);
    fx_spawn_rouge_aura((GameObject *)p, 0);
    for (i = 0; i < 4; i++) {
        pos = p->pos;
        pos.x += RANDOM(50);
        pos.z += RANDOM(50);
        fx_spawn_with_params(&pos, 1.0f, 1.0f, 1.0f, 4.0f);
    }
    p->timer = 30;
    p->count_a = 0;
    obj_set_record_char((GameObject *)p, 115);
}

void pl_rouge_attack_kind2_phase1(Fighter *p)
{
    int i;
    Vec3 pos;
    pl_apply_acceleration(p);
    pl_apply_velocity(p);
    pl_step_motion(p);
    if (p->vel.y > 20.0f)
        p->acc.y = 0.0f;
    if (p->hit_count && p->count_a < 3) {
        p->count_a++;
        if (p->count_a >= 2)
            obj_set_record_char((GameObject *)p, 122);
        else
            obj_set_record_char((GameObject *)p, 115);
    }
    if (--p->timer == 0 || p->count_a >= 3 || p->nwalls) {
        p->step++;
        pl_start_motion(p, 1, 101);
        p->rot.x = 0;
        p->vel.x = -(math_sin_angle16(p->rot.y) * 5.0f);
        p->vel.z = -(math_cos_angle16(p->rot.y) * 5.0f);
        p->acc.x = p->acc.z = 0.0f;
        p->vel.y = 15.0f;
        p->acc.y = -1.0f;
        for (i = 0; i < 4; i++) {
            pos = p->pos;
            pos.x += RANDOM(50);
            pos.z += RANDOM(50);
            fx_spawn_with_params(&pos, 1.0f, 1.0f, 1.0f, 4.0f);
        }
    }
}

void pl_rouge_attack_kind2_phase2(Fighter *p)
{
    pl_apply_acceleration(p);
    pl_apply_velocity(p);
    pl_step_motion(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        p->step++;
        pl_start_motion(p, 0, 9);
    }
}

void pl_rouge_attack_kind2_phase3(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->attack_kind = 0;
        pl_end_action_choose_state(p);
    }
}

void pl_rouge_attack_kind2(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_rouge_attack_kind2_phase0(p);
        break;
    case 1:
        pl_rouge_attack_kind2_phase1(p);
        break;
    case 2:
        pl_rouge_attack_kind2_phase2(p);
        break;
    case 3:
        pl_rouge_attack_kind2_phase3(p);
        break;
    }
}

void pl_rouge_attack_kind4_phase0(Fighter *p)
{
    int i;
    Vec3 pos;
    p->step++;
    if ((p->power_gauge -= 240.0f) < 0)
        p->power_gauge = 0;
    p->rot.y = pl_angle_to_opponent(p);
    p->rot.x += 0x1555;
    p->vel.x = math_sin_angle16(p->rot.y) * 17.0f;
    p->vel.z = math_cos_angle16(p->rot.y) * 17.0f;
    p->acc.z = 0.0f;
    p->acc.x = 0.0f;
    p->vel.y = 0.0f;
    p->acc.y = -0.5f;
    p->ground_mode = 2;
    pl_start_motion(p, 1, 102);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    snd_play_char_voice(p, 25);
    snd_play_char_voice(p, 53);
    fx_spawn_rouge_aura((GameObject *)p, 1);
    for (i = 0; i < 4; i++) {
        pos = p->pos;
        pos.x += RANDOM(50);
        pos.z += RANDOM(50);
        fx_spawn_with_params(&pos, 1.0f, 1.0f, 1.0f, 4.0f);
    }
    p->timer = 30;
    p->count_a = 0;
    obj_set_record_char((GameObject *)p, 116);
}

void pl_rouge_attack_kind4_phase1(Fighter *p)
{
    int i;
    Vec3 pos;
    pl_apply_acceleration(p);
    pl_apply_velocity(p);
    pl_step_motion(p);
    if (p->hit_count && p->count_a < 3) {
        p->count_a++;
        if (p->count_a >= 2)
            obj_set_record_char((GameObject *)p, 123);
        else
            obj_set_record_char((GameObject *)p, 116);
    }
    if (p->count_a >= 3 || p->nwalls) {
        p->step++;
        pl_start_motion(p, 1, 101);
        p->rot.x = 0;
        p->vel.x = -(math_sin_angle16(p->rot.y) * 5.0f);
        p->vel.z = -(math_cos_angle16(p->rot.y) * 5.0f);
        p->acc.x = p->acc.z = 0.0f;
        p->vel.y = 15.0f;
        p->acc.y = -1.0f;
        for (i = 0; i < 4; i++) {
            pos = p->pos;
            pos.x += RANDOM(50);
            pos.z += RANDOM(50);
            fx_spawn_with_params(&pos, 1.0f, 1.0f, 1.0f, 4.0f);
        }
    }
}

void pl_rouge_attack_kind4_phase2(Fighter *p)
{
    pl_apply_acceleration(p);
    pl_apply_velocity(p);
    pl_step_motion(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        p->step++;
        pl_start_motion(p, 0, 9);
    }
}

void pl_rouge_attack_kind4_phase3(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->attack_kind = 0;
        pl_end_action_choose_state(p);
    }
}

void pl_rouge_attack_kind4(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_rouge_attack_kind4_phase0(p);
        break;
    case 1:
        pl_rouge_attack_kind4_phase1(p);
        break;
    case 2:
        pl_rouge_attack_kind4_phase2(p);
        break;
    case 3:
        pl_rouge_attack_kind4_phase3(p);
        break;
    }
}

void pl_rouge_attack_kind5_phase0(Fighter *p)
{
    p->step++;
    p->vel.z = 0.0f;
    p->vel.x = 0.0f;
    p->acc.z = 0.0f;
    p->acc.x = 0.0f;
    p->vel.y = 0.0f;
    p->ground_mode = 0;
    pl_start_motion(p, 1, 105);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    snd_play_char_voice(p, 28);
    p->timer = 0;
}

void pl_rouge_attack_kind5_phase1(Fighter *p)
{
    p->timer++;
    if (p->timer == 31) {
        fx29_spawn_burst8((GameObject *)p, 0);
        snd_play_char_voice(p, 54);
    }
    if (p->timer == 19)
        snd_play_char_voice(p, 27);
    if (p->timer == 18)
        pl_start_hit_freeze(p, 0);
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->timer > 80) {
        p->attack_kind = 0;
        pl_end_action_choose_state(p);
    }
}

void pl_rouge_attack_kind5(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_rouge_attack_kind5_phase0(p);
        break;
    case 1:
        pl_rouge_attack_kind5_phase1(p);
        break;
    }
}

void pl_rouge_attack_kind6_phase0(Fighter *p)
{
    p->step++;
    p->step2 = 0;
    p->vel.y = 0.0f;
    p->vel.z = 0.0f;
    p->vel.x = 0.0f;
    p->acc.y = 0.0f;
    p->acc.z = 0.0f;
    p->acc.x = 0.0f;
    p->ground_mode = 0;
    pl_start_motion(p, 1, 103);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    snd_play_char_voice(p, 27);
    p->timer = 0;
    p->hit_count = 0;
}

void pl_rouge_attack_kind6_phase1(Fighter *p)
{
    int angle;
    p->timer++;
    pl_step_motion(p);
    switch (p->step2) {
    case 0:
        if (p->timer == 5) {
            pl_start_hit_freeze(p, 0);
            p->step2++;
        }
        break;
    default:
        if (p->timer == 8)
            snd_play_char_voice(p, 52);
        p->rot.y += 0x888;
        p->rot.y &= 0xffff;
        pl_apply_velocity(p);
        pl_apply_acceleration(p);
        if (p->timer > 5) {
            if (p->timer % 8 == 0)
                fx_spawn_30(p, 0);
        }
        if (pl_no_ground(p)) {
            pl_apply_gravity(p);
        } else {
            if (hit_calc_step_up_height(p, 60.0f, &p->move_speed) == 2)
                p->pos.y += p->move_speed;
            if (((unsigned int)p->held) & 0xf0) {
                angle = pl_stick_dir_angle(p) + g_cam_yaw16;
                p->vel.x = math_sin_angle16(angle) * 5.0f;
                p->vel.y = 0.0f;
                p->vel.z = math_cos_angle16(angle) * 5.0f;
            } else {
                p->vel.x = p->vel.y = p->vel.z = 0.0f;
            }
        }
        if (p->hit_count && p->opponent->chara != 10) {
            p->step++;
            p->step2 = 0;
            p->rot.y = pl_angle_to_opponent(p);
            pl_start_motion(p, 1, 107);
            snd_play_char_voice(p, 28);
            p->timer = 0;
            fx_spawn_rouge_joint_flame_set(p, 0);
            p->hit_on[1] = -1;
            p->opponent->hit_on[1] = -1;
        } else if (p->timer == 120) {
            p->step = 99;
            p->step2 = 0;
        }
    }
}

void pl_rouge_attack_kind6_phase2(Fighter *p)
{
    int i;
    Vec3 pos;
    p->hit_on[1] = -1;
    p->opponent->hit_on[1] = -1;
    pl_step_motion(p);
    p->timer++;
    if (p->timer == 90) {
        p->step++;
        p->step2 = 0;
    }
    if (p->timer >= 60) {
        p->visible = 0;
        p->opponent->visible = 0;
    }
    if (p->timer == 60) {
        for (i = 0; i < 4; i++) {
            pos = p->pos;
            pos.x += RANDOM(50);
            pos.z += RANDOM(50);
            pos.y += 100.0f;
            fx_spawn_with_params(&pos, 1.0f, 1.0f, 1.0f, 4.0f);
        }
        for (i = 0; i < 4; i++) {
            pos = p->opponent->pos;
            pos.x += RANDOM(50);
            pos.z += RANDOM(50);
            pos.y += 100.0f;
            fx_spawn_with_params(&pos, 1.0f, 1.0f, 1.0f, 4.0f);
        }
    }
}

void pl_rouge_attack_kind6_phase3(Fighter *p)
{
    p->hit_on[1] = -1;
    p->opponent->hit_on[1] = -1;
    p->f720a = 0;
    pl_enter_state_27_28(p, 3);
    p->visible = 0;
    p->opponent->visible = 0;
}

void pl_rouge_attack_kind6_end(Fighter *p)
{
    p->attack_kind = 0;
    pl_end_action_choose_state(p);
}

void pl_rouge_attack_kind6(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_rouge_attack_kind6_phase0(p);
        break;
    case 1:
        pl_rouge_attack_kind6_phase1(p);
        break;
    case 2:
        pl_rouge_attack_kind6_phase2(p);
        break;
    case 3:
        pl_rouge_attack_kind6_phase3(p);
        break;
    default:
        pl_rouge_attack_kind6_end(p);
        break;
    }
}

void pl_rouge_attack_kind7_phase0(Fighter *p)
{
    p->step++;
    p->vel.z = 0.0f;
    p->vel.x = 0.0f;
    p->acc.z = 0.0f;
    p->acc.x = 0.0f;
    p->vel.y = 0.0f;
    p->ground_mode = 2;
    pl_start_motion(p, 1, 106);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    snd_play_char_voice(p, 28);
    p->timer = 0;
}

void pl_rouge_attack_kind7_phase1(Fighter *p)
{
    pl_step_motion(p);
    p->timer++;
    if (p->timer == 18)
        pl_start_hit_freeze(p, 0);
    if (p->timer == 19)
        snd_play_char_voice(p, 27);
    if (p->timer == 72) {
        p->step++;
        p->vel.y = 0.0f;
        p->acc.y = -1.0f;
    }
}

void pl_rouge_attack_kind7_phase2(Fighter *p)
{
    pl_apply_acceleration(p);
    pl_apply_velocity(p);
    pl_step_motion(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        p->attack_kind = 0;
        pl_end_action_choose_state(p);
    }
}

void pl_rouge_attack_kind7(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_rouge_attack_kind7_phase0(p);
        break;
    case 1:
        pl_rouge_attack_kind7_phase1(p);
        break;
    case 2:
        pl_rouge_attack_kind7_phase2(p);
        break;
    }
}

void pl_rouge_attack_kind8_phase0(Fighter *p)
{
    p->step++;
    p->vel.z = 0.0f;
    p->vel.x = 0.0f;
    p->vel.y = 0.0f;
    p->acc.z = 0.0f;
    p->acc.x = 0.0f;
    p->acc.y = 0.0f;
    p->ground_mode = 2;
    pl_start_motion(p, 1, 106);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    snd_play_char_voice(p, 28);
    snd_play_char_voice(p, 56);
    p->timer = 0;
}

void pl_rouge_attack_kind8_phase1(Fighter *p)
{
    Vec3 unused;
    p->rot.y = pl_angle_to_opponent(p);
    pl_step_motion(p);
    p->timer++;
    if (p->timer == 18) {
        p->step++;
        pl_start_hit_freeze(p, 0);
        p->timer = 0;
    }
}

void pl_rouge_attack_kind8_phase2(Fighter *p)
{
    int angle;
    Vec3 unused;
    if (p->vel.x > 10.0f)
        p->vel.x = 10.0f;
    if (p->vel.x < -10.0f)
        p->vel.x = -10.0f;
    if (p->vel.y > 10.0f)
        p->vel.y = 10.0f;
    if (p->vel.y < -10.0f)
        p->vel.y = -10.0f;
    if (p->vel.z > 10.0f)
        p->vel.z = 10.0f;
    if (p->vel.z < -10.0f)
        p->vel.z = -10.0f;
    pl_apply_velocity(p);
    pl_apply_acceleration(p);
    if (((unsigned int)p->held) & 0xf0) {
        angle = pl_stick_dir_angle(p) + g_cam_yaw16;
        p->acc.x = math_sin_angle16(angle) * 1.0f;
        p->acc.y = 0.0f;
        p->acc.z = math_cos_angle16(angle) * 1.0f;
    } else {
        p->acc.x = 0.0f;
        p->acc.y = 0.0f;
        p->acc.z = 0.0f;
        if (FABS(p->vel.x) < 1.0f)
            p->vel.x = 0.0f;
        else if (p->vel.x > 0.0f)
            p->vel.x -= 0.5f;
        else if (p->vel.x < 0.0f)
            p->vel.x += 0.5f;
        if (FABS(p->vel.y) < 1.0f)
            p->vel.y = 0.0f;
        else if (p->vel.y > 0.0f)
            p->vel.y -= 0.5f;
        else if (p->vel.y < 0.0f)
            p->vel.y += 0.5f;
        if (FABS(p->vel.z) < 1.0f)
            p->vel.z = 0.0f;
        else if (p->vel.z > 0.0f)
            p->vel.z -= 0.5f;
        else if (p->vel.z < 0.0f)
            p->vel.z += 0.5f;
    }
    p->rot.y = pl_angle_to_opponent(p);
    p->timer++;
    if (p->timer == 180) {
        p->step++;
        pl_start_motion(p, 0, 8);
        p->vel.y = 0.0f;
        p->acc.y = -1.0f;
    }
}

void pl_rouge_attack_kind8_phase3(Fighter *p)
{
    pl_apply_acceleration(p);
    pl_apply_velocity(p);
    pl_step_motion(p);
    if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
        p->step++;
        pl_start_motion(p, 0, 9);
    }
}

void pl_rouge_attack_kind8_phase4(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->attack_kind = 0;
        pl_end_action_choose_state(p);
    }
}

void pl_rouge_attack_kind8(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_rouge_attack_kind8_phase0(p);
        break;
    case 1:
        pl_rouge_attack_kind8_phase1(p);
        break;
    case 2:
        pl_rouge_attack_kind8_phase2(p);
        break;
    case 3:
        pl_rouge_attack_kind8_phase3(p);
        break;
    default:
        pl_rouge_attack_kind8_phase4(p);
        break;
    }
}

void pl_rouge_attack_dispatch(Fighter *p)
{
    switch (p->attack_kind) {
    case 1:
        pl_rouge_attack_kind1(p);
        break;
    case 2:
        pl_rouge_attack_kind2(p);
        break;
    case 3:
        pl_rouge_attack_kind3(p);
        break;
    case 4:
        pl_rouge_attack_kind4(p);
        break;
    case 5:
        pl_rouge_attack_kind5(p);
        break;
    case 6:
        pl_rouge_attack_kind6(p);
        break;
    case 7:
        pl_rouge_attack_kind7(p);
        break;
    case 8:
        pl_rouge_attack_kind8(p);
        break;
    }
}

void pl_rouge_state21_update(Fighter *p)
{
    Vec3 pos;

    switch (p->step) {
    case 0:
        p->step++;
        p->count_a = 0;
        switch (p->step2) {
        case 0:
            pl_start_motion(p, 3, 2);
            snd_play_char_voice(p, 19);
            fx_spawn_rouge_aura((GameObject *)p, 3);
            break;
        case 1:
            pl_start_motion(p, 3, 2);
            snd_play_char_voice(p, 20);
            fx_spawn_rouge_aura((GameObject *)p, 3);
            break;
        case 2:
        case 3:
            pl_start_motion(p, 3, 5);
            break;
        }
        p->motion_dirty_a = p->motion_dirty_b = 1;
        break;
    case 1:
        pl_step_motion(p);
        pl_apply_motion_translation(p);
        switch (p->step2) {
        case 0:
        case 1:
            p->hit_on[2] = 1;
            p->pos.y += math_sin_angle16(p->count_a) * 5.0f;
            p->count_a += 0x400;
            break;
        }
        break;
    }
}

void pl_rouge_state22_phase0(Fighter *p)
{
    p->step++;
    if (p->step2) {
        pl_start_motion(p, 3, 0);
        fx_spawn_rouge_aura((GameObject *)p, 2);
        snd_play_char_voice(p, 30);
    } else {
        pl_start_motion(p, 3, 1);
        snd_play_char_voice(p, 0);
        fx_spawn_rouge_flame_pair(p);
    }
    p->count_a = 0;
    p->motion_dirty_a = p->motion_dirty_b = 1;
}

void pl_rouge_state22_phase1(Fighter *p)
{
    if (pl_step_motion(p)) {
        pl_end_action_choose_state(p);
        pl_timer_arm_forever(p);
    }
    pl_apply_motion_translation(p);
}

void pl_rouge_state22_update(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_rouge_state22_phase0(p);
        break;
    case 1:
        pl_rouge_state22_phase1(p);
        break;
    }
}
