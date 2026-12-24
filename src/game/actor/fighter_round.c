/* @unit 0c092908-0c09303c @bss 0c439e80-0c439e90 -macsave=1 -extra=a=400 */
/* Frame update of both fighters. */
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    float x, z;
} Vec2View;
typedef struct {
    char p0[4];
    signed char chara; /* 0x0004 */
    char p5[3];
    signed char state; /* 0x0008 */
    signed char ctrl; /* 0x0009 */
    char pa[0x20 - 0xA];
    Vec3 pos; /* 0x0020 */
    char p2c[0x274 - 0x2C];
    float ground_contact; /* 0x0274 */
    char p278[0x2DC - 0x278];
    PadButtons pad; /* 0x02DC */
    char p300[0x71B4 - 0x300];
    signed char use_owner_motion; /* 0x71B4 */
    char p71b5[0x71BA - 0x71B5];
    signed char state_id; /* 0x71BA */
    char p71bb[0x71ED - 0x71BB];
    signed char cpu_controlled; /* 0x71ED */
    char p71ee[0x71F1 - 0x71EE];
    signed char power_form; /* 0x71F1 */
    signed char model_form; /* 0x71F2 */
    signed char power_active; /* 0x71F3 */
    char p71f4[0x7204 - 0x71F4];
    signed char f7204; /* 0x7204 */
    char p7205[2];
    signed char cmd_a; /* 0x7207 */
    char p7208[0x722C - 0x7208];
    float opponent_dist; /* 0x722C */
    char p7230[2];
    signed char world_freeze; /* 0x7232 */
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

/* Translates the buttons of a pad with the key configuration of the player. A button can stand for two actions at
   once. */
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
            g_players[slot].pad.press |=
                k_keycfg_action_buttons[g_save_options.key_config[slot][i]];
            g_players[slot].f7204 =
                k_keycfg_action_shoulder_modes[g_save_options.key_config[slot][i]];
        }
        if (snap.release & k_keycfg_physical_buttons[i]) {
            g_players[slot].pad.release |=
                k_keycfg_action_buttons[g_save_options.key_config[slot][i]];
        }
    }
}

/* Tries the special moves of both fighters, alternating the first one */
void pl_try_special_moves_both(void)
{
    if (g_frame_counter & 1) {
        if (g_players[0].cmd_a) {
            if (pl_try_char_special_move((Fighter *)&g_players[0])) {
                return;
            } else if (g_players[1].cmd_a) {
                if (pl_try_char_special_move((Fighter *)&g_players[1])) {
                    return;
                }
            }
        } else if (g_players[1].cmd_a) {
            if (pl_try_char_special_move((Fighter *)&g_players[1])) {
                return;
            }
        }
    } else {
        if (g_players[1].cmd_a) {
            if (pl_try_char_special_move((Fighter *)&g_players[1])) {
                return;
            } else if (g_players[0].cmd_a) {
                if (pl_try_char_special_move((Fighter *)&g_players[0])) {
                    return;
                }
            }
        } else if (g_players[0].cmd_a) {
            if (pl_try_char_special_move((Fighter *)&g_players[0])) {
                return;
            }
        }
    }
}

/* Updates one fighter: camera position, frame, pose and power form flag */
void pl_update_frame_slot(signed char slot)
{
    cam_publish_active_position(slot);
    if (g_players[slot].world_freeze == 0) {
        g_players[slot].use_owner_motion = 0;
        if (g_players[slot].chara != CHARA_VALGAS_BOSS) {
            pl_update_frame(&g_players[slot]);
        } else {
            pl_boss_update_frame(&g_players[slot]);
        }
        pl_blend_motion_pose((Fighter *)&g_players[slot]);
    }
    if (g_players[slot].state_id != PL_STATE_POWER_CHANGE &&
        g_players[slot].state_id != PL_STATE_TRANSFORM) {
        g_players[slot].power_active = g_players[slot].power_form;
    }
}

/* One frame of both fighters: distances, input, then the update itself. input_mode 0 gives no input, 1 only
   movement and jump, 2 everything; the AI fills the pad of a CPU fighter in the same place. After the commands and
   throws of both, a thrower is updated before its victim; otherwise the order changes every frame, so that nobody
   has an advantage. At the end both are pressed 3 units down to keep the contact with the ground. */
void game_update_fighters(void)
{
    g_fighter_distance = math_signed_sqrt(
        (g_players[0].pos.x - g_players[1].pos.x) * (g_players[0].pos.x - g_players[1].pos.x) +
        (g_players[0].pos.z - g_players[1].pos.z) * (g_players[0].pos.z - g_players[1].pos.z));
    g_players[0].opponent_dist = pl_opponent_dist_to_body_sphere(&g_players[0], 0.0f);
    g_players[1].opponent_dist = pl_opponent_dist_to_body_sphere(&g_players[1], 0.0f);
    g_players[0].model_form = g_players[0].power_form;
    g_players[1].model_form = g_players[1].power_form;
    pl_update_distance_flags((Fighter *)&g_players[0]);
    pl_update_distance_flags((Fighter *)&g_players[1]);
    cam_publish_active_position(0);
    switch (g_game_work.input_mode) {
    case 0:
        g_players[0].pad.cur = g_players[0].pad.prev = g_players[0].pad.press =
            g_players[0].pad.release = 0;
        break;
    case 1:
        if (g_players[0].cpu_controlled) {
            if (g_players[0].chara != CHARA_VALGAS_BOSS) {
                ai_draw_debug_info(&g_players[0]);
            } else {
                ai_update_slot(&g_players[0]);
            }
        } else {
            g_players[0].pad = g_pad_buttons[0];
            keycfg_remap_player_buttons(0);
        }
        if (g_players[0].chara != CHARA_VALGAS_BOSS) {
            g_players[0].pad.cur &= BTN_DIRS | BTN_A;
            g_players[0].pad.prev &= BTN_DIRS | BTN_A;
            g_players[0].pad.press &= BTN_DIRS | BTN_A;
            g_players[0].pad.release &= BTN_DIRS | BTN_A;
        } else {
            g_players[0].pad.cur &= BTN_DIRS;
            g_players[0].pad.prev &= BTN_DIRS;
            g_players[0].pad.press &= BTN_DIRS;
            g_players[0].pad.release &= BTN_DIRS;
        }
        break;
    case 2:
        if (g_players[0].cpu_controlled) {
            if (g_players[0].chara != CHARA_VALGAS_BOSS) {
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
        if (g_players[1].cpu_controlled) {
            if (g_players[1].chara != CHARA_VALGAS_BOSS) {
                ai_draw_debug_info(&g_players[1]);
            } else {
                ai_update_slot(&g_players[1]);
            }
        } else {
            g_players[1].pad = g_pad_buttons[1];
            keycfg_remap_player_buttons(1);
        }
        if (g_players[1].chara != CHARA_VALGAS_BOSS) {
            g_players[1].pad.cur &= BTN_DIRS | BTN_A;
            g_players[1].pad.prev &= BTN_DIRS | BTN_A;
            g_players[1].pad.press &= BTN_DIRS | BTN_A;
            g_players[1].pad.release &= BTN_DIRS | BTN_A;
        } else {
            g_players[1].pad.cur &= BTN_DIRS;
            g_players[1].pad.prev &= BTN_DIRS;
            g_players[1].pad.press &= BTN_DIRS;
            g_players[1].pad.release &= BTN_DIRS;
        }
        break;
    case 2:
        if (g_players[1].cpu_controlled) {
            if (g_players[1].chara != CHARA_VALGAS_BOSS) {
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
    if (g_players[0].cmd_a || g_players[1].cmd_a) {
        pl_try_special_moves_both();
    }
    if (g_players[0].state == 1 && g_players[0].ctrl == PL_CTRL_THROWN) {
        g_players[1].pos.x += g_players[0].pos.x - s_prev_pos[0].x;
        g_players[1].pos.z += g_players[0].pos.z - s_prev_pos[0].z;
        pl_update_frame_slot(1);
        pl_update_frame_slot(0);
    } else if (g_players[1].state == 1 && g_players[1].ctrl == PL_CTRL_THROWN) {
        g_players[0].pos.x += g_players[1].pos.x - s_prev_pos[1].x;
        g_players[0].pos.z += g_players[1].pos.z - s_prev_pos[1].z;
        pl_update_frame_slot(0);
        pl_update_frame_slot(1);
    } else if (g_frame_counter & 1) {
        pl_update_frame_slot(0);
        if (!(g_players[1].state == 1 && g_players[1].ctrl == PL_CTRL_THROWN)) {
            pl_update_frame_slot(1);
        }
    } else {
        pl_update_frame_slot(1);
        if (!(g_players[0].state == 1 && g_players[0].ctrl == PL_CTRL_THROWN)) {
            pl_update_frame_slot(0);
        }
    }
    if (g_players[0].ground_contact > 0.0f) {
        g_players[0].pos.y -= 3.0f;
    }
    if (g_players[1].ground_contact > 0.0f) {
        g_players[1].pos.y -= 3.0f;
    }
    s_prev_pos[0].x = g_players[0].pos.x;
    s_prev_pos[0].z = g_players[0].pos.z;
    s_prev_pos[1].x = g_players[1].pos.x;
    s_prev_pos[1].z = g_players[1].pos.z;
}
