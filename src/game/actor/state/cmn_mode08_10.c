/* @unit 0c064a1c-0c06588c -extra=a=400 -macsave=1 */
/* Attacks that the characters share, part 3: modes 8 and 9 from an edge or a bar, 11 and 12 from a wall that is
   climbed, 13 against an opponent behind, 14. */
#define OWN_g_frame_counter
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    short frame;
    short f2;
    signed char f4;
    Vec3 pos;
    Vec3 rot;
} FxEntry;
typedef struct {
    signed char idx;
    signed char part;
} FxRef;
extern Fighter g_players[2];
extern signed char pl_step_motion(Fighter *);
extern int math_atan_angle16(float x);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern void pl_start_motion(Fighter *, int, int);
extern signed char pl_landed(Fighter *, float);
extern char pl_get_hit_count_of_opponent(void *);
extern void pl_apply_velocity(Fighter *);
extern void pl_apply_acceleration(Fighter *);
extern void pl_change_state(Fighter *, int, int);
extern int pl_angle_to_opponent(Fighter *p);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void pl_apply_motion_translation(Fighter *);
extern void pl_end_action_choose_state(Fighter *);
extern void cam_set_shake_ramp(int, int);
extern int g_frame_counter;
extern FxEntry k_pl_mode13_fx_entries[];
extern FxRef k_pl_mode13_fx_refs[][2][2][2];
extern void pl_set_jump_to_opponent(void *, float, float);
extern void snd_play_jump_se(int, int);
extern void pl_spawn_floor_impact(void *);
extern void pl_turn_to_opponent(Fighter *, int);
extern void pl_set_velocity_forward(Fighter *p, float speed, int frames);
extern void fx_spawn_effect_at_point(int, Vec3 *);
extern signed char hit_probe_step_max(Fighter *p, float max, float *out);
extern void fx_spawn_on_player_part(int, int, int, int, char, int, Vec3 *, Vec3 *);

/* Unused mode 10 dive: aims at the opponent and starts the dive */
void pl_mode10_dive_phase0(Fighter *fighter)
{
    float dist;

    fighter->special_flag = PUSH_OFF;
    if (pl_step_motion(fighter)) {
        dist = g_fighter_distance;
        if (dist == 0.0f) {
            dist = 0.00999999978f;
        }
        fighter->move_speed = fighter->pos.y - fighter->opponent->pos.y - 50.0f;
        fighter->rot.x = (math_atan_angle16(fighter->move_speed / dist) + ANGLE_90) & ANGLE_MASK;
        fighter->vel.y = math_sin_angle16(HEADING_BASE - fighter->rot.x) * 25.0f;
        fighter->move_speed = math_cos_angle16(HEADING_BASE - fighter->rot.x) * 25.0f;
        fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * fighter->move_speed;
        fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * fighter->move_speed;
        fighter->acc.y = fighter->acc.x = fighter->acc.z = 0.0f;
        pl_start_motion(fighter, MOT_BANK_ATTACK, 72);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        thunk_math_mat_get_translate(
            &g_players[fighter->slot].body[g_players[fighter->slot].power_form][2], &fighter->pos);
        fighter->timer = 40;
        fighter->count_c = 2;
        fighter->step++;
    }
}

/* Unused mode 10 dive: flight until landing or a hit */
void pl_mode10_dive_phase1(Fighter *fighter)
{
    if (fighter->count_c) {
        fighter->special_flag = PUSH_OFF;
        fighter->count_c--;
    }
    pl_step_motion(fighter);
    if (pl_landed(fighter, 0.0f) || pl_get_hit_count_of_opponent(fighter) == 2) {
        fighter->rot.x = fighter->rot.z = 0;
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_FALL_AFTER_MOVE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->vel.x = -(math_cos_angle16(HEADING_BASE - fighter->rot.y) * 3.0f);
        fighter->vel.z = -(math_sin_angle16(HEADING_BASE - fighter->rot.y) * 3.0f);
        fighter->vel.y = 10.0f;
        fighter->acc.y = -1.2249999f;
        fighter->acc.x = fighter->acc.z = 0;
        fighter->step = 3;
        return;
    }
    if (--fighter->timer == 0) {
        fighter->rot.x = fighter->rot.z = 0;
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_START);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step++;
    }
    pl_apply_velocity(fighter);
}

/* Unused mode 10 dive: ends in the fall state */
void pl_mode10_dive_phase2(Fighter *fighter)
{
    if (pl_step_motion(fighter))
        pl_change_state(fighter, PL_STATE_FALL, 0);
}

/* Unused mode 10 dive: falls until it lands. */
void pl_mode10_phase3(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_change_state(fighter, PL_STATE_LAND, 0);
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Unused mode 10 dive: phase dispatcher. */
void pl_mode10_dive_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_mode10_dive_phase0(fighter);
        break;
    case 1:
        pl_mode10_dive_phase1(fighter);
        break;
    case 2:
        pl_mode10_dive_phase2(fighter);
        break;
    case 3:
        pl_mode10_phase3(fighter);
        break;
    }
}

/* Modes 8 and 9, first button: turns to the opponent and gets ready to jump. */
void pl_mode08_09_enter_v0(Fighter *fighter)
{
    fighter->rot.y = pl_angle_to_opponent(fighter);
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_EDGE_START);
}

/* Modes 8 and 9, second button: attacks without letting go. */
void pl_mode08_09_enter_v1(Fighter *fighter)
{
    fighter->rot.y = pl_angle_to_opponent(fighter);
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_EDGE_KICK);
    if (fighter->chara == CHARA_KRAKEN) {
        fighter->effect_flag_c = 2;
    }
}

/* Mode 8: enter by button. */
void pl_mode08_enter(Fighter *fighter)
{
    switch (fighter->attack_button) {
    case ATTACK_BUTTON_X:
        pl_mode08_09_enter_v0(fighter);
        break;
    case ATTACK_BUTTON_Y:
        pl_mode08_09_enter_v1(fighter);
        break;
    }
}

/* Modes 8 and 9, phase 0: flies at the opponent. Rouge has a fixed angle, the others turn the whole body into the
   line to him. */
void pl_mode08_09_phase0_launch(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        if (fighter->chara == CHARA_ROUGE) {
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_EDGE_FLIGHT);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * 25.0f;
            fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * 25.0f;
            fighter->vel.y = -(math_cos_angle16(ANGLE_25) * 25.0f);
        } else {
            float dist = g_fighter_distance;
            unsigned short angle;
            if (dist >= 200.0f) {
                dist = 200.0f;
            }
            if (dist == 0.0f) {
                dist = 0.01f;
            }
            fighter->move_speed = (fighter->pos.y - fighter->opponent->pos.y) + -50.0f;
            angle = math_atan_angle16(fighter->move_speed / dist);
            angle += ANGLE_90;
            fighter->rot.x = angle;
            if (fighter->rot.x < 25486) {
                fighter->rot.x = 25486;
            }
            fighter->vel.y = math_sin_angle16(HEADING_BASE - fighter->rot.x) * 25.0f;
            fighter->move_speed = math_cos_angle16(HEADING_BASE - fighter->rot.x) * 25.0f;
            fighter->vel.x = math_cos_angle16(HEADING_BASE - fighter->rot.y) * fighter->move_speed;
            fighter->vel.z = math_sin_angle16(HEADING_BASE - fighter->rot.y) * fighter->move_speed;
            fighter->acc.y = fighter->acc.x = fighter->acc.z = 0.0f;
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_EDGE_FLIGHT);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            thunk_math_mat_get_translate(
                &g_players[fighter->slot].body[g_players[fighter->slot].power_form][2],
                &fighter->pos);
        }
        fighter->timer = 40;
        fighter->count_c = 2;
        fighter->step++;
    }
}

/* Modes 8 and 9, phase 1: the flight. A hit makes the attacker bounce back, a miss ends on the ground. */
void pl_mode08_09_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->chara == CHARA_ROUGE) {
        if (pl_landed(fighter, 0.0f)) {
            fighter->rot.z = 0;
            fighter->rot.x = 0;
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_EDGE_LAND);
            fighter->motion_dirty_a = fighter->motion_dirty_b = (fighter->motion_dirty_a, 1);
            fighter->step = 6;
        }
    } else {
        if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter)) {
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_EDGE_BOUNCE);
            fighter->motion_dirty_a = fighter->motion_dirty_b = (fighter->motion_dirty_a, 1);
            fighter->vel.x = -(math_cos_angle16(HEADING_BASE - fighter->rot.y) * 5.0f);
            fighter->vel.z = -(math_sin_angle16(HEADING_BASE - fighter->rot.y) * 5.0f);
            fighter->vel.y = 15.0f;
            fighter->acc.y = -1.1999999f;
            fighter->acc.x = fighter->acc.z = 0.0f;
            fighter->rot.x = fighter->rot.z = 0;
            fighter->step = 5;
            return;
        }
        if (pl_landed(fighter, 0.0f)) {
            fighter->rot.z = 0;
            fighter->rot.x = 0;
            fighter->pos.y = fighter->ground_height;
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_EDGE_BOUNCE_LAND);
            fighter->motion_dirty_a = fighter->motion_dirty_b = (fighter->motion_dirty_a, 1);
            fighter->step = 6;
            return;
        }
        if (--fighter->timer == 0) {
            fighter->rot.z = 0;
            fighter->rot.x = 0;
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_DIVE_START);
            fighter->motion_dirty_a = fighter->motion_dirty_b = (fighter->motion_dirty_a, 1);
            fighter->step++;
        }
    }
    pl_apply_velocity(fighter);
}

/* Falls when the motion ends. */
void pl_wait_anim_end_to_state14(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_change_state(fighter, PL_STATE_FALL, 0);
    }
}

/* Modes 8 and 9, phase 2: hits the ground lying. */
void pl_mode08_09_phase2_fall(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        cam_set_shake_ramp(10, 10);
        fighter->ground_mode = GROUND_LYING;
        fighter->step++;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Modes 8 and 9, phase 4: gets up after the motion. */
void pl_mode08_09_phase4(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->hit_side = 1;
        pl_change_state(fighter, PL_STATE_GET_UP, 0);
    }
}

/* Modes 8 and 9, phase 5: falls and lands on the feet. */
void pl_mode08_09_phase5_fall(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        pl_change_state(fighter, PL_STATE_LAND, 0);
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Moves with the motion and ends the action with it. */
void pl_wait_anim_end_move(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
        return;
    }
    pl_apply_motion_translation(fighter);
}

/* Modes 8 and 9: update, variant 0 */
void pl_mode08_09_update_v0(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_mode08_09_phase0_launch(fighter);
        break;
    case 1:
        pl_mode08_09_phase1(fighter);
        break;
    case 2:
        pl_wait_anim_end_to_state14(fighter);
        break;
    case 3:
        pl_mode08_09_phase2_fall(fighter);
        break;
    case 4:
        pl_mode08_09_phase4(fighter);
        break;
    case 5:
        pl_mode08_09_phase5_fall(fighter);
        break;
    case 6:
        pl_wait_anim_end_move(fighter);
        break;
    }
}

/* Modes 8 and 9, second button: stays at the edge until the motion ends. */
void pl_mode08_09_update_v1(Fighter *fighter)
{
    fighter->pos.y += 3.0f;
    if (pl_step_motion(fighter)) {
        fighter->held_kind = 0;
        pl_end_action_choose_state(fighter);
    }
    if (fighter->chara == CHARA_VALGAS && fighter->motion_frame == 37) {
        fighter->held_kind = 0;
        pl_end_action_choose_state(fighter);
    }
}

/* Mode 8: update by button. */
void pl_mode08_update(Fighter *fighter)
{
    switch (fighter->attack_button) {
    case ATTACK_BUTTON_X:
        pl_mode08_09_update_v0((Fighter *)fighter);
        break;
    case ATTACK_BUTTON_Y:
        pl_mode08_09_update_v1(fighter);
        break;
    }
}

/* Mode 9: enter by button. */
void pl_mode09_enter(Fighter *fighter)
{
    switch (fighter->attack_button) {
    case ATTACK_BUTTON_X:
        pl_mode08_09_enter_v0((void *)fighter);
        break;
    case ATTACK_BUTTON_Y:
        pl_mode08_09_enter_v1((void *)fighter);
        break;
    }
}

/* Mode 9: update by button. */
void pl_mode09_update(Fighter *fighter)
{
    switch (fighter->attack_button) {
    case ATTACK_BUTTON_X:
        pl_mode08_09_update_v0((Fighter *)fighter);
        break;
    case ATTACK_BUTTON_Y:
        pl_mode08_09_update_v1(fighter);
        break;
    }
}

/* Mode 11: pushes off. */
void pl_mode11_enter(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_WALL_RUN_START);
    snd_play_jump_se(fighter->slot, 1);
}

/* Mode 11 phase 0: turns around and slides at the opponent. */
void pl_mode11_phase0(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_WALL_RUN);
        fighter->motion_dirty_a = fighter->motion_dirty_b = (fighter->motion_dirty_a, 1);
        fighter->effect_flag_b = (fighter->motion_dirty_a, 1);
        fighter->effect_flag_c = (fighter->motion_dirty_a, 1);
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        pl_turn_to_opponent(fighter, 0x1555);
        if (fighter->chara != CHARA_GUNROCK) {
            pl_set_velocity_forward(fighter, 30.0f, 44);
        } else {
            pl_set_velocity_forward(fighter, 15.0f, 84);
        }
        fighter->step_up_timer = 4;
        fighter->step++;
    }
}

/* Mode 11 phase 1 */
void pl_mode11_phase1(Fighter *fighter)
{
    if (!(g_frame_counter & 3)) {
        fx_spawn_effect_at_point(fighter->slot, &fighter->pos);
    }
    if (hit_probe_step_max(fighter, 60.0f, &fighter->move_speed) == 2) {
        if (--fighter->step_up_timer == 0) {
            fighter->pos.y += fighter->move_speed;
            fighter->step_up_timer = 4;
        }
    } else {
        fighter->step_up_timer = 4;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    if (pl_step_motion(fighter) || --fighter->timer == 0) {
        pl_end_action_choose_state(fighter);
    }
}

/* Mode 11: phase dispatcher. */
void pl_mode11_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_mode11_phase0(fighter);
        break;
    case 1:
        pl_mode11_phase1(fighter);
        break;
    }
}

/* Mode 12: pushes off the front that is climbed. */
void pl_mode12_enter(Fighter *fighter)
{
    pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_WALL_AIR_START);
}

/* Mode 12 phase 0: turns around and jumps to the opponent. */
void pl_mode12_phase0(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_WALL_AIR);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        pl_turn_to_opponent(fighter, ANGLE_90);
        if (fighter->chara == CHARA_GARUDA || fighter->chara == CHARA_VALGAS) {
            pl_set_jump_to_opponent(fighter, 40.0f, -2.6f);
        } else {
            pl_set_jump_to_opponent(fighter, 35.0f, -3.5f);
        }
        fighter->step++;
    }
}

/* Mode 12 phase 1: the flight. Heavy characters land with a shock, the others on their feet if they hit. */
void pl_mode12_phase1(Fighter *fighter)
{
    pl_step_motion(fighter);
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        if (fighter->chara == CHARA_GARUDA || fighter->chara == CHARA_VALGAS) {
            pl_spawn_floor_impact(fighter);
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_WALL_AIR_END);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->step = 3;
        } else {
            if (fighter->chara == CHARA_GUNROCK) {
                pl_spawn_floor_impact(fighter);
                if (1U) { /* no effect: steers SHC's registers */
                } else
                    return;
            } else if (fighter->hit_count && pl_get_hit_count_of_opponent(fighter)) {
                pl_change_state(fighter, PL_STATE_LAND, 0);
                return;
            } else {
            }
            pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_WALL_AIR_END);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->step++;
        }
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
}

/* Ends the action with the motion. */
void pl_wait_anim_end_c(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        pl_end_action_choose_state(fighter);
    }
}

/* Mode 12 phase 3: gets up, turned around. */
void pl_mode12_phase3(Fighter *fighter)
{
    if (pl_step_motion(fighter)) {
        fighter->hit_side = 1;
        fighter->rot.y = (unsigned short)(fighter->rot.y + ANGLE_180);
        pl_change_state(fighter, PL_STATE_GET_UP, 0);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Mode 12: phase dispatcher. */
void pl_mode12_update(Fighter *fighter)
{
    switch (fighter->step) {
    case 0:
        pl_mode12_phase0(fighter);
        break;
    case 1:
        pl_mode12_phase1(fighter);
        break;
    case 2:
        pl_wait_anim_end_c(fighter);
        break;
    case 3:
        pl_mode12_phase3(fighter);
        break;
    }
}

/* Mode 13: attack against an opponent behind, by button. */
void pl_mode13_enter(Fighter *fighter)
{
    switch (fighter->attack_button) {
    case ATTACK_BUTTON_X:
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_BEHIND_X);
        break;
    case ATTACK_BUTTON_Y:
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_BEHIND_Y);
        break;
    }
    fighter->count_b = 0;
}

/* Mode 13: spawns the trails of the character's table at their frames, until the motion ends. */
void pl_mode13_update(Fighter *fighter)
{
    int side = (1 - fighter->pad_no) & 1;
    int i;
    FxRef *refs;
    FxEntry *entry;

    fighter->count_b++;
    switch (fighter->attack_button) {
    case ATTACK_BUTTON_X:
        refs = k_pl_mode13_fx_refs[fighter->chara][side][0];
        for (i = 0; i < 2; i++) {
            if (refs[i].idx >= 0) {
                entry = &k_pl_mode13_fx_entries[refs[i].idx];
                if (entry->frame == fighter->count_b) {
                    fx_spawn_on_player_part(fighter->slot, 0, entry->f4, refs[i].part, entry->f2,
                                            82, &entry->pos, &entry->rot);
                }
            }
        }
        break;
    case ATTACK_BUTTON_Y:
        refs = k_pl_mode13_fx_refs[fighter->chara][side][1];
        for (i = 0; i < 2; i++) {
            if (refs[i].idx >= 0) {
                entry = &k_pl_mode13_fx_entries[refs[i].idx];
                if (entry->frame == fighter->count_b) {
                    fx_spawn_on_player_part(fighter->slot, 0, entry->f4, refs[i].part, entry->f2,
                                            82, &entry->pos, &entry->rot);
                }
            }
        }
        break;
    }
    pl_step_motion(fighter);
    pl_apply_motion_translation(fighter);
    if (fighter->key_flags) {
        pl_end_action_choose_state(fighter);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
    }
}

/* Mode 14: attack while getting up, from the front or from the back. */
void pl_mode14_enter(Fighter *fighter)
{
    if (fighter->hit_side) {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_GET_UP_ATTACK_FRONT);
    } else {
        pl_start_motion(fighter, MOT_BANK_ATTACK, MOT_GET_UP_ATTACK_BACK);
    }
}
