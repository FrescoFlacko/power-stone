/* @unit 0c07c1e4-0c07c450 @fill 00 -macsave=1 */

#include "game/globals.h"

extern void pl_start_motion(Fighter *, int, int);
extern int pl_angle_to_opponent(Fighter *);
extern signed char pl_step_motion(Fighter *);
extern void pl_apply_motion_translation(Fighter *);
extern void fx_spawn_garuda_debris(GameObject *, char);
extern void fx_spawn_garuda_hand_shot(GameObject *, char);
extern void fx_spawn_state11_aura(void *, int);
extern void snd_play_char_voice(Fighter *, int);
extern void pl_start_hit_freeze(void *, int);
extern void fx_spawn_garuda_falling_shot(Fighter *, signed char);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern signed char pl_landed(Fighter *, float);
extern void pl_spawn_hit_effect_with_se(Fighter *);
extern void pl_change_state(void *, int, char);

void pl_garuda_attack_kind7_phase0(Fighter *p)
{
    p->step2++;
    p->vel.z = 0.0f;
    p->vel.y = 0.0f;
    p->vel.x = 0.0f;
    p->acc.z = 0.0f;
    p->acc.y = 0.0f;
    p->acc.x = 0.0f;
    p->ground_mode = 2;
    pl_start_motion(p, 1, 99);
    p->motion_dirty_a = p->motion_dirty_b = 1;
    p->rot.y = pl_angle_to_opponent(p);
    p->timer = 61;
    p->count_a = 27;
}

void pl_garuda_attack_kind7_phase1(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    p->timer--;
    if (--p->count_a) {
        fx_spawn_garuda_debris((GameObject *)p, 2);
        fx_spawn_garuda_hand_shot((GameObject *)p, 10);
        fx_spawn_state11_aura(p, 0);
        snd_play_char_voice(p, 48);
        p->step2++;
    }
}

void pl_garuda_attack_kind7_phase2(Fighter *p)
{
    int i;

    if (--p->timer == 0) {
        pl_start_hit_freeze(p, 0);
        snd_play_char_voice(p, 29);
        snd_play_char_voice(p, 49);
        for (i = 0; i < 10; i++) {
            fx_spawn_garuda_falling_shot(p, i);
        }
    }
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        p->timer = 30;
        p->step2++;
    }
}

void pl_garuda_attack_kind7_phase3(Fighter *p)
{
    pl_step_motion(p);
    pl_apply_motion_translation(p);
    if (--p->timer == 0) {
        pl_start_motion(p, 1, 106);
        p->step2++;
    }
}

void pl_garuda_attack_kind7_phase4(Fighter *p)
{
    pl_apply_motion_translation(p);
    if (pl_step_motion(p)) {
        p->vel.y = -1.0f;
        p->acc.y = -1.1999999f;
        p->step2++;
    }
}

void pl_garuda_attack_kind7_phase5(Fighter *p)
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

void pl_garuda_attack_kind7(Fighter *p)
{
    switch (p->step2) {
    case 0:
        pl_garuda_attack_kind7_phase0(p);
        break;
    case 1:
        pl_garuda_attack_kind7_phase1(p);
        break;
    case 2:
        pl_garuda_attack_kind7_phase2(p);
        break;
    case 3:
        pl_garuda_attack_kind7_phase3(p);
        break;
    case 4:
        pl_garuda_attack_kind7_phase4(p);
        break;
    case 5:
        pl_garuda_attack_kind7_phase5(p);
        break;
    }
}
