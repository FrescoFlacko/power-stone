/* @unit 0c094950-0c094a58 @fill 00 */

#include "game/globals.h"
#include "game/protos.h"


void pl_state11_update(Fighter *p)
{
    if (pl_tick_hitstop((GameObject *)p) == 0) {
        if (((signed char)p->state_ticks) || p->record_id)
            p->state_ticks = ((signed char)p->state_ticks) + 1;
        g_char_state11_update_tab[p->chara](p);
    }
}

void pl_state13_update(Fighter *p)
{
    ui_draw_mash_prompt(p->slot);
    pl_mash_reduce_counter(p, (unsigned char *)&p->input_buffer[0]);
    pl_step_motion(p);
    switch (p->step) {
    case 0:
        if (pl_no_ground(p)) {
            pl_apply_gravity(p);
            p->pos.y += p->vel.y;
        } else {
            p->vel.y = 0.0f;
        }
        if (--p->timer == 0 || ((unsigned char)p->input_buffer[0]) <= 0)
            pl_end_action_choose_state(p);
        break;
    case 1:
        if (--p->timer == 0 || ((unsigned char)p->input_buffer[0]) <= 0) {
            p->rot.y = pl_angle_to_opponent(p);
            pl_end_action_choose_state(p);
        }
        break;
    }
}
