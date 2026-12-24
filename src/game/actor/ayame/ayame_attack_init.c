/* @unit 0c07e930-0c07eaa4 */
/* Ayame: start of a normal attack (state 10) and its plain update. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern void fx_spawn_ayame_atk_glint(char *pl, int type);

/* Starts the attack of the current move class: 0 and 2 are her own moves, standing and out of a run (table by move slot), the
   others share the common enter functions. Class 13, against an opponent behind, adds a glint. */
void pl_ayame_attack_init(char *fighter)
{
    switch (fighter[0x721F]) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        g_ayame_move_init_tab[fighter[0x7238]](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        pl_mode01_03_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_DIVE:
        pl_mode04_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_THROW_OBJECT:
        pl_mode05_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_KICK_OBJECT:
        pl_mode06_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_POLE_JUMP:
        pl_mode07_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_EDGE:
        pl_mode08_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_BAR:
        pl_mode09_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_POLE:
        pl_mode10_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_WALL_RUN:
        pl_mode11_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_WALL_AIR:
        pl_mode12_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_BEHIND:
        pl_mode13_enter((Fighter *)fighter);
        if (fighter[0x721E] == 0) {
            fx_spawn_ayame_atk_glint(fighter, 26);
        }
        break;
    case MOVE_CLASS_GET_UP:
        pl_mode14_enter((Fighter *)fighter);
        break;
    case MOVE_CLASS_ITEM:
        pl_mode15_enter((Fighter *)fighter);
        break;
    default:
        pl_end_action_choose_state((Fighter *)fighter);
        break;
    }
    *(unsigned char *)(fighter + 0x71A8) = *(unsigned char *)(fighter + 0x71A9) = 1;
}

/* Plays the attack motion with its own movement and leaves the state when it ends. */
void pl_ayame_move_update_default(char *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter[0x71AA] != 0) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}
