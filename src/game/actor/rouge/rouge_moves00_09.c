/* @unit 0c080ff4-0c081130 -extra=a=400 */
/* Rouge: the hook that runs once per frame, and the start of the normal attacks. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    signed char on;
    char p1;
    short timer;
} Trail;
extern void fx_spawn_31(Fighter *p, int n);

/* Runs once per frame in every state: motion sounds, one effect each time power_active turns on, and the time X has been
   held (up to 255 frames). */
int pl_rouge_frame_hook(Fighter *fighter)
{
    Trail *trail = &(*(Trail *)fighter->work);

    pl_rouge_play_motion_sounds(fighter);
    if (fighter->power_active && !trail->on) {
        trail->on = 1;
        fx_spawn_31(fighter, 0);
    }
    if (!fighter->power_active)
        trail->on = 0;
    if (fighter->held & BTN_X) {
        trail->timer++;
        if (trail->timer >= 255)
            trail->timer = 255;
    } else {
        trail->timer = 0;
    }
    return 0;
}

/* Starts the attack of the current move class: 0 and 2 through the table of the moves, the rest is shared by the
   fighters. */
void pl_rouge_attack_init(Fighter *fighter)
{
    if (fighter->move_class == MOVE_CLASS_GROUND || fighter->move_class == MOVE_CLASS_RUN) {
        fighter->count_b = 0;
        g_rouge_move_init_tab[fighter->move_slot](fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    } else {
        pl_falcon_state_enter(fighter);
    }
}

/* Moves 0 to 9 differ in the motion they start. */
void pl_rouge_move00_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 24);
}

void pl_rouge_move01_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 16);
}

void pl_rouge_move02_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 25);
}

void pl_rouge_move03_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 17);
}

void pl_rouge_move04_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 3);
}

void pl_rouge_move05_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 26);
}

void pl_rouge_move06_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 18);
}

void pl_rouge_move07_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 28);
}

void pl_rouge_move08_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 19);
}

void pl_rouge_move09_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 27);
    fighter->timer = 0;
    fighter->count_a = 0;
}
