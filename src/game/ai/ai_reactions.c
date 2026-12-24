/* @unit 0c08c864-0c08d644 -extra=a=400 */
/* AI of the last boss (Valgas in his second form) and the sounds of his motions. It is separate from the script AI
   of ai_core.c: a slot is in state 0 (waits and approaches), 1 (plays an attack script chosen by distance) or 2
   (plays a reaction to something the opponent did), and byte scripts run one of five modes at a time. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    signed char st[4]; /* 0x00: state, phase, step, unused */
    signed char id; /* 0x04 */
    signed char mode; /* 0x05 */
    signed char prev_mode; /* 0x06 */
    signed char entry; /* 0x07 */
    signed char row; /* 0x08 */
    signed char dist; /* 0x09 */
    signed char target_dist; /* 0x0A */
    signed char dir_row; /* 0x0B */
    short timer; /* 0x0C */
    short range; /* 0x0E */
    signed char *script; /* 0x10 */
    int pad1; /* 0x14 */
    int pad2; /* 0x18 */
    signed char count; /* 0x1C */
    signed char flags; /* 0x1D */
    signed char busy; /* 0x1E */
    signed char reaction; /* 0x1F */
    short health; /* 0x20 */
    short f22;
} React;
extern React g_ai_react_slots[2];
extern void (*k_ai_slot_state0_handlers[])(React *s, Fighter *p);
extern void (*k_ai_slot_update_handlers[])(React *s, Fighter *p);
extern int pl_rel_angle_to_linked(Fighter *p);
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
#define SET_MODE(s, m)          \
    (s)->prev_mode = (s)->mode; \
    (s)->mode = (m);            \
    (s)->st[2] = 0;             \
    (s)->st[3] = 0

/* Plays the boss sounds by motion and frame */
void pl_boss_play_motion_sounds(Fighter *fighter)
{
    if (fighter->sfx_off == 1) {
        return;
    }
    pl_play_common_motion_sounds(fighter);
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_ATTACK, 0):
    case MOTION(MOT_BANK_ATTACK, 1):
        pl_play_side_se_at_frame(fighter, 7, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, 14):
        pl_play_side_se_at_frame(fighter, 9, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, 15):
        pl_play_side_se_at_frame(fighter, 9, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, 2):
        pl_play_side_se_at_frame(fighter, 23, 12);
        break;
    case MOTION(MOT_BANK_ATTACK, 3):
        pl_play_side_se_at_frame(fighter, 16, 12);
        break;
    case MOTION(MOT_BANK_ATTACK, 16):
        pl_play_side_se_at_frame(fighter, 2, 12);
        break;
    case MOTION(MOT_BANK_ATTACK, 17):
        pl_play_side_se_at_frame(fighter, 9, 12);
        break;
    case MOTION(MOT_BANK_ATTACK, 7):
        pl_play_side_se_at_frame(fighter, 0, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, 8):
        pl_play_side_se_at_frame(fighter, 0, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, 9):
        pl_play_side_se_at_frame(fighter, 0, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, 11):
        pl_play_side_se_at_frame(fighter, 0, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_side_se_at_frame(fighter, 0, 11);
        break;
    case MOTION(MOT_BANK_ATTACK, 13):
        pl_play_side_se_at_frame(fighter, 0, 11);
        break;
    case MOTION(MOT_BANK_POWER, 1):
        pl_play_side_se_at_frame(fighter, 54, 11);
        pl_play_side_se_at_frame(fighter, 114, 11);
        break;
    case MOTION(MOT_BANK_POWER, 5):
        pl_play_side_se_at_frame(fighter, 15, 11);
        pl_play_side_se_at_frame(fighter, 100, 12);
        break;
    case MOTION(MOT_BANK_POWER, 2):
        pl_play_side_se_at_frame(fighter, 20, 10);
        break;
    case MOTION(MOT_BANK_POWER, 3):
        pl_play_side_se_at_frame(fighter, 20, 10);
        break;
    case MOTION(MOT_BANK_POWER, 4):
        pl_play_side_se_at_frame(fighter, 35, 11);
        pl_play_side_se_at_frame(fighter, 62, 11);
        pl_play_side_se_at_frame(fighter, 94, 12);
        break;
    }
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_ATTACK, 0):
    case MOTION(MOT_BANK_ATTACK, 1):
    case MOTION(MOT_BANK_ATTACK, 14):
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 15):
        pl_play_voice_at_frame(fighter, 0, 4);
        break;
    case MOTION(MOT_BANK_ATTACK, 8):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 9):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 11):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 12):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 13):
        pl_play_voice_at_frame(fighter, 0, 6);
        break;
    case MOTION(MOT_BANK_ATTACK, 96):
        pl_play_voice_at_frame(fighter, 40, 53);
        break;
    case MOTION(MOT_BANK_ATTACK, 99):
        pl_play_voice_at_frame(fighter, 0, 48);
        break;
    case MOTION(MOT_BANK_ATTACK, 102):
        pl_play_voice_at_frame(fighter, 24, 51);
        pl_play_voice_at_frame(fighter, 58, 52);
        break;
    case MOTION(MOT_BANK_POWER, 0):
        pl_play_voice_at_frame(fighter, 42, 6);
        break;
    case MOTION(MOT_BANK_POWER, 1):
        pl_play_voice_at_frame(fighter, 54, 5);
        pl_play_voice_at_frame(fighter, 114, 5);
        break;
    case MOTION(MOT_BANK_POWER, 5):
        pl_play_voice_at_frame(fighter, 15, 5);
        pl_play_voice_at_frame(fighter, 100, 6);
        break;
    case MOTION(MOT_BANK_POWER, 2):
        pl_play_voice_at_frame(fighter, 0, 3);
        break;
    case MOTION(MOT_BANK_POWER, 3):
        pl_play_voice_at_frame(fighter, 0, 3);
        break;
    case MOTION(MOT_BANK_POWER, 4):
        pl_play_voice_at_frame(fighter, 94, 5);
        break;
    }
}

/* Clears the slot for a new round. */
void ai_reset_slot(Fighter *fighter)
{
    React *react;

    react = &g_ai_react_slots[fighter->slot];
    memset(react, 0, sizeof(React));
    react->prev_mode = 99;
    react->id = fighter->slot;
    react->mode = 0;
}

/* Turns the difficulty (the last boss starts at 20) into a tier from 0 to 2. */
signed char ai_difficulty_tier(void)
{
    signed char level;

    level = g_ai_difficulty_level[0] - 20;
    if (level < 0) {
        level = 0;
    }
    if (level > 11) {
        level = 11;
    }
    level = (level >> 2) & 3;
    return level;
}

/* Distance on the ground. */
float ai_dist_to_opponent(Fighter *fighter)
{
    Vec3 to_opponent;
    float x, z;

    math_vec3_sub(&to_opponent, &fighter->pos, &fighter->opponent->pos);
    return math_signed_sqrt((x = to_opponent.x) * x + (z = to_opponent.z) * z);
}

/* Distance class: 0 to 3 for an opponent in front (below 400, 600, 900, 1500), 4 for one near but not in front, 5
   for far away. */
signed char ai_dist_class(Fighter *fighter)
{
    int angle;
    float dist;
    Vec3 unused;

    angle = pl_rel_angle_to_linked(fighter);
    dist = ai_dist_to_opponent(fighter);
    if ((unsigned short)(angle + 0x271C) > 0x4E38) {
        if (dist < 700.0f) {
            return 4;
        }
    } else {
        if (dist < 400.0f) {
            return 0;
        }
        if (dist < 600.0f) {
            return 1;
        }
        if (dist < 900.0f) {
            return 2;
        }
        if (dist < 1500.0f) {
            return 3;
        }
    }
    return 5;
}

/* Picks one of 16 entries for the distance class and the health row. */
void ai_select_variant_script(React *react, Fighter *fighter)
{
    signed char(*rows)[16];
    signed char **scripts;

    react->dist = ai_dist_class(fighter);
    rows = k_ai_variant_rows_by_dist[react->dist];
    react->entry = rows[react->row][RAND(16)];
    scripts = k_ai_variant_scripts_by_dist[react->dist];
    react->script = scripts[react->entry];
}

/* True with the chance (of 32) that a table gives for the difficulty. */
signed char ai_roll_chance(React *react, unsigned char *chances)
{
    unsigned char roll;

    roll = RAND(32);
    if (roll < chances[(g_ai_difficulty_level[0] - 20) % 12]) {
        return 1;
    }
    return 0;
}

/* Chooses the AI script row from the health difference */
signed char ai_select_script_row_by_health(React *react, Fighter *fighter)
{
    signed char row_by_hp, row_by_gap, old;
    short diff;

    if (react->busy == 0) {
        row_by_hp = k_ai_script_row_by_health[-(g_7f304d[0] / 10)];
        diff = fighter->hp - fighter->opponent->hp + 240;
        row_by_gap = k_ai_script_row_by_health_gap[20 - diff / 24];
        if (row_by_hp < row_by_gap) {
            row_by_hp = row_by_gap;
        }
        old = react->row;
        react->row = row_by_hp % 4;
        if (react->row != old) {
            return 1;
        }
    }
    return 0;
}

/* Pad direction toward the opponent as the camera shows it; row 1 of the table leads around the opponent. */
int ai_lookup_dir_sector(Fighter *fighter, signed char row)
{
    Vec3 to_opponent;
    int angle;

    math_vec3_sub(&to_opponent, &fighter->opponent->pos, &fighter->pos);
    if (to_opponent.z == 0.0f) {
        to_opponent.z = 0.0001f;
    }
    angle = math_atan_angle16(to_opponent.x / to_opponent.z);
    if (to_opponent.z < 0.0f) {
        angle += ANGLE_180;
    }
    angle = (unsigned short)angle - g_cam_yaw16;
    angle = (unsigned short)(angle + 0x1000) / ANGLE_45 & 7;
    return k_ai_dir_sector_angles[row][angle];
}

/* Reaction 0: Ayame uses her character action. Always answered, in another way from the fourth time on. */
signed char ai_reaction_check_0(React *react, Fighter *fighter)
{
    if (fighter->opponent->chara == CHARA_AYAME) {
        if (!(react->flags & 1)) {
            if (fighter->opponent->state_id == PL_STATE_CHAR_ACTION) {
                react->flags |= 1;
                react->st[0] = 2;
                react->st[1] = 0;
                react->st[2] = 0;
                react->st[3] = 0;
                react->reaction = 0;
                if (++react->count <= 3) {
                    react->script = k_ai_reaction0_script_first;
                } else {
                    react->script = k_ai_reaction0_script_repeat;
                }
                return 1;
            }
        }
    }
    return 0;
}

/* Reaction 1: the opponent is stunned. */
int ai_reaction_check_1(React *react, Fighter *fighter)
{
    if (!(react->flags & 2) && fighter->opponent->state_id == PL_STATE_STUN) {
        react->flags |= 2;
        if (ai_roll_chance(react, k_ai_reaction1_chances)) {
            react->st[0] = 2;
            react->st[1] = 0;
            react->st[2] = 0;
            react->st[3] = 0;
            react->reaction = 1;
            react->busy = 1;
            react->script = k_ai_reaction1_scripts_by_dist[ai_dist_class(fighter)];
            return 1;
        }
    }
    return 0;
}

/* Reaction 2: the opponent has begun its power change. */
signed char ai_reaction_check_2(React *react, Fighter *fighter)
{
    Fighter *opp;

    if (!(react->flags & 4)) {
        opp = fighter->opponent;
        if (opp->state_id == PL_STATE_POWER_CHANGE && opp->step) {
            react->flags |= 4;
            if (ai_roll_chance(react, k_ai_reaction2_chances)) {
                react->st[0] = 2;
                react->st[1] = 0;
                react->st[2] = 0;
                react->st[3] = 0;
                react->reaction = 2;
                react->busy = 1;
                react->script = k_ai_reaction2_scripts_by_dist[ai_dist_class(fighter)];
                return 1;
            }
        }
    }
    return 0;
}

/* Reaction 3: he lost health to someone far away. Each reaction sets its bit in flags, so that it is tried only
   once. */
signed char ai_reaction_check_3(React *react, Fighter *fighter)
{
    short old;

    old = react->health;
    react->health = fighter->hp;
    if (react->flags & 8) {
        return 0;
    }
    if (ai_dist_class(fighter) != 5) {
        return 0;
    }
    if (old == fighter->hp) {
        return 0;
    }
    {
        react->flags |= 8;
        if (ai_roll_chance(react, k_ai_reaction3_chances)) {
            react->st[0] = 2;
            react->st[1] = 0;
            react->st[2] = 0;
            react->st[3] = 0;
            react->reaction = 3;
            react->busy = 1;
            react->script = k_ai_reaction3_scripts[RAND(4)];
            return 1;
        }
    }
    return 0;
}

/* Tries the four reactions in order while he stands or walks and is not busy with one. */
void ai_pick_reaction(React *react, Fighter *fighter)
{
    int state;

    if (react->busy) {
        return;
    }
    state = fighter->state_id;
    if (state == 0 || state == 2) {
        if (ai_reaction_check_0(react, fighter)) {
            return;
        }
        if (ai_reaction_check_1(react, fighter)) {
            return;
        }
        if (ai_reaction_check_2(react, fighter)) {
            return;
        }
        if (ai_reaction_check_3(react, fighter)) {
            return;
        }
    }
}

/* Mode 0: stands until the timer ends or the distance class changes. */
void ai_reaction_mode0(React *react, Fighter *fighter)
{
    switch (react->st[2]) {
    case 0:
        fighter->held = 0;
        react->st[2]++;
        if (!react->timer) {
            react->timer = k_ai_reaction_mode0_timers[ai_difficulty_tier()][RAND(16)];
        }
        react->target_dist = ai_dist_class(fighter);
    case 1:
        if (--react->timer == 0 || react->target_dist != ai_dist_class(fighter)) {
            react->st[1] = 1;
        }
        break;
    }
}

/* Mode 1: walks until the wanted distance class is reached or the timer ends. */
void ai_reaction_mode1(React *react, Fighter *fighter)
{
    switch (react->st[2]) {
    case 0:
        react->st[2]++;
        if (!react->timer) {
            react->timer = k_ai_reaction_mode1_timers[ai_dist_class(fighter)][RAND(16)];
        }
        react->target_dist = k_ai_reaction1_target_dists[RAND(16)];
        break;
    case 1:
        if (--react->timer == 0 || react->target_dist >= ai_dist_class(fighter)) {
            react->st[1] = 1;
        } else {
            fighter->held = ai_lookup_dir_sector(fighter, react->dir_row);
        }
        break;
    }
}

/* Mode 2: attacks with one button, presses a second one after `timer` frames, and waits for the end of the power
   attack. */
void ai_reaction_mode2(React *react, Fighter *fighter)
{
    switch (react->st[2]) {
    case 0:
        react->st[2]++;
        fighter->pressed = react->pad1;
        fighter->held = react->pad1;
        break;
    case 1:
        if (react->timer != 0) {
            if (--react->timer == 0) {
                fighter->pressed = react->pad2;
                fighter->held = react->pad2;
            }
        }
        if (fighter->state_id != PL_STATE_SPECIAL) {
            react->st[1] = 1;
        }
        break;
    }
}

/* Mode 3: waits for a time by health row plus a random part. */
void ai_reaction_mode3(React *react, Fighter *fighter)
{
    switch (react->st[2]) {
    case 0:
        react->st[2]++;
        react->timer += RAND(react->range) + k_ai_reaction3_timers[react->row] + 1;
        break;
    case 1:
        if (--react->timer == 0) {
            react->st[1] = 1;
        }
        break;
    }
}

/* Mode 4: uses the character action and waits for its end. */
void ai_reaction_mode4(React *react, Fighter *fighter)
{
    switch (react->st[2]) {
    case 0:
        react->st[2]++;
        fighter->shoulder_mode = 2;
        break;
    case 1:
        if (fighter->state_id != PL_STATE_CHAR_ACTION) {
            react->st[1] = 1;
        }
        break;
    }
}

/* Reads the byte script up to the next command that takes time. 0 stand, 1 and 10 walk toward or around the
   opponent, 2 attack (two pad masks with a delay), 4 pause, 6 character action; each has its arguments behind it.
   3 and 5 roll for a new attack script, with a chance by difficulty or by distance. 7, 8 and 9 set or clear the
   busy mark and the reaction flags. Anything else returns to state 0. */
void ai_run_reaction_script(React *react)
{
    signed char *script;
    signed char more;

    script = react->script;
    do {
        more = 0;
        switch (*script++) {
        case 0:
            react->timer = (script[0] << 8) | script[1];
            script += 2;
            SET_MODE(react, 0);
            break;
        case 1:
            react->timer = (script[0] << 8) | script[1];
            script += 2;
            react->dir_row = 0;
            SET_MODE(react, 1);
            break;
        case 10:
            react->timer = (script[0] << 8) | script[1];
            script += 2;
            react->dir_row = 1;
            SET_MODE(react, 1);
            break;
        case 2:
            react->pad1 = k_ai_reaction_pad_masks[*script++];
            react->timer = (script[0] << 8) | script[1];
            script += 2;
            react->pad2 = k_ai_reaction_pad_masks[*script++];
            SET_MODE(react, 2);
            break;
        case 3:
            if (ai_roll_chance(react, k_ai_reaction_script_chances)) {
                react->st[0] = 1;
                react->st[1] = 0;
                react->st[2] = 0;
                react->st[3] = 0;
            } else {
                more = 1;
            }
            break;
        case 5:
            if (ai_roll_chance(react, k_ai_reaction_chances_by_dist[react->dist])) {
                react->st[0] = 1;
                react->st[1] = 0;
                react->st[2] = 0;
                react->st[3] = 0;
            } else {
                react->st[0] = 0;
                react->st[1] = 0;
                react->st[2] = 0;
                react->st[3] = 0;
                react->flags = 0;
                react->busy = 0;
            }
            break;
        case 4:
            react->timer = *script++;
            react->range = *script++;
            SET_MODE(react, 3);
            break;
        case 6:
            SET_MODE(react, 4);
            break;
        case 7:
            react->busy = 1;
            more = 1;
            break;
        case 8:
            react->busy = 0;
            more = 1;
            break;
        case 9:
            react->flags = 0;
            react->busy = 0;
            more = 1;
            break;
        default:
            react->st[0] = 0;
            react->st[1] = 0;
            react->st[2] = 0;
            react->st[3] = 0;
            react->flags = 0;
            react->busy = 0;
            break;
        }
    } while (more);
    react->script = script;
}

/* State 0: runs the wait script. New commands are read when the mode is done (st[1] = 1). */
void ai_slot_state0_update(React *react, Fighter *fighter)
{
    switch (react->st[1]) {
    case 0:
        react->st[1]++;
        react->script = k_ai_state0_script_wait;
    case 1:
        react->st[1]++;
        if (ai_select_script_row_by_health(react, fighter)) {
            react->script = k_ai_state0_script_wait;
        }
        ai_run_reaction_script(react);
        break;
    case 2:
        k_ai_slot_state0_handlers[react->mode](react, fighter);
        break;
    }
}

/* State 1: runs an attack script. Another one is chosen when the health row or the distance class no longer fits. */
void ai_slot_state1_update(React *react, Fighter *fighter)
{
    signed char dist_class;

    switch (react->st[1]) {
    case 0:
        react->st[1]++;
        ai_select_variant_script(react, fighter);
    case 1:
        react->st[1]++;
        if (ai_select_script_row_by_health(react, fighter)) {
            ai_select_variant_script(react, fighter);
        }
        dist_class = ai_dist_class(fighter);
        if (react->dist == 4) {
            if (dist_class < 4) {
                ai_select_variant_script(react, fighter);
            }
        } else if (react->dist == 5) {
            if (dist_class < 5) {
                ai_select_variant_script(react, fighter);
            }
        } else if (react->dist < dist_class) {
            ai_select_variant_script(react, fighter);
        }
        ai_run_reaction_script(react);
        break;
    case 2:
        k_ai_slot_state0_handlers[react->mode](react, fighter);
        break;
    }
}

/* State 2: runs a reaction script to its end. */
void ai_slot_state2_update(React *react, Fighter *fighter)
{
    switch (react->st[1]) {
    case 0:
        react->st[1]++;
    case 1:
        react->st[1]++;
        ai_run_reaction_script(react);
        break;
    case 2:
        k_ai_slot_state0_handlers[react->mode](react, fighter);
        break;
    }
}

/* One AI frame of the last boss; does nothing outside the fight and during hit stop. */
void ai_update_slot(Fighter *fighter)
{
    React *react;

    if (game_is_battle_active() && fighter->hitstop == 0) {
        react = &g_ai_react_slots[fighter->slot];
        fighter->held = 0;
        fighter->pressed = 0;
        fighter->shoulder_mode = 0;
        ai_pick_reaction(react, fighter);
        if (0U) { /* no effect: steers SHC's registers */
            fighter = 0;
        }
        k_ai_slot_update_handlers[react->st[0]](react, fighter);
    }
}
