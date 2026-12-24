/* @unit 0c094950-0c094a58 @fill 00 */
/* The states power-form attack (11) and stun (13). */

#include "game/globals.h"
#include "game/protos.h"


/* Power-form attack: hit stop, then the handler of the character. */
void pl_state11_update(Fighter *fighter)
{
    if (pl_tick_hitstop((GameObject *)fighter) == 0) {
        if (((signed char)fighter->state_ticks) || fighter->record_id)
            fighter->state_ticks = ((signed char)fighter->state_ticks) + 1;
        g_char_state11_update_tab[fighter->chara](fighter);
    }
}

/* Stun: ends after the time, or when the player has mashed the counter down. */
void pl_state13_update(Fighter *fighter)
{
    ui_draw_mash_prompt(fighter->slot);
    pl_mash_reduce_counter(fighter, (unsigned char *)&fighter->input_buffer[0]);
    pl_step_motion(fighter);
    switch (fighter->step) {
    case 0:
        if (pl_no_ground(fighter)) {
            pl_apply_gravity(fighter);
            fighter->pos.y += fighter->vel.y;
        } else {
            fighter->vel.y = 0.0f;
        }
        if (--fighter->timer == 0 || ((unsigned char)fighter->input_buffer[0]) <= 0)
            pl_end_action_choose_state(fighter);
        break;
    case 1:
        if (--fighter->timer == 0 || ((unsigned char)fighter->input_buffer[0]) <= 0) {
            fighter->rot.y = pl_angle_to_opponent(fighter);
            pl_end_action_choose_state(fighter);
        }
        break;
    }
}
