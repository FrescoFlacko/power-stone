/* @unit 0c067944-0c067a68 */
/* Falcon: start of a normal attack (state 10). */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

/* Starts the attack of the current move class: 0 and 2 are his own ground and air moves (table by move slot), the
   others share the common enter functions. */
void pl_falcon_state_enter(Fighter *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        fighter->count_b = 0;
        g_pl_falcon_start_action_tbl[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        pl_mode01_03_enter(fighter);
        break;
    case MOVE_CLASS_DIVE:
        pl_mode04_enter(fighter);
        break;
    case MOVE_CLASS_THROW_OBJECT:
        pl_mode05_enter(fighter);
        break;
    case MOVE_CLASS_KICK_OBJECT:
        pl_mode06_enter(fighter);
        break;
    case MOVE_CLASS_POLE_JUMP:
        pl_mode07_enter(fighter);
        break;
    case MOVE_CLASS_EDGE:
        pl_mode08_enter(fighter);
        break;
    case MOVE_CLASS_BAR:
        pl_mode09_enter(fighter);
        break;
    case MOVE_CLASS_POLE:
        pl_mode10_enter(fighter);
        break;
    case MOVE_CLASS_WALL_RUN:
        pl_mode11_enter(fighter);
        break;
    case MOVE_CLASS_WALL_AIR:
        pl_mode12_enter(fighter);
        break;
    case MOVE_CLASS_BEHIND:
        pl_mode13_enter(fighter);
        break;
    case MOVE_CLASS_GET_UP:
        pl_mode14_enter(fighter);
        break;
    case MOVE_CLASS_ITEM:
        pl_mode15_enter(fighter);
        break;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}
