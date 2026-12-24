/* @unit 0c065cb4-0c06734c -macsave=1 -extra=a=400 */
/* Attack with a held item (move class 15). The class of the item (item kind + 2) picks the function; f0 is its
   version on the ground, f1 the one in the air. All follow one pattern: at a fixed frame of the motion the item is
   told to act, and when its uses are up the fighter lets go of it. */

#define OWN_g_players
#define OWN_pl_mode15_update
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char pad0[0xA50];
    float ma50[16];
    char pad2[0xC60 - 0xA90];
    float mc60[16];
    char pad3[0xDC0 - 0xCA0];
} FormMats;

typedef struct Player {
    char pad0[0x3];
    signed char slot; /* 0x0003 */
    char pad4[0xA - 0x4];
    signed char step; /* 0x000A */
    signed char step2; /* 0x000B */
    signed char phase; /* 0x000C */
    char pad0d[0x20 - 0x0D];
    Vec3 pos; /* 0x0020 */
    Rot3 rot; /* 0x002C (rot.y = angle at 0x30) */
    Vec3 vel; /* 0x0038 */
    Vec3 acc; /* 0x0044 */
    char pad50[0xEC - 0x50];
    short timer; /* 0x00EC */
    short count_a; /* 0x00EE */
    short count_b; /* 0x00F0 */
    short count_c; /* 0x00F2 */
    char padf4[0x27C - 0xF4];
    signed char surface_type; /* 0x027C */
    char pad27d[0x2D4 - 0x27D];
    float ground_height; /* 0x02D4 */
    char pad2d8[0x2DC - 0x2D8];
    unsigned int held; /* 0x02DC */
    unsigned int held_prev; /* 0x02E0 */
    unsigned int pressed; /* 0x02E4 */
    char pad2e8[0x300 - 0x2E8];
    FormMats forms[2]; /* 0x0300..0x1E80 */
    char pad1e80[0x719E - 0x1E80];
    unsigned short motion_frame; /* 0x719E */
    char pad71a0[0x71AA - 0x71A0];
    signed char key_flags; /* 0x71AA */
    char pad71ab[0x71BC - 0x71AB];
    signed char ground_mode; /* 0x71BC */
    char pad71bd[0x71CC - 0x71BD];
    void *held_obj; /* 0x71CC */
    char pad71d0[0x71F1 - 0x71D0];
    signed char power_form; /* 0x71F1 */
    char pad71f2[0x71F4 - 0x71F2];
    short power_gauge; /* 0x71F4 */
    char pad71f6[0x721E - 0x71F6];
    signed char attack_button; /* 0x721E */
    char pad721f[0x7236 - 0x721F];
    signed char held_kind; /* 0x7236 */
    char pad7237[0x7248 - 0x7237];
    int target_yaw; /* 0x7248 */
    char pad724c[0x728C - 0x724C];
    float saved_acc_y; /* 0x728C */
    char pad7290[0x72D0 - 0x7290];
} Player;


extern Player g_players[2];

/* Mode 15, item class 11, ground: throws the large bomb at frame 10. */
void pl_mode15_cls11_f0(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        }
        fighter->vel.y = 0.0f;
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->motion_frame == 10) {
        pl_held_item_set_mode15((Fighter *)fighter);
    }
}

/* Mode 15, item class 11, air: the same. */
void pl_mode15_cls11_f1(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        }
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->motion_frame == 10) {
        pl_held_item_set_mode15((Fighter *)fighter);
    }
}

/* Mode 15, item class 2, ground: fires at frame 18 and slides back from the recoil, with dust at both feet.
   Pressing again fires the next shot. */
void pl_mode15_cls02_f0(Player *fighter)
{
    Vec3 vec;

    if (pl_step_motion((Fighter *)fighter)) {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        } else {
            obj_set_mode_owner(fighter->held_obj, ITEM_MODE_HELD, fighter->slot);
        }
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->motion_frame == 18) {
        pl_held_item_fire((Fighter *)fighter);
    }
    if (fighter->motion_frame > 18) {
        if (fighter->count_b != 0) {
            fighter->pos.x += math_cos_angle16(HEADING_BASE - fighter->rot.y) * fighter->vel.x;
            fighter->pos.z += math_sin_angle16(HEADING_BASE - fighter->rot.y) * fighter->vel.x;
            fighter->vel.x -= fighter->acc.y;
            fighter->count_b--;
            if (!(g_frame_counter & 3)) {
                thunk_math_mat_get_translate((Joint *)g_players[fighter->slot]
                                                 .forms[g_players[fighter->slot].power_form]
                                                 .mc60,
                                             &vec);
                vec.y = fighter->ground_height;
                fx_spawn_effect_at_point(fighter->slot, &vec);
                thunk_math_mat_get_translate((Joint *)g_players[fighter->slot]
                                                 .forms[g_players[fighter->slot].power_form]
                                                 .ma50,
                                             &vec);
                vec.y = fighter->ground_height;
                fx_spawn_effect_at_point(fighter->slot, &vec);
            }
        }
    }
    if (!pl_can_release_held_item((Fighter *)fighter)) {
        if (!fighter->power_form || (fighter->power_form && fighter->power_gauge)) {
            if (fighter->motion_frame > 38) {
                if (fighter->pressed & BTN_XY) {
                    pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_RECOIL_GUN_USE);
                    fighter->timer = 10;
                    fighter->count_b = 9;
                    fighter->vel.x = -4.0f;
                    fighter->acc.x = -fighter->vel.x / (float)fighter->count_b;
                    fighter->vel.y = fighter->acc.y = 0.0f;
                }
            }
        }
    }
}

/* Mode 15, item class 2, air: fires at frame 18; the recoil pushes back until the landing. */
void pl_mode15_cls02_f1(Player *fighter)
{
    Vec3 vec;

    if (pl_step_motion((Fighter *)fighter) ||
        (fighter->vel.y <= 0.0f && pl_landed((Fighter *)fighter, 0.0f))) {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        } else {
            obj_set_mode_owner(fighter->held_obj, ITEM_MODE_HELD, fighter->slot);
        }
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->motion_frame == 18) {
        pl_held_item_fire((Fighter *)fighter);
        fighter->vel.y /= 2.0f;
    }
    if (fighter->motion_frame > 18) {
        if (fighter->count_b != 0) {
            if (fighter->vel.y < 0.0f) {
                fighter->pos.x += math_cos_angle16(HEADING_BASE - fighter->rot.y) * fighter->vel.x;
                fighter->pos.z += math_sin_angle16(HEADING_BASE - fighter->rot.y) * fighter->vel.x;
                fighter->vel.x -= fighter->acc.y;
            }
            fighter->count_b--;
        }
    }
    fighter->pos.y += fighter->vel.y;
    fighter->vel.y += fighter->acc.y;
    if (fighter->vel.y < 0.0f) {
        fighter->vel.x = fighter->vel.z = fighter->acc.x = fighter->acc.z = 0.0f;
    }
}

/* Mode 15, item class 8, ground: strikes the ground in front at frame 20. */
void pl_mode15_cls08_f0(Player *fighter)
{
    Vec3 vec;

    if (pl_step_motion((Fighter *)fighter)) {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        } else {
            obj_set_mode_owner(fighter->held_obj, ITEM_MODE_HELD, fighter->slot);
        }
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    if (fighter->motion_frame == 20) {
        obj_set_mode_owner(fighter->held_obj, ITEM_MODE_USE, fighter->slot);
    }
    if (fighter->motion_frame == 10) {
        fx_spawn_on_player_part(fighter->slot, 0, 8, 1, 20, 67, &k_weapon_class8_trail_from,
                                &k_weapon_class8_trail_to);
    }
    if (fighter->motion_frame == 19) {
        vec.x = fighter->pos.x + math_cos_angle16(HEADING_BASE - fighter->rot.y) * 200.0f;
        vec.z = fighter->pos.z + math_sin_angle16(HEADING_BASE - fighter->rot.y) * 200.0f;
        vec.y = fighter->pos.y;
        if (fighter->surface_type == 2) {
            fx_spawn_ground_burst(&vec, 1);
        } else {
            fx_spawn_eight_point_effect(fighter->slot, &vec);
            fx_spawn_falling_sprite_kind85(&vec, (unsigned short)(fighter->rot.y + ANGLE_180));
        }
    }
    pl_apply_motion_translation((Fighter *)fighter);
}

/* Mode 15, item class 8, air: strikes at frame 20. */
void pl_mode15_cls08_f1(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        } else {
            obj_set_mode_owner(fighter->held_obj, ITEM_MODE_HELD, fighter->slot);
        }
        fighter->vel.y = 0.0f;
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    if (fighter->motion_frame == 20) {
        obj_set_mode_owner(fighter->held_obj, ITEM_MODE_USE, fighter->slot);
    }
    if (fighter->motion_frame == 12) {
        fx_spawn_on_player_part(fighter->slot, 0, 8, 1, 13, 67, &k_weapon_class8_trail_from,
                                &k_weapon_class8_trail_to);
    }
    pl_apply_motion_translation((Fighter *)fighter);
}

/* Mode 15, item classes 9, 10 and 12, ground: throws the item when count_a has run out. */
void pl_mode15_cls09_10_12_f0(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->count_a == 0) {
        pl_held_item_set_mode15((Fighter *)fighter);
    }
    if (fighter->key_flags) {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        }
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Mode 15, item classes 9, 10 and 12, air: the same. */
void pl_mode15_cls09_10_12_f1(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->count_a == 0) {
        pl_held_item_set_mode15((Fighter *)fighter);
    }
    if (fighter->key_flags) {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        }
        fighter->vel.y = 0.0f;
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Mode 15, item classes 4 and 16, ground: fires at frame 10; pressing again fires up to five shots in a row. */
void pl_mode15_cls04_16_f0(Player *fighter)
{
    signed char form;

    if (pl_step_motion((Fighter *)fighter)) {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        } else {
            obj_set_mode_owner(fighter->held_obj, ITEM_MODE_HELD, fighter->slot);
        }
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->motion_frame == 10 && !fighter->count_a) {
        pl_held_item_fire((Fighter *)fighter);
        fighter->count_a++;
    }
    if (!pl_can_release_held_item((Fighter *)fighter)) {
        if (!(form = fighter->power_form) || (form && fighter->power_gauge)) {
            if (fighter->count_a < 5) {
                if ((fighter->count_a == 1 && fighter->motion_frame >= 24) ||
                    (fighter->count_a >= 2 && fighter->motion_frame >= 13)) {
                    if (fighter->pressed & BTN_XY) {
                        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_BURST_USE_NEXT);
                        pl_held_item_fire((Fighter *)fighter);
                        fighter->count_a++;
                    }
                }
            }
        }
    }
}

/* Mode 15, item classes 4 and 16, air: the same. */
void pl_mode15_cls04_16_f1(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        } else {
            obj_set_mode_owner(fighter->held_obj, ITEM_MODE_HELD, fighter->slot);
        }
        fighter->vel.y = 0.0f;
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    pl_apply_motion_translation((Fighter *)fighter);
    if (fighter->motion_frame == 10 && !fighter->count_a) {
        pl_held_item_fire((Fighter *)fighter);
        fighter->count_a++;
    }
    if (!pl_can_release_held_item((Fighter *)fighter)) {
        if (fighter->count_a < 5) {
            if (((fighter->count_a == 1 && fighter->motion_frame >= 29) ||
                 (fighter->count_a >= 2 && fighter->motion_frame >= 13))) {
                if (fighter->pressed & BTN_XY) {
                    pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_BURST_USE_AIR_NEXT);
                    pl_held_item_fire((Fighter *)fighter);
                    fighter->count_a++;
                }
            }
        }
    }
}

/* Mode 15, item class 15, ground, phase 0: opens fire at frame 20. */
void pl_mode15_cls15_f0_phase0(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (fighter->motion_frame == 20) {
        pl_held_item_fire((Fighter *)fighter);
        fighter->phase++;
    }
}

/* Mode 15, item class 15, ground, phase 1: fires while the button is held. */
void pl_mode15_cls15_f0_phase1(Player *fighter)
{
    if (fighter->count_b == 0) {
        if (!fighter->power_form || (fighter->power_form && fighter->power_gauge)) {
            if (!(fighter->held & BTN_XY)) {
                obj_set_mode_owner(fighter->held_obj, ITEM_MODE_HELD, fighter->slot);
                pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_AUTO_USE_NEXT);
                fighter->phase++;
            }
        }
    } else {
        fighter->count_b--;
    }
}

/* Ends the action with the motion. */
void pl_wait_anim_end_d(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Mode 15, item class 15, ground: phase dispatcher. While it fires, the stick turns the fighter by 2 degrees a
   frame. */
void pl_mode15_cls15_f0(Player *fighter)
{
    if (pl_can_release_held_item((Fighter *)fighter)) {
        pl_held_item_release((Fighter *)fighter);
        fighter->held_kind = 0;
        fighter->held_obj = 0;
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    if (fighter->phase == 1 && (fighter->held & BTN_DIRS)) {
        fighter->target_yaw =
            (unsigned short)(pl_stick_dir_angle((Fighter *)fighter) + g_cam_yaw16 - fighter->rot.y);
        if (fighter->target_yaw & ANGLE_SIGN) {
            fighter->target_yaw |= ANGLE_SIGN_EXT;
        }
        if (fighter->target_yaw > ANGLE_2 || fighter->target_yaw < -ANGLE_2) {
            if (fighter->target_yaw > 0) {
                fighter->target_yaw = ANGLE_2;
            } else {
                fighter->target_yaw = -ANGLE_2;
            }
            fighter->rot.y = (unsigned short)(fighter->rot.y + (short)fighter->target_yaw);
        }
    }
    switch (fighter->phase) {
    case 0:
        pl_mode15_cls15_f0_phase0(fighter);
        break;
    case 1:
        pl_mode15_cls15_f0_phase1(fighter);
        break;
    case 2:
        pl_wait_anim_end_d(fighter);
        break;
    }
}

/* Mode 15, item class 15, air, phase 0: opens fire at frame 16. */
void pl_mode15_cls15_f1_phase0(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    if (fighter->motion_frame == 16) {
        pl_held_item_fire((Fighter *)fighter);
        fighter->phase++;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Mode 15, held item class 15, phase 1 */
void pl_mode15_cls15_f1_phase1(Player *fighter)
{
    if (fighter->count_b == 0) {
        if (!fighter->power_form || (fighter->power_form && fighter->power_gauge)) {
            if (!(fighter->held & BTN_XY)) {
                pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_AUTO_USE_AIR_NEXT);
                obj_set_mode_owner(fighter->held_obj, ITEM_MODE_HELD, fighter->slot);
                fighter->acc.y = fighter->saved_acc_y;
                fighter->phase++;
            }
        }
    } else {
        fighter->count_b--;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Mode 15, item class 15, air, phase 2: falls until the landing. */
void pl_mode15_cls15_f1_phase2(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter) ||
        (!(fighter->vel.y > 0.0f) && pl_landed((Fighter *)fighter, 0.0f))) {
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Mode 15, item class 15, air: phase dispatcher, with the same turning. */
void pl_mode15_cls15_f1(Player *fighter)
{
    if (pl_can_release_held_item((Fighter *)fighter)) {
        pl_held_item_release((Fighter *)fighter);
        fighter->held_kind = 0;
        fighter->held_obj = 0;
        fighter->acc.y = fighter->saved_acc_y;
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    if (fighter->phase == 1 && (fighter->held & BTN_DIRS)) {
        fighter->target_yaw =
            (unsigned short)(pl_stick_dir_angle((Fighter *)fighter) + g_cam_yaw16 - fighter->rot.y);
        if (fighter->target_yaw & ANGLE_SIGN) {
            fighter->target_yaw |= ANGLE_SIGN_EXT;
        }
        if (fighter->target_yaw > ANGLE_2 || fighter->target_yaw < -ANGLE_2) {
            if (fighter->target_yaw > 0) {
                fighter->target_yaw = ANGLE_2;
            } else {
                fighter->target_yaw = -ANGLE_2;
            }
            fighter->rot.y = (unsigned short)(fighter->rot.y + (short)fighter->target_yaw);
        }
    }
    switch (fighter->phase) {
    case 0:
        pl_mode15_cls15_f1_phase0(fighter);
        break;
    case 1:
        pl_mode15_cls15_f1_phase1(fighter);
        break;
    case 2:
        pl_mode15_cls15_f1_phase2(fighter);
        break;
    }
}

/* Mode 15, item classes 5, 6, 7 and 14, ground: swings the weapon; the hit is on from frame 13, the trail starts
   at frame 9. */
void pl_mode15_cls05_07_f0(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        } else {
            obj_set_mode_owner(fighter->held_obj, ITEM_MODE_HELD, fighter->slot);
        }
        pl_end_action_choose_state((Fighter *)fighter);
        return;
    }
    if (fighter->motion_frame == 13) {
        obj_set_mode_owner(fighter->held_obj, ITEM_MODE_USE, fighter->slot);
    }
    if (fighter->motion_frame == 9) {
        switch (fighter->step) {
        case 5:
        case 14:
            fx_spawn_on_player_part(fighter->slot, 0, 8, 1, 20, 67,
                                    &k_weapon_swing_trail_step5_from,
                                    &k_weapon_swing_trail_step5_to);
            break;
        case 6:
            fx_spawn_on_player_part(fighter->slot, 0, 8, 1, 20, 67,
                                    &k_weapon_swing_trail_step6_from,
                                    &k_weapon_swing_trail_step6_to);
            break;
        case 7:
            fx_spawn_on_player_part(fighter->slot, 0, 8, 1, 20, 67,
                                    &k_weapon_swing_trail_step7_from,
                                    &k_weapon_swing_trail_step7_to);
            break;
        }
    }
    pl_apply_motion_translation((Fighter *)fighter);
}

/* Mode 15, item classes 5 to 7, air, phase 0: raises the weapon, then dives forward. */
void pl_mode15_cls05_07_f1_move(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_motion_translation((Fighter *)fighter);
    if (--fighter->count_a == 0) {
        obj_set_mode_owner(fighter->held_obj, ITEM_MODE_USE, fighter->slot);
        fighter->vel.y = -17.5f;
        fighter->acc.y = 0.0f;
        fighter->vel.x = math_cos_angle16(-fighter->rot.y + HEADING_BASE) * 17.5f;
        fighter->vel.z = math_sin_angle16(-fighter->rot.y + HEADING_BASE) * 17.5f;
        fighter->phase++;
    }
}

/* Mode 15, item classes 5 to 7, air, phase 1: dives until the landing. */
void pl_mode15_cls05_07_f1_land(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        } else {
            obj_set_mode_owner(fighter->held_obj, ITEM_MODE_HELD, fighter->slot);
        }
        pl_change_state((Fighter *)fighter, PL_STATE_LAND, 0);
    }
}

/* Mode 15, item classes 5 to 7, air: phase dispatcher and trail. */
void pl_mode15_cls05_07_f1(Player *fighter)
{
    switch (fighter->phase) {
    case 0:
        pl_mode15_cls05_07_f1_move(fighter);
        break;
    case 1:
        pl_mode15_cls05_07_f1_land(fighter);
        break;
    }
    if (fighter->motion_frame == 9) {
        switch (fighter->step) {
        case 5:
        case 14:
            fx_spawn_on_player_part(fighter->slot, 0, 8, 1, 30, 67,
                                    &k_weapon_swing_trail_step5_from,
                                    &k_weapon_swing_trail_step5_to);
            break;
        case 6:
            fx_spawn_on_player_part(fighter->slot, 0, 8, 1, 30, 67,
                                    &k_weapon_swing_trail_step6_from,
                                    &k_weapon_swing_trail_step6_to);
            break;
        case 7:
            fx_spawn_on_player_part(fighter->slot, 0, 8, 1, 30, 67,
                                    &k_weapon_swing_trail_step7_from,
                                    &k_weapon_swing_trail_step7_to);
            break;
        }
    }
}

/* Mode 15, item class 14, ground, phase 0: raises the weapon and lets it stretch. */
void pl_mode15_cls14_f0_phase0(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        obj_set_mode_owner(fighter->held_obj, ITEM_MODE_USE, fighter->slot);
        fighter->count_a = 20;
        fighter->phase++;
    }
}

/* Mode 15, item class 14, ground, phase 1: waits 20 frames. */
void pl_mode15_cls14_f0_phase1(Player *fighter)
{
    if (--fighter->count_a <= 0) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_STRETCH_USE_NEXT);
        fighter->phase++;
    }
}

/* Mode 15, item class 14, ground, phase 2: ends with the motion. */
void pl_mode15_cls14_f0_phase2(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        } else {
            obj_set_mode_owner(fighter->held_obj, ITEM_MODE_HELD, fighter->slot);
        }
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Mode 15, item class 14, ground: phase dispatcher. */
void pl_mode15_cls14_f0(Player *fighter)
{
    switch (fighter->phase) {
    case 0:
        pl_mode15_cls14_f0_phase0(fighter);
        break;
    case 1:
        pl_mode15_cls14_f0_phase1(fighter);
        break;
    case 2:
        pl_mode15_cls14_f0_phase2(fighter);
        break;
    }
}

/* Mode 15, item class 14, air, phase 0: lets the weapon stretch at frame 18. */
void pl_mode15_cls14_f1_phase0(Player *fighter)
{
    if (pl_step_motion((Fighter *)fighter)) {
        fighter->count_a = 6;
        fighter->phase++;
        return;
    }
    if (fighter->motion_frame == 18) {
        obj_set_mode_owner(fighter->held_obj, ITEM_MODE_USE, fighter->slot);
    }
}

/* Mode 15, held item class 14, phase 1 */
void pl_mode15_cls14_f1_phase1(Player *fighter)
{
    if (--fighter->count_a == 0) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_STRETCH_USE_AIR_NEXT);
        fighter->rot.x = 0;
        fighter->phase++;
    }
}

/* Mode 15, item class 14, air, phase 2: falls until the landing. */
void pl_mode15_cls14_f1_phase2(Player *fighter)
{
    pl_step_motion((Fighter *)fighter);
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
    if (fighter->vel.y < 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        } else {
            obj_set_mode_owner(fighter->held_obj, ITEM_MODE_HELD, fighter->slot);
        }
        pl_end_action_choose_state((Fighter *)fighter);
    }
}

/* Mode 15, item class 14, air: phase dispatcher. */
void pl_mode15_cls14_f1(Player *fighter)
{
    switch (fighter->phase) {
    case 0:
        pl_mode15_cls14_f1_phase0(fighter);
        break;
    case 1:
        pl_mode15_cls14_f1_phase1(fighter);
        break;
    case 2:
        pl_mode15_cls14_f1_phase2(fighter);
        break;
    }
}

/* Mode 15, item class 3, ground: keeps firing while the button is held, but at least for count_c frames. The stick
   turns the fighter by 2 degrees a frame. */
void pl_mode15_cls03_f0(Player *fighter)
{
    signed char form;

    if ((fighter->held & BTN_XY) || fighter->count_c != 0) {
        if (fighter->held & BTN_DIRS) {
            fighter->target_yaw = (unsigned short)(pl_stick_dir_angle((Fighter *)fighter) +
                                                   g_cam_yaw16 - fighter->rot.y);
            if (fighter->target_yaw & ANGLE_SIGN) {
                fighter->target_yaw |= ANGLE_SIGN_EXT;
            }
            if (fighter->target_yaw > ANGLE_2 || fighter->target_yaw < -ANGLE_2) {
                if (fighter->target_yaw > 0) {
                    fighter->target_yaw = ANGLE_2;
                } else {
                    fighter->target_yaw = -ANGLE_2;
                }
                fighter->rot.y = (unsigned short)(fighter->rot.y + fighter->target_yaw);
            }
        }
        if (--fighter->count_a < 0) {
            fighter->count_a = 4;
        }
        pl_step_motion((Fighter *)fighter);
        pl_apply_motion_translation((Fighter *)fighter);
        if (pl_can_release_held_item((Fighter *)fighter)) {
            if (!(form = fighter->power_form) || (form && fighter->power_gauge)) {
                pl_held_item_release((Fighter *)fighter);
                fighter->held_kind = 0;
                fighter->held_obj = 0;
                pl_end_action_choose_state((Fighter *)fighter);
            }
        }
    } else {
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        } else {
            obj_set_mode_owner(fighter->held_obj, ITEM_MODE_HELD, fighter->slot);
        }
        pl_end_action_choose_state((Fighter *)fighter);
    }
    if (fighter->count_c != 0) {
        fighter->count_c--;
    }
}

/* Mode 15, item class 3, air: the same while it sinks slowly. */
void pl_mode15_cls03_f1(Player *fighter)
{
    if ((fighter->held & BTN_XY) || fighter->count_c) {
        if (fighter->held & BTN_DIRS) {
            fighter->target_yaw = (unsigned short)(pl_stick_dir_angle((Fighter *)fighter) +
                                                   g_cam_yaw16 - fighter->rot.y);
            if (fighter->target_yaw & ANGLE_SIGN)
                fighter->target_yaw |= ANGLE_SIGN_EXT;
            if (fighter->target_yaw > ANGLE_2 || fighter->target_yaw < -ANGLE_2) {
                if (fighter->target_yaw > 0)
                    fighter->target_yaw = ANGLE_2;
                else
                    fighter->target_yaw = -ANGLE_2;
                fighter->rot.y = (unsigned short)(fighter->rot.y + fighter->target_yaw);
            }
        }
        if (--fighter->count_a < 0)
            fighter->count_a = 4;
        pl_step_motion((Fighter *)fighter);
        pl_apply_motion_translation((Fighter *)fighter);
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
            fighter->acc.y = fighter->saved_acc_y;
            pl_end_action_choose_state((Fighter *)fighter);
        }
    } else {
        fighter->acc.y = fighter->saved_acc_y;
        if (pl_can_release_held_item((Fighter *)fighter)) {
            pl_held_item_release((Fighter *)fighter);
            fighter->held_kind = 0;
            fighter->held_obj = 0;
        } else {
            obj_set_mode_owner(fighter->held_obj, ITEM_MODE_HELD, fighter->slot);
        }
        pl_end_action_choose_state((Fighter *)fighter);
    }
    if (fighter->vel.y <= 0.0f && pl_landed((Fighter *)fighter, 0.0f)) {
        pl_start_motion((Fighter *)fighter, MOT_BANK_COMMON, MOT_GUN_LAND);
        fighter->ground_mode = GROUND_STAND;
        fighter->step2 = 0;
        return;
    }
    if (!--fighter->count_b)
        fighter->acc.y *= 10.0f;
    if (fighter->count_c)
        fighter->count_c--;
    pl_apply_velocity((Fighter *)fighter);
    pl_apply_acceleration((Fighter *)fighter);
}

/* Mode 15: turns toward the opponent during the first frames if the first button was used, then calls the function
   for the item class (step) and ground or air (step2). */
void pl_mode15_update(Player *fighter)
{
    int diff;

    if (fighter->attack_button == ATTACK_BUTTON_X && fighter->timer) {
        diff = (unsigned short)(pl_angle_to_opponent((Fighter *)fighter) - fighter->rot.y);
        if (diff & ANGLE_SIGN) {
            diff |= ANGLE_SIGN_EXT;
        }
        if (fighter->timer > 0) {
            fighter->rot.y = (unsigned short)(fighter->rot.y + diff / fighter->timer);
        }
    }
    fighter->timer--;
    switch (fighter->step) {
    case 11:
        if (!fighter->step2) {
            pl_mode15_cls11_f0(fighter);
        } else {
            pl_mode15_cls11_f1(fighter);
        }
        break;
    case 2:
        if (!fighter->step2) {
            pl_mode15_cls02_f0(fighter);
        } else {
            pl_mode15_cls02_f1(fighter);
        }
        break;
    case 4:
    case 16:
        if (!fighter->step2) {
            pl_mode15_cls04_16_f0(fighter);
        } else {
            pl_mode15_cls04_16_f1(fighter);
        }
        break;
    case 15:
        if (!fighter->step2) {
            pl_mode15_cls15_f0(fighter);
        } else {
            pl_mode15_cls15_f1(fighter);
        }
        break;
    case 5:
    case 6:
    case 7:
        if (!fighter->step2) {
            pl_mode15_cls05_07_f0(fighter);
        } else {
            pl_mode15_cls05_07_f1(fighter);
        }
        break;
    case 14:
        if (!fighter->step2) {
            pl_mode15_cls14_f0(fighter);
        } else {
            pl_mode15_cls14_f1(fighter);
        }
        break;
    case 8:
        if (!fighter->step2) {
            pl_mode15_cls08_f0(fighter);
        } else {
            pl_mode15_cls08_f1(fighter);
        }
        break;
    case 9:
    case 10:
    case 12:
        if (!fighter->step2) {
            pl_mode15_cls09_10_12_f0(fighter);
        } else {
            pl_mode15_cls09_10_12_f1(fighter);
        }
        break;
    case 3:
        if (!fighter->step2) {
            pl_mode15_cls03_f0(fighter);
        } else {
            pl_mode15_cls03_f1(fighter);
        }
        break;
    }
}
