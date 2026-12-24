/* @unit 0c063318-0c0641a0 -extra=a=400 -macsave=1 */
/* Attacks that the characters share, part 1. The modes of these functions are the move classes of PL_STATE_ATTACK:
   1 and 3 in the air, 4 the dive onto the opponent, 5 throw the carried object, 6 kick or push an object, 7 and 8
   off a pole or an edge. Each has an enter function and an update function; attack_button tells which button started it. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    short count;
    signed char used;
} Work;
extern int obj_can_interact(GameObject *o, int mode, int slot);
extern signed char obj_touched_by_slot(GameObject *o, int slot);
extern void obj_set_mode_owner(GameObject *, int, int);
extern void snd_play_side_se(int side, int id);
extern char pl_get_hit_count_of_opponent(void *p);
extern signed char pl_step_motion(Fighter *);
extern signed char pl_landed(Fighter *, float);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_end_action_choose_state(Fighter *);
extern void pl_change_state(Fighter *, int, int);
extern void pl_start_motion(void *p, char bank, int motion);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern char hit_probe_step_list(void *, float, void *);
extern void pl_spawn_hit_effect_with_se(Fighter *);
extern void pl_apply_motion_translation(Fighter *p);
extern int pl_angle_to_opponent(Fighter *p);
extern void snd_play_char_voice(Fighter *p, int id);
extern void cam_set_shake_ramp(int a, int b);
extern int pl_snap_to_climb_obj_kind1(Fighter *, float);
extern int math_angle_between_points_xz(Vec3 *a, Vec3 *b);

/* Sets the near object to mode 12 */
int pl_near_obj_set_mode12(Fighter *fighter)
{
    GameObject *obj = fighter->near_obj;

    if (obj && obj_can_interact(obj, INTERACT_KICK, fighter->slot) &&
        obj_touched_by_slot(obj, fighter->slot)) {
        obj_set_mode_owner(obj, OBJ_MODE_SLIDING, fighter->slot);
        snd_play_side_se(fighter->slot, SE_OBJECT_KICK);
        return 1;
    }
    return 0;
}

/* Sets the near object to mode 11 */
int pl_near_obj_set_mode11(Fighter *fighter)
{
    GameObject *obj = fighter->near_obj;

    if (obj && obj_can_interact(obj, INTERACT_KICK, fighter->slot) &&
        obj_touched_by_slot(obj, fighter->slot)) {
        obj_set_mode_owner(obj, OBJ_MODE_KICKED_BACK, fighter->slot);
        snd_play_side_se(fighter->slot, SE_OBJECT_KICK);
        return 1;
    }
    return 0;
}

/* Sets the near object to mode 10 */
int pl_near_obj_set_mode10(Fighter *fighter)
{
    GameObject *obj = fighter->near_obj;

    if (obj && obj_can_interact(obj, INTERACT_KICK, fighter->slot) &&
        obj_touched_by_slot(obj, fighter->slot)) {
        obj_set_mode_owner(obj, OBJ_MODE_KICKED, fighter->slot);
        snd_play_side_se(fighter->slot, SE_OBJECT_KICK);
        return 1;
    }
    return 0;
}

/* Sets the held item to mode 15 (special use) */
char pl_held_item_set_mode15(Fighter *fighter)
{
    if (fighter->held_obj) {
        if (fighter->held_obj->kind == OBJ_KIND_ITEM) {
            if (fighter->held_obj->mode == ITEM_MODE_HELD) {
                obj_set_mode_owner(fighter->held_obj, ITEM_MODE_SPECIAL_USE, fighter->slot);
                return 1;
            }
        }
    }
    return 0;
}

/* Sets the held item to mode 14 (fire) */
char pl_held_item_fire(Fighter *fighter)
{
    if (fighter->held_obj) {
        if (fighter->held_obj->kind == OBJ_KIND_ITEM) {
            if (fighter->held_obj->mode == ITEM_MODE_HELD ||
                fighter->held_obj->mode == ITEM_MODE_FIRE) {
                obj_set_mode_owner(fighter->held_obj, ITEM_MODE_FIRE, fighter->slot);
                return 1;
            }
        }
    }
    return 0;
}

/* Releases the held item (mode 4) */
char pl_held_item_release(Fighter *fighter)
{
    if (fighter->held_obj) {
        fighter->held_kind = 0;
        obj_set_mode_owner(fighter->held_obj, ITEM_MODE_THROWN, fighter->slot);
        fighter->held_obj = 0;
        return 1;
    }
    return 0;
}

/* Air attack with the first button. */
void pl_start_motion_10(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 10);
}

/* Modes 1 and 3: update, variant 0 */
void pl_mode01_03_update_v0(Fighter *fighter)
{
    if (fighter->vel.y <= 0.0f && pl_landed(fighter, 0.0f)) {
        pl_change_state(fighter, PL_STATE_LAND, 0);
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Modes 1 and 3: enter, variant 1 */
void pl_mode01_03_enter_v1(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, 12);
    fighter->timer = 8;
}

/* Modes 1 and 3: update, variant 1 */
void pl_mode01_03_update_v1(Fighter *fighter)
{
    char hits;

    switch (fighter->step) {
    case 0:
        pl_step_motion(fighter);
        if (--fighter->timer == 0) {
            fighter->vel.y = -17.5f;
            fighter->acc.y = 0.0f;
            if (fighter->move_class == MOVE_CLASS_AIR_2) {
                fighter->vel.x += math_cos_angle16(HEADING_BASE - fighter->rot.y) * 17.5f;
                fighter->vel.z += math_sin_angle16(HEADING_BASE - fighter->rot.y) * 17.5f;
            } else {
                fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 17.5f;
                fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 17.5f;
            }
            fighter->step++;
        }
        break;
    case 1:
        pl_step_motion(fighter);
        hits = pl_get_hit_count_of_opponent(fighter);
        if (!(char)hits && hit_probe_step_list(fighter, 60.0f, (Vec3 *)&fighter->move_speed) == 1) {
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_WALL_BUMP);
            fighter->timer = 9;
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->vel.x = -(math_cos_angle16(HEADING_BASE - fighter->rot.y) * 6.0f);
            fighter->vel.z = -(math_sin_angle16(HEADING_BASE - fighter->rot.y) * 6.0f);
            fighter->vel.y = 15.0f;
            fighter->acc.y = -1.2249999f;
            fighter->acc.x = fighter->acc.z = 0.0f;
            fighter->step++;
            return;
        }
        if ((char)hits == 2) {
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_FALL_AFTER_MOVE);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->vel.x = -(math_cos_angle16(HEADING_BASE - fighter->rot.y) * 4.5f);
            fighter->vel.z = -(math_sin_angle16(HEADING_BASE - fighter->rot.y) * 4.5f);
            fighter->vel.y = 14.0f;
            fighter->acc.y = -2.5f;
            fighter->acc.x = fighter->acc.z = 0.0f;
            fighter->step = 3;
            return;
        }
        if (pl_landed(fighter, 0.0f)) {
            pl_change_state(fighter, PL_STATE_LAND, 0);
            return;
        }
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        break;
    case 2:
        if (pl_step_motion(fighter) || --fighter->timer == 0) {
            fighter->step++;
        }
        break;
    case 3:
        pl_step_motion(fighter);
        if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
            pl_change_state(fighter, PL_STATE_LAND, 0);
            return;
        }
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        break;
    }
}

/* Modes 1 and 3: enter by button. */
void pl_mode01_03_enter(Fighter *fighter)
{
    switch (fighter->attack_button) {
    case ATTACK_BUTTON_X:
        pl_start_motion_10(fighter);
        break;
    case ATTACK_BUTTON_Y:
        pl_mode01_03_enter_v1(fighter);
        break;
    }
}

/* Modes 1 and 3: update by button. */
void pl_mode01_03_update(Fighter *fighter)
{
    switch (fighter->attack_button) {
    case ATTACK_BUTTON_X:
        pl_mode01_03_update_v0(fighter);
        break;
    case ATTACK_BUTTON_Y:
        pl_mode01_03_update_v1(fighter);
        break;
    }
}

/* Mode 4: a hop up before the dive. */
void pl_mode04_enter(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_START);
    fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->vel.y = 20.0f;
    fighter->acc.y = -2.8f;
}

/* Mode 4 phase 0: rises, then starts the dive */
void pl_mode04_phase0(Fighter *fighter)
{
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_step_motion(fighter)) {
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = -15.0f;
        fighter->acc.y = -1.0f;
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
    }
}

/* Mode 4 phase 1: dives and homes on the opponent below */
void pl_mode04_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->opponent->ground_mode != GROUND_AIR && fighter->pos.y > fighter->opponent->pos.y &&
        g_fighter_distance < 200.0f) {
        fighter->pos.x += (fighter->opponent->pos.x - fighter->pos.x) / 6.0f;
        fighter->pos.z += (fighter->opponent->pos.z - fighter->pos.z) / 6.0f;
    }
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_NEXT);
        fighter->step++;
        return;
    }
    if (pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_LAND);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_c = fighter->effect_flag_b = (fighter->motion_dirty_a, 1);
        pl_spawn_hit_effect_with_se(fighter);
        fighter->step = 5;
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Mode 4 phase 2: stays on the opponent */
void pl_mode04_phase2(Fighter *fighter)
{
    if (fighter->opponent->ground_mode != GROUND_AIR && fighter->pos.y > fighter->opponent->pos.y &&
        g_fighter_distance < 200.0f) {
        fighter->pos.x += (fighter->opponent->pos.x - fighter->pos.x) / 6.0f;
        fighter->pos.z += (fighter->opponent->pos.z - fighter->pos.z) / 6.0f;
    }
    if (fighter->motion_frame <= 43) {
        pl_step_motion(fighter);
    } else {
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
    }
    if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_END);
        fighter->step++;
        return;
    }
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_LAND);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_spawn_hit_effect_with_se(fighter);
        fighter->step = 5;
        return;
    }
    pl_apply_motion_translation(fighter);
}

/* Mode 4 phase 3: jumps off */
void pl_mode04_phase3(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->ground_mode = GROUND_AIR;
        fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 1.0f;
        fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 1.0f;
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = 20.0f;
        fighter->acc.y = -1.5f;
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_JUMP_UP);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->effect_flag_b = 1;
        fighter->effect_flag_c = 1;
        fighter->step++;
    }
}

/* Mode 4 phase 4: falls and lands */
void pl_mode04_phase4(Fighter *fighter)
{
    pl_step_motion(fighter);
    fighter->hit_a = 0;
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_LAND);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        pl_spawn_hit_effect_with_se(fighter);
        fighter->step++;
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Ends the action with the motion. */
void pl_wait_anim_end(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Mode 4: phase dispatcher. */
void pl_mode04_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_mode04_phase0(fighter);
        break;
    case 1:
        pl_mode04_phase1(fighter);
        break;
    case 2:
        pl_mode04_phase2(fighter);
        break;
    case 3:
        pl_mode04_phase3(fighter);
        break;
    case 4:
        pl_mode04_phase4(fighter);
        break;
    case 5:
        pl_wait_anim_end(fighter);
        break;
    }
}

/* Mode 5: starts the throw of the carried object, on the ground or with a hop back in the air. */
void pl_mode05_enter(Fighter *fighter)
{
    if (fighter->ground_mode != GROUND_AIR) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_THROW_OBJECT);
        fighter->timer = 15;
    } else {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CARRY_THROW_AIR);
        fighter->timer = 15;
        fighter->effect_flag_b = 1;
        fighter->effect_flag_c = 1;
        fighter->vel.x = -(math_cos_angle16(HEADING_BACK - fighter->rot.y) * 5.0f);
        fighter->vel.z = -(math_sin_angle16(HEADING_BACK - fighter->rot.y) * 5.0f);
        fighter->vel.y = 18.0f;
        fighter->acc.y = -1.2249999f;
        fighter->acc.x = fighter->acc.z = 0.0f;
    }
}

/* Mode 5: turns toward the opponent and lets go after 15 frames. Button and ground or air choose the object mode
   (6 to 9) and with it the flight. */
void pl_mode05_update(Fighter *fighter)
{
    int diff;

    if (fighter->attack_button == ATTACK_BUTTON_X && fighter->timer) {
        diff = (pl_angle_to_opponent(fighter) - fighter->rot.y) & ANGLE_MASK;
        if (diff & ANGLE_SIGN) {
            diff |= ANGLE_SIGN_EXT;
        }
        if (fighter->timer > 0) {
            fighter->rot.y = (fighter->rot.y + diff / fighter->timer) & ANGLE_MASK;
        }
    }
    if (--fighter->timer == 0 && fighter->held_obj) {
        if (fighter->ground_mode != GROUND_AIR) {
            snd_play_char_voice(fighter, VOICE_THROW_OBJECT);
            if (fighter->attack_button == ATTACK_BUTTON_X) {
                obj_set_mode_owner(fighter->held_obj, OBJ_MODE_THROWN_GROUND_X, fighter->slot);
            } else {
                obj_set_mode_owner(fighter->held_obj, OBJ_MODE_THROWN_GROUND_Y, fighter->slot);
            }
        } else {
            snd_play_char_voice(fighter, VOICE_THROW_OBJECT);
            if (fighter->attack_button == ATTACK_BUTTON_X) {
                obj_set_mode_owner(fighter->held_obj, OBJ_MODE_THROWN_AIR_X, fighter->slot);
            } else {
                obj_set_mode_owner(fighter->held_obj, OBJ_MODE_THROWN_AIR_Y, fighter->slot);
            }
        }
        fighter->held_kind = 0;
    }
    if (fighter->ground_mode != GROUND_AIR) {
        if (pl_step_motion(fighter)) {
            pl_end_action_choose_state(fighter);
        }
    } else {
        pl_step_motion(fighter);
        if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
            pl_change_state(fighter, PL_STATE_LAND, 0);
            return;
        }
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
    }
}

/* Mode 6: decides what to do with the object in reach: kick it when it lies toward the opponent, a back kick when
   it lies behind, or set it sliding with the other button. */
void pl_mode06_enter(Fighter *fighter)
{
    int diff;
    GameObject *obj = fighter->near_obj;

    if (obj && obj_touched_by_slot(fighter->near_obj, fighter->slot) &&
        obj_can_interact(obj, INTERACT_KICK, fighter->slot)) {
        if (fighter->attack_button == ATTACK_BUTTON_X) {
            diff = (pl_angle_to_opponent(fighter) -
                    math_angle_between_points_xz(&fighter->pos, &obj->pos)) &
                   ANGLE_MASK;
            if (diff & ANGLE_SIGN) {
                diff |= ANGLE_SIGN_EXT;
            }
            if (diff < ANGLE_90 && diff > -ANGLE_90) {
                fighter->rot.y = pl_angle_to_opponent(fighter);
                pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_KICK_OBJECT_AHEAD);
                fighter->effect_flag_b = 1;
                fighter->timer = 8;
                fighter->step = 0;
                return;
            } else {
                fighter->rot.y = (pl_angle_to_opponent(fighter) + ANGLE_180) & ANGLE_MASK;
                pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_KICK_OBJECT_BEHIND);
                fighter->effect_flag_b = 1;
                fighter->effect_flag_c = 1;
                fighter->step = 2;
                return;
            }
        } else {
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_KICK_OBJECT);
            fighter->effect_flag_b = 1;
            fighter->timer = 13;
            fighter->step = 1;
            return;
        }
    } else {
        if (0U) { /* no effect: steers SHC's registers */
        }
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_RUN_STOP);
        fighter->effect_flag_b = 1;
        fighter->timer = 13;
        fighter->step = 0;
        return;
    }
}

/* Mode 6: update with the object in mode 10 */
void pl_mode06_update_obj_mode10(Fighter *fighter)
{
    if (--fighter->timer == 0) {
        snd_play_char_voice(fighter, VOICE_THROW_OBJECT);
        pl_near_obj_set_mode10(fighter);
    }
    if (pl_step_motion(fighter)) {
        fighter->held_kind = 0;
        pl_end_action_choose_state(fighter);
    }
}

/* Mode 6: update with the object in mode 12 */
void pl_mode06_update_obj_mode12(Fighter *fighter)
{
    if (--fighter->timer == 0) {
        pl_near_obj_set_mode12(fighter);
        snd_play_char_voice(fighter, VOICE_THROW_OBJECT);
    }
    if (pl_step_motion(fighter)) {
        fighter->held_kind = 0;
        pl_end_action_choose_state(fighter);
    }
}

/* Mode 6: update with the object in mode 11 */
void pl_mode06_update_obj_mode11(Fighter *fighter)
{
    switch (fighter->step2) {
    case 0:
        if (pl_step_motion(fighter)) {
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_KICK_OBJECT_BEHIND_END);
            fighter->effect_flag_b = 1;
            fighter->effect_flag_c = 1;
            fighter->timer = 6;
            fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 4.0816326f;
            fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 4.0816326f;
            fighter->vel.y = 0.0f;
            fighter->step2++;
        }
        break;
    case 1:
        if (--fighter->timer == 0) {
            pl_near_obj_set_mode11(fighter);
            snd_play_char_voice(fighter, VOICE_THROW_OBJECT);
        }
        pl_apply_velocity(fighter);
        if (pl_step_motion(fighter)) {
            pl_end_action_choose_state(fighter);
        }
        break;
    }
}

/* Mode 6: phase dispatcher. */
void pl_mode06_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_mode06_update_obj_mode10(fighter);
        break;
    case 1:
        pl_mode06_update_obj_mode12(fighter);
        break;
    case 2:
        pl_mode06_update_obj_mode11(fighter);
        break;
    }
}

/* Mode 7: gets ready on the pole. */
void pl_mode07_enter(Fighter *fighter)
{
    fighter->special_flag = PUSH_OFF;
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_POLE_JUMP_START);
    fighter->timer = 10;
    pl_snap_to_climb_obj_kind1(fighter, 0.099999994f);
}
