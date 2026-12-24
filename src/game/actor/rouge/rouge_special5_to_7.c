/* @unit 0c0835dc-0c08376c -macsave=1 */
/* Rouge: throw 2, the phases between the grab and the landing. */

#define OWN_g_players
#define OWN_pl_start_motion
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void pl_start_motion(Fighter *p, int a, signed char b);

/* Throw 2, phase 1: the opponent is thrown down in frame 67. */
void pl_rouge_special_id5(Fighter *fighter)
{
    Vec3 pos;

    pl_step_motion(fighter);
    if (++fighter->timer >= 67) {
        fighter->opponent->vel.y = -10.0f;
        fighter->opponent->acc.y = -6.3999996f;
        fighter->opponent->vel.x = fighter->opponent->vel.z = 0.0f;
        fighter->opponent->acc.x = fighter->opponent->acc.z = 0.0f;
        fighter->step++;
        fighter->opponent->step3++;
    }
    fighter->count_a--;
    if (fighter->timer == 1) {
        thunk_math_mat_get_translate(
            &PLAYER(fighter->opponent->slot)->body[PLAYER(fighter->opponent->slot)->power_form][4],
            &pos);
        fx_spawn_hit_effect(&pos, &fighter->opponent->rot, fighter->opponent->slot, 1);
        snd_play_hit_se(1 - fighter->slot, 0);
    }
}

/* Throw 2, phase 2: hangs in the air until frame 85, then falls. */
void pl_rouge_special_id6(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->count_a-- <= 0) {
        fighter->vel.y = -1.0f;
        fighter->acc.y = -1.1999999f;
        fighter->vel.x = fighter->opponent->vel.z = 0.0f;
        fighter->acc.x = fighter->opponent->acc.z = 0.0f;
        fighter->step++;
    }
}

/* Throw 2, phase 3: falls and lands. */
void pl_rouge_special_id7(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, 146);
        fighter->step++;
    }
}
