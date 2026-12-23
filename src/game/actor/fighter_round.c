/* @unit 0c092908-0c09303c @bss 0c439e80-0c439e90 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"

typedef struct {
    float x, z;
} Vec2View;
typedef struct {
    char p0[4];
    signed char kind; /* 0x0004 */
    char p5[3];
    signed char f8; /* 0x0008 */
    signed char f9; /* 0x0009 */
    char pa[0x20 - 0xA];
    Vec3 pos; /* 0x0020 */
    char p2c[0x274 - 0x2C];
    float f274; /* 0x0274 */
    char p278[0x2DC - 0x278];
    PadButtons pad; /* 0x02DC */
    char p300[0x71B4 - 0x300];
    signed char f71b4; /* 0x71B4 */
    char p71b5[0x71BA - 0x71B5];
    signed char state; /* 0x71BA */
    char p71bb[0x71ED - 0x71BB];
    signed char f71ed; /* 0x71ED */
    char p71ee[0x71F1 - 0x71EE];
    signed char f71f1; /* 0x71F1 */
    signed char f71f2; /* 0x71F2 */
    signed char f71f3; /* 0x71F3 */
    char p71f4[0x7204 - 0x71F4];
    signed char f7204; /* 0x7204 */
    char p7205[2];
    signed char f7207; /* 0x7207 */
    char p7208[0x722C - 0x7208];
    float f722c; /* 0x722C */
    char p7230[2];
    signed char f7232; /* 0x7232 */
    char p7233[0x7241 - 0x7233];
    signed char f7241; /* 0x7241 */
    char p7242[0x72D0 - 0x7242];
} Player;

extern Player g_players[2];
extern SaveOptions g_save_options;
static Vec2View s_prev_pos[2];

extern char pl_try_char_special_move(Fighter *);
extern void cam_publish_active_position(char);
extern void pl_update_frame(Player *);
extern void pl_boss_update_frame(Player *);
extern void pl_blend_motion_pose(Fighter *);
extern float math_signed_sqrt(float);
extern float pl_opponent_dist_to_body_sphere(Player *, float);
extern void pl_update_distance_flags(Fighter *);
extern void ai_draw_debug_info(Player *);
extern void ai_update_slot(Player *);
extern void pl_vib_update(Fighter *);
extern void cmd_input_update(Fighter *);
extern void cmd_input_apply_to_fighter(Fighter *);

void keycfg_remap_player_buttons(int slot)
{
    PadButtons snap;
    int i;

    snap = g_players[slot].pad;
    g_players[slot].pad.cur &= 0xFFFCF8F8;
    g_players[slot].pad.prev &= 0xFFFCF8F8;
    g_players[slot].pad.press &= 0xFFFCF8F8;
    g_players[slot].pad.release &= 0xFFFCF8F8;
    g_players[slot].f7204 = 0;
    for (i = 0; i < 8; i++) {
        if (snap.cur & k_keycfg_physical_buttons[i]) {
            g_players[slot].pad.cur |= k_keycfg_action_buttons[g_save_options.key_config[slot][i]];
        }
        if (snap.prev & k_keycfg_physical_buttons[i]) {
            g_players[slot].pad.prev |= k_keycfg_action_buttons[g_save_options.key_config[slot][i]];
        }
        if (snap.press & k_keycfg_physical_buttons[i]) {
            g_players[slot].pad.press |= k_keycfg_action_buttons[g_save_options.key_config[slot][i]];
            g_players[slot].f7204 = k_keycfg_action_shoulder_modes[g_save_options.key_config[slot][i]];
        }
        if (snap.release & k_keycfg_physical_buttons[i]) {
            g_players[slot].pad.release |= k_keycfg_action_buttons[g_save_options.key_config[slot][i]];
        }
    }
}

void pl_try_special_moves_both(void)
{
    if (g_frame_counter & 1) {
        if (g_players[0].f7207) {
            if (pl_try_char_special_move((Fighter *)&g_players[0])) {
                return;
            } else if (g_players[1].f7207) {
                if (pl_try_char_special_move((Fighter *)&g_players[1])) {
                    return;
                }
            }
        } else if (g_players[1].f7207) {
            if (pl_try_char_special_move((Fighter *)&g_players[1])) {
                return;
            }
        }
    } else {
        if (g_players[1].f7207) {
            if (pl_try_char_special_move((Fighter *)&g_players[1])) {
                return;
            } else if (g_players[0].f7207) {
                if (pl_try_char_special_move((Fighter *)&g_players[0])) {
                    return;
                }
            }
        } else if (g_players[0].f7207) {
            if (pl_try_char_special_move((Fighter *)&g_players[0])) {
                return;
            }
        }
    }
}

void pl_update_frame_slot(signed char slot)
{
    cam_publish_active_position(slot);
    if (g_players[slot].f7232 == 0) {
        g_players[slot].f71b4 = 0;
        if (g_players[slot].kind != 10) {
            pl_update_frame(&g_players[slot]);
        } else {
            pl_boss_update_frame(&g_players[slot]);
        }
        pl_blend_motion_pose((Fighter *)&g_players[slot]);
    }
    if (g_players[slot].state != 23 && g_players[slot].state != 42) {
        g_players[slot].f71f3 = g_players[slot].f71f1;
    }
}

void game_update_fighters(void)
{
    g_fighter_distance = math_signed_sqrt(
        (g_players[0].pos.x - g_players[1].pos.x) * (g_players[0].pos.x - g_players[1].pos.x) +
        (g_players[0].pos.z - g_players[1].pos.z) * (g_players[0].pos.z - g_players[1].pos.z));
    g_players[0].f722c = pl_opponent_dist_to_body_sphere(&g_players[0], 0.0f);
    g_players[1].f722c = pl_opponent_dist_to_body_sphere(&g_players[1], 0.0f);
    g_players[0].f71f2 = g_players[0].f71f1;
    g_players[1].f71f2 = g_players[1].f71f1;
    pl_update_distance_flags((Fighter *)&g_players[0]);
    pl_update_distance_flags((Fighter *)&g_players[1]);
    cam_publish_active_position(0);
    switch (g_game_work.input_mode) {
    case 0:
        g_players[0].pad.cur = g_players[0].pad.prev = g_players[0].pad.press =
            g_players[0].pad.release = 0;
        break;
    case 1:
        if (g_players[0].f71ed) {
            if (g_players[0].kind != 10) {
                ai_draw_debug_info(&g_players[0]);
            } else {
                ai_update_slot(&g_players[0]);
            }
        } else {
            g_players[0].pad = g_pad_buttons[0];
            keycfg_remap_player_buttons(0);
        }
        if (g_players[0].kind != 10) {
            g_players[0].pad.cur &= 0xF4;
            g_players[0].pad.prev &= 0xF4;
            g_players[0].pad.press &= 0xF4;
            g_players[0].pad.release &= 0xF4;
        } else {
            g_players[0].pad.cur &= 0xF0;
            g_players[0].pad.prev &= 0xF0;
            g_players[0].pad.press &= 0xF0;
            g_players[0].pad.release &= 0xF0;
        }
        break;
    case 2:
        if (g_players[0].f71ed) {
            if (g_players[0].kind != 10) {
                ai_draw_debug_info(&g_players[0]);
            } else {
                ai_update_slot(&g_players[0]);
            }
        } else {
            g_players[0].pad = g_pad_buttons[0];
            keycfg_remap_player_buttons(0);
        }
        break;
    }
    if (g_players[0].f7241) {
        g_players[0].pad.cur = g_players[0].pad.prev = g_players[0].pad.press =
            g_players[0].pad.release = 0;
    }
    pl_vib_update((Fighter *)&g_players[0]);
    cmd_input_update((Fighter *)&g_players[0]);
    cmd_input_apply_to_fighter((Fighter *)&g_players[0]);
    cam_publish_active_position(1);
    switch (g_game_work.input_mode) {
    case 0:
        g_players[1].pad.cur = g_players[1].pad.prev = g_players[1].pad.press =
            g_players[1].pad.release = 0;
        break;
    case 1:
        if (g_players[1].f71ed) {
            if (g_players[1].kind != 10) {
                ai_draw_debug_info(&g_players[1]);
            } else {
                ai_update_slot(&g_players[1]);
            }
        } else {
            g_players[1].pad = g_pad_buttons[1];
            keycfg_remap_player_buttons(1);
        }
        if (g_players[1].kind != 10) {
            g_players[1].pad.cur &= 0xF4;
            g_players[1].pad.prev &= 0xF4;
            g_players[1].pad.press &= 0xF4;
            g_players[1].pad.release &= 0xF4;
        } else {
            g_players[1].pad.cur &= 0xF0;
            g_players[1].pad.prev &= 0xF0;
            g_players[1].pad.press &= 0xF0;
            g_players[1].pad.release &= 0xF0;
        }
        break;
    case 2:
        if (g_players[1].f71ed) {
            if (g_players[1].kind != 10) {
                ai_draw_debug_info(&g_players[1]);
            } else {
                ai_update_slot(&g_players[1]);
            }
        } else {
            g_players[1].pad = g_pad_buttons[1];
            keycfg_remap_player_buttons(1);
        }
        break;
    }
    if (g_players[1].f7241) {
        g_players[1].pad.cur = g_players[1].pad.prev = g_players[1].pad.press =
            g_players[1].pad.release = 0;
    }
    pl_vib_update((Fighter *)&g_players[1]);
    cmd_input_update((Fighter *)&g_players[1]);
    cmd_input_apply_to_fighter((Fighter *)&g_players[1]);
    if (g_players[0].f7207 || g_players[1].f7207) {
        pl_try_special_moves_both();
    }
    if (g_players[0].f8 == 1 && g_players[0].f9 == 3) {
        g_players[1].pos.x += g_players[0].pos.x - s_prev_pos[0].x;
        g_players[1].pos.z += g_players[0].pos.z - s_prev_pos[0].z;
        pl_update_frame_slot(1);
        pl_update_frame_slot(0);
    } else if (g_players[1].f8 == 1 && g_players[1].f9 == 3) {
        g_players[0].pos.x += g_players[1].pos.x - s_prev_pos[1].x;
        g_players[0].pos.z += g_players[1].pos.z - s_prev_pos[1].z;
        pl_update_frame_slot(0);
        pl_update_frame_slot(1);
    } else if (g_frame_counter & 1) {
        pl_update_frame_slot(0);
        if (!(g_players[1].f8 == 1 && g_players[1].f9 == 3)) {
            pl_update_frame_slot(1);
        }
    } else {
        pl_update_frame_slot(1);
        if (!(g_players[0].f8 == 1 && g_players[0].f9 == 3)) {
            pl_update_frame_slot(0);
        }
    }
    if (g_players[0].f274 > 0.0f) {
        g_players[0].pos.y -= 3.0f;
    }
    if (g_players[1].f274 > 0.0f) {
        g_players[1].pos.y -= 3.0f;
    }
    s_prev_pos[0].x = g_players[0].pos.x;
    s_prev_pos[0].z = g_players[0].pos.z;
    s_prev_pos[1].x = g_players[1].pos.x;
    s_prev_pos[1].z = g_players[1].pos.z;
}
