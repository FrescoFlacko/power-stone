/* @unit 0c065cb4-0c06734c -macsave=1 -extra=a=400 */

#define OWN_g_players
#define OWN_pl_mode15_update
#include "game/globals.h"
#include "game/protos.h"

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
    short fec; /* 0x00EC */
    short fee; /* 0x00EE */
    short ff0; /* 0x00F0 */
    short ff2; /* 0x00F2 */
    char padf4[0x27C - 0xF4];
    signed char f27c; /* 0x027C */
    char pad27d[0x2D4 - 0x27D];
    float f2d4; /* 0x02D4 */
    char pad2d8[0x2DC - 0x2D8];
    unsigned int buttons; /* 0x02DC */
    unsigned int f2e0; /* 0x02E0 */
    unsigned int pressed; /* 0x02E4 */
    char pad2e8[0x300 - 0x2E8];
    FormMats forms[2]; /* 0x0300..0x1E80 */
    char pad1e80[0x719E - 0x1E80];
    unsigned short f719e; /* 0x719E */
    char pad71a0[0x71AA - 0x71A0];
    signed char f71aa; /* 0x71AA */
    char pad71ab[0x71BC - 0x71AB];
    signed char f71bc; /* 0x71BC */
    char pad71bd[0x71CC - 0x71BD];
    void *f71cc; /* 0x71CC */
    char pad71d0[0x71F1 - 0x71D0];
    signed char f71f1; /* 0x71F1 */
    char pad71f2[0x71F4 - 0x71F2];
    short f71f4; /* 0x71F4 */
    char pad71f6[0x721E - 0x71F6];
    signed char f721e; /* 0x721E */
    char pad721f[0x7236 - 0x721F];
    signed char f7236; /* 0x7236 */
    char pad7237[0x7248 - 0x7237];
    int f7248; /* 0x7248 */
    char pad724c[0x728C - 0x724C];
    float f728c; /* 0x728C */
    char pad7290[0x72D0 - 0x7290];
} Player;


extern Player g_players[2];

void pl_mode15_cls11_f0(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        }
        p->vel.y = 0.0f;
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    pl_apply_motion_translation((Fighter *)p);
    if (p->f719e == 10) {
        pl_held_item_set_mode15((Fighter *)p);
    }
}

void pl_mode15_cls11_f1(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        }
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    pl_apply_motion_translation((Fighter *)p);
    if (p->f719e == 10) {
        pl_held_item_set_mode15((Fighter *)p);
    }
}

void pl_mode15_cls02_f0(Player *p)
{
    Vec3 vec;

    if (pl_step_motion((Fighter *)p)) {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        } else {
            obj_set_mode_owner(p->f71cc, 5, p->slot);
        }
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    pl_apply_motion_translation((Fighter *)p);
    if (p->f719e == 18) {
        pl_held_item_fire((Fighter *)p);
    }
    if (p->f719e > 18) {
        if (p->ff0 != 0) {
            p->pos.x += math_cos_angle16(0x14000 - p->rot.y) * p->vel.x;
            p->pos.z += math_sin_angle16(0x14000 - p->rot.y) * p->vel.x;
            p->vel.x -= p->acc.y;
            p->ff0--;
            if (!(g_frame_counter & 3)) {
                thunk_math_mat_get_translate(
                    (Joint *)g_players[p->slot].forms[g_players[p->slot].f71f1].mc60, &vec);
                vec.y = p->f2d4;
                fx_spawn_effect_at_point(p->slot, &vec);
                thunk_math_mat_get_translate(
                    (Joint *)g_players[p->slot].forms[g_players[p->slot].f71f1].ma50, &vec);
                vec.y = p->f2d4;
                fx_spawn_effect_at_point(p->slot, &vec);
            }
        }
    }
    if (!pl_can_release_held_item((Fighter *)p)) {
        if (!p->f71f1 || (p->f71f1 && p->f71f4)) {
            if (p->f719e > 38) {
                if (p->pressed & 0x600) {
                    pl_start_motion((Fighter *)p, 2, 243);
                    p->fec = 10;
                    p->ff0 = 9;
                    p->vel.x = -4.0f;
                    p->acc.x = -p->vel.x / (float)p->ff0;
                    p->vel.y = p->acc.y = 0.0f;
                }
            }
        }
    }
}

void pl_mode15_cls02_f1(Player *p)
{
    Vec3 vec;

    if (pl_step_motion((Fighter *)p) || (p->vel.y <= 0.0f && pl_landed((Fighter *)p, 0.0f))) {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        } else {
            obj_set_mode_owner(p->f71cc, 5, p->slot);
        }
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    pl_apply_motion_translation((Fighter *)p);
    if (p->f719e == 18) {
        pl_held_item_fire((Fighter *)p);
        p->vel.y /= 2.0f;
    }
    if (p->f719e > 18) {
        if (p->ff0 != 0) {
            if (p->vel.y < 0.0f) {
                p->pos.x += math_cos_angle16(0x14000 - p->rot.y) * p->vel.x;
                p->pos.z += math_sin_angle16(0x14000 - p->rot.y) * p->vel.x;
                p->vel.x -= p->acc.y;
            }
            p->ff0--;
        }
    }
    p->pos.y += p->vel.y;
    p->vel.y += p->acc.y;
    if (p->vel.y < 0.0f) {
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
    }
}

void pl_mode15_cls08_f0(Player *p)
{
    Vec3 vec;

    if (pl_step_motion((Fighter *)p)) {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        } else {
            obj_set_mode_owner(p->f71cc, 5, p->slot);
        }
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    if (p->f719e == 20) {
        obj_set_mode_owner(p->f71cc, 13, p->slot);
    }
    if (p->f719e == 10) {
        fx_spawn_on_player_part(p->slot, 0, 8, 1, 20, 67, &k_weapon_class8_trail_from, &k_weapon_class8_trail_to);
    }
    if (p->f719e == 19) {
        vec.x = p->pos.x + math_cos_angle16(0x14000 - p->rot.y) * 200.0f;
        vec.z = p->pos.z + math_sin_angle16(0x14000 - p->rot.y) * 200.0f;
        vec.y = p->pos.y;
        if (p->f27c == 2) {
            fx_spawn_ground_burst(&vec, 1);
        } else {
            fx_spawn_eight_point_effect(p->slot, &vec);
            fx_spawn_falling_sprite_kind85(&vec, (unsigned short)(p->rot.y + 0x8000));
        }
    }
    pl_apply_motion_translation((Fighter *)p);
}

void pl_mode15_cls08_f1(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        } else {
            obj_set_mode_owner(p->f71cc, 5, p->slot);
        }
        p->vel.y = 0.0f;
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    if (p->f719e == 20) {
        obj_set_mode_owner(p->f71cc, 13, p->slot);
    }
    if (p->f719e == 12) {
        fx_spawn_on_player_part(p->slot, 0, 8, 1, 13, 67, &k_weapon_class8_trail_from, &k_weapon_class8_trail_to);
    }
    pl_apply_motion_translation((Fighter *)p);
}

void pl_mode15_cls09_10_12_f0(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->fee == 0) {
        pl_held_item_set_mode15((Fighter *)p);
    }
    if (p->f71aa) {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        }
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_mode15_cls09_10_12_f1(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->fee == 0) {
        pl_held_item_set_mode15((Fighter *)p);
    }
    if (p->f71aa) {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        }
        p->vel.y = 0.0f;
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_mode15_cls04_16_f0(Player *p)
{
    signed char form;

    if (pl_step_motion((Fighter *)p)) {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        } else {
            obj_set_mode_owner(p->f71cc, 5, p->slot);
        }
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    pl_apply_motion_translation((Fighter *)p);
    if (p->f719e == 10 && !p->fee) {
        pl_held_item_fire((Fighter *)p);
        p->fee++;
    }
    if (!pl_can_release_held_item((Fighter *)p)) {
        if (!(form = p->f71f1) || (form && p->f71f4)) {
            if (p->fee < 5) {
                if ((p->fee == 1 && p->f719e >= 24) || (p->fee >= 2 && p->f719e >= 13)) {
                    if (p->pressed & 0x600) {
                        pl_start_motion((Fighter *)p, 2, 87);
                        pl_held_item_fire((Fighter *)p);
                        p->fee++;
                    }
                }
            }
        }
    }
}

void pl_mode15_cls04_16_f1(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        } else {
            obj_set_mode_owner(p->f71cc, 5, p->slot);
        }
        p->vel.y = 0.0f;
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    pl_apply_motion_translation((Fighter *)p);
    if (p->f719e == 10 && !p->fee) {
        pl_held_item_fire((Fighter *)p);
        p->fee++;
    }
    if (!pl_can_release_held_item((Fighter *)p)) {
        if (p->fee < 5) {
            if (((p->fee == 1 && p->f719e >= 29) || (p->fee >= 2 && p->f719e >= 13))) {
                if (p->pressed & 0x600) {
                    pl_start_motion((Fighter *)p, 2, 89);
                    pl_held_item_fire((Fighter *)p);
                    p->fee++;
                }
            }
        }
    }
}

void pl_mode15_cls15_f0_phase0(Player *p)
{
    pl_step_motion((Fighter *)p);
    if (p->f719e == 20) {
        pl_held_item_fire((Fighter *)p);
        p->phase++;
    }
}

void pl_mode15_cls15_f0_phase1(Player *p)
{
    if (p->ff0 == 0) {
        if (!p->f71f1 || (p->f71f1 && p->f71f4)) {
            if (!(p->buttons & 0x600)) {
                obj_set_mode_owner(p->f71cc, 5, p->slot);
                pl_start_motion((Fighter *)p, 2, 120);
                p->phase++;
            }
        }
    } else {
        p->ff0--;
    }
}

void pl_wait_anim_end_d(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_mode15_cls15_f0(Player *p)
{
    if (pl_can_release_held_item((Fighter *)p)) {
        pl_held_item_release((Fighter *)p);
        p->f7236 = 0;
        p->f71cc = 0;
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    if (p->phase == 1 && (p->buttons & 0xf0)) {
        p->f7248 = (unsigned short)(pl_stick_dir_angle((Fighter *)p) + g_cam_yaw16 - p->rot.y);
        if (p->f7248 & 0x8000) {
            p->f7248 |= 0xffff0000;
        }
        if (p->f7248 > 364 || p->f7248 < -364) {
            if (p->f7248 > 0) {
                p->f7248 = 364;
            } else {
                p->f7248 = -364;
            }
            p->rot.y = (unsigned short)(p->rot.y + (short)p->f7248);
        }
    }
    switch (p->phase) {
    case 0:
        pl_mode15_cls15_f0_phase0(p);
        break;
    case 1:
        pl_mode15_cls15_f0_phase1(p);
        break;
    case 2:
        pl_wait_anim_end_d(p);
        break;
    }
}

void pl_mode15_cls15_f1_phase0(Player *p)
{
    pl_step_motion((Fighter *)p);
    if (p->f719e == 16) {
        pl_held_item_fire((Fighter *)p);
        p->phase++;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_mode15_cls15_f1_phase1(Player *p)
{
    if (p->ff0 == 0) {
        if (!p->f71f1 || (p->f71f1 && p->f71f4)) {
            if (!(p->buttons & 0x600)) {
                pl_start_motion((Fighter *)p, 2, 122);
                obj_set_mode_owner(p->f71cc, 5, p->slot);
                p->acc.y = p->f728c;
                p->phase++;
            }
        }
    } else {
        p->ff0--;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_mode15_cls15_f1_phase2(Player *p)
{
    if (pl_step_motion((Fighter *)p) || (!(p->vel.y > 0.0f) && pl_landed((Fighter *)p, 0.0f))) {
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_mode15_cls15_f1(Player *p)
{
    if (pl_can_release_held_item((Fighter *)p)) {
        pl_held_item_release((Fighter *)p);
        p->f7236 = 0;
        p->f71cc = 0;
        p->acc.y = p->f728c;
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    if (p->phase == 1 && (p->buttons & 0xf0)) {
        p->f7248 = (unsigned short)(pl_stick_dir_angle((Fighter *)p) + g_cam_yaw16 - p->rot.y);
        if (p->f7248 & 0x8000) {
            p->f7248 |= 0xffff0000;
        }
        if (p->f7248 > 364 || p->f7248 < -364) {
            if (p->f7248 > 0) {
                p->f7248 = 364;
            } else {
                p->f7248 = -364;
            }
            p->rot.y = (unsigned short)(p->rot.y + (short)p->f7248);
        }
    }
    switch (p->phase) {
    case 0:
        pl_mode15_cls15_f1_phase0(p);
        break;
    case 1:
        pl_mode15_cls15_f1_phase1(p);
        break;
    case 2:
        pl_mode15_cls15_f1_phase2(p);
        break;
    }
}

void pl_mode15_cls05_07_f0(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        } else {
            obj_set_mode_owner(p->f71cc, 5, p->slot);
        }
        pl_end_action_choose_state((Fighter *)p);
        return;
    }
    if (p->f719e == 13) {
        obj_set_mode_owner(p->f71cc, 13, p->slot);
    }
    if (p->f719e == 9) {
        switch (p->step) {
        case 5:
        case 14:
            fx_spawn_on_player_part(p->slot, 0, 8, 1, 20, 67, &k_weapon_swing_trail_step5_from, &k_weapon_swing_trail_step5_to);
            break;
        case 6:
            fx_spawn_on_player_part(p->slot, 0, 8, 1, 20, 67, &k_weapon_swing_trail_step6_from, &k_weapon_swing_trail_step6_to);
            break;
        case 7:
            fx_spawn_on_player_part(p->slot, 0, 8, 1, 20, 67, &k_weapon_swing_trail_step7_from, &k_weapon_swing_trail_step7_to);
            break;
        }
    }
    pl_apply_motion_translation((Fighter *)p);
}

void pl_mode15_cls05_07_f1_move(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_motion_translation((Fighter *)p);
    if (--p->fee == 0) {
        obj_set_mode_owner(p->f71cc, 13, p->slot);
        p->vel.y = -17.5f;
        p->acc.y = 0.0f;
        p->vel.x = math_cos_angle16(-p->rot.y + 0x14000) * 17.5f;
        p->vel.z = math_sin_angle16(-p->rot.y + 0x14000) * 17.5f;
        p->phase++;
    }
}

void pl_mode15_cls05_07_f1_land(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    if (p->vel.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        } else {
            obj_set_mode_owner(p->f71cc, 5, p->slot);
        }
        pl_change_state((Fighter *)p, 6, 0);
    }
}

void pl_mode15_cls05_07_f1(Player *p)
{
    switch (p->phase) {
    case 0:
        pl_mode15_cls05_07_f1_move(p);
        break;
    case 1:
        pl_mode15_cls05_07_f1_land(p);
        break;
    }
    if (p->f719e == 9) {
        switch (p->step) {
        case 5:
        case 14:
            fx_spawn_on_player_part(p->slot, 0, 8, 1, 30, 67, &k_weapon_swing_trail_step5_from, &k_weapon_swing_trail_step5_to);
            break;
        case 6:
            fx_spawn_on_player_part(p->slot, 0, 8, 1, 30, 67, &k_weapon_swing_trail_step6_from, &k_weapon_swing_trail_step6_to);
            break;
        case 7:
            fx_spawn_on_player_part(p->slot, 0, 8, 1, 30, 67, &k_weapon_swing_trail_step7_from, &k_weapon_swing_trail_step7_to);
            break;
        }
    }
}

void pl_mode15_cls14_f0_phase0(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        obj_set_mode_owner(p->f71cc, 13, p->slot);
        p->fee = 20;
        p->phase++;
    }
}

void pl_mode15_cls14_f0_phase1(Player *p)
{
    if (--p->fee <= 0) {
        pl_start_motion((Fighter *)p, 2, 100);
        p->phase++;
    }
}

void pl_mode15_cls14_f0_phase2(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        } else {
            obj_set_mode_owner(p->f71cc, 5, p->slot);
        }
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_mode15_cls14_f0(Player *p)
{
    switch (p->phase) {
    case 0:
        pl_mode15_cls14_f0_phase0(p);
        break;
    case 1:
        pl_mode15_cls14_f0_phase1(p);
        break;
    case 2:
        pl_mode15_cls14_f0_phase2(p);
        break;
    }
}

void pl_mode15_cls14_f1_phase0(Player *p)
{
    if (pl_step_motion((Fighter *)p)) {
        p->fee = 6;
        p->phase++;
        return;
    }
    if (p->f719e == 18) {
        obj_set_mode_owner(p->f71cc, 13, p->slot);
    }
}

void pl_mode15_cls14_f1_phase1(Player *p)
{
    if (--p->fee == 0) {
        pl_start_motion((Fighter *)p, 2, 102);
        p->rot.x = 0;
        p->phase++;
    }
}

void pl_mode15_cls14_f1_phase2(Player *p)
{
    pl_step_motion((Fighter *)p);
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
    if (p->vel.y < 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        } else {
            obj_set_mode_owner(p->f71cc, 5, p->slot);
        }
        pl_end_action_choose_state((Fighter *)p);
    }
}

void pl_mode15_cls14_f1(Player *p)
{
    switch (p->phase) {
    case 0:
        pl_mode15_cls14_f1_phase0(p);
        break;
    case 1:
        pl_mode15_cls14_f1_phase1(p);
        break;
    case 2:
        pl_mode15_cls14_f1_phase2(p);
        break;
    }
}

void pl_mode15_cls03_f0(Player *p)
{
    signed char form;

    if ((p->buttons & 0x600) || p->ff2 != 0) {
        if (p->buttons & 0xF0) {
            p->f7248 = (unsigned short)(pl_stick_dir_angle((Fighter *)p) + g_cam_yaw16 - p->rot.y);
            if (p->f7248 & 0x8000) {
                p->f7248 |= 0xFFFF0000;
            }
            if (p->f7248 > 364 || p->f7248 < -364) {
                if (p->f7248 > 0) {
                    p->f7248 = 364;
                } else {
                    p->f7248 = -364;
                }
                p->rot.y = (unsigned short)(p->rot.y + p->f7248);
            }
        }
        if (--p->fee < 0) {
            p->fee = 4;
        }
        pl_step_motion((Fighter *)p);
        pl_apply_motion_translation((Fighter *)p);
        if (pl_can_release_held_item((Fighter *)p)) {
            if (!(form = p->f71f1) || (form && p->f71f4)) {
                pl_held_item_release((Fighter *)p);
                p->f7236 = 0;
                p->f71cc = 0;
                pl_end_action_choose_state((Fighter *)p);
            }
        }
    } else {
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        } else {
            obj_set_mode_owner(p->f71cc, 5, p->slot);
        }
        pl_end_action_choose_state((Fighter *)p);
    }
    if (p->ff2 != 0) {
        p->ff2--;
    }
}

void pl_mode15_cls03_f1(Player *p)
{
    if ((p->buttons & 0x600) || p->ff2) {
        if (p->buttons & 0xF0) {
            p->f7248 = (unsigned short)(pl_stick_dir_angle((Fighter *)p) + g_cam_yaw16 - p->rot.y);
            if (p->f7248 & 0x8000)
                p->f7248 |= 0xFFFF0000;
            if (p->f7248 > 364 || p->f7248 < -364) {
                if (p->f7248 > 0)
                    p->f7248 = 364;
                else
                    p->f7248 = -364;
                p->rot.y = (unsigned short)(p->rot.y + p->f7248);
            }
        }
        if (--p->fee < 0)
            p->fee = 4;
        pl_step_motion((Fighter *)p);
        pl_apply_motion_translation((Fighter *)p);
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
            p->acc.y = p->f728c;
            pl_end_action_choose_state((Fighter *)p);
        }
    } else {
        p->acc.y = p->f728c;
        if (pl_can_release_held_item((Fighter *)p)) {
            pl_held_item_release((Fighter *)p);
            p->f7236 = 0;
            p->f71cc = 0;
        } else {
            obj_set_mode_owner(p->f71cc, 5, p->slot);
        }
        pl_end_action_choose_state((Fighter *)p);
    }
    if (p->vel.y <= 0.0f && pl_landed((Fighter *)p, 0.0f)) {
        pl_start_motion((Fighter *)p, 2, 242);
        p->f71bc = 0;
        p->step2 = 0;
        return;
    }
    if (!--p->ff0)
        p->acc.y *= 10.0f;
    if (p->ff2)
        p->ff2--;
    pl_apply_velocity((Fighter *)p);
    pl_apply_acceleration((Fighter *)p);
}

void pl_mode15_update(Player *p)
{
    int diff;

    if (p->f721e == 0 && p->fec) {
        diff = (unsigned short)(pl_angle_to_opponent((Fighter *)p) - p->rot.y);
        if (diff & 0x8000) {
            diff |= 0xFFFF0000;
        }
        if (p->fec > 0) {
            p->rot.y = (unsigned short)(p->rot.y + diff / p->fec);
        }
    }
    p->fec--;
    switch (p->step) {
    case 11:
        if (!p->step2) {
            pl_mode15_cls11_f0(p);
        } else {
            pl_mode15_cls11_f1(p);
        }
        break;
    case 2:
        if (!p->step2) {
            pl_mode15_cls02_f0(p);
        } else {
            pl_mode15_cls02_f1(p);
        }
        break;
    case 4:
    case 16:
        if (!p->step2) {
            pl_mode15_cls04_16_f0(p);
        } else {
            pl_mode15_cls04_16_f1(p);
        }
        break;
    case 15:
        if (!p->step2) {
            pl_mode15_cls15_f0(p);
        } else {
            pl_mode15_cls15_f1(p);
        }
        break;
    case 5:
    case 6:
    case 7:
        if (!p->step2) {
            pl_mode15_cls05_07_f0(p);
        } else {
            pl_mode15_cls05_07_f1(p);
        }
        break;
    case 14:
        if (!p->step2) {
            pl_mode15_cls14_f0(p);
        } else {
            pl_mode15_cls14_f1(p);
        }
        break;
    case 8:
        if (!p->step2) {
            pl_mode15_cls08_f0(p);
        } else {
            pl_mode15_cls08_f1(p);
        }
        break;
    case 9:
    case 10:
    case 12:
        if (!p->step2) {
            pl_mode15_cls09_10_12_f0(p);
        } else {
            pl_mode15_cls09_10_12_f1(p);
        }
        break;
    case 3:
        if (!p->step2) {
            pl_mode15_cls03_f0(p);
        } else {
            pl_mode15_cls03_f1(p);
        }
        break;
    }
}
