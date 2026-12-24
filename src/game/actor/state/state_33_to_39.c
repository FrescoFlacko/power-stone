/* @unit 0c096454-0c0975c8 -extra=a=400 -macsave=1 */
/* The states 33 to 39 and 26: character action, climbing, picking up, hanging, the start of a throw and the jump
   off a wall. The functions keep the numbers of the states. */
#define OWN_pl_snap_to_climb_obj_kind1
#define OWN_g_cam_yaw16
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    float x0, y0, z0;
    float x1, y1, z1;
} WallEnt;
#define ABS(x) ((x) < 0.0f ? -(x) : (x))
typedef struct {
    char p0[0x38];
    float speed;
    char p3c[0x4C - 0x3C];
} CharParam;
extern CharParam g_pl_char_param_tbl[][2];
extern int g_cam_yaw16;
extern signed char hit_find_wall_entry_by_kind(Fighter *p, int kind);
extern signed char hit_find_contact_obj_of_type(Fighter *p, int kind);
extern void hit_get_body_entry_and_shape(Fighter *p, void **out);
extern float hit_get_raw_cylinder_radius(void *a, Fighter *p);
extern signed char pl_is_airborne(Fighter *p);
extern signed char pl_can_enter_state39_hang(Fighter *p);
extern signed char pl_snap_to_climb_obj_kind1(Fighter *p, float k);
extern signed char pl_snap_to_climb_obj_kind2(Fighter *p, float k);
extern signed char pl_can_enter_state36_hang(Fighter *p);

/* State 33, phase 0: runs the character handler */
void pl_state33_phase0(Fighter *fighter)
{
    g_char_state31_update_tab[fighter->chara](fighter);
}

/* State 33, phase 1: ends the action */
void pl_state33_phase1(Fighter *fighter)
{
    pl_end_action_choose_state(fighter);
}

/* Character action: step dispatcher. */
void pl_state33_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_state33_phase0(fighter);
        break;
    case 1:
        pl_state33_phase1(fighter);
        break;
    }
}

/* Climb, phase 0: holds on. Left and right turn the fighter around the pole; an opponent on the same pole within
   150 units is in the way. */
void pl_state34_phase0(Fighter *fighter)
{
    int turn;
    int diff;

    if (pl_step_motion(fighter))
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CLIMB_HOLD);
    if (fighter->held & BTN_UP_DOWN) {
        fighter->move_dir = 99;
        fighter->step = 2;
    }
    if (fighter->held & BTN_LEFT)
        turn = ANGLE_5;
    else if (fighter->held & BTN_RIGHT)
        turn = -ANGLE_5;
    else
        turn = 0;
    if (fighter->opponent->state_id == PL_STATE_CLIMB) {
        if (ABS(fighter->pos.y - fighter->opponent->pos.y) <= 150.0f) {
            if (((Fighter *)fighter->near_obj)) {
                if (((Fighter *)fighter->opponent->near_obj)) {
                    if (((Fighter *)fighter->near_obj) ==
                        ((Fighter *)fighter->opponent->near_obj)) {
                        diff = (unsigned short)(fighter->rot.y + turn - fighter->opponent->rot.y);
                        if (diff & ANGLE_SIGN)
                            diff |= ANGLE_SIGN_EXT;
                        if (diff <= 14563 && diff >= -14563) {
                            turn = 0;
                            if (diff <= ANGLE_75 && diff >= -ANGLE_75) {
                                if (diff > 0)
                                    turn = ANGLE_5;
                                else
                                    turn = -ANGLE_5;
                            }
                        }
                    }
                }
            }
        }
    }
    fighter->rot.y = (unsigned short)(fighter->rot.y + turn);
}

/* Climb, phase 1: turns to the opponent. */
void pl_state34_phase1(Fighter *fighter)
{
    int diff;

    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CLIMB_HOLD);
        fighter->step = 0;
        return;
    }
    if (fighter->timer) {
        diff = (unsigned short)(pl_angle_to_opponent(fighter) - fighter->rot.y);
        if (diff & ANGLE_SIGN)
            diff |= ANGLE_SIGN_EXT;
        fighter->rot.y = (unsigned short)(fighter->rot.y + diff / fighter->timer--);
    }
}

/* State 34: climbs up or down a climbable object of kind 1 */
signed char pl_state34_climb_by_stick(Fighter *fighter)
{
    if (fighter->held & BTN_UP) {
        if (fighter->move_dir != 0) {
            if (fighter->state_id == PL_STATE_CLIMB)
                pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CLIMB_UP);
            fighter->move_dir = 0;
        }
        {
            signed char contact;

            if (contact = hit_find_interactable_contact(fighter, INTERACT_CLIMB)) {
                fighter->vel.y = hit_get_body_top_or_bottom(fighter->contacts[contact - 1], 0) >
                                         hit_get_body_top_or_bottom(fighter, 0)
                                     ? 5.0f
                                     : 0.0f;
            }
        }
    } else if (fighter->held & BTN_DOWN) {
        if (fighter->move_dir != 1) {
            if (fighter->state_id == PL_STATE_CLIMB)
                pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CLIMB_DOWN);
            fighter->move_dir = 1;
        }
        {
            signed char contact;

            if (contact = hit_find_interactable_contact(fighter, INTERACT_CLIMB)) {
                if (fighter->contacts[contact - 1]->pos.y < 300.0f) {
                    if (hit_get_body_top_or_bottom(fighter->contacts[contact - 1], 1) >=
                        fighter->pos.y + -11.709999f) {
                        fighter->pos.y = fighter->ground_height + -1.0f;
                        fighter->ground_contact = 1.0f;
                        fighter->vel.y = 0.0f;
                        return 1;
                    }
                }
                fighter->vel.y = -11.709999f;
            }
        }
    }
    return 0;
}

/* Climb, phase 2: moves up or down while the stick is held. */
void pl_state34_phase2(Fighter *fighter)
{
    if (fighter->held & BTN_UP_DOWN) {
        if (pl_state34_climb_by_stick(fighter)) {
            pl_change_state(fighter, PL_STATE_LAND, 0);
            return;
        }
    } else {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CLIMB_HOLD);
        fighter->step = 0;
        return;
    }
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
}

/* State 34: moves the fighter off the climbed object toward the stick */
void pl_state34_shift_off_object(Fighter *fighter)
{
    signed char contact;
    short obj_entry[2];
    short own_entry[2];
    float own_radius;
    float obj_radius;
    float gap;
    int yaw;
    int heading;

    contact = hit_find_contact_obj_of_type(fighter, 2);
    hit_get_body_entry_and_shape(fighter, (void **)own_entry);
    hit_get_body_entry_and_shape(fighter->contacts[contact - 1], (void **)obj_entry);
    own_radius = hit_get_raw_cylinder_radius(*(void **)own_entry, fighter);
    obj_radius = hit_get_raw_cylinder_radius(*(void **)obj_entry, fighter->contacts[contact - 1]);
    yaw = pl_stick_dir_angle(fighter) + g_cam_yaw16;
    gap = own_radius + obj_radius + 1.0f;
    heading = (unsigned short)yaw;
    if (pl_is_wall_along_z(fighter)) {
        if (heading < ANGLE_90 || heading > ANGLE_270)
            fighter->pos.z += gap;
        else
            fighter->pos.z -= gap;
    } else {
        if (heading < ANGLE_180)
            fighter->pos.x += gap;
        else
            fighter->pos.x -= gap;
    }
}

/* Climb: jump goes off toward the stick (or to the side), an attack button starts mode 7, left or right can change
   to a bar. Then the phase. */
void pl_state34_update(Fighter *fighter)
{
    if (pl_button_jump_pressed(fighter)) {
        if (fighter->held & BTN_DIRS) {
            fighter->target_yaw = pl_stick_dir_angle(fighter) + g_cam_yaw16;
        } else if (fighter->mirror) {
            fighter->target_yaw = fighter->rot.y + ANGLE_90;
        } else {
            fighter->target_yaw = fighter->rot.y + ANGLE_270;
        }
        fighter->target_yaw &= ANGLE_MASK;
        fighter->pos.x += math_cos_angle16(0x5000 - fighter->target_yaw) * 50.0f;
        fighter->pos.z += math_sin_angle16(HEADING_BASE - fighter->target_yaw) * 50.0f;
        pl_change_state(fighter, PL_STATE_JUMP, JUMP_NORMAL);
        return;
    }
    if (pl_try_start_basic_attack(fighter)) {
        pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_POLE_JUMP);
        return;
    }
    if ((fighter->pressed & BTN_LEFT_RIGHT) && pl_can_enter_state39_hang(fighter)) {
        pl_change_state(fighter, PL_STATE_HANG_BAR, 0);
        pl_state34_shift_off_object(fighter);
        return;
    }
    switch (fighter->step) {
    case 0:
        pl_state34_phase0(fighter);
        break;
    case 1:
        pl_state34_phase1(fighter);
        break;
    case 2:
        pl_state34_phase2(fighter);
        break;
    }
    if (fighter->state_id == PL_STATE_CLIMB && pl_snap_to_climb_obj_kind1(fighter, 15.0f)) {
        pl_change_state(fighter, PL_STATE_FALL, 0);
        return;
    }
}

/* Climb on a front, phase 0: holds on. */
void pl_state26_phase0(Fighter *fighter)
{
    if (pl_step_motion(fighter))
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CLIMB_FRONT_HOLD);
    if (fighter->held & BTN_UP_DOWN) {
        fighter->move_dir = 99;
        fighter->step = 2;
        fighter->count_c = 0;
    }
}

/* Climb on a front, phase 1: waits for the motion. */
void pl_state26_phase1(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CLIMB_FRONT_HOLD);
        fighter->step = 0;
    }
}

/* State 26: climbs up or down a climbable object of kind 2 */
signed char pl_state26_climb_by_stick(Fighter *fighter)
{
    if (fighter->held & BTN_UP) {
        if (fighter->move_dir != 0) {
            if (fighter->state_id == PL_STATE_CLIMB_FRONT)
                pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CLIMB_FRONT_UP);
            fighter->move_dir = 0;
        }
        {
            signed char contact;

            if (contact = hit_find_interactable_contact(fighter, INTERACT_CLIMB_FRONT)) {
                if (hit_get_body_top_or_bottom(fighter->contacts[contact - 1], 0) >
                    hit_get_body_top_or_bottom(fighter, 0)) {
                    fighter->vel.y = 5.0f;
                } else {
                    fighter->vel.y = 0.0f;
                    return 2;
                }
            }
        }
    } else if (fighter->held & BTN_DOWN) {
        if (fighter->move_dir != 1) {
            if (fighter->state_id == PL_STATE_CLIMB_FRONT)
                pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CLIMB_FRONT_DOWN);
            fighter->move_dir = 1;
        }
        {
            signed char contact;

            if (contact = hit_find_interactable_contact(fighter, INTERACT_CLIMB_FRONT)) {
                if (fighter->contacts[contact - 1]->pos.y < 300.0f) {
                    if (hit_get_body_top_or_bottom(fighter->contacts[contact - 1], 1) >=
                        fighter->pos.y + -5.0f) {
                        fighter->pos.y = fighter->ground_height + -1.0f;
                        fighter->ground_contact = 1.0f;
                        fighter->vel.y = 0.0f;
                        return 1;
                    }
                }
                fighter->vel.y = -5.0f;
            }
        }
    }
    return 0;
}

/* Climb on a front, phase 2: moves up or down; at the top it hops onto the edge. */
void pl_state26_phase2(Fighter *fighter)
{
    if (fighter->held & BTN_UP_DOWN) {
        switch (pl_state26_climb_by_stick(fighter)) {
        case 1:
            pl_change_state(fighter, PL_STATE_LAND, 0);
            return;
        case 2:
            fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
            pl_change_state(fighter, PL_STATE_JUMP, JUMP_OVER_TOP);
            return;
        }
    } else {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CLIMB_FRONT_HOLD);
        fighter->step = 0;
        return;
    }
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    if (fighter->count_c == 0) {
        snd_play_floor_footstep_se(fighter->slot, fighter->surface_type, 0);
        fighter->count_c = 24;
    }
    if (fighter->count_c == 12)
        snd_play_floor_footstep_se(fighter->slot, fighter->surface_type, 1);
    fighter->count_c--;
}

/* Climb on a front: jump, attack (mode 12), then the phase. */
void pl_state26_update(Fighter *fighter)
{
    if (pl_button_jump_pressed(fighter)) {
        if (fighter->held & BTN_DIRS) {
            fighter->target_yaw = pl_stick_dir_angle(fighter) + g_cam_yaw16;
        } else if (fighter->mirror) {
            fighter->target_yaw = fighter->rot.y + ANGLE_90;
        } else {
            fighter->target_yaw = fighter->rot.y + ANGLE_270;
        }
        fighter->target_yaw &= ANGLE_MASK;
        fighter->pos.x += math_cos_angle16(0x5000 - fighter->target_yaw) * 50.0f;
        fighter->pos.z += math_sin_angle16(HEADING_BASE - fighter->target_yaw) * 50.0f;
        pl_change_state(fighter, PL_STATE_JUMP, JUMP_NORMAL);
        return;
    }
    if (pl_try_start_basic_attack(fighter)) {
        pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_WALL_AIR);
        return;
    }
    switch (fighter->step) {
    case 0:
        pl_state26_phase0(fighter);
        break;
    case 1:
        pl_state26_phase1(fighter);
        break;
    case 2:
        pl_state26_phase2(fighter);
        break;
    }
    if (fighter->state_id == PL_STATE_CLIMB_FRONT && pl_snap_to_climb_obj_kind2(fighter, 15.0f)) {
        pl_change_state(fighter, PL_STATE_FALL, 0);
        return;
    }
}

/* Pick up, phase 0: ends with the motion. */
void pl_state35_phase0(Fighter *fighter)
{
    if (pl_step_motion(fighter))
        pl_end_action_choose_state(fighter);
}

/* State 35, phase 1: turns to the near object and picks it up */
void pl_state35_phase1(Fighter *fighter)
{
    Fighter *obj = (Fighter *)fighter->near_obj;
    int diff;

    if (obj) {
        diff = math_angle_between_points_xz(&fighter->pos, &obj->pos);
        diff = (unsigned short)(diff - fighter->rot.y);
        if (diff & ANGLE_SIGN)
            diff |= ANGLE_SIGN_EXT;
        fighter->rot.y = (unsigned short)(fighter->rot.y + diff / fighter->timer);
        if (--fighter->timer <= 0) {
            fighter->step = 0;
            if (obj_touched_by_slot((GameObject *)obj, fighter->slot)) {
                obj_set_mode_owner((GameObject *)obj, OBJ_MODE_HELD, fighter->slot);
                fighter->held_obj = (GameObject *)obj;
            }
            pl_set_item_carry_motion(fighter, 0);
        }
    } else {
        pl_end_action_choose_state(fighter);
    }
    pl_step_motion(fighter);
}

/* Pick up: phase dispatcher. */
void pl_state35_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_state35_phase0(fighter);
        break;
    case 1:
        pl_state35_phase1(fighter);
        break;
    }
}

/* Hang, phase 0: takes hold. */
void pl_state36_phase0(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HANG);
        fighter->step++;
    }
}

/* Hang, phase 1: hangs still until a direction is held. */
void pl_state36_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->held & BTN_DIRS) {
        fighter->rot.y = pl_stick_dir_angle(fighter) + g_cam_yaw16;
        fighter->rot.y &= ANGLE_MASK;
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HANG_MOVE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
    }
}

/* State 36, phase 2: moves while hanging */
void pl_state36_phase2(Fighter *fighter)
{
    int diff;

    if (!(fighter->held & BTN_DIRS)) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HANG);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step = 1;
        return;
    }
    diff = pl_stick_dir_angle(fighter) + g_cam_yaw16;
    diff -= fighter->rot.y;
    diff = (unsigned short)diff;
    if (diff & ANGLE_SIGN)
        diff |= ANGLE_SIGN_EXT;
    if (diff <= -ANGLE_10)
        fighter->rot.y -= ANGLE_10;
    else if (diff >= ANGLE_10)
        fighter->rot.y += ANGLE_10;
    else
        fighter->rot.y += diff / 2;
    fighter->rot.y &= ANGLE_MASK;
    pl_set_run_velocity(fighter);
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    switch (fighter->motion_frame) {
    case 19:
    case 39:
        snd_play_side_se(fighter->slot, SE_GRAB);
        break;
    }
}

/* Hang from an edge: jump lets go, two buttons start the dive, one button mode 8. On stage 1 it can only hop off. */
void pl_state36_update(Fighter *fighter)
{
    if (g_stage_id == 1) {
        if (fighter->state_prev != PL_STATE_HIT && pl_can_enter_state36_hang(fighter) != 1) {
            pl_change_state(fighter, PL_STATE_HANG_HOP, 0);
            return;
        }
    }
    if (pl_button_jump_pressed(fighter) || !pl_can_enter_state36_hang(fighter)) {
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
        pl_change_state(fighter, PL_STATE_JUMP, JUMP_FALL);
        fighter->pos.y -= 0.0099999998f;
        fighter->hang_y = 0.0f;
        return;
    }
    fighter->pos.y += 1.0f;
    if (fighter->step != 0 && pl_check_dual_button_input(fighter) != 0 &&
        fighter->shoulder_mode != 1 && pl_is_airborne(fighter) != 0) {
        pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_DIVE);
        return;
    }
    if (pl_try_start_move(fighter) != 0) {
        pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_EDGE);
        return;
    }
    switch (fighter->step) {
    case 0:
        pl_state36_phase0(fighter);
        break;
    case 1:
        pl_state36_phase1(fighter);
        break;
    case 2:
        pl_state36_phase2(fighter);
        break;
    }
}

/* Throw try: turns to the opponent; when the timer ends cmd_a = 1 lets the throw be tested. */
void pl_state37_update(Fighter *fighter)
{
    int diff;

    if (fighter->timer) {
        diff = (unsigned short)((*(short *)&fighter->aim_angle) - fighter->rot.y);
        if (diff & ANGLE_SIGN)
            diff |= ANGLE_SIGN_EXT;
        diff /= fighter->timer;
        fighter->rot.y = (unsigned short)(fighter->rot.y + diff);
    }
    if (--fighter->timer == 0)
        fighter->cmd_a = 1;
    if (pl_no_ground(fighter)) {
        pl_change_state(fighter, PL_STATE_FALL, 0);
        return;
    }
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
        return;
    }
    pl_apply_motion_translation(fighter);
}

/* Wall jump: jumps off after 8 frames, or attacks. */
void pl_state38_update(Fighter *fighter)
{
    if (--fighter->timer == 0) {
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        pl_change_state(fighter, PL_STATE_JUMP, JUMP_OFF_WALL);
    } else {
        if (!pl_try_start_basic_attack(fighter))
            return;
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_AIR);
    }
}

/* Hang from a bar, phase 0: takes hold. */
void pl_state39_phase0(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HANG);
        fighter->step++;
    }
}

/* Hang from a bar, phase 1: hangs still until a direction is held. */
void pl_state39_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->held & BTN_DIRS) {
        fighter->rot.y = pl_stick_dir_angle(fighter) + g_cam_yaw16;
        fighter->rot.y &= ANGLE_MASK;
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HANG_MOVE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
    }
}

/* Tests if the touched wall of kind 10 runs along the Z axis */
int pl_is_wall_along_z(Fighter *fighter)
{
    signed char contact = hit_find_wall_entry_by_kind(fighter, 10);
    WallEnt wall;

    wall = *((WallEnt **)fighter->wall_vol)[contact - 1];
    if (wall.x1 > wall.z1)
        return 0;
    return 1;
}

/* Hang from a bar, phase 2: moves along the bar, in whichever of its two directions is nearer to the stick. */
void pl_state39_phase2(Fighter *fighter)
{
    int yaw;
    int heading;
    signed char wall;
    WallEnt entry;

    if (!(fighter->held & BTN_DIRS)) {
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_HANG);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step = 1;
        return;
    }
    yaw = pl_stick_dir_angle(fighter) + g_cam_yaw16;
    heading = (unsigned short)yaw;
    if (pl_is_wall_along_z(fighter)) {
        if (heading < ANGLE_90 || heading > ANGLE_270)
            heading = 0;
        else
            heading = ANGLE_180;
    } else {
        if (heading < ANGLE_180)
            heading = ANGLE_90;
        else
            heading = ANGLE_270;
    }
    fighter->rot.y &= ANGLE_MASK;
    fighter->move_speed = g_pl_char_param_tbl[fighter->chara][fighter->power_form].speed;
    fighter->vel.x = math_cos_angle16(HEADING_BASE - heading) * fighter->move_speed;
    fighter->vel.z = math_sin_angle16(HEADING_BASE - heading) * fighter->move_speed;
    wall = hit_find_wall_entry_by_kind(fighter, 10);
    entry = *((WallEnt **)fighter->wall_vol)[wall - 1];
    if (entry.x1 > entry.z1)
        fighter->pos.z = entry.z0;
    else
        fighter->pos.x = entry.x0;
    fighter->pos.y = entry.y0 - entry.y1 - hit_get_body_height(fighter) + 1.0f;
    pl_step_motion(fighter);
    pl_apply_velocity(fighter);
    switch (fighter->motion_frame) {
    case 19:
    case 39:
        snd_play_side_se(fighter->slot, SE_GRAB);
        break;
    }
}

/* Hang from a bar: two buttons start the dive, one button mode 9, a pole in reach is climbed, jump lets go. Then
   the phase. */
void pl_state39_update(Fighter *fighter)
{
    signed char contact;

    if (fighter->step != 0 && pl_check_dual_button_input(fighter) != 0 &&
        pl_is_airborne(fighter) != 0) {
        pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_DIVE);
        return;
    }
    if (pl_try_start_move(fighter) != 0) {
        pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_BAR);
        return;
    }
    if (contact = hit_find_contact_obj_of_type(fighter, 2)) {
        fighter->near_obj = (GameObject *)(fighter->contacts[contact - 1]);
        pl_change_state(fighter, PL_STATE_CLIMB, 0);
        return;
    }
    if (pl_button_jump_pressed(fighter) || !pl_can_enter_state39_hang(fighter)) {
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->pos.y -= 1.0f;
        pl_change_state(fighter, PL_STATE_JUMP, JUMP_FALL);
        return;
    }
    fighter->pos.y += 1.0f;
    switch (fighter->step) {
    case 0:
        pl_state39_phase0(fighter);
        break;
    case 1:
        pl_state39_phase1(fighter);
        break;
    case 2:
        pl_state39_phase2(fighter);
        break;
    }
}
