/* @unit 0c0a18f8-0c0a2ee8 -extra=a=400 -macsave=1 */
/* Change of state, and the tests which action the buttons ask for. */

#define OWN_g_cam_yaw16
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    unsigned char kind;
    char p1[3];
    float dist;
    float y_off;
    float radius;
    int angle;
} SpCmd;

typedef struct {
    signed char state_flag;
    signed char can_throw;
    signed char throwable;
    signed char f3;
} StateFlag;

typedef struct {
    signed char kind;
    char pad1[11];
    signed char length;
    char pad0d[3];
} MoveCmd;

typedef struct {
    signed char f0;
    signed char f1;
} AttackAttr;

typedef struct {
    char p0[20];
} AttackRec;

typedef struct {
    char p0[7];
    unsigned char f7;
} HitRec;

typedef struct {
    short count;
    signed char used;
} Work;

extern Fighter g_players[2];
extern int g_cam_yaw16;
extern StateFlag g_pl_state_flags_tbl[];
extern MoveCmd *g_move_cmd_list_tab[];
extern AttackAttr k_pl_attack_attrs[];
extern AttackRec *g_attack_record_tab[];
extern AttackRec k_attack_records[];

extern int pl_stick_dir_angle(Fighter *p);
extern signed char obj_touched_by_slot(GameObject *o, int slot);
extern int obj_can_interact(GameObject *o, int mode, int slot);
extern void pl_reset_pose(Fighter *p);
extern signed char pl_get_held_item_class(Fighter *p);
extern void pl_gauge_on_cpu_state10_b(GameObject *);
extern int pl_angle_to_opponent(Fighter *p);
extern int math_angle_between_points_xz(Vec3 *a, Vec3 *b);
extern void pl_gauge_on_cpu_state10_a(GameObject *);
extern void pl_turn_to_opponent(Fighter *p, int limit);
extern void pl_aim_move_at_opponent(Fighter *p);
extern void pl_timer_arm_forever(Fighter *p);
extern void pl_timer_disable(Fighter *p);
extern void pl_reset_combo_counter(Fighter *p);
extern void pl_vib_stop(Fighter *p);
extern void pl_gauge_on_cpu_state11_12_a(GameObject *);
extern void pl_gauge_on_cpu_state11_12_b(GameObject *);
extern void pl_start_motion(Fighter *p, int bank, int motion);
extern void fx_spawn_joint_marker(GameObject *);
extern void fx_spawn_state13_ring(signed char);
extern void fx_spawn_state13_scatter(signed char);
extern signed char pl_is_touching_wall_kind9(Fighter *p);
extern signed char pl_is_below_wall_kind10(Fighter *p);
extern int pl_no_ground(Fighter *p);
extern signed char pl_has_item_action(Fighter *p);
extern int pl_button_jump_pressed(Fighter *p);
extern void pl_start_fall_motion(Fighter *p);
extern void obj_set_mode_owner(GameObject *o, int mode, int slot);
extern float hit_get_body_top_or_bottom(Fighter *, int);
extern signed char hit_find_contact_direction(Fighter *p);
extern signed char hit_probe_step_first(Fighter *p, float *out, float d);
extern void snd_play_throw_start_se(int id, int k);
extern void pl_set_power_form_off(Fighter *p);
extern int hit_is_within_range_of_owner(Fighter *p, float d);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern signed char hit_find_interactable_contact(Fighter *, int);
extern char hit_probe_step_by_velocity(Fighter *p, float *out, float d);
extern void pl_apply_acceleration(Fighter *p);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);

void pl_change_state(Fighter *p, char state, char sub);

/* Tests if a throw can start and sets its direction */
signed char pl_can_start_throw(Fighter *fighter, signed char arg)
{
    if (!fighter->held_kind && !fighter->throw_protect_timer &&
        !fighter->opponent->throw_protect_timer) {
        if (g_pl_state_flags_tbl[fighter->state_id].can_throw &&
            g_pl_state_flags_tbl[fighter->opponent->state_id].throwable) {
            if (g_pl_check_special_input_tbl[fighter->chara](fighter) != 99) {
                if (((unsigned int)fighter->held) & BTN_DIRS) {
                    if (fighter->chara == CHARA_GUNROCK || fighter->chara == CHARA_GARUDA) {
                        fighter->target_yaw =
                            (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16 + ANGLE_180);
                    } else {
                        fighter->target_yaw =
                            (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16);
                    }
                } else {
                    fighter->target_yaw = fighter->rot.y;
                }
                if (fighter->ground_mode == GROUND_AIR) {
                    fighter->cmd_a = 1;
                } else {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Starts to pick up the object in reach. The pickups 15 to 17 need no button. */
signed char pl_try_start_pickup_touched(Fighter *fighter)
{
    GameObject *obj;

    obj = fighter->near_obj;
    if (obj && obj_touched_by_slot(obj, fighter->slot)) {
        if (obj->kind == OBJ_KIND_ITEM) {
            if (obj->item_kind == ITEM_KIND_PICKUP_A || obj->item_kind == ITEM_KIND_PICKUP_B ||
                obj->item_kind == ITEM_KIND_PICKUP_C) {
                return 0;
            }
        }
        if (obj->mode == OBJ_MODE_FREE) {
            if (obj->kind == OBJ_KIND_CARRY || obj->kind == OBJ_KIND_ITEM) {
                pl_change_state(fighter, PL_STATE_PICKUP, 0);
                return 1;
            }
        } else if (obj->kind == OBJ_KIND_CARRY) {
            pl_change_state(fighter, PL_STATE_PICKUP_BUSY, 0);
            return 1;
        }
    }
    return 0;
}

/* Starts power special 1-4 by button and ground or air */
void pl_start_button_special(Fighter *fighter)
{
    if (fighter->ground_mode != GROUND_AIR) {
        if (fighter->attack_button == ATTACK_BUTTON_X) {
            fighter->power_attack_cmd = POWER_ATTACK_GROUND_X;
        }
        if (fighter->attack_button == ATTACK_BUTTON_Y) {
            fighter->power_attack_cmd = POWER_ATTACK_GROUND_Y;
        }
    } else {
        if (fighter->attack_button == ATTACK_BUTTON_X) {
            fighter->power_attack_cmd = POWER_ATTACK_AIR_X;
        }
        if (fighter->attack_button == ATTACK_BUTTON_Y) {
            fighter->power_attack_cmd = POWER_ATTACK_AIR_Y;
        }
    }
    pl_change_state(fighter, PL_STATE_SPECIAL, 0);
}

/* Attack: sets up the move. A held item changes the class to 5 (carried object) or 15 (item);
   the guard item (class 13) leaves it as it is. A plain ground attack becomes mode 13 when the opponent is behind,
   or mode 6 when an object to kick is in reach. In the power form a power attack can replace it. Then the fighter
   turns as the class wants it and the character starts its motion. */
void pl_enter_state_10(Fighter *fighter, signed char move_class)
{
    signed char item_class;
    int diff;
    MoveCmd **tab;

    fighter->state_id = PL_STATE_ATTACK;
    fighter->move_class = move_class;
    pl_reset_pose(fighter);
    fighter->effect_flag_a = 0;
    fighter->effect_flag_b = 0;
    fighter->effect_flag_c = 0;
    if (fighter->held_kind) {
        if ((item_class = pl_get_held_item_class(fighter)) != 0) {
            if (item_class != ITEM_CLASS_GUARD) {
                if (item_class == ITEM_CLASS_CARRY) {
                    fighter->move_class = MOVE_CLASS_THROW_OBJECT;
                } else {
                    fighter->move_class = MOVE_CLASS_ITEM;
                }
                pl_gauge_on_cpu_state10_b((GameObject *)fighter);
            }
        }
    }
    fighter->hitstop_pressed = 0;
    fighter->f71f0 = 6;
    fighter->state_ticks = 1;
    fighter->queued_move = 0;
    tab = g_move_cmd_list_tab;
    fighter->state_limit = tab[fighter->chara][fighter->move_slot].length;
    if (fighter->move_class == MOVE_CLASS_GROUND || fighter->move_class == MOVE_CLASS_RUN) {
        if (tab[fighter->chara][fighter->move_slot].kind == 0) {
            diff = (unsigned short)(fighter->rot.y - pl_angle_to_opponent(fighter));
            if (diff & ANGLE_SIGN) {
                diff |= ANGLE_SIGN_EXT;
            }
            if (!fighter->power_form && fighter->in_mid_range &&
                (diff >= ANGLE_135 || diff <= -ANGLE_135)) {
                fighter->move_class = MOVE_CLASS_BEHIND;
            } else if (!fighter->power_form && !fighter->power_gauge) {
                GameObject *obj = fighter->near_obj;
                if (obj && obj_touched_by_slot(obj, fighter->slot) &&
                    obj_can_interact(obj, INTERACT_KICK, fighter->slot) && !obj->mode) {
                    if (fighter->attack_button == ATTACK_BUTTON_Y) {
                        diff = math_angle_between_points_xz(&fighter->pos, &obj->pos);
                        diff = (unsigned short)(diff - fighter->rot.y);
                        if (diff & ANGLE_SIGN) {
                            diff |= ANGLE_SIGN_EXT;
                        }
                        if (diff <= ANGLE_60 && diff >= -ANGLE_60) {
                            pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_KICK_OBJECT);
                            pl_gauge_on_cpu_state10_b((GameObject *)fighter);
                            return;
                        }
                    } else {
                        pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_KICK_OBJECT);
                        pl_gauge_on_cpu_state10_b((GameObject *)fighter);
                        return;
                    }
                }
            }
        }
    }
    if (fighter->power_form || fighter->power_gauge) {
        if (fighter->move_class != MOVE_CLASS_THROW_OBJECT &&
            fighter->move_class != MOVE_CLASS_ITEM) {
            if (!k_pl_attack_attrs[fighter->move_class].f0) {
                pl_start_button_special(fighter);
            }
        }
    }
    switch (fighter->move_class) {
    case MOVE_CLASS_AIR:
        fighter->air_attack_count++;
    case MOVE_CLASS_AIR_2:
        fighter->rot.y = pl_angle_to_opponent(fighter);
        break;
    case MOVE_CLASS_DIVE:
    case MOVE_CLASS_THROW_OBJECT:
    case MOVE_CLASS_EDGE:
        break;
    case MOVE_CLASS_POLE_JUMP:
        pl_turn_to_opponent(fighter, ANGLE_90);
        pl_gauge_on_cpu_state10_a((GameObject *)fighter);
        break;
    case MOVE_CLASS_POLE:
        pl_turn_to_opponent(fighter, ANGLE_90);
        pl_gauge_on_cpu_state10_a((GameObject *)fighter);
        break;
    case MOVE_CLASS_WALL_RUN:
        pl_gauge_on_cpu_state10_a((GameObject *)fighter);
        break;
    case MOVE_CLASS_WALL_AIR:
        pl_gauge_on_cpu_state10_a((GameObject *)fighter);
        break;
    case MOVE_CLASS_ITEM:
        if (fighter->ground_mode == GROUND_AIR) {
            fighter->air_attack_count++;
        }
        break;
    default:
        pl_aim_move_at_opponent(fighter);
        break;
    }
    g_char_attack_init_tab[fighter->chara](fighter);
}

/* Gives an object an attack record of its owner's character and clears its list of hits. */
void obj_set_record_char(GameObject *obj, signed char id)
{
    int i;

    obj->record_id = id;
    obj->attack_rec = (void *)(&g_attack_record_tab[g_players[obj->slot].chara][(unsigned char)id]);
    obj->hit_count = 0;
    for (i = 0; i < 10; i++) {
        ((int *)obj->hits)[i] = 0;
    }
    obj->nhits = 0;
}

/* The same with a record of the common table. */
void obj_set_record_common(GameObject *obj, unsigned char id)
{
    int i;

    obj->record_id = id;
    obj->attack_rec = (void *)(&g_attack_record_tab[11][id]);
    obj->hit_count = 0;
    for (i = 0; i < 10; i++) {
        ((int *)obj->hits)[i] = 0;
    }
    obj->nhits = 0;
}

/* The same with a record of the stage objects. */
void obj_set_record(GameObject *obj, signed char id)
{
    int i;

    obj->record_id = id;
    obj->attack_rec = (void *)(&k_attack_records[(unsigned char)id]);
    obj->hit_count = 0;
    for (i = 0; i < 10; i++) {
        ((int *)obj->hits)[i] = 0;
    }
    obj->nhits = 0;
}

/* Power-form attack: attack_kind says which one, power_level grows with what is left of the power gauge. */
void pl_enter_state_11_12(Fighter *fighter)
{
    fighter->state_id = PL_STATE_SPECIAL;
    fighter->attack_kind = fighter->power_attack_cmd;
    pl_timer_arm_forever(fighter);
    fighter->state_ticks = 0;
    fighter->held_kind = 0;
    if ((float)fighter->power_gauge < 1680.0f) {
        fighter->power_level = 0;
    } else if ((float)fighter->power_gauge < 1920.0f) {
        fighter->power_level = 1;
    } else if ((float)fighter->power_gauge < 2160.0f) {
        fighter->power_level = 2;
    } else {
        fighter->power_level = 3;
    }
    if (fighter->power_attack_cmd < 5) {
        pl_gauge_on_cpu_state11_12_a((GameObject *)fighter);
    } else {
        pl_gauge_on_cpu_state11_12_b((GameObject *)fighter);
    }
}

/* Stun: 180 frames that mashing shortens; how much depends on the character. The status flags of the last hit
   choose the effect around him, without them the opponent's character does. With `arg` 96 it is the hold that
   replaced hit reaction 10. */
void pl_enter_state_13(Fighter *fighter, signed char arg)
{
    unsigned char flag;

    fighter->state_id = PL_STATE_STUN;
    fighter->ground_mode = GROUND_STAND;
    fighter->vel.y = 0.0f;
    fighter->vel.z = 0.0f;
    fighter->vel.x = 0.0f;
    fighter->acc.y = 0.0f;
    fighter->acc.z = 0.0f;
    fighter->acc.x = 0.0f;
    fighter->was_stunned = 1;
    pl_reset_pose(fighter);
    fighter->effect_flag_a = 0;
    fighter->effect_flag_b = 0;
    fighter->effect_flag_c = 0;
    fighter->stun_meter = k_pl_stun_limit_by_char[fighter->chara];
    fighter->input_buffer[0] = k_pl_state13_input_delay_by_char[fighter->chara];
    pl_start_motion(fighter, MOT_BANK_COMMON, MOT_STUN);
    fighter->motion_dirty_b = 1;
    fighter->motion_dirty_a = 1;
    fighter->timer = 180;
    flag = 0;
    if (((HitRec *)fighter->recv_rec) != 0) {
        flag = ((HitRec *)fighter->recv_rec)->f7 & 0xC0;
    }
    fighter->step = 0;
    if (arg == 96) {
        fighter->step = 1;
        pl_start_motion(fighter, MOT_BANK_COMMON, MOT_MASH_HOLD);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->ground_mode = GROUND_STAND;
        fighter->timer = 180;
        fighter->input_buffer[0] = 20;
        fx_spawn_joint_marker((GameObject *)fighter);
    } else {
        switch (flag) {
        case 0:
        default:
            flag = k_pl_state13_opponent_flags[fighter->opponent->chara];
            switch (flag) {
            case 64:
                fx_spawn_state13_ring(fighter->slot);
                break;
            case 128:
            case 192:
            default:
                fx_spawn_state13_scatter(fighter->slot);
                break;
            }
            break;
        case 64:
        case 128:
            if (flag == 64) {
                fx_spawn_state13_ring(fighter->slot);
            } else {
                fx_spawn_state13_scatter(fighter->slot);
            }
            break;
        }
    }
}

/* Ends any action: clears everything that belongs to it, then picks the next state from where the fighter is. An
   attack from an edge or a bar goes back to hanging. On the ground the buttons decide between run, jump, walk and
   idle. In the air it goes on as a jump with a side speed of at most 3. */
void pl_end_action_choose_state(Fighter *fighter)
{
    fighter->ctrl = PL_CTRL_SELF;
    fighter->step = fighter->step2 = fighter->step3 = fighter->work_b = 0;
    pl_reset_pose(fighter);
    fighter->effect_flag_a = 0;
    fighter->effect_flag_b = 0;
    fighter->effect_flag_c = 0;
    pl_reset_combo_counter(fighter);
    fighter->state_limit = 0;
    fighter->throw_kind = THROW_KIND_MOVE;
    pl_timer_disable(fighter);
    fighter->was_stunned = 0;
    fighter->jump_start_y = fighter->pos.y;
    fighter->hang_y = 0.0f;
    {
        short *pair = fighter->hang_xz;
        pair[1] = 0;
        pair[0] = 0;
    }
    pl_vib_stop(fighter);
    fighter->record_id = 0;
    fighter->attack_rec = 0;
    fighter->move_slot = 0;
    if (fighter->power_form || fighter->power_gauge) {
        if (fighter->ground_contact > 0.0f) {
            pl_change_state(fighter, PL_STATE_IDLE, 0);
        } else {
            pl_change_state(fighter, PL_STATE_JUMP, JUMP_FALL);
        }
        return;
    }
    if (fighter->state_id == PL_STATE_ATTACK && fighter->move_class == MOVE_CLASS_EDGE &&
        fighter->state_prev == PL_STATE_HANG && pl_is_touching_wall_kind9(fighter)) {
        fighter->pos.y += 3.0f;
        pl_change_state(fighter, PL_STATE_HANG, 1);
        return;
    }
    if (fighter->state_id == PL_STATE_ATTACK && fighter->move_class == MOVE_CLASS_BAR &&
        fighter->state_prev == PL_STATE_HANG_BAR && pl_is_below_wall_kind10(fighter)) {
        fighter->pos.y += 3.0f;
        pl_change_state(fighter, PL_STATE_HANG_BAR, 1);
        return;
    }
    fighter->move_class = MOVE_CLASS_GROUND;
    if (fighter->ground_contact > 0.0f) {
        if (fighter->ground_mode == GROUND_RISE) {
            pl_change_state(fighter, PL_STATE_IDLE, 1);
            return;
        }
        if (pl_no_ground(fighter)) {
            pl_change_state(fighter, PL_STATE_FALL, 0);
            return;
        }
        fighter->ground_mode = GROUND_STAND;
        if (pl_has_item_action(fighter)) {
            pl_change_state(fighter, PL_STATE_RUN, 0);
            return;
        } else if (pl_button_jump_pressed(fighter)) {
            pl_change_state(fighter, PL_STATE_JUMP_START, 0);
            return;
        } else if (((unsigned int)fighter->held) & BTN_DIRS) {
            pl_change_state(fighter, PL_STATE_WALK, 0);
            return;
        } else {
            pl_change_state(fighter, PL_STATE_IDLE, 0);
            return;
        }
    } else {
        fighter->state_id = PL_STATE_JUMP;
        fighter->ground_mode = GROUND_AIR;
        fighter->jump_kind = JUMP_NORMAL;
        fighter->air_jump_count++;
        fighter->f721a++;
        fighter->acc.x = fighter->acc.z = 0.0f;
        if (fighter->vel.x < -3.0f) {
            fighter->vel.x = -3.0f;
        }
        if (fighter->vel.x > 3.0f) {
            fighter->vel.x = 3.0f;
        }
        if (fighter->vel.z < -3.0f) {
            fighter->vel.z = -3.0f;
        }
        if (fighter->vel.z > 3.0f) {
            fighter->vel.z = 3.0f;
        }
        if (fighter->acc.y >= 0.0f) {
            fighter->acc.y = fighter->gravity;
        }
        pl_start_fall_motion(fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Tests for both attack buttons, on the ground or in the air. */
int pl_check_dual_button_input(Fighter *fighter)
{
    if (fighter->ground_mode == GROUND_AIR || fighter->ground_contact != 0.0f) {
        if ((((unsigned int)fighter->pressed) & BTN_X) && (((unsigned int)fighter->held) & BTN_Y)) {
            return 1;
        }
        if ((((unsigned int)fighter->pressed) & BTN_Y) && (((unsigned int)fighter->held) & BTN_X)) {
            return 1;
        }
    }
    return 0;
}

/* Tests for the power attack: jump together with an attack button, in the power form with something left in the
   gauge. */
signed char pl_check_power_form_attack_input(Fighter *fighter)
{
    if (pl_get_held_item_class(fighter) == ITEM_CLASS_GUARD) {
        return 0;
    }
    if (fighter->power_form && fighter->power_gauge) {
        if ((((unsigned int)fighter->pressed) & BTN_A) &&
            (((unsigned int)fighter->held) & BTN_XY)) {
            return 1;
        }
        if (((((unsigned int)fighter->pressed) | ((unsigned int)fighter->buttons_buffered)) &
             BTN_AX) == BTN_AX) {
            return 1;
        }
        if (((((unsigned int)fighter->pressed) | ((unsigned int)fighter->buttons_buffered)) &
             BTN_AY) == BTN_AY) {
            return 1;
        }
    }
    return 0;
}

/* Uses the pole in reach: heavy characters tear it out, the others spin around it (mode 10). */
signed char pl_try_grab_target_object(Fighter *fighter)
{
    float obj_top, obj_bottom;

    if (fighter->ground_mode != GROUND_AIR && fighter->near_obj &&
        obj_can_interact(fighter->near_obj, INTERACT_CLIMB, fighter->slot)) {
        if (fighter->chara == CHARA_GUNROCK || fighter->chara == CHARA_GARUDA ||
            fighter->chara == CHARA_VALGAS || fighter->power_form) {
            if (fighter->near_obj->mode) {
                return 0;
            }
            obj_set_mode_owner(fighter->near_obj, OBJ_MODE_HELD, fighter->slot);
            pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_POLE);
            fighter->held_kind = 1;
        } else {
            if ((obj_top = hit_get_body_top_or_bottom((Fighter *)fighter->near_obj, 0)) <
                hit_get_body_top_or_bottom(fighter, 0)) {
                fighter->pos.y = obj_top;
            }
            if ((obj_bottom = hit_get_body_top_or_bottom((Fighter *)fighter->near_obj, 1)) >
                hit_get_body_top_or_bottom(fighter, 1)) {
                fighter->pos.y = obj_bottom;
            }
            pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_POLE);
        }
        return 1;
    }
    return 0;
}

/* What both attack buttons do, in this order: drop the held item, throw the opponent, use a pole, pick something
   up. */
signed char pl_try_dual_button_action(Fighter *fighter)
{
    signed char dir;

    if (pl_get_held_item_class(fighter)) {
        if (fighter->shoulder_mode == 1 && pl_get_held_item_class(fighter) != ITEM_CLASS_GUARD) {
            return 0;
        }
    }
    if (pl_get_held_item_class(fighter)) {
        fighter->held_kind = 0;
        fighter->held_obj = 0;
        fighter->pressed = ~BTN_XY & ((unsigned int)fighter->pressed);
        if (fighter->ground_mode != GROUND_AIR) {
            pl_change_state(fighter, PL_STATE_IDLE, 0);
        } else {
            pl_change_state(fighter, PL_STATE_JUMP, JUMP_FALL);
        }
        return 1;
    }
    if (fighter->state_id != PL_STATE_GET_UP && pl_can_start_throw(fighter, fighter->move_class)) {
        pl_change_state(fighter, PL_STATE_THROW_TRY, 0);
        return 1;
    }
    if (pl_try_grab_target_object(fighter)) {
        return 1;
    }
    if (fighter->ground_mode != GROUND_AIR && pl_try_start_pickup_touched(fighter)) {
        return 1;
    }
    if (fighter->ground_mode == GROUND_AIR && fighter->ground_contact == 0.0f &&
        (((unsigned int)fighter->held) & BTN_DIRS)) {
        if ((dir = hit_find_contact_direction(fighter)) != 0) {
            fighter->rot.y = (unsigned short)((dir + 0xFFFC) * ANGLE_90);
            pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_WALL_AIR);
            return 1;
        }
    }
    if (fighter->state_id == PL_STATE_RUN || fighter->state_id == PL_STATE_GET_UP) {
        float *out = &fighter->move_speed;
        if (hit_probe_step_first(fighter, out, 60.0f) == 1) {
            fighter->rot.y = (fighter->rot.y + ANGLE_45) & ANGLE_QUARTER_MASK;
            pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_WALL_RUN);
            return 1;
        }
    }
    return 0;
}

/* Starts power attack 5 or 6 on the ground, 7 or 8 in the air. */
signed char pl_start_power_form_attack(Fighter *fighter)
{
    if (fighter->ground_mode != GROUND_AIR) {
        if ((((unsigned int)fighter->pressed) | ((unsigned int)fighter->held) |
             ((unsigned int)fighter->buttons_buffered)) &
            BTN_X) {
            fighter->power_attack_cmd = POWER_CHORD_GROUND_X;
        } else {
            fighter->power_attack_cmd = POWER_CHORD_GROUND_Y;
        }
    } else {
        if ((((unsigned int)fighter->pressed) | ((unsigned int)fighter->held) |
             ((unsigned int)fighter->buttons_buffered)) &
            BTN_X) {
            fighter->power_attack_cmd = POWER_CHORD_AIR_X;
        } else {
            fighter->power_attack_cmd = POWER_CHORD_AIR_Y;
        }
    }
    pl_change_state(fighter, PL_STATE_SPECIAL, 0);
    return 1;
}

/* Cancels into a power special when the buttons allow it */
signed char pl_try_cancel_into_special(Fighter *fighter, signed char arg)
{
    int mask;

    if (fighter->power_form && fighter->power_gauge) {
        if (pl_check_power_form_attack_input(fighter) && pl_start_power_form_attack(fighter)) {
            return 1;
        }
        if (arg != 3) {
            switch (arg) {
            case 0:
                mask = 0x600;
                break;
            case 1:
                mask = 0x400;
                break;
            case 2:
                mask = 0x200;
                break;
            }
            if (((unsigned int)fighter->pressed) & BTN_XY) {
                if (((unsigned int)fighter->pressed) & mask) {
                    if (((unsigned int)fighter->pressed) & mask & BTN_X) {
                        fighter->attack_button = ATTACK_BUTTON_X;
                    } else {
                        fighter->attack_button = ATTACK_BUTTON_Y;
                    }
                    pl_start_button_special(fighter);
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Starts a throw: the fighter becomes the thrower, the opponent the victim, and nothing can hit them. */
void pl_enter_state_27_28(Fighter *fighter, char k)
{
    fighter->ctrl = PL_CTRL_THROWING;
    fighter->step = fighter->step2 = 0;
    fighter->step_up_timer = 10;
    fighter->attack_button = ATTACK_BUTTON_X;
    if (fighter->throw_kind == THROW_KIND_MOVE && fighter->state_id != PL_STATE_THROW_TRY) {
        fighter->target_yaw = fighter->rot.y;
    }
    fighter->state_prev = fighter->state_id;
    fighter->state_id = PL_STATE_THROW;
    fighter->special_cam = 0;
    fighter->throw_escape_timer = 10;
    fighter->special_index = k;
    pl_timer_arm_forever(fighter);
    fighter->effect_flag_a = 0;
    fighter->effect_flag_b = 0;
    fighter->effect_flag_c = 0;
    fighter->held_kind = 0;
    fighter->hit_on[1] = 1;
    fighter->opponent->ctrl = PL_CTRL_THROWN;
    fighter->opponent->step = fighter->opponent->step2 = fighter->opponent->step3 =
        fighter->opponent->work_b = 0;
    fighter->opponent->state_prev = fighter->opponent->state_id;
    fighter->opponent->state_id = PL_STATE_THROWN;
    fighter->opponent->state_flag = 0;
    pl_timer_arm_forever(fighter->opponent);
    fighter->opponent->throw_escape_timer = 0;
    fighter->opponent->status_timer = 0;
    fighter->opponent->hit_on[1] = 1;
    fighter->opponent->held_kind = 0;
    pl_reset_pose(fighter->opponent);
    if (fighter->throw_kind != THROW_KIND_COUNTER) {
        snd_play_throw_start_se(fighter->opponent->slot, 0);
    }
    if (fighter->power_form && fighter->stones == 0) {
        pl_set_power_form_off(fighter);
    }
}

/* Puts the opponent in the thrown state */
void pl_put_opponent_in_state29(Fighter *fighter)
{
    fighter->opponent->ctrl = PL_CTRL_THROWN;
    fighter->opponent->step = 7;
    fighter->opponent->step2 = fighter->opponent->step3 = fighter->opponent->work_b = 0;
    fighter->opponent->state_prev = fighter->opponent->state_id;
    fighter->opponent->state_id = PL_STATE_THROWN;
    pl_timer_arm_forever(fighter->opponent);
    fighter->opponent->throw_escape_timer = 0;
    fighter->opponent->status_timer = 0;
    fighter->opponent->held_kind = 0;
    pl_reset_pose(fighter->opponent);
    if (fighter->power_form && !fighter->stones) {
        pl_set_power_form_off(fighter);
    }
}

/* Tests if the move `cmd` can start on the opponent from here: both states must allow it, and the
   opponent must be in range. cmd->kind sets the rest: 0 at the same height, 1 both in the air,
   2 from behind, 3 in front and without the power form. */
signed char pl_detect_special_input(Fighter *fighter, SpCmd *cmd)
{
    Vec3 own_pos, opp_pos;
    register float max_height_diff;
    register unsigned int angle;

    if (fighter->opponent->chara == CHARA_VALGAS_BOSS) {
        goto fail;
    }
    if ((cmd->kind != 3 || fighter->opponent->state_id != PL_STATE_RECOVER) &&
        (fighter->throw_protect_timer || fighter->opponent->throw_protect_timer)) {
        goto fail;
    }
    if (g_pl_state_flags_tbl[fighter->opponent->state_id].throwable == 0) {
        goto fail;
    }
    if (g_pl_state_flags_tbl[fighter->state_id].can_throw == 0) {
        goto fail;
    }
    if (fighter->state_id == PL_STATE_ATTACK &&
        !k_pl_attack_no_special_cancel[fighter->move_class * 2]) {
        goto fail;
    }
    if (fighter->state_id == PL_STATE_ATTACK && fighter->move_class == MOVE_CLASS_RUN) {
        goto fail;
    }
    switch (cmd->kind) {
    case 0:
        if (fighter->ground_mode != GROUND_STAND) {
            goto fail;
        }
        {
            int opp_ground = fighter->opponent->ground_mode;
            if (opp_ground == GROUND_STAND || opp_ground == GROUND_RISE) {
            } else if (opp_ground == GROUND_AIR) {
                if (fighter->pos.y > fighter->ground_height + 50.0f) {
                    goto fail;
                }
            } else {
                goto fail;
            }
        }
        if (100.0f > ((fighter->pos.y - fighter->opponent->pos.y < 0.0f)
                          ? (fighter->opponent->pos.y - fighter->pos.y)
                          : (fighter->pos.y - fighter->opponent->pos.y))) {
            goto c1chk;
        }
        goto fail;
    case 1:
        if (fighter->ground_mode != GROUND_AIR || fighter->opponent->ground_mode != GROUND_AIR ||
            fighter->pos.y < 50.0f) {
            goto fail;
        }
        thunk_math_mat_get_translate(
            &g_players[fighter->slot].body[g_players[fighter->slot].power_form][2], &own_pos);
        thunk_math_mat_get_translate(&g_players[fighter->opponent->slot]
                                          .body[g_players[fighter->opponent->slot].power_form][2],
                                     &opp_pos);
        if (own_pos.y + cmd->y_off - opp_pos.y + cmd->radius > cmd->radius * 2.0f) {
            goto fail;
        }
    c1chk:
        if (!hit_is_within_range_of_owner(fighter, cmd->dist)) {
            goto fail;
        }
        return 1;
    case 2:
        max_height_diff = 100.0f;
        if (fighter->ground_mode != GROUND_STAND) {
            goto fail;
        }
        if (fighter->opponent->ground_mode != GROUND_STAND &&
            fighter->opponent->ground_mode != GROUND_RISE) {
            goto fail;
        }
        {
            register float opp_y;
            if (max_height_diff > ((fighter->pos.y - (opp_y = fighter->opponent->pos.y) < 0.0f)
                                       ? (opp_y - fighter->pos.y)
                                       : (fighter->pos.y - opp_y)))
                ;
            else
                goto fail;
        }
        angle = (unsigned short)(fighter->rot.y - pl_angle_to_opponent(fighter));
        if (angle & ANGLE_SIGN)
            angle |= ANGLE_SIGN_EXT;
        if ((int)angle < -cmd->angle || (int)angle > cmd->angle) {
            goto fail;
        }
        angle = (unsigned short)(fighter->rot.y - fighter->opponent->rot.y);
        if (angle & ANGLE_SIGN)
            angle |= ANGLE_SIGN_EXT;
        if ((int)angle < -ANGLE_60) {
            goto fail;
        } else if ((int)angle > ANGLE_60) {
            goto fail;
        }
        if (!hit_is_within_range_of_owner(fighter, cmd->dist)) {
            goto fail;
        }
        return 1;
    case 3:
        if (fighter->ground_mode != GROUND_STAND || fighter->power_form != 0) {
            goto fail;
        }
        if (fighter->opponent->ground_mode != GROUND_STAND &&
            fighter->opponent->ground_mode != GROUND_RISE) {
            goto fail;
        }
        {
            float own_y = fighter->pos.y;
            if (100.0f > ((own_y - fighter->opponent->pos.y < 0.0f)
                              ? (fighter->opponent->pos.y - own_y)
                              : (own_y - fighter->opponent->pos.y)))
                ;
            else
                goto fail;
        }
        angle = (unsigned short)(fighter->rot.y - pl_angle_to_opponent(fighter));
        if (angle & ANGLE_SIGN)
            angle |= ANGLE_SIGN_EXT;
        if ((int)angle < -cmd->angle || (int)angle > cmd->angle) {
            goto fail;
        }
        break;
    default:
        goto fail;
    }
    if (!hit_is_within_range_of_owner(fighter, cmd->dist)) {
        goto fail;
    }
    return 1;
fail:
    return 0;
}

/* Asks for a throw with its number already known. */
void pl_set_command_stage2(Fighter *fighter, char value)
{
    fighter->cmd_b = value;
    fighter->cmd_a = 2;
}

/* Tests the throws of the character and starts one. */
char pl_try_char_special_move(Fighter *fighter)
{
    signed char move;

    fighter->cmd_a = 0;
    fighter->throw_kind = THROW_KIND_MOVE;
    if ((move = g_pl_check_special_input_tbl[fighter->chara](fighter)) != 99) {
        pl_change_state(fighter, PL_STATE_THROW, move);
        if (++fighter->combo_count > 99) {
            fighter->combo_count = 99;
        }
        return 1;
    }
}

/* Left empty. */
void pl_special_input_noop_hook(void)
{
}

/* How far the fighter moved in this frame. */
void pl_update_pos_delta(Fighter *fighter)
{
    fighter->pos_delta.x = fighter->pos.x - fighter->prev_pos.x;
    fighter->pos_delta.y = fighter->pos.y - fighter->prev_pos.y;
    fighter->pos_delta.z = fighter->pos.z - fighter->prev_pos.z;
}

/* Sets the object mode to 1 when a contact of type 10 exists */
char pl_trigger_obj_on_contact10(Fighter *fighter, GameObject *obj)
{
    if (hit_find_interactable_contact(fighter, INTERACT_ANY)) {
        obj->mode = OBJ_MODE_SHAKE;
        return 0;
    }
    return 1;
}

/* Steers a running attack by the stick and climbs small steps */
void pl_run_attack_steer(Fighter *fighter)
{
    int diff;

    float *out = &fighter->move_speed;
    if (hit_probe_step_by_velocity(fighter, out, 60.0f) == 2) {
        if (++fighter->step_up_timer >= 4) {
            fighter->pos.y += fighter->move_speed;
            fighter->step_up_timer = 4;
        }
    } else {
        fighter->step_up_timer = 0;
    }
    if (pl_no_ground(fighter)) {
        pl_apply_acceleration(fighter);
    } else {
        fighter->vel.y = 0.0f;
        fighter->acc.y = fighter->gravity;
    }
    if (((unsigned int)fighter->held) & BTN_DIRS) {
        diff = g_cam_yaw16 + pl_stick_dir_angle(fighter);
        diff -= fighter->rot.y;
        diff = (unsigned short)diff;
        if (diff & ANGLE_SIGN)
            diff |= ANGLE_SIGN_EXT;
        if (diff <= -1274) {
            fighter->rot.y -= 1274;
        } else if (diff >= 1274) {
            fighter->rot.y += 1274;
        } else {
            fighter->rot.y += diff / 2;
        }
        fighter->rot.y &= ANGLE_MASK;
    }
}

/* Slides forward and comes to a stop after `frames`. */
void pl_set_velocity_forward(Fighter *fighter, float speed, char frames)
{
    fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * speed;
    fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * speed;
    fighter->acc.x = -fighter->vel.x / frames;
    fighter->acc.z = -fighter->vel.z / frames;
    fighter->vel.y = fighter->acc.y = 0.0f;
    fighter->timer = frames;
}

/* Starts a state: clears the steps, model parts and move data of the last one, and calls the enter function of the
   new one with `sub`. */
void pl_change_state(Fighter *fighter, char state, char sub)
{
    fighter->ctrl = PL_CTRL_SELF;
    fighter->step = fighter->step2 = fighter->step3 = fighter->work_b = 0;
    if (state != 9) {
        fighter->effect_flag_a = 0;
        fighter->effect_flag_b = 0;
        fighter->effect_flag_c = 0;
    }
    if (state != 10) {
        fighter->move_slot = 0;
        fighter->move_class = MOVE_CLASS_GROUND;
    }
    fighter->state_prev = fighter->state_id;
    pl_reset_combo_counter(fighter);
    fighter->hitreact_count = 0;
    pl_timer_arm_forever(fighter);
    fighter->state_flag = g_pl_state_flags_tbl[state].state_flag;
    if (g_pl_state_enter_off == 0) {
        g_pl_state_enter_tbl[state](fighter, sub);
    }
}
