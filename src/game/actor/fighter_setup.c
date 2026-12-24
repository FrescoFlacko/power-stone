/* @unit 0c099390-0c099c08 @fill 00 -extra=a=400 -macsave=1 */
/* Set-up of a fighter: record, start of a round, model parts, tint and pose. */

#include "game/game.h"
#include "../include/ps1_constants.h"

typedef struct {
    char a[72];
    char b[72];
} TexEntry;
extern TexEntry k_pl_tex_entries[12][2];

extern Fighter g_players[2];
extern unsigned char g_select_player_mode;
extern SaveOptions g_save_options;
extern signed char k_pl_stun_limit_by_char[];
extern signed char g_7f304b;
extern signed char g_last_match_result[];
extern GameState g_game_state;
extern Vec3 g_start_pos_tab[2][15];
extern Vec3 g_spawn_pos_tab[2];
extern Rot3 k_set_spawn_position_rot[2];
extern char k_pl_effect_flags_by_form[12][2][3];
extern float g_model_scale_tab[][2];
extern unsigned int g_frame_counter;

extern void res_pl_textures_release(void);
extern void res_pl_textures_release_all(void);
extern void res_load_pl_models(char);
extern int res_load_pl_motion_data(char, char);
extern int hit_load_player_table(char, char);
extern void pl_timer_arm_forever(Fighter *p);
extern void pl_load_gravity(Fighter *p);
extern void pl_init_model_parts(Fighter *p, char *a, char *b);
extern void pl_change_state(Fighter *p, int a, int b);
extern int pl_angle_to_opponent(Fighter *p);
extern Joint *pl_get_part_by_type(Fighter *p, int a, int b);
extern void pl_sway_reset(Fighter *p);
extern void pl_reset_model_parts_noop_hook(Fighter *p);
extern void fxslot_start_player_light(signed char);

void pl_reset_for_new_round(Fighter *p);
void pl_set_spawn_position(Fighter *p);
void pl_reset_model_parts(Fighter *p);
void pl_setup_noop(Fighter *p);
void pl_clear_tint_flag(Fighter *p);
void pl_reset_pose(Fighter *p);

/* Calls res_pl_textures_release */
void res_pl_textures_release_call(void)
{
    res_pl_textures_release();
}

/* Jump thunk to `res_pl_textures_release_all` */
void thunk_res_pl_textures_release_all(void)
{
    res_pl_textures_release_all();
}

/* Loads models, motions and hit tables of both fighters for the debug editors */
void res_load_players_for_debug(void)
{
    res_load_pl_models(0);
    res_load_pl_models(1);
    res_load_pl_motion_data(0, g_players[0].chara);
    res_load_pl_motion_data(1, g_players[1].chara);
    hit_load_player_table(0, g_players[0].chara);
    hit_load_player_table(1, g_players[1].chara);
}

/* Fills the record for a match. Decides who is a CPU fighter, and gives him the other colour when both have the
   same character. */
void pl_init_player_record(char slot)
{
    Fighter *fighter = &g_players[slot];

    fighter->opponent = &g_players[1 - (slot & 1)];
    switch (g_select_player_mode) {
    case 0:
        g_players[slot].cpu_controlled = 1;
        fighter->pad_no = 1;
        if (fighter->chara == fighter->opponent->chara &&
            fighter->pad_no == fighter->opponent->pad_no)
            fighter->pad_no = (fighter->pad_no == 1) ? 2 : 1;
        break;
    case 3:
        fighter->cpu_controlled = 0;
        break;
    default:
        if (slot != g_select_player_mode - 1) {
            fighter->pad_no = 1;
            if (fighter->chara == fighter->opponent->chara &&
                fighter->pad_no == fighter->opponent->pad_no)
                fighter->pad_no = (fighter->pad_no == 1) ? 2 : 1;
            fighter->cpu_controlled = 1;
        } else {
            fighter->cpu_controlled = 0;
        }
        break;
    }
    fighter->active = 1;
    fighter->visible = 1;
    fighter->flags = 0;
    fighter->prio = fighter->slot ? 28 : 26;
    fighter->slot = slot;
    fighter->state = fighter->ctrl = fighter->step = fighter->step2 = fighter->step3 =
        fighter->work_b = 0;
    fighter->power_form = 0;
    fighter->status_effect = 0;
    fighter->status_timer = 0;
    pl_timer_arm_forever(fighter);
    fighter->slide_off = 1;
    fighter->held_kind = 0;
    pl_setup_noop(fighter);
    pl_set_spawn_position(fighter);
    pl_reset_pose(fighter);
    pl_load_gravity(fighter);
    pl_init_model_parts(fighter, k_pl_tex_entries[fighter->chara][1 - (fighter->pad_no & 1)].a,
                        k_pl_tex_entries[fighter->chara][1 - (fighter->pad_no & 1)].b);
    pl_reset_model_parts(fighter);
    switch (fighter->chara) {
    case CHARA_AYAME:
    case CHARA_ROUGE:
        break;
    }
    pl_reset_for_new_round(fighter);
}

/* Puts a fighter back for a round: normal form, full stun meter, one power stone. Health is filled up, except with an unlocked option where only the loser of the last round starts fresh. (The high nibble of the round result is explained in game_mode_intro.c.) */
extern Vec3 k_reset_for_new_round_zero;
extern char *k_pl_part_visibility_by_form[12][2];
extern float k_pl_tint_cycle_colors[4][3];
void pl_reset_for_new_round(Fighter *player)
{
    register Fighter *fighter;
    register SaveOptions *opt;
    Vec3 zero;

    opt = &g_save_options, fighter = player;
    zero = k_reset_for_new_round_zero;
    pl_change_state(fighter, PL_STATE_IDLE, 0);
    fighter->pos.y -= 10.0f;
    fighter->vel = zero;
    fighter->acc = zero;
    fighter->visible = 1;
    fighter->power_gauge = 0;
    fighter->power_active = 0;
    fighter->model_form = 0;
    fighter->power_form = 0;
    pl_reset_model_parts(fighter);
    pl_reset_pose(fighter);
    fighter->world_freeze = 0 << fighter->slot;
    fighter->combo_count = 0;
    fighter->cmd_a = 0;
    fighter->ground_contact = 1.0f;
    fighter->combo_flag = 0 << fighter->slot;
    fighter->shoulder_mode = 0 << fighter->slot;
    fighter->stun_meter = k_pl_stun_limit_by_char[fighter->chara];
    fighter->held_kind = 0 << fighter->slot;
    fighter->hp_ref = fighter->hp_display = fighter->hp;
    if (opt->unlock[5] && opt->option[6] && g_7f304b) {
        char *m = (char *)&g_last_match_result;
        switch (*m & 0xF0) {
        case 0x00:
        case 0x10:
            if (fighter->hp < 0)
                fighter->hp = fighter->hp_ref = fighter->hp_display = PL_HP_FULL;
            break;
        case 0x20:
            switch (*m & 0x0F) {
            case 1:
            case 2:
                if (fighter->slot != (*m & 0x0F) - 1)
                    fighter->hp = fighter->hp_ref = fighter->hp_display = PL_HP_FULL;
                break;
            }
            break;
        }
    } else {
        fighter->hp = fighter->hp_ref = fighter->hp_display = PL_HP_FULL;
    }
    fighter->hp_regen_timer = 0;
    if (fighter->chara != CHARA_VALGAS_BOSS) {
        fighter->stones = 1;
        if ((!opt->option[1] || !opt->unlock[5]) && fighter->opponent->chara != CHARA_VALGAS_BOSS &&
            fighter->slot)
            fighter->stone_bits = 2;
        else
            fighter->stone_bits = 1;
    } else {
        fighter->stones = 0;
        fighter->stone_bits = 0;
    }
}

/* Puts both on the start positions of the stage, looking at each other. */
void pl_place_start_positions(void)
{
    g_players[0].pos = g_start_pos_tab[0][((unsigned char)g_game_state.stage)];
    g_players[1].pos = g_start_pos_tab[1][((unsigned char)g_game_state.stage)];
    pl_reset_for_new_round(&g_players[0]);
    pl_reset_for_new_round(&g_players[1]);
    g_players[0].rot.y = pl_angle_to_opponent(&g_players[0]);
    g_players[1].rot.y = pl_angle_to_opponent(&g_players[1]);
}

/* Calls a function for every model part of the groups `start` to `end`: 0 body, 1 face, 2 and 3 hands, 4 extra. */
void pl_for_each_part_slot(Fighter *fighter, char start, char end, void (*callback)(Joint *))
{
    char index[3];
    Joint *part;
    char mode = fighter->power_form;

    for (index[1] = start; index[1] <= end; index[1]++) {
        switch (index[1]) {
        case 0:
            part = fighter->body[mode];
            index[2] = 20;
            break;
        case 1:
            part = fighter->face[mode];
            index[2] = 30;
            break;
        case 2:
            part = fighter->hand_r[mode];
            index[2] = 10;
            break;
        case 3:
            part = fighter->hand_l[mode];
            index[2] = 10;
            break;
        case 4:
            part = fighter->extra[mode];
            index[2] = 10;
            break;
        }
        for (index[0] = 0; index[0] < index[2]; part++, index[0]++)
            callback(part);
    }
}

/* Puts a fighter on its place for the screens without a stage. */
void pl_set_spawn_position(Fighter *fighter)
{
    fighter->pos.x = g_spawn_pos_tab[fighter->slot].x;
    fighter->pos.y = g_spawn_pos_tab[fighter->slot].y;
    fighter->pos.z = g_spawn_pos_tab[fighter->slot].z;
    fighter->rot.x = k_set_spawn_position_rot[fighter->slot].x;
    fighter->rot.y = k_set_spawn_position_rot[fighter->slot].y;
    fighter->rot.z = k_set_spawn_position_rot[fighter->slot].z;
}

/* Resets the scale of a part. */
void obj_node_scale_one(Joint *joint)
{
    joint->scale.x = joint->scale.y = joint->scale.z = 1.0f;
}

/* Sets the size of the character and resets the scale of all parts. */
void pl_reset_scale(Fighter *fighter)
{
    fighter->body_scale = fighter->scale.x = fighter->scale.y = fighter->scale.z =
        g_model_scale_tab[fighter->chara][fighter->power_form];
    pl_for_each_part_slot(fighter, 0, 4, obj_node_scale_one);
}

/* Shows a part. */
void obj_set_flag_40(Joint *joint)
{
    joint->active = 1;
}

/* Shows the model parts listed for the current form and hides the others */
void pl_init_part_visibility(Fighter *fighter)
{
    char *hidden;
    Joint *part;

    fighter->visible = 1;
    pl_for_each_part_slot(fighter, 0, 4, obj_set_flag_40);
    hidden = k_pl_part_visibility_by_form[fighter->chara][fighter->power_form];
    while (*hidden != -1) {
        part = pl_get_part_by_type(fighter, hidden[0], hidden[1]);
        if (part)
            part->active = 0;
        hidden += 2;
    }
}

/* Puts a part back to its rest pose and its parent. */
void pl_part_copy_pose_vectors(Joint *joint)
{
    joint->parent_set = joint->rest_parent_set;
    joint->parent_index = joint->rest_parent_index;
    joint->pos = joint->rest_pos;
    (*(Vec3 *)&joint->rot) = joint->rest_scale;
}

/* Copies the pose vectors of all model parts */
void pl_copy_part_poses(Fighter *fighter)
{
    pl_for_each_part_slot(fighter, 1, 4, pl_part_copy_pose_vectors);
}

/* Everything that a change of the model needs: sway, tint, visible parts, scale, light. The head keeps its angle. */
void pl_reset_model_parts(Fighter *fighter)
{
    pl_sway_reset(fighter);
    pl_reset_model_parts_noop_hook(fighter);
    pl_clear_tint_flag(fighter);
    pl_init_part_visibility(fighter);
    pl_reset_scale(fighter);
    fxslot_start_player_light(fighter->slot);
    (*(Vec3 *)&fighter->body[fighter->power_form][4].rot) =
        (*(Vec3 *)&fighter->body[1 - fighter->power_form][4].rot);
}

/* Left empty. */
void pl_setup_noop(Fighter *fighter)
{
}

/* Ends the tint. */
void pl_clear_tint_flag(Fighter *fighter)
{
    (*(unsigned short *)&fighter->flags) &= ~0x200;
}

/* Tints a fighter magenta (status 32) */
void pl_set_tint_magenta(Fighter *fighter)
{
    (*(unsigned short *)&fighter->flags) |= 0x200;
    fighter->tint.x = 1.0f;
    fighter->tint.y = 0.0f;
    fighter->tint.z = 1.0f;
}

/* Tints a fighter magenta, without the pulse. */
void pl_set_tint_magenta_plain(Fighter *fighter)
{
    (*(unsigned short *)&fighter->flags) |= 0x200;
    fighter->tint.x = 1.0f;
    fighter->tint.y = 0.0f;
    fighter->tint.z = 1.0f;
}

/* Tints a fighter orange (status 64) */
void pl_set_tint_orange(Fighter *fighter)
{
    (*(unsigned short *)&fighter->flags) |= 0x200;
    fighter->tint.x = 1.0f;
    fighter->tint.y = 0.29999998f;
    fighter->tint.z = 0.0f;
}

/* Tints a fighter cyan (status 128) */
void pl_set_tint_cyan(Fighter *fighter)
{
    (*(unsigned short *)&fighter->flags) |= 0x200;
    fighter->tint.x = 0.0f;
    fighter->tint.y = 1.0f;
    fighter->tint.z = 1.0f;
}

/* Cycles the tint colours of a fighter (status 96) */
void pl_set_tint_cycle(Fighter *fighter)
{
    float *color;

    (*(unsigned short *)&fighter->flags) |= 0x200;
    color = k_pl_tint_cycle_colors[(g_frame_counter & 6) >> 1];
    fighter->tint.x = *color++;
    fighter->tint.y = *color++;
    fighter->tint.z = *color;
}

/* Rest pose with the normal hands. */
void pl_reset_pose(Fighter *fighter)
{
    pl_reset_scale(fighter);
    pl_init_part_visibility(fighter);
    pl_copy_part_poses(fighter);
    fighter->rot.x = fighter->rot.z = 0;
    fighter->pose_offset.x = fighter->pose_offset.y = fighter->pose_offset.z = 0.0f;
    fighter->effect_flag_a = k_pl_effect_flags_by_form[fighter->chara][fighter->power_form][0];
    fighter->effect_flag_b = k_pl_effect_flags_by_form[fighter->chara][fighter->power_form][1];
    fighter->effect_flag_c = k_pl_effect_flags_by_form[fighter->chara][fighter->power_form][2];
}
