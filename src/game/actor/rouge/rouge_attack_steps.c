/* @unit 0c0818c4-0c081bd8 */
#include "game/globals.h"

typedef struct {
    Joint m[20];
} Pose;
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
extern void snd_play_char_voice(Fighter *, int);
extern GameObject *fx_spawn_25(GameObject *, char);
extern signed char pl_try_cancel_into_special(Fighter *, int);

void pl_rouge_attack_kind1_phase0(Fighter *p)
{
    p->step++;
    if ((p->power_gauge -= 240.0f) < 0)
        p->power_gauge = 0;
    p->rot.y = pl_angle_to_opponent(p);
    p->vel.z = 0.0f;
    p->vel.x = 0.0f;
    p->acc.z = 0.0f;
    p->acc.x = 0.0f;
    p->vel.y = 0.0f;
    p->ground_mode = 0;
    pl_start_motion(p, 1, 96);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    snd_play_char_voice(p, 24);
    p->count_b = p->count_a = 0;
}

void pl_rouge_attack_kind1_phase1(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (p->count_a < 120)
        p->count_a++;
    if (p->count_a > 9) {
        p->step++;
        pl_start_motion(p, 1, 97);
        p->count_a = 0;
    }
}

void pl_rouge_attack_kind1_phase2(Fighter *p)
{
    pl_step_motion(p);
    p->count_a++;
    if (p->count_a == 10)
        snd_play_char_voice(p, 50);
    if (p->count_a >= 10) {
        if (p->count_a % 5 == 0) {
            p->count_b++;
            p->rot.y = pl_angle_to_opponent(p);
            fx_spawn_25((GameObject *)p, p->count_b);
        }
    }
    if (p->count_a == 40) {
        p->step++;
        pl_start_motion(p, 1, 98);
    }
}

void pl_rouge_attack_kind1_phase3(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->attack_kind = 0;
        pl_end_action_choose_state(p);
    }
}

void pl_rouge_attack_kind1(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_rouge_attack_kind1_phase0(p);
        break;
    case 1:
        pl_rouge_attack_kind1_phase1(p);
        break;
    case 2:
        pl_rouge_attack_kind1_phase2(p);
        break;
    case 3:
        pl_rouge_attack_kind1_phase3(p);
        break;
    }
}

void pl_rouge_attack_kind3_phase0(Fighter *p)
{
    p->step++;
    if ((p->power_gauge -= 240.0f) < 0)
        p->power_gauge = 0;
    p->ground_mode = 2;
    pl_start_motion(p, 1, 99);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    snd_play_char_voice(p, 26);
    snd_play_char_voice(p, 48);
    p->timer = 0;
}

void pl_rouge_attack_kind3_phase1(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->step++;
        pl_start_motion(p, 0, 8);
    }
}

void pl_rouge_attack_kind3_phase2(Fighter *p)
{
    if (!pl_try_cancel_into_special(p, 3)) {
        pl_apply_acceleration(p);
        pl_apply_velocity(p);
        pl_step_motion(p);
        if (p->vel.y < 0.0f && pl_landed(p, 0.0f)) {
            p->step++;
            pl_start_motion(p, 0, 9);
        }
    }
}

void pl_rouge_attack_kind3_phase3(Fighter *p)
{
    if (pl_step_motion(p)) {
        p->attack_kind = 0;
        pl_end_action_choose_state(p);
    }
}

void pl_rouge_attack_kind3(Fighter *p)
{
    switch (p->step) {
    case 0:
        pl_rouge_attack_kind3_phase0(p);
        break;
    case 1:
        pl_rouge_attack_kind3_phase1(p);
        break;
    case 2:
        pl_rouge_attack_kind3_phase2(p);
        break;
    default:
        pl_rouge_attack_kind3_phase3(p);
        break;
    }
}
