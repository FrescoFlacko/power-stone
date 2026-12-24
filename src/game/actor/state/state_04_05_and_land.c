/* @unit 0c093d88-0c0942dc -extra=a=400 */
/* Jump: the take-off, the flight and the landing. */
#include "game/game.h"
#include "../include/ps1_constants.h"

typedef struct {
    float x, y, z;
} Vec3View;
typedef struct {
    unsigned int hi : 29;
    unsigned int b2 : 1;
    unsigned int lo : 2;
} HB;
typedef struct {
    unsigned int lo : 2;
    unsigned int b2 : 1;
    unsigned int hi : 29;
} HC;
typedef struct {
    int x, y, z;
} Rot3View;
typedef struct {
    char p00[0x6C];
    Vec3View scale; /* 0x6C */
    char p78[0xB0 - 0x78];
} Mat;
typedef struct {
    char p00[6];
    unsigned char f6; /* 0x06 */
} Hit;
typedef struct {
    char p00[2];
    signed char script; /* 0x02 */
    signed char mode[5]; /* 0x03 */
    signed char count[5]; /* 0x08 */
} ScaleScript;
typedef struct Pl Pl;
struct Pl {
    char p0000[0x3 - 0x0];
    signed char slot; /* 0x0003 */
    signed char chara; /* 0x0004 */
    char p0005[0x8 - 0x5];
    signed char state; /* 0x0008 */
    signed char ctrl; /* 0x0009 */
    signed char step; /* 0x000A */
    signed char step2; /* 0x000B */
    signed char f0c; /* 0x000C */
    char p000d[0x1C - 0xD];
    Pl *opponent; /* 0x001C */
    Vec3View pos; /* 0x0020 */
    Rot3View rot; /* 0x002C */
    Vec3View vel; /* 0x0038 */
    Vec3View acc; /* 0x0044 */
    Vec3View scale; /* 0x0050 */
    float alpha; /* 0x005C */
    char p0060[0xEC - 0x60];
    short timer; /* 0x00EC */
    short count_a; /* 0x00EE */
    short count_b; /* 0x00F0 */
    short count_c; /* 0x00F2 */
    char p00f4[0xF8 - 0xF4];
    Hit *recv_rec; /* 0x00F8 */
    char p00fc[0x106 - 0xFC];
    signed char f106; /* 0x0106 */
    signed char f107; /* 0x0107 */
    signed char hit_count; /* 0x0108 */
    char p0109[0x10B - 0x109];
    signed char hitstop; /* 0x010B */
    char p010c[0x274 - 0x10C];
    float ground_contact; /* 0x0274 */
    char p0278[0x27C - 0x278];
    signed char surface_type; /* 0x027C */
    char p027d[0x2D4 - 0x27D];
    float ground_height; /* 0x02D4 */
    char p02d8[0x2D9 - 0x2D8];
    signed char special_flag; /* 0x02D9 */
    char p02da[0x2DC - 0x2DA];
    unsigned long held; /* 0x02DC */
    char p02e0[0x2E4 - 0x2E0];
    unsigned long pressed; /* 0x02E4 */
    char p02e8[0x2FC - 0x2E8];
    short f2fc; /* 0x02FC */
    unsigned short f2fe; /* 0x02FE */
    Mat mats[8][20]; /* 0x0300 */
    char p7100[0x7198 - 0x7100];
    unsigned short motion_base; /* 0x7198 */
    char p719a[0x719C - 0x719A];
    signed char key_index; /* 0x719C */
    char p719d[0x719E - 0x719D];
    unsigned short motion_frame; /* 0x719E */
    char p71a0[0x71A4 - 0x71A0];
    signed char motion_bank; /* 0x71A4 */
    unsigned char motion_id; /* 0x71A5 */
    char p71a6[0x71A8 - 0x71A6];
    signed char motion_dirty_a; /* 0x71A8 */
    signed char motion_dirty_b; /* 0x71A9 */
    char p71aa[0x71BA - 0x71AA];
    signed char state_id; /* 0x71BA */
    char p71bb[0x71BC - 0x71BB];
    signed char ground_mode; /* 0x71BC */
    char p71bd[0x71D4 - 0x71BD];
    short hp; /* 0x71D4 */
    char p71d6[0x71E0 - 0x71D6];
    float jump_start_y; /* 0x71E0 */
    float gravity; /* 0x71E4 */
    float fall_speed; /* 0x71E8 */
    char p71ec[0x71ED - 0x71EC];
    signed char cpu_controlled; /* 0x71ED */
    char p71ee[0x71EF - 0x71EE];
    signed char jump_stick_zone; /* 0x71EF */
    char p71f0[0x71F1 - 0x71F0];
    signed char power_form; /* 0x71F1 */
    char p71f2[0x7204 - 0x71F2];
    signed char f7204; /* 0x7204 */
    signed char hit_side; /* 0x7205 */
    char p7206[0x720C - 0x7206];
    short throw_protect_timer; /* 0x720C */
    char p720e[0x7214 - 0x720E];
    signed char stun_meter; /* 0x7214 */
    char p7215[0x7219 - 0x7215];
    signed char air_jump_count; /* 0x7219 */
    char p721a[0x721B - 0x721A];
    signed char jump_kind; /* 0x721B */
    signed char air_attack_count; /* 0x721C */
    char p721d[0x721E - 0x721D];
    signed char attack_button; /* 0x721E */
    char p721f[0x7236 - 0x721F];
    signed char held_kind; /* 0x7236 */
    char p7237[0x7243 - 0x7237];
    signed char turn_frames; /* 0x7243 */
    char p7244[0x7248 - 0x7244];
    int target_yaw; /* 0x7248 */
    char p724c[0x7254 - 0x724C];
    float move_speed; /* 0x7254 */
    char p7258[0x729C - 0x7258];
    float hang_y; /* 0x729C */
    char p72a0[0x72BC - 0x72A0];
    ScaleScript script; /* 0x72BC */
    char p72c9[0x72D0 - 0x72C9];
};
extern signed char pl_step_motion(Pl *pl);
extern void pl_start_motion(Pl *pl, int bank, int motion);
extern signed char pl_landed(Pl *pl, float y);
extern void pl_change_state(Pl *pl, int state, char arg);
extern void pl_apply_velocity(Pl *pl);
extern void pl_apply_acceleration(Pl *pl);
extern void pl_end_action_choose_state(Pl *pl);
extern int pl_stick_dir_angle(Pl *pl);
extern signed char pl_check_dual_button_input(Pl *pl);
extern signed char pl_try_dual_button_action(Pl *pl);
extern signed char pl_check_power_form_attack_input(Pl *pl);
extern signed char pl_start_power_form_attack(Pl *pl);
extern signed char pl_check_pickup_input(Pl *pl);
extern signed char pl_try_start_basic_attack(Pl *pl);
extern signed char pl_get_held_item_class(Pl *pl);
extern signed char pl_is_airborne(Pl *pl);
extern void pl_start_fall_motion(Pl *pl);
extern void pl_spawn_hit_effect_with_se(Pl *pl);
extern signed char pl_can_release_held_item(Pl *pl);
extern void pl_held_item_release(Pl *pl);
extern void fx_spawn_player_afterimage(int id, int arg);
extern void pl_apply_air_control(Pl *pl);
extern signed char pl_can_enter_state36_hang(Pl *pl);
extern signed char pl_can_enter_state39_hang(Pl *pl);
extern signed char pl_can_enter_state34_climb(Pl *pl);
extern signed char pl_can_enter_state26_climb(Pl *pl);
extern signed char pl_can_pick_obj_in_air(Pl *pl);
extern signed char pl_has_item_action(Pl *pl);
extern void snd_play_jump_se(int id, char arg);
extern void fx_spawn_falcon_atk57(Pl *pl, int arg);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern unsigned short g_cam_yaw16;
extern float k_state05_phase1_vel[];

/* Jump start: up to 4 frames on the ground, in which two buttons still make a throw or a power attack out of it. */
void pl_state04_update(Pl *fighter)
{
    pl_step_motion(fighter);
    if (!fighter->timer) {
        if (pl_check_dual_button_input(fighter) && pl_try_dual_button_action(fighter)) {
            return;
        }
        if (pl_check_power_form_attack_input(fighter) && pl_start_power_form_attack(fighter)) {
            return;
        }
    }
    if (!(fighter->held & BTN_A) || ++fighter->timer >= 4) {
        pl_change_state(fighter, PL_STATE_JUMP, JUMP_NORMAL);
    }
}

/* State 5 (jump), phase 0: flight, attacks, grabs and landing */
void pl_state05_phase0(Pl *fighter)
{
    signed char hang_kind;
    signed char item;
    int kind;

    if (fighter->held_kind && pl_can_release_held_item(fighter)) {
        pl_held_item_release(fighter);
        pl_start_fall_motion(fighter);
    }
    if (fighter->vel.y < 0.0f && pl_landed(fighter, 0.0f)) {
        fighter->air_attack_count = 0;
        if (fighter->jump_kind == JUMP_FROM_RUN && fighter->timer == 0) {
            if (0U) { /* no effect: steers SHC's registers */
                fighter;
            }
            pl_spawn_hit_effect_with_se(fighter);
            if (0U) { /* no effect: steers SHC's registers */
                hang_kind = 0;
            }
            pl_change_state(fighter, PL_STATE_RUN, 1);
            return;
        }
        pl_change_state(fighter, PL_STATE_LAND, 0);
        return;
    }
    pl_apply_velocity(fighter);
    pl_apply_acceleration(fighter);
    pl_step_motion(fighter);
    if (fighter->jump_kind == JUMP_EVADE && fighter->motion_frame == 1) {
        fx_spawn_player_afterimage(fighter->slot, 1);
    }
    pl_apply_air_control(fighter);
    if (pl_check_dual_button_input(fighter)) {
        if (pl_try_dual_button_action(fighter)) {
            return;
        }
        if ((hang_kind = pl_can_enter_state36_hang(fighter))) {
            pl_change_state(fighter, PL_STATE_HANG, hang_kind == 1 ? 0 : 2);
            return;
        }
        if (pl_can_enter_state39_hang(fighter)) {
            pl_change_state(fighter, PL_STATE_HANG_BAR, 0);
            return;
        }
        if (pl_can_enter_state34_climb(fighter)) {
            pl_change_state(fighter, PL_STATE_CLIMB, 0);
            return;
        }
        if (pl_can_enter_state26_climb(fighter)) {
            pl_change_state(fighter, PL_STATE_CLIMB_FRONT, 0);
            return;
        }
        if (pl_can_pick_obj_in_air(fighter)) {
            pl_change_state(fighter, PL_STATE_SWING, 0);
            return;
        }
        if (pl_is_airborne(fighter)) {
            pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_DIVE);
            return;
        }
    }
    if (pl_check_power_form_attack_input(fighter) && pl_start_power_form_attack(fighter)) {
        return;
    }
    if ((item = pl_check_pickup_input(fighter)) != 0) {
        pl_change_state(fighter, PL_STATE_WALL_JUMP, item);
        return;
    }
    if (!(fighter->held & BTN_DIRS)) {
        fighter->timer++;
    }
    if (pl_try_start_basic_attack(fighter)) {
        if (fighter->attack_button != ATTACK_BUTTON_Y) {
            if (0U) { /* no effect: steers SHC's registers */
                fighter = 0;
            }
            pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_AIR);
            return;
        }
        item = pl_get_held_item_class(fighter);
        if ((item == ITEM_CLASS_NONE && fighter->pos.y - fighter->jump_start_y > 100.0f) ||
            fighter->pos.y - fighter->ground_height > 100.0f) {
            pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_AIR);
            return;
        }
        if (item == ITEM_CLASS_SWING_A || item == ITEM_CLASS_SWING_B ||
            item == ITEM_CLASS_SWING_C) {
            if (fighter->pos.y - fighter->jump_start_y > 100.0f ||
                fighter->pos.y - fighter->ground_height > 100.0f) {
                if (0U) { /* no effect: steers SHC's registers */
                    hang_kind = 0;
                }
                pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_AIR);
                return;
            }
        } else if (item != 0) {
            pl_change_state(fighter, PL_STATE_ATTACK, MOVE_CLASS_AIR);
            return;
        }
    }
    if (pl_get_held_item_class(fighter) == ITEM_CLASS_NONE) {
        kind = fighter->chara;
        if ((kind == 0 || kind == 6) &&
            (fighter->pos.y - fighter->jump_start_y > 100.0f ||
             fighter->pos.y - fighter->ground_height > 100.0f) &&
            !fighter->air_jump_count && (fighter->pressed & BTN_A)) {
            pl_start_motion(fighter, MOT_BANK_SCENE, MOT_OWN_AIR_JUMP);
            fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
            fighter->timer = 4;
            fighter->air_jump_count++;
            fighter->hang_y = 0.0f;
            fighter->step = 1;
            snd_play_jump_se(fighter->slot, 1);
            if (fighter->chara == CHARA_FALCON && fighter->power_form) {
                fx_spawn_falcon_atk57(fighter, 2);
            }
        }
    }
}

/* State 5 (jump), phase 1: short wait, then a second jump */
void pl_state05_phase1(Pl *fighter)
{
    signed char i;
    int heading;

    pl_step_motion(fighter);
    if (--fighter->timer == 0) {
        fighter->jump_stick_zone = 4;
        if (fighter->chara == CHARA_FALCON) {
            i = fighter->jump_kind != JUMP_FROM_RUN ? 0 : 3;
        } else {
            i = fighter->jump_kind != JUMP_FROM_RUN ? 6 : 9;
        }
        if (0U) { /* no effect: steers SHC's registers */
            i = 0;
        }
        fighter->vel.y = k_state05_phase1_vel[i];
        fighter->acc.y = k_state05_phase1_vel[i + 1];
        if (fighter->held & BTN_DIRS) {
            heading = (unsigned short)(pl_stick_dir_angle(fighter) + g_cam_yaw16);
            fighter->vel.x = math_cos_angle16(HEADING_BASE - heading) * k_state05_phase1_vel[i + 2];
            fighter->vel.z = math_sin_angle16(HEADING_BASE - heading) * k_state05_phase1_vel[i + 2];
        }
        fighter->pos.y += 20.0f;
        pl_start_motion(fighter, MOT_BANK_BASIC, MOT_JUMP_LATE);
        fighter->motion_dirty_a = fighter->motion_dirty_b = 1;
        fighter->step = 0;
    }
}

/* Jump: step dispatcher. */
void pl_state05_update(Pl *fighter)
{
    fighter->count_c++;
    switch (fighter->step) {
    case 0:
        pl_state05_phase0(fighter);
        break;
    case 1:
        pl_state05_phase1(fighter);
        break;
    }
}

/* Landing: ends after its few frames, or at once with a run. */
void pl_state_land_update(Pl *fighter)
{
    if (pl_has_item_action(fighter)) {
        pl_change_state(fighter, PL_STATE_RUN, 1);
        return;
    }
    pl_step_motion(fighter);
    if (--fighter->timer <= 0) {
        pl_end_action_choose_state(fighter);
    }
}
