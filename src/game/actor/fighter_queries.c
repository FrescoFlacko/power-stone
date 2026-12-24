/* @unit 0c09b7a4-0c09c974 -macsave=1 -extra=a=400 */
/* Small functions about a fighter: vibration, hand and face models, hit effects, combo counter and held items. */

#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    unsigned short motion;
    unsigned char frame;
    signed char a, b, c;
} VibEnt;

typedef struct {
    unsigned char v[1];
} VibByte;

typedef struct {
    float near, mid, far;
} DistRec;

extern Fighter g_players[2];
extern VibByte k_vib_preset_byte_a;
extern VibByte k_vib_preset_byte_b;
extern VibByte k_vib_custom_byte_a;
extern VibByte k_vib_custom_byte_b;
extern short g_pl_hit_freeze_timer;
extern DistRec k_pl_distance_ranges_by_char[];

extern int vib_port_has_vibration(int h);
extern int game_is_battle_active(void);
extern void pdVibSetStopTime(int h, char *a, char *b, int n);
extern void pdVibStart(int h, signed char *a, int n);
extern void pdVibMxStop(int h);
extern void obj_clear_slot_contact(int id);
extern void obj_collect_slot_contacts(Fighter *p);
extern void pl_change_state(Fighter *p, int st, int f);
extern void fx_spawn_ground_burst(Vec3 *pos, int n);
extern void fx_spawn_eight_point_effect(int id, Vec3 *pos);
extern void snd_play_floor_land_se(int id, int n);
extern void fx_spawn_double_ring(int id, Vec3 *pos);
extern void snd_play_floor_impact_se(int id, int n);
extern void fxslot_start_dim(int n);
extern void fx_spawn_hit_freeze_sprites(GameObject *, signed char);
extern void snd_play_side_se(int id, int se);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);

/* Prepares vibration `preset` for the player's pad, if a vibration unit is there. It starts in pl_vib_update, one
   frame later. */
void pl_vib_start_preset(register Fighter *fighter, char preset)
{
    struct {
        VibByte b, p1[3];
        VibByte a, p5[3];
    } w;
    int i = 0;
    unsigned char *bytes;

    w.a = k_vib_preset_byte_a;
    bytes = (unsigned char *)&w;
    w.b = k_vib_preset_byte_b;
    if (!g_vib_disabled && game_is_battle_active() && !fighter->cpu_controlled) {
        if (vib_port_has_vibration(g_vib_handles[fighter->slot][i]) == 0) {
            i++;
            if (vib_port_has_vibration(g_vib_handles[fighter->slot][i]) == 0) {
                return;
            }
        }
        fighter->vib_param[0] = 1;
        fighter->vib_param[1] = 1;
        fighter->vib_param[2] = k_vib_presets[preset][0];
        fighter->vib_param[3] = k_vib_presets[preset][1];
        fighter->vib_param[4] = 0;
        *bytes = k_vib_presets[preset][2];
        pdVibSetStopTime(g_vib_handles[fighter->slot][i], (char *)&w.a, (char *)bytes, 1);
        fighter->vib_start_delay = 2;
        fighter->vib_stop_timer = k_vib_presets[preset][2];
    }
}

/* The same with given strength, frequency and time. */
void pl_vib_start_custom(Fighter *fighter, char x, char y, char time)
{
    struct {
        VibByte b, p1[3];
        VibByte a, p5[3];
    } w;
    int i = 0;
    unsigned char *bytes;

    w.a = k_vib_custom_byte_a;
    bytes = (unsigned char *)&w;
    w.b = k_vib_custom_byte_b;
    if (!g_vib_disabled && !fighter->cpu_controlled) {
        if (vib_port_has_vibration(g_vib_handles[fighter->slot][i]) == 0) {
            i++;
            if (vib_port_has_vibration(g_vib_handles[fighter->slot][i]) == 0) {
                return;
            }
        }
        fighter->vib_param[0] = 1;
        fighter->vib_param[1] = 1;
        fighter->vib_param[2] = x;
        fighter->vib_param[3] = y;
        fighter->vib_param[4] = 0;
        *bytes = 255;
        pdVibSetStopTime(g_vib_handles[fighter->slot][i], (char *)&w.a.v[0], (char *)bytes, 1);
        fighter->vib_start_delay = 2;
        fighter->vib_stop_timer = time;
    }
}

/* Starts a prepared vibration and stops it when its time is over. */
void pl_vib_update(Fighter *fighter)
{
    int i = 0;

    if (fighter->vib_start_delay) {
        if ((unsigned char)--fighter->vib_start_delay == 0 && fighter->cpu_controlled == 0) {
            if (vib_port_has_vibration(g_vib_handles[fighter->slot][i]) == 0) {
                i++;
                if (vib_port_has_vibration(g_vib_handles[fighter->slot][i]) == 0) {
                    return;
                }
            }
            if (g_vib_disabled == 0) {
                pdVibStart(g_vib_handles[fighter->slot][i], fighter->vib_param, 1);
            }
        }
    }
    if (fighter->vib_stop_timer) {
        if ((unsigned char)--fighter->vib_stop_timer == 0 && fighter->cpu_controlled == 0) {
            if (vib_port_has_vibration(g_vib_handles[fighter->slot][i]) == 0) {
                i++;
                if (vib_port_has_vibration(g_vib_handles[fighter->slot][i]) == 0) {
                    return;
                }
            }
            pdVibMxStop(g_vib_handles[fighter->slot][i]);
        }
    }
}

/* Stops the vibration of a player. */
void pl_vib_stop(Fighter *fighter)
{
    int i = 0;

    if (fighter->cpu_controlled == 0) {
        if (vib_port_has_vibration(g_vib_handles[fighter->slot][i]) == 0) {
            i++;
            if (vib_port_has_vibration(g_vib_handles[fighter->slot][i]) == 0) {
                return;
            }
        }
        pdVibMxStop(g_vib_handles[fighter->slot][i]);
    }
}

/* Stops all vibration units. */
void vib_stop_all(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (vib_port_has_vibration(g_vib_handles[i][0])) {
            pdVibMxStop(g_vib_handles[i][0]);
        }
        if (vib_port_has_vibration(g_vib_handles[i][1])) {
            pdVibMxStop(g_vib_handles[i][1]);
        }
    }
}

/* Tests whether any vibration unit is connected. */
int vib_is_any_active(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (vib_port_has_vibration(g_vib_handles[i][0])) {
            return 1;
        }
        if (vib_port_has_vibration(g_vib_handles[i][1])) {
            return 1;
        }
    }
    return 0;
}

/* Changes hand and face models from a motion and frame table */
void pl_apply_part_changes_by_motion(Fighter *fighter, VibEnt *changes)
{
    int i;

    for (i = 0; changes[i].motion != 0x999; i++) {
        if (changes[i].motion == (fighter->motion_bank << 8) + fighter->motion_id) {
            if (changes[i].frame == fighter->motion_frame) {
                fighter->effect_flag_b = changes[i].a;
                fighter->effect_flag_c = changes[i].b;
                if (fighter->power_form == 0) {
                    fighter->effect_flag_a = changes[i].c;
                }
            }
        }
    }
}

/* Sets face and hand models from a per-character table */
void pl_set_hand_face_by_char(Fighter *fighter, signed char (*table)[3])
{
    fighter->effect_flag_a = table[fighter->chara][0];
    fighter->effect_flag_b = table[fighter->chara][1];
    fighter->effect_flag_c = table[fighter->chara][2];
}

/* Sets face and hand models from a per-character table after a frame */
void pl_set_hand_face_by_char_at_frame(Fighter *fighter, char frame, signed char (*flags_tab)[3])
{
    if (fighter->motion_frame >= frame) {
        fighter->effect_flag_a = flags_tab[fighter->chara][0];
        fighter->effect_flag_b = flags_tab[fighter->chara][1];
        fighter->effect_flag_c = flags_tab[fighter->chara][2];
    }
}

/* Chooses face and hand models by the current motion */
void pl_update_hand_face_by_motion(Fighter *fighter)
{
    switch ((fighter->motion_bank << 8) + fighter->motion_id) {
    case MOTION(MOT_BANK_COMMON, MOT_STRIKE_RUN_START):
    case MOTION(MOT_BANK_COMMON, 79):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_motion_24e);
        break;
    case MOTION(MOT_BANK_COMMON, 80):
    case MOTION(MOT_BANK_COMMON, MOT_BURST_IDLE):
    case MOTION(MOT_BANK_COMMON, MOT_BURST_WALK):
    case MOTION(MOT_BANK_COMMON, MOT_BURST_JUMP_START):
    case MOTION(MOT_BANK_COMMON, MOT_BURST_FALL):
    case MOTION(MOT_BANK_COMMON, MOT_BURST_LAND):
    case MOTION(MOT_BANK_COMMON, MOT_BURST_USE):
    case MOTION(MOT_BANK_COMMON, MOT_BURST_USE_NEXT):
    case MOTION(MOT_BANK_COMMON, MOT_BURST_USE_AIR):
    case MOTION(MOT_BANK_COMMON, MOT_BURST_USE_AIR_NEXT):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_motion_250);
        break;
    case MOTION(MOT_BANK_COMMON, 54):
    case MOTION(MOT_BANK_COMMON, MOT_GUARD_IDLE):
    case MOTION(MOT_BANK_COMMON, MOT_GUARD_WALK):
    case MOTION(MOT_BANK_COMMON, MOT_GUARD_RUN_START):
    case MOTION(MOT_BANK_COMMON, MOT_GUARD_RUN):
    case MOTION(MOT_BANK_COMMON, MOT_GUARD_RUN_STOP):
    case MOTION(MOT_BANK_COMMON, MOT_POLE_PULL_START):
    case MOTION(MOT_BANK_COMMON, MOT_POLE_PULL):
    case MOTION(MOT_BANK_COMMON, MOT_GUARD_JUMP_START):
    case MOTION(MOT_BANK_COMMON, MOT_GUARD_FALL):
    case MOTION(MOT_BANK_COMMON, 94):
    case MOTION(MOT_BANK_COMMON, MOT_GUARD_LAND):
    case MOTION(MOT_BANK_COMMON, 103):
    case MOTION(MOT_BANK_COMMON, MOT_AUTO_IDLE):
    case MOTION(MOT_BANK_COMMON, MOT_AUTO_WALK):
    case MOTION(MOT_BANK_COMMON, MOT_AUTO_JUMP_START):
    case MOTION(MOT_BANK_COMMON, MOT_AUTO_FALL):
    case MOTION(MOT_BANK_COMMON, MOT_GUARD_BLOCK):
    case MOTION(MOT_BANK_COMMON, MOT_GUARD_BLOCK_NEXT):
    case MOTION(MOT_BANK_COMMON, MOT_GUARD_BLOCK_AIR):
    case MOTION(MOT_BANK_COMMON, MOT_GUARD_BLOCK_AIR_NEXT):
    case MOTION(MOT_BANK_COMMON, MOT_AUTO_LAND):
    case MOTION(MOT_BANK_COMMON, MOT_AUTO_USE):
    case MOTION(MOT_BANK_COMMON, MOT_AUTO_USE_NEXT):
    case MOTION(MOT_BANK_COMMON, MOT_AUTO_USE_AIR):
    case MOTION(MOT_BANK_COMMON, MOT_AUTO_USE_AIR_NEXT):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_motion_236);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_IDLE):
    case MOTION(MOT_BANK_COMMON, 30):
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_WALK):
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_JUMP_START):
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_FALL):
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_LAND):
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_RUN_START):
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_RUN):
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_RUN_STOP):
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_USE):
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_USE_NEXT):
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_USE_AIR):
    case MOTION(MOT_BANK_COMMON, MOT_STRETCH_USE_AIR_NEXT):
    case MOTION(MOT_BANK_COMMON, MOT_SWING_IDLE):
    case MOTION(MOT_BANK_COMMON, 195):
    case MOTION(MOT_BANK_COMMON, MOT_SWING_WALK):
    case MOTION(MOT_BANK_COMMON, MOT_SWING_USE):
    case MOTION(MOT_BANK_COMMON, MOT_SWING_JUMP_START):
    case MOTION(MOT_BANK_COMMON, MOT_SWING_FALL):
    case MOTION(MOT_BANK_COMMON, MOT_SWING_LAND):
    case MOTION(MOT_BANK_COMMON, MOT_SWING_USE_AIR):
    case MOTION(MOT_BANK_COMMON, MOT_SWING_RUN_START):
    case MOTION(MOT_BANK_COMMON, MOT_SWING_RUN):
    case MOTION(MOT_BANK_COMMON, MOT_SWING_RUN_STOP):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_motion_21a);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_HANG_GRAB):
    case MOTION(MOT_BANK_COMMON, MOT_HANG):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_motion_2cf);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_HANG_MOVE):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_motion_2d1);
        pl_set_hand_face_by_char_at_frame(fighter, 19, k_hand_faces_motion_2d1_frame19);
        pl_set_hand_face_by_char_at_frame(fighter, 38, k_hand_faces_motion_2d1_frame38);
        pl_set_hand_face_by_char_at_frame(fighter, 39, k_hand_faces_motion_2d1);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_CLIMB_GRAB):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_motion_2d3);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_CLIMB_HOLD):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_motion_2d4);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_CLIMB_FRONT_GRAB):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_motion_2d7);
        pl_set_hand_face_by_char_at_frame(fighter, 7, k_hand_faces_motion_2d7_frame7);
        pl_set_hand_face_by_char_at_frame(fighter, 10, k_hand_faces_motion_2d7_frame10);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_CLIMB_FRONT_HOLD):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_motion_2d8);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_CLIMB_FRONT_UP):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_motion_2d9);
        pl_set_hand_face_by_char_at_frame(fighter, 1, k_hand_faces_motion_2d9_frame1);
        pl_set_hand_face_by_char_at_frame(fighter, 12, k_hand_faces_motion_2d9_frame12);
        pl_set_hand_face_by_char_at_frame(fighter, 13, k_hand_faces_motion_2d9_frame13);
        break;
    case MOTION(MOT_BANK_COMMON, MOT_CLIMB_FRONT_DOWN):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_motion_2da);
        pl_set_hand_face_by_char_at_frame(fighter, 1, k_hand_faces_motion_2da_frame1);
        pl_set_hand_face_by_char_at_frame(fighter, 12, k_hand_faces_motion_2da_frame12);
        pl_set_hand_face_by_char_at_frame(fighter, 13, k_hand_faces_motion_2da_frame13);
        break;
    case MOTION(MOT_BANK_COMMON, 219):
    case MOTION(MOT_BANK_COMMON, MOT_CARRY_IDLE):
    case MOTION(MOT_BANK_COMMON, MOT_CARRY_WALK):
    case MOTION(MOT_BANK_COMMON, MOT_CARRY_JUMP_START):
    case MOTION(MOT_BANK_COMMON, MOT_CARRY_FALL):
    case MOTION(MOT_BANK_COMMON, MOT_CARRY_LAND):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_motion_2db);
        break;
    case MOTION(MOT_BANK_COMMON, 229):
    case MOTION(MOT_BANK_COMMON, MOT_BOMB_IDLE):
    case MOTION(MOT_BANK_COMMON, MOT_BOMB_WALK):
    case MOTION(MOT_BANK_COMMON, MOT_BOMB_JUMP_START):
    case MOTION(MOT_BANK_COMMON, MOT_BOMB_FALL):
    case MOTION(MOT_BANK_COMMON, MOT_BOMB_LAND):
    case MOTION(MOT_BANK_COMMON, MOT_BOMB_USE):
    case MOTION(MOT_BANK_COMMON, MOT_BOMB_USE_AIR):
    case MOTION(MOT_BANK_COMMON, 237):
    case MOTION(MOT_BANK_COMMON, MOT_GUN_IDLE):
    case MOTION(MOT_BANK_COMMON, MOT_GUN_WALK):
    case MOTION(MOT_BANK_COMMON, MOT_GUN_JUMP_START):
    case MOTION(MOT_BANK_COMMON, MOT_GUN_FALL):
    case MOTION(MOT_BANK_COMMON, MOT_GUN_LAND):
    case MOTION(MOT_BANK_COMMON, MOT_RECOIL_GUN_USE):
    case MOTION(MOT_BANK_COMMON, MOT_RECOIL_GUN_USE_AIR):
    case MOTION(MOT_BANK_COMMON, MOT_STREAM_GUN_USE):
    case MOTION(MOT_BANK_COMMON, MOT_STREAM_GUN_USE_AIR):
    case MOTION(MOT_BANK_COMMON, 247):
    case MOTION(MOT_BANK_COMMON, MOT_STRIKE_IDLE):
    case MOTION(MOT_BANK_COMMON, MOT_STRIKE_WALK):
    case MOTION(MOT_BANK_COMMON, MOT_STRIKE_JUMP_START):
    case MOTION(MOT_BANK_COMMON, MOT_STRIKE_FALL):
    case MOTION(MOT_BANK_COMMON, MOT_STRIKE_LAND):
    case MOTION(MOT_BANK_COMMON, MOT_STRIKE_USE):
    case MOTION(MOT_BANK_COMMON, MOT_STRIKE_USE_AIR):
    case MOTION(MOT_BANK_COMMON, 255):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_motion_2e5);
        break;
    case MOTION(MOT_BANK_BASIC, MOT_IDLE):
    case MOTION(MOT_BANK_BASIC, MOT_WALK_AHEAD):
    case MOTION(MOT_BANK_BASIC, MOT_WALK_BACK):
    case MOTION(MOT_BANK_BASIC, MOT_FALL):
    case MOTION(MOT_BANK_BASIC, MOT_LAND):
    case MOTION(MOT_BANK_BASIC, MOT_RUN):
    case MOTION(MOT_BANK_BASIC, MOT_WALK_SIDE_A):
    case MOTION(MOT_BANK_BASIC, MOT_WALK_SIDE_B):
        pl_set_hand_face_by_char_at_frame(fighter, 0, k_hand_faces_default);
        break;
    }
}

/* Tests if any fighter is throwing or being thrown */
int pl_is_any_in_throw(void)
{
    if (g_players[0].ctrl == PL_CTRL_THROWING) {
        return 1;
    }
    if (g_players[0].ctrl == PL_CTRL_THROWN) {
        return 1;
    }
    if (g_players[1].ctrl == PL_CTRL_THROWING) {
        return 1;
    }
    if (g_players[1].ctrl == PL_CTRL_THROWN) {
        return 1;
    }
    return 0;
}

/* Lifts hanging fighters and renews the contacts of climbing ones */
void pl_refresh_climbing_fighters(void)
{
    if (g_players[0].state_id == PL_STATE_HANG || g_players[0].state_id == PL_STATE_HANG_BAR) {
        g_players[0].pos.y += 3.0f;
    }
    if (g_players[1].state_id == PL_STATE_HANG || g_players[1].state_id == PL_STATE_HANG_BAR) {
        g_players[1].pos.y += 3.0f;
    }
    if (g_players[0].state_id == PL_STATE_CLIMB) {
        obj_clear_slot_contact(g_players[0].slot);
        obj_collect_slot_contacts(&g_players[0]);
        pl_change_state(&g_players[0], PL_STATE_CLIMB, 1);
    }
    if (g_players[1].state_id == PL_STATE_CLIMB) {
        obj_clear_slot_contact(g_players[1].slot);
        obj_collect_slot_contacts(&g_players[1]);
        pl_change_state(&g_players[1], PL_STATE_CLIMB, 1);
    }
}

/* Tests if an attack button of the mask was pressed without jump */
int pl_is_attack_button_pressed(Fighter *fighter, int mask)
{
    int x = fighter->buttons_buffered_prev | fighter->buttons_buffered | fighter->pressed;
    if (x & 4) {
        return 0;
    }
    if ((fighter->pressed & mask) & BTN_XY) {
        return 1;
    }
    return 0;
}

/* Dust or a splash under a landing, with its sound. */
void pl_spawn_hit_effect_with_se(Fighter *fighter)
{
    if (fighter->surface_type == 2) {
        fx_spawn_ground_burst(&fighter->pos, 1);
    } else {
        fx_spawn_eight_point_effect(fighter->slot, &fighter->pos);
    }
    snd_play_floor_land_se(fighter->slot, fighter->surface_type);
}

/* Spawns the impact effect and sound of the floor type */
void pl_spawn_floor_impact(Fighter *fighter)
{
    if (fighter->surface_type == 2) {
        fx_spawn_ground_burst(&fighter->pos, 2);
    } else {
        fx_spawn_double_ring(fighter->slot, &fighter->pos);
    }
    snd_play_floor_impact_se(fighter->slot, fighter->surface_type);
}

/* Stops both fighters for 40 frames with a dimmed screen, at the start of a big power attack, which uses up the whole gauge. */
void pl_start_hit_freeze(Fighter *fighter)
{
    fighter->world_freeze = 1;
    fighter->opponent->world_freeze = 1;
    g_pl_hit_freeze_timer = 40;
    fxslot_start_dim(40);
    fx_spawn_hit_freeze_sprites((GameObject *)fighter, fighter->ground_mode == GROUND_AIR ? 1 : 0);
    snd_play_side_se(fighter->slot, 41);
    fighter->power_gauge = 0;
    pl_vib_start_preset(fighter, 11);
}

/* Ends the combo of the opponent. */
void pl_reset_combo_counter(Fighter *fighter)
{
    if (fighter->opponent->combo_count > 10) {
        fighter->opponent->combo_count = 10;
    }
    fighter->opponent->combo_count = 0;
}

/* Starts the extra push-back after a hit */
void pl_start_extra_pushback(Fighter *fighter)
{
    int i = 0;

    if (fighter->state_id == PL_STATE_SPECIAL) {
        fighter->push_frame = 0;
        return;
    }
    if (fighter->attacker) {
        fighter->push_heading =
            fighter->push_heading - (int)(fighter->push_angle * ANGLE_TURN_32 / DEGREES_TURN);
    } else {
        fighter->push_heading =
            fighter->rot.y - (int)(fighter->push_angle * ANGLE_TURN_32 / DEGREES_TURN);
    }
    fighter->push_heading &= ANGLE_MASK;
    while (k_pl_extra_pushback_speeds[fighter->push_strength][i] > 0.0f) {
        i++;
    }
    if (fighter->hitstop >= i) {
    }
    fighter->push_frame = 1;
    fighter->status_effect = STATUS_ORANGE;
    fighter->status_timer = 5;
}

/* Moves a fighter along the extra push-back table */
int pl_step_extra_pushback(Fighter *fighter)
{
    if (fighter->push_frame) {
        if (k_pl_extra_pushback_speeds[fighter->push_strength][fighter->push_frame - 1] > 0.0f) {
            fighter->pos.x +=
                3.0f * (math_cos_angle16(HEADING_BASE - fighter->push_heading) *
                        k_pl_extra_pushback_speeds[fighter->push_strength][fighter->push_frame]);
            fighter->pos.z +=
                3.0f * (math_sin_angle16(HEADING_BASE - fighter->push_heading) *
                        k_pl_extra_pushback_speeds[fighter->push_strength][fighter->push_frame]);
            fighter->push_frame++;
            return 1;
        }
        fighter->push_frame = 0;
        pl_reset_combo_counter(fighter);
    }
    return 0;
}

/* Class of what the fighter holds: 0 nothing, 1 a carried object, from 2 on the item kind + 2. */
int pl_get_held_item_class(Fighter *fighter)
{
    if (fighter->held_obj) {
        if (fighter->held_obj->kind == OBJ_KIND_CARRY)
            return 1;
        if (fighter->held_obj->kind == OBJ_KIND_ITEM) {
            switch (fighter->held_obj->item_kind) {
            case ITEM_KIND_RECOIL_GUN:
                return ITEM_CLASS_RECOIL_GUN;
            case ITEM_KIND_STREAM_GUN:
                return ITEM_CLASS_STREAM_GUN;
            case ITEM_KIND_BURST_GUN_A:
                return ITEM_CLASS_BURST_GUN_A;
            case ITEM_KIND_SWING_A:
                return ITEM_CLASS_SWING_A;
            case ITEM_KIND_SWING_B:
                return ITEM_CLASS_SWING_B;
            case ITEM_KIND_SWING_C:
                return ITEM_CLASS_SWING_C;
            case ITEM_KIND_GROUND_STRIKE:
                return ITEM_CLASS_GROUND_STRIKE;
            case ITEM_KIND_BOMB_A:
                return ITEM_CLASS_BOMB_A;
            case ITEM_KIND_BOMB_B:
                return ITEM_CLASS_BOMB_B;
            case ITEM_KIND_BIG_BOMB:
                return ITEM_CLASS_BIG_BOMB;
            case ITEM_KIND_BOTTLE:
                return ITEM_CLASS_BOTTLE;
            case ITEM_KIND_GUARD:
                return ITEM_CLASS_GUARD;
            case ITEM_KIND_STRETCH:
                return ITEM_CLASS_STRETCH;
            case ITEM_KIND_AUTO_GUN:
                return ITEM_CLASS_AUTO_GUN;
            case ITEM_KIND_BURST_GUN_B:
                return ITEM_CLASS_BURST_GUN_B;
            case ITEM_KIND_PICKUP_A:
                return ITEM_CLASS_PICKUP_A;
            case ITEM_KIND_PICKUP_B:
                return ITEM_CLASS_PICKUP_B;
            case ITEM_KIND_PICKUP_C:
                return ITEM_CLASS_PICKUP_C;
            }
        }
    }
    return 0;
}

/* Tests if the held item can be released now */
int pl_can_release_held_item(Fighter *fighter)
{
    if (fighter->held_obj) {
        if (fighter->held_obj->kind == OBJ_KIND_CARRY) {
            if (fighter->held_obj->mode == OBJ_MODE_HELD) {
                return 0;
            }
        }
        if (fighter->held_obj->kind == OBJ_KIND_ITEM) {
            if (fighter->held_obj->count_c) {
                return 0;
            }
        }
    }
    return 1;
}

/* Counts down for each press while mashing: 1 for a button, 2 more for left or right, 1 more for letting go of the
   stick. */
void pl_mash_reduce_counter(Fighter *fighter, unsigned char *counter)
{
    if (0x6C4 & fighter->pressed) {
        if ((*counter) != 0) {
            (*counter)--;
        }
    }
    if (0x30 & fighter->pressed) {
        if (*counter > 1) {
            *counter -= 2;
        }
    }
    if ((0xF0 & fighter->held) == 0 && (fighter->released & BTN_DIRS) && (*counter) != 0) {
        (*counter)--;
    }
}

/* Updates the near, middle and far flags of a fighter */
void pl_update_distance_flags(Fighter *fighter)
{
    if (g_fighter_distance >= k_pl_distance_ranges_by_char[fighter->chara].near) {
        fighter->in_near_range = 0;
    } else {
        fighter->in_near_range = 1;
    }
    if (g_fighter_distance < k_pl_distance_ranges_by_char[fighter->chara].mid) {
        fighter->in_mid_range = 1;
    } else {
        fighter->in_mid_range = 0;
    }
    if (g_fighter_distance > k_pl_distance_ranges_by_char[fighter->chara].far) {
        fighter->in_far_range = 0;
    } else {
        fighter->in_far_range = 1;
    }
}

/* Number of hits of the running attack, if the opponent is among those hit. */
signed char pl_get_hit_count_of_opponent(Fighter *fighter)
{
    signed char i;

    for (i = 0; i < fighter->nhits; i++) {
        if (fighter->hits[i] == &g_players[1 - fighter->slot]) {
            return fighter->hit_count;
        }
    }
    return 0;
}

/* Returns the opponent if the running attack hit him. */
Fighter *pl_find_opponent_in_hit_list(Fighter *fighter)
{
    signed char i;

    for (i = 0; i < fighter->nhits; i++) {
        if (fighter->hits[i] == &g_players[1 - fighter->slot]) {
            return fighter->hits[i];
        }
    }
    return 0;
}

/* Returns the opponent if the bodies touch. */
Fighter *pl_find_opponent_in_target_list(Fighter *fighter)
{
    signed char i;

    for (i = 0; i < fighter->ncontacts; i++) {
        if (fighter->contacts[i] == &g_players[1 - fighter->slot]) {
            return fighter->contacts[i];
        }
    }
    return 0;
}
