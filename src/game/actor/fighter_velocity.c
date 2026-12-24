/* @unit 0c09db78-0c09f6a8 -extra=a=400 -macsave=1 */
/* Movement and input of a fighter: angles, stick direction, speeds from the character tables, tests for buttons
   and moves, and the start of the simple states idle to fall. Angles count 65536 for a full turn; 0 looks along
   +Z. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    float gravity, move_speed, f08, carry_speed;
    float jump_vel_y, jump_speed, jump_acc_y, air_speed;
    float f20, f24, launch_vel_y, launch_speed;
    float f30, f34, heading_jump_speed, f3c;
    float f40, f44, f48;
} FormParam;
typedef struct {
    FormParam forms[2];
} CharParam;
typedef struct {
    char kind;
    int buttons;
    int dirs;
    int fc;
} MoveCmd;
extern FormParam g_pl_char_param_tbl[][2];
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern signed char pl_get_held_item_class(Fighter *);
extern MoveCmd *g_move_cmd_list_tab[];
typedef struct {
    signed char a, b;
} MovePair;
extern MovePair *k_pl_combo_moves_by_char[];
extern void pl_change_state(Fighter *p, int state, int arg);
extern void pl_timer_disable(Fighter *p);
extern void pl_start_motion(Fighter *p, int group, int id);
extern void pl_reset_pose(Fighter *p);
extern void pl_spawn_hit_effect_with_se(Fighter *p);
extern signed char hit_find_floor_obj_type1(Fighter *p);
extern void snd_play_side_se(int side, int id);
extern void snd_play_char_voice(Fighter *p, int id);
extern void snd_play_jump_se(int side, int a);
extern void cam_set_shake_ramp(int a, int b);

/* Heading from a fighter to the opponent. */
int pl_angle_to_opponent(Fighter *fighter)
{
    register float dx;
    register float dz;
    int angle;

    dx = g_players[1].pos.x - g_players[0].pos.x;
    dz = g_players[1].pos.z - g_players[0].pos.z;
    if (fighter->slot == 1) {
        dx = -dx;
        dz = -dz;
    }
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        angle += ANGLE_180;
    }
    angle += ANGLE_90;
    return (unsigned short)angle;
}

/* Heading to the place where the opponent was in the last frame. */
int pl_angle_to_target_pos(Fighter *fighter)
{
    float dx;
    float dz;
    int angle;

    dx = fighter->opponent->prev_pos.x - fighter->pos.x;
    dz = fighter->opponent->prev_pos.z - fighter->pos.z;
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f) {
        angle += ANGLE_180;
    }
    angle += ANGLE_90;
    return (unsigned short)angle;
}

/* Heading from one point to another. */
int math_angle_between_points_xz(Vec3 *from, Vec3 *to)
{
    float dx;
    float dz;
    int angle;

    dx = to->x - from->x;
    dz = to->z - from->z;
    if (dx == 0.0f) {
        dx = 0.000001f;
    }
    angle = math_atan_angle16(-dz / dx) & ANGLE_MASK;
    if (dx < 0.0f) {
        angle += ANGLE_180;
    }
    angle += ANGLE_90;
    return (unsigned short)angle;
}

/* Turns toward the opponent by at most `step`. */
void pl_turn_to_opponent(Fighter *fighter, int step)
{
    int angle;
    int diff;

    angle = pl_angle_to_opponent(fighter);
    diff = fighter->rot.y;
    diff -= angle;
    diff &= ANGLE_MASK;
    if (diff & ANGLE_SIGN) {
        diff |= ANGLE_SIGN_EXT;
    }
    if (diff >= -step && diff <= step) {
        fighter->rot.y = angle;
        return;
    }
    if (diff > 0) {
        fighter->rot.y -= step;
    } else {
        fighter->rot.y += step;
    }
    fighter->rot.y &= ANGLE_MASK;
}

/* Turns to the opponent if it is within an angle, keeps the speed */
void pl_turn_to_opponent_within(Fighter *fighter, int range)
{
    int angle;
    int diff;
    float speed;

    diff = fighter->rot.y - (angle = pl_angle_to_opponent(fighter));
    diff &= ANGLE_MASK;
    if (diff & ANGLE_SIGN) {
        diff |= ANGLE_SIGN_EXT;
    }
    if (diff >= -range && diff <= range) {
        fighter->rot.y = pl_angle_to_opponent(fighter);
        if (fighter->move_class == MOVE_CLASS_RUN || fighter->move_class == MOVE_CLASS_AIR_2) {
            speed =
                math_signed_sqrt(fighter->vel.x * fighter->vel.x + fighter->vel.z * fighter->vel.z);
            fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * speed;
            fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * speed;
        }
    }
}

/* Turns a move toward the opponent and keeps the speed */
void pl_aim_move_at_opponent(Fighter *fighter)
{
    float speed;

    if (fighter->in_mid_range) {
        fighter->rot.y = pl_angle_to_opponent(fighter);
        if (fighter->move_class == MOVE_CLASS_RUN || fighter->move_class == MOVE_CLASS_AIR_2) {
            speed =
                math_signed_sqrt(fighter->vel.x * fighter->vel.x + fighter->vel.z * fighter->vel.z);
            fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * speed;
            fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * speed;
        }
    }
}

/* Angle of the stick on the screen; add the camera yaw for the world. */
int pl_stick_dir_angle(Fighter *fighter)
{
    int dirs;
    int angle;

    dirs = fighter->held & BTN_DIRS;
    if (dirs == BTN_UP) {
        angle = ANGLE_180;
    } else if (dirs == (BTN_UP | BTN_RIGHT)) {
        angle = ANGLE_135;
    } else if (dirs == BTN_RIGHT) {
        angle = ANGLE_90;
    } else if (dirs == (BTN_DOWN | BTN_RIGHT)) {
        angle = ANGLE_45;
    } else if (dirs == BTN_DOWN) {
        angle = 0;
    } else if (dirs == (BTN_DOWN | BTN_LEFT)) {
        angle = 0xE000;
    } else if (dirs == BTN_LEFT) {
        angle = ANGLE_270;
    } else {
        angle = 0xA000;
    }
    return angle;
}

/* Returns the stick direction as an index from 1 to 8 */
int pl_get_stick_dir_index(Fighter *fighter)
{
    int dirs;

    dirs = fighter->held & BTN_DIRS;
    if (dirs == BTN_UP) {
        return 1;
    } else if (dirs == (BTN_UP | BTN_RIGHT)) {
        return 2;
    } else if (dirs == BTN_RIGHT) {
        return 3;
    } else if (dirs == (BTN_DOWN | BTN_RIGHT)) {
        return 4;
    } else if (dirs == BTN_DOWN) {
        return 5;
    } else if (dirs == (BTN_DOWN | BTN_LEFT)) {
        return 6;
    } else if (dirs == BTN_LEFT) {
        return 7;
    } else {
        return 8;
    }
}

/* Where the stick points as seen from the fighter: 0 ahead, 1 and 2 to the sides, 3 behind, 4 not held. */
int pl_stick_zone(Fighter *fighter)
{
    int angle;
    int diff;

    if (!(fighter->held & BTN_DIRS)) {
        return 4;
    }
    angle = (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16);
    diff = (unsigned short)(angle - fighter->rot.y);
    if (diff & ANGLE_SIGN) {
        diff |= ANGLE_SIGN_EXT;
    }
    if (diff < ANGLE_45 && diff > -ANGLE_45) {
        return 0;
    } else if (diff < -ANGLE_45 && diff > -ANGLE_135) {
        return 1;
    } else if (diff > ANGLE_45 && diff < ANGLE_135) {
        return 2;
    }
    return 3;
}

/* Walking speed in a direction, slower backwards and with heavy things in the hands. */
void pl_set_velocity_from_move_table(Fighter *fighter, int angle_in)
{
    fighter->acc.x = fighter->acc.z = 0.0f;
    switch (pl_get_held_item_class(fighter)) {
    case ITEM_CLASS_NONE:
    default:
        if (fighter->move_dir != 3) {
            fighter->vel.x =
                math_cos_angle16(HEADING_BASE - angle_in) *
                g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)]
                    .move_speed;
            fighter->vel.z =
                math_sin_angle16(HEADING_BASE - angle_in) *
                g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)]
                    .move_speed;
        } else {
            fighter->vel.x =
                math_cos_angle16(HEADING_BASE - angle_in) *
                g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].f08;
            fighter->vel.z =
                math_sin_angle16(HEADING_BASE - angle_in) *
                g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].f08;
        }
        break;
    case ITEM_CLASS_CARRY:
    case ITEM_CLASS_RECOIL_GUN:
    case ITEM_CLASS_STREAM_GUN:
    case ITEM_CLASS_AUTO_GUN:
    case ITEM_CLASS_BURST_GUN_B:
        fighter->vel.x =
            math_cos_angle16(HEADING_BASE - angle_in) *
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].carry_speed;
        fighter->vel.z =
            math_sin_angle16(HEADING_BASE - angle_in) *
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].carry_speed;
        break;
    }
}

/* Loads the gravity of the character and form. */
void pl_load_gravity(Fighter *fighter)
{
    fighter->gravity =
        g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].gravity;
}

/* Speed of a jump toward the stick; within 30 degrees of the opponent straight at him. Without the stick it goes
   straight up. */
void pl_set_velocity_toward_target(Fighter *fighter)
{
    int angle;
    int diff;

    angle = (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16);
    diff = angle - pl_angle_to_opponent(fighter);
    diff &= ANGLE_MASK;
    if (diff & ANGLE_SIGN) {
        diff |= ANGLE_SIGN_EXT;
    }
    if (diff >= -ANGLE_30 && diff <= ANGLE_30) {
        angle = pl_angle_to_opponent(fighter);
    }
    if (fighter->jump_stick_zone == 4) {
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y =
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].jump_vel_y;
        fighter->acc.y =
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].jump_acc_y;
    } else {
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y =
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].jump_vel_y;
        fighter->acc.y =
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].jump_acc_y;
        fighter->vel.x =
            math_cos_angle16(HEADING_BASE - angle) *
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].jump_speed;
        fighter->vel.z =
            math_sin_angle16(HEADING_BASE - angle) *
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].jump_speed;
    }
}

/* Speed of a jump out of a run, along the heading. */
void pl_set_velocity_from_heading(Fighter *fighter)
{
    if (fighter->jump_stick_zone == 4) {
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y =
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].jump_vel_y;
        fighter->acc.y =
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].jump_acc_y;
    } else {
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y =
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].jump_vel_y;
        fighter->acc.y =
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].jump_acc_y;
        fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) *
                         g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)]
                             .heading_jump_speed;
        fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) *
                         g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)]
                             .heading_jump_speed;
    }
}

/* Speed of a jump off a wall. */
void pl_launch_jump(Fighter *fighter)
{
    fighter->acc.x = fighter->acc.z = 0.0f;
    fighter->vel.y =
        g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].launch_vel_y;
    fighter->acc.y =
        g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].jump_acc_y;
    fighter->vel.x =
        math_cos_angle16(HEADING_BASE - fighter->rot.y) *
        g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].launch_speed;
    fighter->vel.z =
        math_sin_angle16(HEADING_BASE - fighter->rot.y) *
        g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].launch_speed;
}

/* Tests whether a fighter is more than 150 units above the ground and the opponent is not in the air: the
   condition for the dive. */
char pl_is_airborne(Fighter *fighter)
{
    if (fighter->ground_height + 150.0f > fighter->pos.y ||
        fighter->opponent->ground_mode == GROUND_AIR) {
        return 0;
    }
    return 1;
}

/* Tests for both attack buttons. */
int pl_both_attack_buttons_pressed(Fighter *fighter)
{
    if (((fighter->pressed | fighter->buttons_buffered) & BTN_XY) == BTN_XY) {
        return 1;
    }
    return 0;
}

/* Searches the move command list for the pressed buttons and direction */
char pl_find_move_input(Fighter *fighter, char *idx, char *flag)
{
    int bits;
    int held;
    char i;
    MoveCmd *tab;

    if (fighter->ground_mode == GROUND_STAND || fighter->ground_mode == GROUND_RISE) {
        int cur = fighter->pressed;
        if ((cur | fighter->buttons_buffered | fighter->buttons_buffered_prev) & BTN_XY) {
            bits = fighter->pressed & BTN_XY;
            if (bits == 0) {
                bits = fighter->buttons_buffered & BTN_XY;
                if (bits == 0) {
                    bits = fighter->buttons_buffered_prev & BTN_XY;
                }
            }
            bits |=
                (fighter->pressed | fighter->buttons_buffered | fighter->buttons_buffered_prev) &
                BTN_DIRS;
            if ((bits & BTN_LEFT_RIGHT) && fighter->mirror == 1) {
                bits ^= BTN_LEFT_RIGHT;
            }
            tab = g_move_cmd_list_tab[fighter->chara];
            for (*idx = 0; tab[*idx].kind != MOVE_CMD_END; (*idx)++) {
                if (!tab[*idx].kind && tab[*idx].dirs) {
                    if ((tab[*idx].buttons & bits & BTN_XY) &&
                        (tab[*idx].dirs & bits & tab[*idx].dirs & BTN_DIRS)) {
                        *flag = 1;
                        break;
                    }
                }
            }
        }
        if ((held = fighter->pressed & BTN_XY) != 0) {
            if (*flag == 0) {
                tab = g_move_cmd_list_tab[fighter->chara];
                for (i = 0; tab[i].kind != MOVE_CMD_END; i++) {
                    if (!tab[i].kind) {
                        if (!tab[i].dirs) {
                            if (tab[i].buttons & held & BTN_XY) {
                                *idx = i;
                                if (held & BTN_X) {
                                    fighter->attack_button = ATTACK_BUTTON_X;
                                } else {
                                    fighter->attack_button = ATTACK_BUTTON_Y;
                                }
                                return 1;
                            }
                        }
                    }
                }
            } else {
                if (held & BTN_X) {
                    fighter->attack_button = ATTACK_BUTTON_X;
                } else {
                    fighter->attack_button = ATTACK_BUTTON_Y;
                }
                return 1;
            }
        }
    } else {
        if (fighter->pressed & BTN_XY) {
            if (fighter->pressed & BTN_X) {
                fighter->attack_button = ATTACK_BUTTON_X;
            } else {
                fighter->attack_button = ATTACK_BUTTON_Y;
            }
            return 1;
        }
    }
    return 0;
}

/* Searches the move list for a command with a direction. Unlike pl_find_move_input it also takes the buttons
   pressed during the hit stop. */
char pl_find_move_input_any(Fighter *fighter)
{
    int bits;
    char i;
    MoveCmd *tab;

    bits = fighter->pressed;
    if ((bits | fighter->buttons_buffered | fighter->buttons_buffered_prev) & BTN_XY) {
        bits = fighter->pressed & BTN_XY;
        if (bits == 0) {
            bits = fighter->buttons_buffered & BTN_XY;
            if (bits == 0) {
                bits = fighter->buttons_buffered_prev & BTN_XY;
            }
            i++;
        }
        bits |= fighter->held & BTN_DIRS;
        if ((bits & BTN_LEFT_RIGHT) && fighter->mirror == 1) {
            bits ^= BTN_LEFT_RIGHT;
        }
        tab = g_move_cmd_list_tab[fighter->chara];
        i = 0;
        while (tab[i].kind != MOVE_CMD_END) {
            if (!tab[i].kind && tab[i].dirs) {
                if (tab[i].buttons == (bits & BTN_XY) &&
                    (tab[i].dirs & bits & tab[i].dirs & BTN_DIRS)) {
                    if (bits & BTN_X) {
                        fighter->attack_button = ATTACK_BUTTON_X;
                    } else {
                        fighter->attack_button = ATTACK_BUTTON_Y;
                    }
                    return i + 1;
                }
            }
            i++;
        }
    }
    return 0;
}

/* Finds the move for the buttons and stores it. */
char pl_try_start_move(Fighter *fighter)
{
    char flag, idx;

    idx = flag = 0;
    if (pl_get_held_item_class(fighter) != ITEM_CLASS_GUARD &&
        pl_find_move_input(fighter, &idx, &flag)) {
        fighter->move_slot = idx;
        fighter->combo_used = flag;
        return 1;
    }
    return 0;
}

/* Tests for one attack button in the air; allowed once per jump. */
char pl_try_start_basic_attack(Fighter *fighter)
{
    if (pl_get_held_item_class(fighter) == ITEM_CLASS_GUARD) {
        return 0;
    }
    if (!fighter->air_attack_count) {
        if (fighter->pressed & BTN_XY) {
            if (fighter->pressed & BTN_X) {
                fighter->attack_button = ATTACK_BUTTON_X;
            } else {
                fighter->attack_button = ATTACK_BUTTON_Y;
            }
            return 1;
        }
    }
    return 0;
}

/* Tests for the jump button. */
char pl_button_jump_pressed(Fighter *fighter)
{
    if (fighter->pressed & BTN_A) {
        return 1;
    }
    return 0;
}

/* Tests whether the ground is touched, and if so stands on it. */
char pl_landed(Fighter *fighter, float unused)
{
    if (fighter->ground_contact > 0.0f) {
        fighter->ground_mode = GROUND_STAND;
        return 1;
    }
    return 0;
}

/* Tests whether there is no ground below the feet. */
char pl_no_ground(Fighter *fighter)
{
    if (fighter->ground_contact <= 0.0f) {
        return 1;
    }
    return 0;
}

/* Tests if the stick input means walking instead of running */
char pl_should_walk(Fighter *fighter)
{
    signed char item;
    int diff;

    item = pl_get_held_item_class(fighter);
    if (fighter->stick_tilt > 15 && fighter->stick_tilt < 40) {
        return 1;
    } else {
        if (item == ITEM_CLASS_NONE || item == ITEM_CLASS_SWING_A || item == ITEM_CLASS_SWING_B ||
            item == ITEM_CLASS_SWING_C || item == ITEM_CLASS_GROUND_STRIKE ||
            item == ITEM_CLASS_GUARD || item == ITEM_CLASS_STRETCH) {
            if (!fighter->in_near_range) {
                return 0;
            }
            if (fighter->held & BTN_DIRS) {
                diff = (pl_angle_to_opponent(fighter) - g_cam_yaw16 - pl_stick_dir_angle(fighter)) &
                       ANGLE_MASK;
                if (diff & ANGLE_SIGN) {
                    diff |= ANGLE_SIGN_EXT;
                }
                if (diff > -ANGLE_135 && diff < ANGLE_135) {
                    return 1;
                }
                return 0;
            }
        }
    }
    return 1;
}

/* Tests if a free-handed fighter can start an item action */
char pl_has_item_action(Fighter *fighter)
{
    if (pl_get_held_item_class(fighter)) {
        return 0;
    }
    if (fighter->evade_cmd) {
        return 1;
    }
    return 0;
}

/* Unused copy of pl_has_item_action */
char pl_has_item_action_copy(Fighter *fighter)
{
    if (pl_get_held_item_class(fighter)) {
        return 0;
    }
    if (fighter->evade_cmd) {
        return 1;
    }
    return 0;
}

/* Tests the input that evades or counters a close attack */
char pl_check_evade_input(Fighter *fighter)
{
    int diff;

    if (pl_get_held_item_class(fighter)) {
        return 0;
    }
    if (0U) { /* no effect: steers SHC's registers */
        fighter++;
    }
    if (fighter->in_far_range == 0) {
        return 0;
    }
    if ((((float *)fighter)[9] - ((Fighter *)((int *)fighter)[7])->pos.y < 0.0f
             ? -(fighter->pos.y - fighter->opponent->pos.y)
             : fighter->pos.y - fighter->opponent->pos.y) > 100.0f) {
        return 0;
    }
    if (fighter->opponent->ground_mode) {
        return 0;
    }
    if ((PL_STATE_ATTACK == fighter->opponent->state_id && fighter->opponent->state_ticks <= 15 &&
         fighter->opponent->record_id) ||
        (fighter->opponent->state_id == PL_STATE_SPECIAL && fighter->opponent->state_ticks <= 15 &&
         fighter->opponent->record_id)) {
        if (fighter->pressed & BTN_A) {
            fighter->combo_flag = 1;
            fighter->evade_cmd = 12;
            return 1;
        }
        if (fighter->pressed & BTN_DIRS) {
            fighter->combo_flag = 1;
            diff = (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16);
            diff = (unsigned short)(diff - pl_angle_to_opponent(fighter));
            if (diff & ANGLE_SIGN) {
                diff |= ANGLE_SIGN_EXT;
            }
            if (fighter->opponent->state_id != PL_STATE_SPECIAL && -ANGLE_20 <= diff &&
                diff <= ANGLE_20) {
                fighter->evade_cmd = 9;
            } else if (0 < diff && diff <= 18204) {
                fighter->evade_cmd = 10;
                if (0U) { /* no effect: steers SHC's registers */
                    diff = 0;
                }
            } else if (diff < 0 && diff >= -18204) {
                fighter->evade_cmd = 11;
                if (0U) { /* no effect: steers SHC's registers */
                    diff = 0;
                }
            } else {
                fighter->evade_cmd = pl_get_stick_dir_index(fighter);
            }
            return 1;
        }
    }
    return 0;
}

/* Starts the counter against a close attack. */
void pl_start_state28_item(Fighter *fighter)
{
    fighter->throw_kind = THROW_KIND_COUNTER;
    pl_change_state(fighter, PL_STATE_THROW, 0);
    fighter->opponent->step = 3;
}

/* Does what an evade command asked for: the counter (9), a jump away (12) or a sidestep. */
void pl_start_item_action(Fighter *fighter)
{
    switch (fighter->evade_cmd) {
    case 9:
        pl_start_state28_item(fighter);
        break;
    case 12:
        pl_change_state(fighter, PL_STATE_JUMP, JUMP_EVADE);
        break;
    default:
        pl_change_state(fighter, PL_STATE_SIDESTEP, fighter->evade_cmd);
        break;
    }
}

/* Tests for left or right. */
int pl_holds_left_or_right(Fighter *fighter)
{
    if (fighter->held & BTN_LEFT_RIGHT) {
        return -1;
    }
    return 0;
}

/* Tests for the direction toward the opponent. */
int pl_holds_forward(Fighter *fighter)
{
    if (!fighter->mirror) {
        if (fighter->held & BTN_RIGHT) {
            return 1;
        }
    } else {
        if (fighter->held & BTN_LEFT) {
            return 1;
        }
    }
    return 0;
}

/* Tests for the direction away from the opponent. */
int pl_holds_back(Fighter *fighter)
{
    if (!fighter->mirror) {
        if (fighter->held & BTN_LEFT) {
            return 1;
        }
    } else {
        if (fighter->held & BTN_RIGHT) {
            return 1;
        }
    }
    return 0;
}

/* Tests the buttons of one move command without direction */
char pl_match_neutral_move_input(Fighter *fighter, signed char i)
{
    MoveCmd *cmd;
    int bits;

    bits = (fighter->pressed | fighter->buttons_buffered | (fighter->held & BTN_DIRS)) &
           (BTN_XY | BTN_DIRS);
    cmd = &g_move_cmd_list_tab[fighter->chara][i];
    if (cmd->kind != MOVE_CMD_END) {
        if (!cmd->dirs) {
            if (0U) { /* no effect: steers SHC's registers */
                i = 0;
            }
            if (cmd->buttons & bits & BTN_XY) {
                if (bits & BTN_X) {
                    fighter->attack_button = ATTACK_BUTTON_X;
                } else {
                    fighter->attack_button = ATTACK_BUTTON_Y;
                }
                return 1;
            }
        }
    }
    return 0;
}

/* Tests once per attack for any move input */
char pl_check_any_combo_input(Fighter *fighter)
{
    char found;

    if (!fighter->combo_used) {
        if ((found = pl_find_move_input_any((Fighter *)fighter)) != 0) {
            fighter->combo_used = 1;
            return found;
        }
    }
    return 0;
}

/* Tests the two follow-up moves of the current move */
char pl_check_next_combo_move(Fighter *fighter)
{
    MovePair *pair;

    pair = &k_pl_combo_moves_by_char[fighter->chara][fighter->move_slot];
    if (pair->a != 98) {
        if (pl_match_neutral_move_input(fighter, pair->a)) {
            return pair->a + 1;
        }
    }
    if (pair->b != 98) {
        if (pl_match_neutral_move_input(fighter, pair->b)) {
            return pair->b + 1;
        }
    }
    return 0;
}

/* Starts the idle motion for the item in the hands. */
void pl_start_idle_motion(Fighter *fighter)
{
    switch (pl_get_held_item_class(fighter)) {
    case ITEM_CLASS_NONE:
    case ITEM_CLASS_PICKUP_A:
    case ITEM_CLASS_PICKUP_B:
    case ITEM_CLASS_PICKUP_C:
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_IDLE);
        break;
    case ITEM_CLASS_GUARD:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_IDLE);
        break;
    case ITEM_CLASS_CARRY:
    case ITEM_CLASS_BIG_BOMB:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CARRY_IDLE);
        break;
    case ITEM_CLASS_RECOIL_GUN:
    case ITEM_CLASS_STREAM_GUN:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUN_IDLE);
        break;
    case ITEM_CLASS_AUTO_GUN:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_AUTO_IDLE);
        break;
    case ITEM_CLASS_BURST_GUN_A:
    case ITEM_CLASS_BURST_GUN_B:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BURST_IDLE);
        break;
    case ITEM_CLASS_SWING_A:
    case ITEM_CLASS_SWING_B:
    case ITEM_CLASS_SWING_C:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_SWING_IDLE);
        break;
    case ITEM_CLASS_STRETCH:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRETCH_IDLE);
        break;
    case ITEM_CLASS_GROUND_STRIKE:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRIKE_IDLE);
        break;
    case ITEM_CLASS_BOMB_A:
    case ITEM_CLASS_BOMB_B:
    case ITEM_CLASS_BOTTLE:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BOMB_IDLE);
        break;
    }
}

/* Start of the state idle; `moving` keeps the lower pose after getting up. */
void pl_state_idle_init(Fighter *fighter, char moving)
{
    fighter->state_id = PL_STATE_IDLE;
    pl_timer_disable(fighter);
    fighter->vel.x = fighter->vel.z = fighter->vel.y = 0.0f;
    fighter->acc.x = fighter->acc.z = fighter->acc.y = 0.0f;
    if (moving) {
        fighter->ground_mode = GROUND_RISE;
        pl_start_motion(fighter, MOT_BANK_BASIC, 1);
    } else {
        if (0U) { /* no effect: steers SHC's registers */
            fighter++;
        }
        fighter->ground_mode = GROUND_STAND;
        pl_start_idle_motion(fighter);
    }
}

/* Picks the walk motion by the direction of the stick relative to the body: forward, left, right or back, with a
   set of motions for each kind of held item. Starts it only when the direction changes. */
void pl_update_walk_motion(Fighter *fighter)
{
    int angle;
    int diff;
    int zone;

    angle = (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16);
    diff = (unsigned short)(angle - fighter->rot.y);
    if (diff & ANGLE_SIGN) {
        diff |= ANGLE_SIGN_EXT;
    }
    if (diff < ANGLE_45 && diff > -ANGLE_45) {
        zone = 0;
    } else if (diff < -ANGLE_45 && diff > -ANGLE_135) {
        zone = 1;
    } else if (diff > ANGLE_45 && diff < ANGLE_135) {
        zone = 2;
    } else {
        zone = 3;
    }
    if (fighter->move_dir != (signed char)zone || fighter->held_kind == 8) {
        fighter->move_dir = zone;
        switch (pl_get_held_item_class(fighter)) {
        case ITEM_CLASS_NONE:
        case ITEM_CLASS_PICKUP_A:
        case ITEM_CLASS_PICKUP_B:
        case ITEM_CLASS_PICKUP_C:
            switch (fighter->move_dir) {
            case 0:
                pl_start_motion(fighter, MOT_BANK_BASIC, MOT_WALK_AHEAD);
                break;
            case 1:
                pl_start_motion(fighter, MOT_BANK_BASIC, MOT_WALK_SIDE_B);
                break;
            case 2:
                pl_start_motion(fighter, MOT_BANK_BASIC, MOT_WALK_SIDE_A);
                break;
            default:
                pl_start_motion(fighter, MOT_BANK_BASIC, MOT_WALK_BACK);
                break;
            }
            break;
        case ITEM_CLASS_GUARD:
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_WALK);
            break;
        case ITEM_CLASS_CARRY:
        case ITEM_CLASS_BIG_BOMB:
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CARRY_WALK);
            break;
        case ITEM_CLASS_RECOIL_GUN:
        case ITEM_CLASS_STREAM_GUN:
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUN_WALK);
            break;
        case ITEM_CLASS_AUTO_GUN:
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_AUTO_WALK);
            break;
        case ITEM_CLASS_BURST_GUN_A:
        case ITEM_CLASS_BURST_GUN_B:
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BURST_WALK);
            break;
        case ITEM_CLASS_SWING_A:
        case ITEM_CLASS_SWING_B:
        case ITEM_CLASS_SWING_C:
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_SWING_WALK);
            break;
        case ITEM_CLASS_STRETCH:
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRETCH_WALK);
            break;
        case ITEM_CLASS_GROUND_STRIKE:
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRIKE_WALK);
            break;
        case ITEM_CLASS_BOMB_A:
        case ITEM_CLASS_BOMB_B:
        case ITEM_CLASS_BOTTLE:
            pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BOMB_WALK);
            break;
        }
        fighter->motion_dirty_a = 0;
        fighter->motion_dirty_b = 8;
    }
}

/* Start of the state walk. */
void pl_state_walk_init(Fighter *fighter)
{
    fighter->state_id = PL_STATE_WALK;
    fighter->ground_mode = GROUND_STAND;
    pl_timer_disable(fighter);
    if (pl_get_held_item_class(fighter)) {
        fighter->timer = 10;
    } else {
        fighter->timer = 7;
    }
    fighter->count_a = 0;
    fighter->count_c = 15;
    fighter->vel.y = fighter->acc.y = 0.0f;
    fighter->step_up_timer = 4;
    fighter->move_dir = 99;
    pl_update_walk_motion(fighter);
    fighter->target_yaw = (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16);
    pl_set_velocity_from_move_table(fighter, fighter->target_yaw);
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* Start of the state jump start: crouches, with the motion for the held item. */
void pl_state04_init(Fighter *fighter)
{
    fighter->state_id = PL_STATE_JUMP_START;
    fighter->ground_mode = GROUND_STAND;
    pl_timer_disable(fighter);
    fighter->jump_kind = JUMP_NORMAL;
    fighter->timer = 0;
    fighter->count_b = 6;
    fighter->air_attack_count = 0;
    fighter->vel.x = fighter->vel.z = fighter->vel.y = fighter->acc.x = fighter->acc.z =
        fighter->acc.y = 0.0f;
    switch (pl_get_held_item_class(fighter)) {
    case ITEM_CLASS_NONE:
    case ITEM_CLASS_PICKUP_A:
    case ITEM_CLASS_PICKUP_B:
    case ITEM_CLASS_PICKUP_C:
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_JUMP_START);
        break;
    case ITEM_CLASS_GUARD:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_JUMP_START);
        break;
    case ITEM_CLASS_BOMB_A:
    case ITEM_CLASS_BOMB_B:
    case ITEM_CLASS_BOTTLE:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BOMB_JUMP_START);
        break;
    case ITEM_CLASS_CARRY:
    case ITEM_CLASS_BIG_BOMB:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CARRY_JUMP_START);
        break;
    case ITEM_CLASS_RECOIL_GUN:
    case ITEM_CLASS_STREAM_GUN:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUN_JUMP_START);
        break;
    case ITEM_CLASS_AUTO_GUN:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_AUTO_JUMP_START);
        break;
    case ITEM_CLASS_BURST_GUN_A:
    case ITEM_CLASS_BURST_GUN_B:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BURST_JUMP_START);
        break;
    case ITEM_CLASS_SWING_A:
    case ITEM_CLASS_SWING_B:
    case ITEM_CLASS_SWING_C:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_SWING_JUMP_START);
        break;
    case ITEM_CLASS_STRETCH:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRETCH_JUMP_START);
        break;
    case ITEM_CLASS_GROUND_STRIKE:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRIKE_JUMP_START);
        break;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* Starts the fall motion for the held item. */
void pl_start_fall_motion(Fighter *fighter)
{
    switch (pl_get_held_item_class(fighter)) {
    case ITEM_CLASS_NONE:
    case ITEM_CLASS_PICKUP_A:
    case ITEM_CLASS_PICKUP_B:
    case ITEM_CLASS_PICKUP_C:
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_FALL);
        break;
    case ITEM_CLASS_GUARD:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_FALL);
        break;
    case ITEM_CLASS_BOMB_A:
    case ITEM_CLASS_BOMB_B:
    case ITEM_CLASS_BOTTLE:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BOMB_FALL);
        break;
    case ITEM_CLASS_CARRY:
    case ITEM_CLASS_BIG_BOMB:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CARRY_FALL);
        break;
    case ITEM_CLASS_RECOIL_GUN:
    case ITEM_CLASS_STREAM_GUN:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUN_FALL);
        break;
    case ITEM_CLASS_AUTO_GUN:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_AUTO_FALL);
        break;
    case ITEM_CLASS_BURST_GUN_A:
    case ITEM_CLASS_BURST_GUN_B:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BURST_FALL);
        break;
    case ITEM_CLASS_SWING_A:
    case ITEM_CLASS_SWING_B:
    case ITEM_CLASS_SWING_C:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_SWING_FALL);
        break;
    case ITEM_CLASS_STRETCH:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRETCH_FALL);
        break;
    case ITEM_CLASS_GROUND_STRIKE:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRIKE_FALL);
        break;
    }
}

/* Start of the state jump. `sub` says what kind of jump it is: 0 normal, 1 the second jump in the air, 2 out of a
   run, 3 off a wall, 4 the evade with a few frames that cannot be hit, 5 over the top of a front that was climbed,
   6 a plain fall. A held item allows only 0 and 6. */
void pl_state05_init(Fighter *fighter, char sub)
{
    fighter->state_id = PL_STATE_JUMP;
    fighter->ground_mode = GROUND_AIR;
    pl_timer_disable(fighter);
    fighter->timer = 0;
    fighter->count_c = 0;
    fighter->jump_kind = sub;
    if (!fighter->held_kind && fighter->jump_kind != JUMP_OVER_TOP) {
        fighter->rot.y = pl_angle_to_opponent(fighter);
    }
    fighter->jump_stick_zone = pl_stick_zone(fighter);
    if (fighter->jump_kind >= 6) {
        if (!(fighter->acc.y < 0.0f)) {
            fighter->acc.y = fighter->gravity;
        }
        pl_start_fall_motion(fighter);
        fighter->count_b = 0;
        return;
    }
    if (pl_get_held_item_class(fighter)) {
        fighter->jump_kind = JUMP_NORMAL;
    }
    fighter->jump_start_y = fighter->pos.y;
    switch (fighter->jump_kind) {
    case JUMP_EVADE:
        fighter->hit_on[1] = 10;
        snd_play_side_se(fighter->slot, SE_HIGH_JUMP);
        snd_play_char_voice(fighter, VOICE_EVADE_JUMP);
    case JUMP_NORMAL:
    default:
        pl_start_fall_motion(fighter);
        pl_set_velocity_toward_target(fighter);
        fighter->air_jump_count = 0;
        fighter->f721a = 0;
        break;
    case JUMP_SECOND:
        switch (fighter->jump_stick_zone) {
        case 0:
        case 1:
        case 2:
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_JUMP_AHEAD);
            break;
        case 3:
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_JUMP_BACK);
            break;
        case 4:
            pl_start_motion(fighter, MOT_BANK_BASIC, MOT_JUMP_UP);
            break;
        }
        pl_set_velocity_toward_target(fighter);
        fighter->air_jump_count = 0;
        fighter->f721a = 0;
        fighter->count_b = 0;
        break;
    case JUMP_FROM_RUN:
        if (1U) { /* no effect: steers SHC's registers */
        } else {
            return;
        }
        fighter->rot.y = (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16);
        fighter->air_attack_count = 0;
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_JUMP_UP);
        pl_set_velocity_from_heading(fighter);
        fighter->air_jump_count = 0;
        fighter->f721a = 0;
        fighter->count_b = 0;
        break;
    case JUMP_OFF_WALL:
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_JUMP_AHEAD);
        pl_launch_jump(fighter);
        fighter->count_b = 0;
        snd_play_jump_se(fighter->slot, 1);
        return;
    case JUMP_OVER_TOP:
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_FALL);
        fighter->acc.x = fighter->acc.z = 0.0f;
        fighter->vel.y = 25.0f;
        fighter->acc.y = -1.0999999f;
        fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 2.1999998f;
        fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 2.1999998f;
        break;
    }
    snd_play_jump_se(fighter->slot, 0);
    if (1U) { /* no effect: steers SHC's registers */
    } else {
        return;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
}

/* Moves a jumping fighter by the stick */
void pl_apply_air_control(Fighter *fighter)
{
    int angle;

    if (!(fighter->held & BTN_DIRS)) {
        return;
    }
    angle = (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16);
    switch (fighter->jump_kind) {
    case JUMP_NORMAL:
    case JUMP_SECOND:
    case JUMP_EVADE:
    case JUMP_FALL:
    default:
        fighter->pos.x +=
            math_cos_angle16(HEADING_BASE - angle) *
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].air_speed;
        fighter->pos.z +=
            math_sin_angle16(HEADING_BASE - angle) *
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].air_speed;
        break;
    case JUMP_OFF_WALL:
        fighter->pos.x +=
            math_cos_angle16(HEADING_BASE - angle) *
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].f30;
        fighter->pos.z +=
            math_sin_angle16(HEADING_BASE - angle) *
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].f30;
        break;
    case JUMP_FROM_RUN:
        fighter->pos.x +=
            math_cos_angle16(HEADING_BASE - angle) *
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].f34;
        fighter->pos.z +=
            math_sin_angle16(HEADING_BASE - angle) *
            g_pl_char_param_tbl[fighter->chara][((unsigned char)fighter->power_form)].f34;
        break;
    case JUMP_OVER_TOP:
        break;
    }
}

/* Start of the state land: 4 frames, with the motion for the held item. On top of an object the fighter is moved
   10 units off its middle. Gunrock shakes the camera. */
void pl_state06_init(Fighter *fighter)
{
    signed char contact;
    int angle;

    fighter->state_id = PL_STATE_LAND;
    fighter->ground_mode = GROUND_STAND;
    pl_timer_disable(fighter);
    pl_reset_pose(fighter);
    fighter->effect_flag_a = 0;
    fighter->effect_flag_b = 0;
    fighter->effect_flag_c = 0;
    fighter->vel.x = fighter->vel.z = 0.0f;
    fighter->timer = 4;
    fighter->air_attack_count = 0;
    if (fighter->pos.y != fighter->jump_start_y &&
        (contact = hit_find_floor_obj_type1(fighter)) != 0) {
        angle = math_angle_between_points_xz(&fighter->pos, &fighter->contacts[contact - 1]->pos);
        fighter->pos.x += math_cos_angle16(HEADING_BASE - angle) * 10.0f;
        fighter->pos.z += math_sin_angle16(HEADING_BASE - angle) * 10.0f;
    }
    switch (pl_get_held_item_class(fighter)) {
    case ITEM_CLASS_NONE:
    case ITEM_CLASS_PICKUP_A:
    case ITEM_CLASS_PICKUP_B:
    case ITEM_CLASS_PICKUP_C:
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_LAND);
        break;
    case ITEM_CLASS_GUARD:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUARD_LAND);
        break;
    case ITEM_CLASS_BOMB_A:
    case ITEM_CLASS_BOMB_B:
    case ITEM_CLASS_BOTTLE:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BOMB_LAND);
        break;
    case ITEM_CLASS_CARRY:
    case ITEM_CLASS_BIG_BOMB:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_CARRY_LAND);
        break;
    case ITEM_CLASS_RECOIL_GUN:
    case ITEM_CLASS_STREAM_GUN:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_GUN_LAND);
        break;
    case ITEM_CLASS_AUTO_GUN:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_AUTO_LAND);
        break;
    case ITEM_CLASS_BURST_GUN_A:
    case ITEM_CLASS_BURST_GUN_B:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_BURST_LAND);
        break;
    case ITEM_CLASS_SWING_A:
    case ITEM_CLASS_SWING_B:
    case ITEM_CLASS_SWING_C:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_SWING_LAND);
        break;
    case ITEM_CLASS_STRETCH:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRETCH_LAND);
        break;
    case ITEM_CLASS_GROUND_STRIKE:
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STRIKE_LAND);
        break;
    }
    fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    pl_spawn_hit_effect_with_se(fighter);
    if (fighter->chara == CHARA_GUNROCK) {
        cam_set_shake_ramp(10, 10);
    }
}

/* Start of the state fall. */
void pl_state_fall_init(Fighter *fighter)
{
    fighter->state_id = PL_STATE_FALL;
    fighter->ground_mode = GROUND_AIR;
    pl_timer_disable(fighter);
    fighter->air_attack_count = 0;
    fighter->vel.x = fighter->vel.z = fighter->vel.y = fighter->acc.x = fighter->acc.z =
        fighter->acc.y = 0.0f;
    pl_start_fall_motion(fighter);
}
