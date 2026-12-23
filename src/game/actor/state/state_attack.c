/* @unit 0c09468c-0c094950 -extra=a=400 */
#define OWN_g_frame_counter
#include "game/globals.h"
#include "game/protos.h"

extern unsigned int g_frame_counter;
extern signed char pl_can_enter_state34_climb(Fighter *pl);
extern signed char pl_can_enter_state26_climb(Fighter *pl);
extern signed char pl_can_pick_obj_in_air(Fighter *pl);
extern signed char pl_can_enter_state36_hang(Fighter *pl);
extern signed char pl_can_enter_state39_hang(Fighter *pl);
extern signed char pl_is_airborne(Fighter *pl);
extern void fx_spawn_player_afterimage(int, int);

void pl_state_attack_update(Fighter *pl)
{
    signed char r;
    signed char k;

    if (pl->state_ticks <= 1) {
        if (pl_check_power_form_attack_input(pl) && pl_start_power_form_attack(pl))
            return;
        if (pl_check_dual_button_input(pl)) {
            if (pl->move_class == 0 || pl->move_class == 2 || pl->move_class == 1) {
                if (pl_try_dual_button_action(pl))
                    return;
            }
            if (pl_can_enter_state34_climb(pl)) {
                pl_change_state(pl, 34, 0);
                return;
            }
            if (pl_can_enter_state26_climb(pl)) {
                pl_change_state(pl, 26, 0);
                return;
            }
            if (pl_can_pick_obj_in_air(pl)) {
                pl_change_state(pl, 41, 0);
                return;
            }
            if ((k = pl_can_enter_state36_hang(pl))) {
                pl_change_state(pl, 36, k == 1 ? 0 : 2);
                return;
            }
            if (pl_can_enter_state39_hang(pl)) {
                pl_change_state(pl, 39, 0);
                return;
            }
            if (pl->move_class == 8 || pl->move_class == 1 || pl->move_class == 9) {
                if (pl_is_airborne(pl)) {
                    pl_change_state(pl, 10, 4);
                    return;
                }
            }
        }
        if (pl->move_class == 0 || pl->move_class == 13)
            pl_aim_move_at_opponent(pl);
    }
    if (pl->move_class == 0 || pl->move_class == 2) {
        if ((pl->state_limit <= pl->state_ticks || pl->state_ticks <= 2) && !pl->f7239) {
            if ((r = pl_check_any_combo_input(pl))) {
                if (pl->hitstop) {
                    pl->f7239 = r;
                } else {
                    pl->move_slot = r - 1;
                    pl_change_state(pl, 10, 0);
                    return;
                }
            }
        }
        if (pl->state_limit <= pl->state_ticks) {
            if ((r = pl_check_next_combo_move(pl))) {
                if (pl->hitstop) {
                    pl->f7239 = r;
                } else {
                    pl->move_slot = r - 1;
                    pl_change_state(pl, 10, 0);
                    return;
                }
            }
        }
    }
    if (pl_tick_hitstop((GameObject *)pl)) {
        if (pl->hitstop == 0 && pl->f7239) {
            pl->move_slot = pl->f7239 - 1;
            pl_change_state(pl, 10, 0);
            return;
        }
        return;
    }
    switch (pl->move_class) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
    case 13:
    case 15:
        break;
    default:
        if (g_frame_counter % 12 == 0)
            fx_spawn_player_afterimage(pl->slot, 0);
        break;
    }
    pl->state_ticks++;
    g_char_attack_update_tab[pl->chara](pl);
    if (pl->ground_mode != 2 && !(pl->ground_contact > 0.0f) && pl->special_flag != 2) {
        pl->fall_speed += pl->gravity;
        pl->pos.y += pl->fall_speed;
    } else {
        pl->fall_speed = 0.0f;
    }
}
