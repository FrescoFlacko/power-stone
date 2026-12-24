/* @unit 0c095430-0c095ef8 @fill 00 */
/* The states 19 to 25 and 30: poses, the change of form, recovery after a hit. */

#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef void (*PlFunc)(Fighter *);
extern short g_pl_hit_freeze_timer;
extern SaveOptions g_save_options;

extern void obj_spawn_power_stone_knocked_out(Vec3 *pos, int ang, float dist, int kind);
extern void item_director_queue_kind(int a);
extern void snd_spawn_delayed_sound(int id, int se, int delay);

/* State 19 (broke free of a hold): ends with the motion. */
void pl_state19_update(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Pose at the end of the round: handler of the character. */
void pl_state21_update(Fighter *fighter)
{
    g_char_state21_update_tab[fighter->chara](fighter);
}

/* Pose at the start of the match: handler of the character. */
void pl_state22_update(Fighter *fighter)
{
    g_char_state22_update_tab[fighter->chara](fighter);
}

/* Returns which fighter (1 or 2) is in or enters the power form */
int game_get_power_form_side(void)
{
    Fighter *fighter;

    if (g_players[0].state_id != PL_STATE_POWER_CHANGE &&
        g_players[1].state_id != PL_STATE_POWER_CHANGE) {
        if (g_players[0].power_active) {
            return 1;
        }
        if (g_players[1].power_active) {
            return 2;
        }
    } else {
        if (g_players[0].state_id == PL_STATE_POWER_CHANGE && g_players[0].step) {
            return 1;
        }
        if (g_players[1].state_id == PL_STATE_POWER_CHANGE && g_players[1].step) {
            return 2;
        }
    }
    return 0;
}

/* Change to the power form. count_a frames after the start the form changes for good; during the last 15 frames
   before that the model flickers between both. The rest is the motion for each character: a pose, and for those
   who change in the air also the fall and a landing motion. It ends when the motion does (timer = 0). */
void pl_state23_phase0(Fighter *fighter)
{
    if (fighter->count_a) {
        if (fighter->count_a < 15) {
            if (fighter->count_a & 1) {
                fighter->power_form = 1;
            } else {
                fighter->power_form = 0;
            }
            pl_reset_model_parts(fighter);
        }
        if (--fighter->count_a == 0) {
            pl_set_power_form_on(fighter);
            fighter->power_active = fighter->power_form;
            if (game_is_battle_active() && !fighter->cpu_controlled) {
                g_pl_state23_counts_by_char[fighter->chara]++;
            }
        }
    }
    switch (fighter->chara) {
    case CHARA_RYOMA:
        if (fighter->ground_mode != GROUND_AIR) {
            if (pl_step_motion(fighter)) {
                fighter->timer = 0;
            }
            fighter->effect_flag_c = 0;
            if (fighter->motion_frame >= 72 && fighter->motion_frame <= 94) {
                fighter->effect_flag_c = 1;
            }
            if (fighter->motion_frame >= 138 && fighter->motion_frame <= 150) {
                fighter->effect_flag_c = 1;
            }
        } else {
            switch (fighter->step2) {
            case 0:
                pl_step_motion(fighter);
                if (fighter->motion_frame == 30) {
                    fighter->step2++;
                }
                break;
            case 1:
                pl_apply_gravity(fighter);
                pl_apply_velocity(fighter);
                pl_step_motion(fighter);
                if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
                    fighter->step2++;
                    pl_start_motion(fighter, MOT_BANK_SCENE, 12);
                    return;
                }
                if (fighter->motion_frame >= 72 && fighter->motion_frame <= 94) {
                    fighter->effect_flag_c = 1;
                }
                if (fighter->motion_frame >= 138 && fighter->motion_frame <= 150) {
                    fighter->effect_flag_c = 1;
                }
                break;
            case 2:
                if (pl_step_motion(fighter)) {
                    fighter->timer = 0;
                }
                fighter->effect_flag_c = 0;
                if (fighter->motion_frame >= 3 && fighter->motion_frame <= 25) {
                    fighter->effect_flag_c = 1;
                }
                if (fighter->motion_frame >= 69 && fighter->motion_frame <= 80) {
                    fighter->effect_flag_c = 1;
                }
                break;
            }
        }
        if (0U) { /* no effect: steers SHC's registers */
            fighter->effect_flag_c = 1;
            fighter->timer = 0;
            pl_apply_motion_translation(fighter);
        }
        break;
    case CHARA_WANGTANG:
    case CHARA_JACK:
        switch (fighter->step2) {
        case 0:
            if (fighter->ground_mode != GROUND_AIR) {
                if (pl_step_motion(fighter)) {
                    pl_start_motion(fighter, MOT_BANK_SCENE, 11);
                    fighter->step2 = 2;
                }
            } else {
                if (pl_step_motion(fighter)) {
                    fighter->step2++;
                }
                pl_apply_motion_translation(fighter);
            }
            break;
        case 1:
            pl_apply_gravity(fighter);
            pl_apply_velocity(fighter);
            pl_step_motion(fighter);
            pl_apply_motion_translation(fighter);
            if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
                fighter->step2++;
                pl_start_motion(fighter, MOT_BANK_SCENE, 11);
            }
            break;
        case 2:
            if (pl_step_motion(fighter)) {
                fighter->timer = 0;
            }
            pl_apply_motion_translation(fighter);
            break;
        }
        break;
    case CHARA_FALCON:
    case CHARA_GUNROCK:
    case CHARA_GARUDA:
    case CHARA_AYAME:
    case CHARA_ROUGE:
    default:
        if (0U) /* no effect: steers SHC's registers */
            pl_step_motion(fighter);
        switch (fighter->step2) {
        case 0:
            if (pl_step_motion(fighter)) {
                if (!(fighter->ground_contact > 0.0f)) {
                    fighter->step2++;
                } else {
                    fighter->timer = 0;
                }
            }
            pl_apply_motion_translation(fighter);
            break;
        case 1:
            pl_apply_gravity(fighter);
            pl_apply_velocity(fighter);
            pl_step_motion(fighter);
            pl_apply_motion_translation(fighter);
            if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
                fighter->step2++;
                pl_start_motion(fighter, MOT_BANK_SCENE, 12);
            }
            break;
        case 2:
            if (pl_step_motion(fighter)) {
                fighter->timer = 0;
            }
            pl_apply_motion_translation(fighter);
            break;
        }
        break;
    }
}

/* Change back to the normal form. The fighter loses all power stones: one is thrown toward the middle between both
   fighters, one far away toward the stage centre, and the third goes into the queue of the item director. In close
   distance both fly toward the stage centre. Then comes the motion of the character, with a fall if it was in the
   air. */
void pl_state23_phase1(Fighter *fighter)
{
    if (--fighter->count_a == 0) {
        pl_set_power_form_off(fighter);
        fighter->power_active = fighter->power_form;
        snd_play_side_se(fighter->slot, SE_POWER_CHANGE);
        fighter->stun_meter = k_pl_stun_limit_by_char[fighter->chara];
        if (fighter->stones >= 3) {
            Vec3 pos;
            Vec3 zero;
            int angle;

            pos = fighter->pos;
            pos.y += 100.0f;
            if (g_fighter_distance > 500.0f) {
                angle = pl_angle_to_opponent(fighter);
                obj_spawn_power_stone_knocked_out(&pos, angle, g_fighter_distance / 2.0f, 0);
                zero.x = zero.y = zero.z = 0.0f;
                angle = math_angle_between_points_xz(&fighter->pos, &zero);
                angle = (angle +
                         (int)((float)(short)((unsigned int)(math_rand_float() * RAND_SPAN) % 180) *
                               ANGLE_TURN / DEGREES_TURN) -
                         ANGLE_90) &
                        ANGLE_MASK;
                if (g_save_options.option[1] && g_save_options.unlock[5]) {
                    obj_spawn_power_stone_knocked_out(&pos, angle, g_fighter_distance * 1.5f, 0);
                    item_director_queue_kind(0);
                } else {
                    obj_spawn_power_stone_knocked_out(&pos, angle, g_fighter_distance * 1.5f, 1);
                    item_director_queue_kind(2);
                }
            } else {
                zero.x = zero.y = zero.z = 0.0f;
                angle = math_angle_between_points_xz(&fighter->pos, &zero);
                if (g_save_options.option[1] && g_save_options.unlock[5]) {
                    obj_spawn_power_stone_knocked_out(&pos, angle, 1500.0f, 0);
                    obj_spawn_power_stone_knocked_out(&pos, (unsigned short)(angle + 0x1555),
                                                      1000.0f, 0);
                    item_director_queue_kind(0);
                } else {
                    obj_spawn_power_stone_knocked_out(&pos, angle, 1500.0f, 0);
                    obj_spawn_power_stone_knocked_out(&pos, (unsigned short)(angle + 0x1555),
                                                      1000.0f, 1);
                    item_director_queue_kind(2);
                }
            }
            snd_play_side_se(fighter->slot, SE_STONES_OUT);
            snd_spawn_delayed_sound(fighter->slot, 17, 3);
            snd_spawn_delayed_sound(fighter->slot, 17, 6);
            fighter->stones = 0;
            fighter->stone_bits = 0;
            fx_spawn_pickup_spin_rings((GameObject *)fighter);
        }
    }
    switch (fighter->chara) {
    case CHARA_FALCON:
    case CHARA_GUNROCK:
    case CHARA_VALGAS:
    default:
        switch (fighter->step2) {
        case 0:
            if (pl_step_motion(fighter)) {
                if (fighter->ground_contact > 0.0f) {
                    if (fighter->chara == CHARA_GUNROCK) {
                        pl_start_motion(fighter, MOT_BANK_SCENE, 10);
                    } else {
                        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_LAND);
                    }
                    fighter->step2 = 2;
                } else {
                    fighter->step2++;
                }
            }
            break;
        case 1:
            pl_apply_gravity(fighter);
            pl_apply_velocity(fighter);
            pl_step_motion(fighter);
            if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
                if (fighter->chara == CHARA_GUNROCK) {
                    pl_start_motion(fighter, MOT_BANK_SCENE, 10);
                } else {
                    pl_start_motion(fighter, MOT_BANK_BASIC, MOT_LAND);
                }
                fighter->step2++;
            }
            break;
        case 2:
            if (pl_step_motion(fighter)) {
                if (!fighter->power_form) {
                    fighter->timer = 0;
                }
            }
            break;
        }
        break;
    case CHARA_RYOMA:
        switch (fighter->step2) {
        case 0:
            if (pl_step_motion(fighter)) {
                if (fighter->ground_contact > 0.0f) {
                    pl_start_motion(fighter, MOT_BANK_SCENE, 10);
                    fighter->step2 = 2;
                } else {
                    fighter->step2++;
                }
            }
            break;
        case 1:
            pl_apply_gravity(fighter);
            pl_apply_velocity(fighter);
            pl_step_motion(fighter);
            if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
                pl_start_motion(fighter, MOT_BANK_SCENE, 10);
                fighter->step2++;
            }
            break;
        case 2:
            if (pl_step_motion(fighter)) {
                if (!fighter->power_form) {
                    fighter->timer = 0;
                }
            }
            break;
        }
        break;
    }
}

/* Change of form: 0 to the power form, during which nothing can hit it and the opponent stands still, 1 back. */
void pl_state23_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        fighter->hit_on[1] = 1;
        pl_state23_phase0(fighter);
        if (--fighter->timer <= 0) {
            g_pl_hit_freeze_timer = 0;
            fxslot_stop_dim();
            fighter->held_kind = 0;
            fighter->held_obj = 0;
            pl_end_action_choose_state(fighter);
        }
        break;
    case 1:
        pl_state23_phase1(fighter);
        if (--fighter->timer <= 0) {
            fighter->held_kind = 0;
            fighter->held_obj = 0;
            pl_end_action_choose_state(fighter);
        }
        break;
    }
}

/* Recovery from a hit. count_b tells how: 0 on the feet, turning to the opponent and open to any new action, 1 and
   3 waits for the motion, 2 in the air with attacks allowed, 4 a jump away until the landing. */
void pl_state24_update(Fighter *fighter)
{
    int angle;
    int diff;

    switch (fighter->count_b) {
    case 0:
    default:
        pl_step_motion(fighter);
        if (--fighter->timer <= 0) {
            pl_end_action_choose_state(fighter);
        } else {
            diff = fighter->rot.y - (angle = pl_angle_to_opponent(fighter));
            diff &= ANGLE_MASK;
            if (diff & ANGLE_SIGN) {
                diff |= ANGLE_SIGN_EXT;
            }
            if (diff <= -ANGLE_10 || diff >= ANGLE_10) {
                fighter->rot.y += (diff > 0 ? -ANGLE_5 : ANGLE_5);
                fighter->rot.y &= ANGLE_MASK;
            }
            if (pl_no_ground(fighter)) {
                pl_change_state(fighter, PL_STATE_FALL, 0);
                return;
            } else {
                if (pl_button_jump_pressed(fighter)) {
                    pl_change_state(fighter, PL_STATE_JUMP_START, 0);
                    return;
                } else {
                    if (pl_try_start_move(fighter)) {
                        pl_change_state(fighter, PL_STATE_ATTACK,
                                        fighter->ground_mode == GROUND_STAND ? 0 : 1);
                        return;
                    } else {
                        if (fighter->held & BTN_DIRS) {
                            if (pl_should_walk(fighter)) {
                                pl_change_state(fighter, PL_STATE_WALK, 0);
                                return;
                            }
                            pl_change_state(fighter, PL_STATE_RUN, 1);
                            return;
                        } else if (pl_has_item_action(fighter)) {
                            pl_change_state(fighter, PL_STATE_RUN, 1);
                            return;
                        }
                    }
                }
            }
        }
        break;
    case 2:
        if (pl_try_start_move(fighter)) {
            pl_change_state(fighter, PL_STATE_ATTACK, fighter->ground_mode == GROUND_STAND ? 0 : 1);
            return;
        }
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
            pl_change_state(fighter, PL_STATE_LAND, 0);
            return;
        }
        pl_step_motion(fighter);
        break;
    case 1:
    case 3:
        pl_step_motion(fighter);
        if (fighter->key_flags) {
            pl_end_action_choose_state(fighter);
            return;
        }
        break;
    case 4:
        pl_step_motion(fighter);
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
            fighter->rot.y = pl_angle_to_opponent(fighter);
            pl_change_state(fighter, PL_STATE_LAND, 0);
            return;
        }
        break;
    }
}

/* Pick up of an object in use: ends with the motion. */
void pl_state25_update(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
        return;
    }
    pl_apply_motion_translation(fighter);
}

/* Hop back from an edge: rises straight, then flies until the landing. */
void pl_state30_update(Fighter *fighter)
{
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_spawn_hit_effect_with_se(fighter);
        pl_change_state(fighter, PL_STATE_LAND, 0);
        return;
    }
    pl_step_motion(fighter);
    switch (fighter->step) {
    case 0:
        fighter->pos.y += fighter->vel.y;
        fighter->vel.y += fighter->acc.y;
        if (fighter->vel.y < 0.0f) {
            fighter->step++;
        }
        break;
    case 1:
        pl_apply_velocity(fighter);
        pl_apply_acceleration(fighter);
        break;
    }
}
