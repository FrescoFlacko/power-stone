/* @unit 0c07ac20-0c07b3cc */
/* Garuda: start and update of the normal attacks, the dive of mode 4, and moves 12, 14 and 13, which turn into a
   throw. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


/* Starts the attack of the current move class: 0 and 2 through the table of the moves, 4 is Garuda's own dive, the
   others share the common enter functions. */
void pl_garuda_attack_init(Fighter *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        fighter->count_b = 0;
        g_garuda_move_init_tab[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        pl_mode01_03_enter(fighter);
        break;
    case MOVE_CLASS_DIVE:
        pl_garuda_mode04_enter(fighter);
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

/* Moves 0 to 14 differ in the motion they start; 12 and 14 also set a timer. */
void pl_garuda_move00_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 16);
}
void pl_garuda_move01_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 24);
}
void pl_garuda_move02_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 18);
}
void pl_garuda_move03_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 26);
}
void pl_garuda_move04_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 20);
}
void pl_garuda_move05_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 1);
}
void pl_garuda_move06_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 21);
}
void pl_garuda_move07_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 27);
}
void pl_garuda_move08_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 19);
}
void pl_garuda_move09_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 2);
}
void pl_garuda_move10_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 28);
}
void pl_garuda_move11_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 0);
}
void pl_garuda_move12_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 22);
    fighter->timer = 10;
}
void pl_garuda_move13_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 29);
}
void pl_garuda_move14_init(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 22);
    fighter->timer = 10;
}

/* Runs the current attack by move class, in the same way as the start function. */
void pl_garuda_attack_update(Fighter *fighter)
{
    switch (fighter->move_class) {
    case MOVE_CLASS_GROUND:
    case MOVE_CLASS_RUN:
        g_garuda_move_update_tab[fighter->move_slot](fighter);
        break;
    case MOVE_CLASS_AIR:
    case MOVE_CLASS_AIR_2:
        pl_mode01_03_update(fighter);
        break;
    case MOVE_CLASS_DIVE:
        pl_garuda_mode04_update(fighter);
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
        pl_garuda_mode13_update(fighter);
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
void pl_garuda_move_update_default(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
    }
}

/* A hit on an opponent who stands within 100 units of height turns into throw 6. Not against the final boss. */
void pl_garuda_move12_update(Fighter *fighter)
{
    float own_y, opponent_y;

    pl_apply_motion_translation(fighter);
    if (game_is_battle_active() == 1 && !fighter->opponent->ground_mode) {
        own_y = fighter->pos.y;
        opponent_y = fighter->opponent->pos.y;
        if (own_y <= opponent_y + 100.0f && own_y >= opponent_y + -100.0f) {
            if (pl_get_hit_count_of_opponent(fighter) == 1 &&
                fighter->opponent->chara != CHARA_VALGAS_BOSS) {
                fighter->throw_kind = THROW_KIND_MOVE;
                pl_enter_state_27_28(fighter, 6);
                return;
            }
        }
    }
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Same as move 12, with throw 7. */
void pl_garuda_move14_update(Fighter *fighter)
{
    float own_y, opponent_y;

    pl_apply_motion_translation(fighter);
    if (game_is_battle_active() == 1 && !fighter->opponent->ground_mode) {
        own_y = fighter->pos.y;
        opponent_y = fighter->opponent->pos.y;
        if (own_y <= opponent_y + 100.0f && own_y >= opponent_y + -100.0f) {
            if (pl_get_hit_count_of_opponent(fighter) == 1 &&
                fighter->opponent->chara != CHARA_VALGAS_BOSS) {
                fighter->throw_kind = THROW_KIND_MOVE;
                pl_enter_state_27_28(fighter, 7);
                return;
            }
        }
    }
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Same test as move 12, with throw 8. */
void pl_garuda_mode13_phase0(Fighter *fighter)
{
    float own_y, opponent_y;

    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (game_is_battle_active() == 1 && !fighter->opponent->ground_mode) {
        own_y = fighter->pos.y;
        opponent_y = fighter->opponent->pos.y;
        if (own_y <= opponent_y + 100.0f && own_y >= opponent_y + -100.0f) {
            if (pl_get_hit_count_of_opponent(fighter) == 1 &&
                fighter->opponent->chara != CHARA_VALGAS_BOSS) {
                fighter->throw_kind = THROW_KIND_MOVE;
                pl_enter_state_27_28(fighter, 8);
                return;
            }
        }
    }
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
    }
}

/* Waits for the end of the motion. */
void pl_garuda_mode13_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
    }
}

/* Garuda mode 13 phase dispatcher */
void pl_garuda_mode13_update(Fighter *fighter)
{
    switch (fighter->attack_button) {
    case ATTACK_BUTTON_X:
        pl_garuda_mode13_phase0(fighter);
        break;
    case ATTACK_BUTTON_Y:
        pl_garuda_mode13_phase1(fighter);
        break;
    }
}

/* Mode 4: a hop up before the dive. */
void pl_garuda_mode04_enter(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_START);
    fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->vel.y = 40.0f;
    fighter->acc.y = -2.8f;
    fighter->timer = 18;
}

/* End of the hop: drops straight down. */
void pl_garuda_mode04_phase0(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE);
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = -20.0f;
        fighter->acc.y = -1.0f;
        fighter->timer = 10;
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        snd_play_side_se(fighter->slot, 12);
        snd_play_char_voice(fighter, 4);
        fighter->step++;
    }
}

/* Dive: drifts toward an opponent within 200 units. A hit or the ground ends it. */
void pl_garuda_mode04_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (g_fighter_distance < 200.0f) {
        fighter->pos.x += (fighter->opponent->pos.x - fighter->pos.x) / 8.0f;
        fighter->pos.z += (fighter->opponent->pos.z - fighter->pos.z) / 8.0f;
    }
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter)) {
        fighter->step++;
        return;
    }
    if (pl_landed(fighter, 0.0f)) {
        fighter->step++;
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Falls the rest of the way. The landing shakes the camera. */
void pl_garuda_mode04_phase2(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        cam_set_shake_ramp(30, 20);
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_END);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_spawn_floor_impact(fighter);
        fighter->step++;
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Impact motion, then the motion of getting up. */
void pl_garuda_mode04_phase3(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_LAND);
        fighter->step++;
    }
}

/* Waits for the end of the motion. */
void pl_garuda_mode04_phase4(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Mode 4, the dive: phase dispatcher. */
void pl_garuda_mode04_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_garuda_mode04_phase0(fighter);
        break;
    case 1:
        pl_garuda_mode04_phase1(fighter);
        break;
    case 2:
        pl_garuda_mode04_phase2(fighter);
        break;
    case 3:
        pl_garuda_mode04_phase3(fighter);
        break;
    case 4:
        pl_garuda_mode04_phase4(fighter);
        break;
    }
}
