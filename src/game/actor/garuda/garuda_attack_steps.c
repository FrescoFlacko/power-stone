/* @unit 0c07c1e4-0c07c450 @fill 00 -macsave=1 */
/* Garuda: power attack 7, the rain of ten shots cast in the air. */

#include "game/globals.h"
#include "../include/ps1_constants.h"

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

/* Garuda power attack 7, phase 0: stops and starts the cast */
void pl_garuda_attack_kind7_phase0(Fighter *fighter)
{
    fighter->step2++;
    fighter->vel.z = 0.0f;
    fighter->vel.y = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->ground_mode = GROUND_AIR;
    pl_start_motion(fighter, MOT_BANK_ATTACK, 99);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    fighter->rot.y = pl_angle_to_opponent(fighter);
    fighter->timer = 61;
    fighter->count_a = 27;
}

/* Garuda power attack 7, phase 1: spawns the charge effects */
void pl_garuda_attack_kind7_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    fighter->timer--;
    if (--fighter->count_a) {
        fx_spawn_garuda_debris((GameObject *)fighter, 2);
        fx_spawn_garuda_hand_shot((GameObject *)fighter, 10);
        fx_spawn_state11_aura(fighter, 0);
        snd_play_char_voice(fighter, 48);
        fighter->step2++;
    }
}

/* Garuda power attack 7, phase 2: fires ten falling shots */
void pl_garuda_attack_kind7_phase2(Fighter *fighter)
{
    int i;

    if (--fighter->timer == 0) {
        pl_start_hit_freeze(fighter, 0);
        snd_play_char_voice(fighter, 29);
        snd_play_char_voice(fighter, 49);
        for (i = 0; i < 10; i++) {
            fx_spawn_garuda_falling_shot(fighter, i);
        }
    }
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        fighter->timer = 30;
        fighter->step2++;
    }
}

/* Garuda power attack 7, phase 3: holds the pose */
void pl_garuda_attack_kind7_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (--fighter->timer == 0) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 106);
        fighter->step2++;
    }
}

/* Garuda power attack 7, phase 4: starts the fall */
void pl_garuda_attack_kind7_phase4(Fighter *fighter)
{
    pl_apply_motion_translation(fighter);
    if (pl_step_motion(fighter)) {
        fighter->vel.y = -1.0f;
        fighter->acc.y = -1.1999999f;
        fighter->step2++;
    }
}

/* Garuda power attack 7, phase 5: falls and lands */
void pl_garuda_attack_kind7_phase5(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_spawn_hit_effect_with_se(fighter);
        fighter->vel.y = 0.0f;
        fighter->acc.y = 0.0f;
        fighter->ground_mode = GROUND_STAND;
        fighter->attack_kind = 0;
        pl_change_state(fighter, PL_STATE_LAND, 0);
    }
}

/* Garuda power attack 7: phase dispatcher */
void pl_garuda_attack_kind7(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        pl_garuda_attack_kind7_phase0(fighter);
        break;
    case 1:
        pl_garuda_attack_kind7_phase1(fighter);
        break;
    case 2:
        pl_garuda_attack_kind7_phase2(fighter);
        break;
    case 3:
        pl_garuda_attack_kind7_phase3(fighter);
        break;
    case 4:
        pl_garuda_attack_kind7_phase4(fighter);
        break;
    case 5:
        pl_garuda_attack_kind7_phase5(fighter);
        break;
    }
}
