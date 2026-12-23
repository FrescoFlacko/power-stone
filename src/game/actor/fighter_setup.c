/* @unit 0c099390-0c099c08 @fill 00 -extra=a=400 -macsave=1 */

#include "game/game.h"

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

void res_pl_textures_release_call(void)
{
    res_pl_textures_release();
}

void thunk_res_pl_textures_release_all(void)
{
    res_pl_textures_release_all();
}

void res_load_players_for_debug(void)
{
    res_load_pl_models(0);
    res_load_pl_models(1);
    res_load_pl_motion_data(0, g_players[0].chara);
    res_load_pl_motion_data(1, g_players[1].chara);
    hit_load_player_table(0, g_players[0].chara);
    hit_load_player_table(1, g_players[1].chara);
}

void pl_init_player_record(char slot)
{
    Fighter *p = &g_players[slot];

    p->opponent = &g_players[1 - (slot & 1)];
    switch (g_select_player_mode) {
    case 0:
        g_players[slot].cpu_controlled = 1;
        p->pad_no = 1;
        if (p->chara == p->opponent->chara && p->pad_no == p->opponent->pad_no)
            p->pad_no = (p->pad_no == 1) ? 2 : 1;
        break;
    case 3:
        p->cpu_controlled = 0;
        break;
    default:
        if (slot != g_select_player_mode - 1) {
            p->pad_no = 1;
            if (p->chara == p->opponent->chara && p->pad_no == p->opponent->pad_no)
                p->pad_no = (p->pad_no == 1) ? 2 : 1;
            p->cpu_controlled = 1;
        } else {
            p->cpu_controlled = 0;
        }
        break;
    }
    p->active = 1;
    p->visible = 1;
    p->flags = 0;
    p->prio = p->slot ? 28 : 26;
    p->slot = slot;
    p->state = p->ctrl = p->step = p->step2 = p->f0c = p->f0d = 0;
    p->power_form = 0;
    p->f7226 = 0;
    p->f7228 = 0;
    pl_timer_arm_forever(p);
    p->f2da = 1;
    p->held_kind = 0;
    pl_setup_noop(p);
    pl_set_spawn_position(p);
    pl_reset_pose(p);
    pl_load_gravity(p);
    pl_init_model_parts(p, k_pl_tex_entries[p->chara][1 - (p->pad_no & 1)].a,
                 k_pl_tex_entries[p->chara][1 - (p->pad_no & 1)].b);
    pl_reset_model_parts(p);
    switch (p->chara) {
    case 6:
    case 7:
        break;
    }
    pl_reset_for_new_round(p);
}

extern Vec3 k_reset_for_new_round_zero;
extern char *k_pl_part_visibility_by_form[12][2];
extern float k_pl_tint_cycle_colors[4][3];
void pl_reset_for_new_round(Fighter *p0)
{
    register Fighter *p;
    register SaveOptions *opt;
    Vec3 zero;

    opt = &g_save_options, p = p0;
    zero = k_reset_for_new_round_zero;
    pl_change_state(p, 0, 0);
    p->pos.y -= 10.0f;
    p->vel = zero;
    p->acc = zero;
    p->visible = 1;
    p->power_gauge = 0;
    p->f71f3 = 0;
    p->f71f2 = 0;
    p->power_form = 0;
    pl_reset_model_parts(p);
    pl_reset_pose(p);
    p->f7232 = 0 << p->slot;
    p->combo_count = 0;
    p->cmd_a = 0;
    p->ground_contact = 1.0f;
    p->combo_flag = 0 << p->slot;
    p->f7204 = 0 << p->slot;
    p->f7214 = k_pl_stun_limit_by_char[p->chara];
    p->held_kind = 0 << p->slot;
    p->hp_ref = p->hp_display = p->hp;
    if (opt->unlock[5] && opt->option[6] && g_7f304b) {
        char *m = (char *)&g_last_match_result;
        switch (*m & 0xF0) {
        case 0x00:
        case 0x10:
            if (p->hp < 0)
                p->hp = p->hp_ref = p->hp_display = 240;
            break;
        case 0x20:
            switch (*m & 0x0F) {
            case 1:
            case 2:
                if (p->slot != (*m & 0x0F) - 1)
                    p->hp = p->hp_ref = p->hp_display = 240;
                break;
            }
            break;
        }
    } else {
        p->hp = p->hp_ref = p->hp_display = 240;
    }
    p->hp_regen_timer = 0;
    if (p->chara != 10) {
        p->stones = 1;
        if ((!opt->option[1] || !opt->unlock[5]) && p->opponent->chara != 10 && p->slot)
            p->stone_bits = 2;
        else
            p->stone_bits = 1;
    } else {
        p->stones = 0;
        p->stone_bits = 0;
    }
}

void pl_place_start_positions(void)
{
    g_players[0].pos = g_start_pos_tab[0][((unsigned char)g_game_state.stage)];
    g_players[1].pos = g_start_pos_tab[1][((unsigned char)g_game_state.stage)];
    pl_reset_for_new_round(&g_players[0]);
    pl_reset_for_new_round(&g_players[1]);
    g_players[0].rot.y = pl_angle_to_opponent(&g_players[0]);
    g_players[1].rot.y = pl_angle_to_opponent(&g_players[1]);
}

void pl_for_each_part_slot(Fighter *p, char start, char end, void (*fn)(Joint *))
{
    char c[3];
    Joint *part;
    char mode = p->power_form;

    for (c[1] = start; c[1] <= end; c[1]++) {
        switch (c[1]) {
        case 0:
            part = p->body[mode];
            c[2] = 20;
            break;
        case 1:
            part = p->face[mode];
            c[2] = 30;
            break;
        case 2:
            part = p->hand_r[mode];
            c[2] = 10;
            break;
        case 3:
            part = p->hand_l[mode];
            c[2] = 10;
            break;
        case 4:
            part = p->extra[mode];
            c[2] = 10;
            break;
        }
        for (c[0] = 0; c[0] < c[2]; part++, c[0]++)
            fn(part);
    }
}

void pl_set_spawn_position(Fighter *p)
{
    p->pos.x = g_spawn_pos_tab[p->slot].x;
    p->pos.y = g_spawn_pos_tab[p->slot].y;
    p->pos.z = g_spawn_pos_tab[p->slot].z;
    p->rot.x = k_set_spawn_position_rot[p->slot].x;
    p->rot.y = k_set_spawn_position_rot[p->slot].y;
    p->rot.z = k_set_spawn_position_rot[p->slot].z;
}

void obj_node_scale_one(Joint *s)
{
    s->scale.x = s->scale.y = s->scale.z = 1.0f;
}

void pl_reset_scale(Fighter *p)
{
    p->body_scale = p->scale.x = p->scale.y = p->scale.z =
        g_model_scale_tab[p->chara][p->power_form];
    pl_for_each_part_slot(p, 0, 4, obj_node_scale_one);
}

void obj_set_flag_40(Joint *s)
{
    s->active = 1;
}

void pl_init_part_visibility(Fighter *p)
{
    char *t;
    Joint *part;

    p->visible = 1;
    pl_for_each_part_slot(p, 0, 4, obj_set_flag_40);
    t = k_pl_part_visibility_by_form[p->chara][p->power_form];
    while (*t != -1) {
        part = pl_get_part_by_type(p, t[0], t[1]);
        if (part)
            part->active = 0;
        t += 2;
    }
}

void pl_part_copy_pose_vectors(Joint *s)
{
    s->parent_set = s->f44;
    s->parent_index = s->f45;
    s->pos = s->rest_pos;
    (*(Vec3 *)&s->rot) = s->rest_scale;
}

void pl_copy_part_poses(Fighter *p)
{
    pl_for_each_part_slot(p, 1, 4, pl_part_copy_pose_vectors);
}

void pl_reset_model_parts(Fighter *p)
{
    pl_sway_reset(p);
    pl_reset_model_parts_noop_hook(p);
    pl_clear_tint_flag(p);
    pl_init_part_visibility(p);
    pl_reset_scale(p);
    fxslot_start_player_light(p->slot);
    (*(Vec3 *)&p->body[p->power_form][4].rot) = (*(Vec3 *)&p->body[1 - p->power_form][4].rot);
}

void pl_setup_noop(Fighter *p)
{
}

void pl_clear_tint_flag(Fighter *p)
{
    (*(unsigned short *)&p->flags) &= ~0x200;
}

void pl_set_tint_magenta(Fighter *p)
{
    (*(unsigned short *)&p->flags) |= 0x200;
    p->tint.x = 1.0f;
    p->tint.y = 0.0f;
    p->tint.z = 1.0f;
}

void pl_set_tint_magenta_plain(Fighter *p)
{
    (*(unsigned short *)&p->flags) |= 0x200;
    p->tint.x = 1.0f;
    p->tint.y = 0.0f;
    p->tint.z = 1.0f;
}

void pl_set_tint_orange(Fighter *p)
{
    (*(unsigned short *)&p->flags) |= 0x200;
    p->tint.x = 1.0f;
    p->tint.y = 0.29999998f;
    p->tint.z = 0.0f;
}

void pl_set_tint_cyan(Fighter *p)
{
    (*(unsigned short *)&p->flags) |= 0x200;
    p->tint.x = 0.0f;
    p->tint.y = 1.0f;
    p->tint.z = 1.0f;
}

void pl_set_tint_cycle(Fighter *p)
{
    float *c;

    (*(unsigned short *)&p->flags) |= 0x200;
    c = k_pl_tint_cycle_colors[(g_frame_counter & 6) >> 1];
    p->tint.x = *c++;
    p->tint.y = *c++;
    p->tint.z = *c;
}

void pl_reset_pose(Fighter *p)
{
    pl_reset_scale(p);
    pl_init_part_visibility(p);
    pl_copy_part_poses(p);
    p->rot.x = p->rot.z = 0;
    p->pose_offset.x = p->pose_offset.y = p->pose_offset.z = 0.0f;
    p->effect_flag_a = k_pl_effect_flags_by_form[p->chara][p->power_form][0];
    p->effect_flag_b = k_pl_effect_flags_by_form[p->chara][p->power_form][1];
    p->effect_flag_c = k_pl_effect_flags_by_form[p->chara][p->power_form][2];
}
