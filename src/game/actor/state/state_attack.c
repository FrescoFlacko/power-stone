/* @unit 0c09468c-0c094950 -extra=a=400 */
/* The state attack (10). */
#define OWN_g_frame_counter
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern unsigned int g_frame_counter;
extern signed char pl_can_enter_state34_climb(Fighter *pl);
extern signed char pl_can_enter_state26_climb(Fighter *pl);
extern signed char pl_can_pick_obj_in_air(Fighter *pl);
extern signed char pl_can_enter_state36_hang(Fighter *pl);
extern signed char pl_can_enter_state39_hang(Fighter *pl);
extern signed char pl_is_airborne(Fighter *pl);
extern void fx_spawn_player_afterimage(int, int);

/* Attack. In the first frame it can still turn into a power attack, a throw, or grabbing something. A press from
   then on asks for the next move of the combo: it starts when state_limit is over, or is kept in queued_move until
   the hit stop ends. After the hit stop the handler of the character runs (g_char_attack_update_tab), then gravity. */
void pl_state_attack_update(Fighter *fighter)
{
    signed char found;
    signed char k;

    if (fighter->state_ticks <= 1) {
        if (pl_check_power_form_attack_input(fighter) && pl_start_power_form_attack(fighter))
            return;
        if (pl_check_dual_button_input(fighter)) {
            if (fighter->move_class == MOVE_CLASS_GROUND || fighter->move_class == MOVE_CLASS_RUN ||
                fighter->move_class == MOVE_CLASS_AIR) {
                if (pl_try_dual_button_action(fighter))
                    return;
            }
            if (pl_can_enter_state34_climb(fighter)) {
                pl_change_state(fighter, PL_STATE_CLIMB, 0);
                return;
            }
            if (pl_can_enter_state26_climb(fighter)) {
                pl_change_state(fighter, PL_STATE_CLIMB_FRONT, 0);
                return;
            }
            if (pl_can_pick_obj_in_air(fighter)) {
                pl_change_state(fighter, PL_STATE_SWING, 0);
                return;
            }
            if ((k = pl_can_enter_state36_hang(fighter))) {
                pl_change_state(fighter, PL_STATE_HANG, k == 1 ? 0 : 2);
                return;
            }
            if (pl_can_enter_state39_hang(fighter)) {
                pl_change_state(fighter, PL_STATE_HANG_BAR, 0);
                return;
            }
            if (fighter->move_class == MOVE_CLASS_EDGE || fighter->move_class == MOVE_CLASS_AIR ||
                fighter->move_class == MOVE_CLASS_BAR) {
                if (pl_is_airborne(fighter)) {
                    pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_DIVE);
                    return;
                }
            }
        }
        if (fighter->move_class == MOVE_CLASS_GROUND || fighter->move_class == MOVE_CLASS_BEHIND)
            pl_aim_move_at_opponent(fighter);
    }
    if (fighter->move_class == MOVE_CLASS_GROUND || fighter->move_class == MOVE_CLASS_RUN) {
        if ((fighter->state_limit <= fighter->state_ticks || fighter->state_ticks <= 2) &&
            !fighter->queued_move) {
            if ((found = pl_check_any_combo_input(fighter))) {
                if (fighter->hitstop) {
                    fighter->queued_move = found;
                } else {
                    fighter->move_slot = found - 1;
                    pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_GROUND);
                    return;
                }
            }
        }
        if (fighter->state_limit <= fighter->state_ticks) {
            if ((found = pl_check_next_combo_move(fighter))) {
                if (fighter->hitstop) {
                    fighter->queued_move = found;
                } else {
                    fighter->move_slot = found - 1;
                    pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_GROUND);
                    return;
                }
            }
        }
    }
    if (pl_tick_hitstop((GameObject *)fighter)) {
        if (fighter->hitstop == 0 && fighter->queued_move) {
            fighter->move_slot = fighter->queued_move - 1;
            pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_GROUND);
            return;
        }
        return;
    }
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_RUN:
    case MOVE_CLASS_AIR_2:
    case MOVE_CLASS_THROW_OBJECT:
    case MOVE_CLASS_KICK_OBJECT:
    case MOVE_CLASS_BEHIND:
    case MOVE_CLASS_ITEM:
        break;
    default:
        if (g_frame_counter % 12 == 0)
            fx_spawn_player_afterimage(fighter->slot, 0);
        break;
    }
    fighter->state_ticks++;
    g_char_attack_update_tab[fighter->chara](fighter);
    if (fighter->ground_mode != GROUND_AIR && !(fighter->ground_contact > 0.0f) &&
        fighter->special_flag != PUSH_OFF) {
        fighter->fall_speed += fighter->gravity;
        fighter->pos.y += fighter->fall_speed;
    } else {
        fighter->fall_speed = 0.0f;
    }
}
