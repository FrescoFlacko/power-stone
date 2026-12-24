/* @unit 0c067a68-0c067bcc */
/* Falcon: plain updates of a normal attack. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef void (*FN)(Fighter *);
void pl_falcon_state_update(Fighter *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        g_pl_falcon_update_action_tbl[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        pl_mode01_03_update(fighter);
        break;
    case MOVE_CLASS_DIVE:
        pl_mode04_update(fighter);
        break;
    case MOVE_CLASS_THROW_OBJECT:
        pl_mode05_update(fighter);
        break;
    case MOVE_CLASS_KICK_OBJECT:
        pl_mode06_update(fighter);
        break;
    case MOVE_CLASS_POLE_JUMP:
        pl_mode07_update(fighter);
        break;
    case MOVE_CLASS_EDGE:
        pl_mode08_update(fighter);
        break;
    case MOVE_CLASS_BAR:
        pl_mode09_update(fighter);
        break;
    case MOVE_CLASS_POLE:
        pl_mode10_update(fighter);
        break;
    case MOVE_CLASS_WALL_RUN:
        pl_mode11_update(fighter);
        break;
    case MOVE_CLASS_WALL_AIR:
        pl_mode12_update(fighter);
        break;
    case MOVE_CLASS_BEHIND:
        pl_mode13_update(fighter);
        break;
    case MOVE_CLASS_GET_UP:
        pl_mode14_update(fighter);
        break;
    case MOVE_CLASS_ITEM:
        pl_mode15_update(fighter);
        break;
    }
}
/* Plays the attack motion with its own movement and leaves the state when it ends. */
void pl_falcon_update_action_default(Fighter *fighter)
{
    int unused = pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags)
        pl_end_action_choose_state(fighter);
}
/* Like the default, with a landing effect at frame 34. */
void pl_falcon_update_action_7(Fighter *fighter)
{
    if ((char)pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
        return;
    }
    if (fighter->motion_frame == 34)
        pl_spawn_hit_effect_with_se(fighter);
    pl_apply_motion_translation(fighter);
}
