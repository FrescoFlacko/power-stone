/* @unit 0c02ca74-0c02d774 -extra=a=400 -macsave=1 */
#define OWN_g_item_state
#define OWN_g_res_kyoutsuu
#define OWN_g_stage_id
#include "game/globals.h"

extern void dbg_set_text_color(int color);
extern void dbg_set_cell_size(int w, int h);
extern void dbg_set_cursor_cell(int x, int y);
extern void dbg_printf(char *, ...);
extern float math_mat_row0_length(void *m);
extern float math_mat_row1_length(void *m);
extern float math_mat_row2_length(void *m);
extern void nl_set_cull_radius_scale(float s);

typedef struct Node {
    int flags;
    char p4[0x4C - 4];
    int size;
} Node;

typedef struct {
    float r, g, b;
} Color3;
typedef struct {
    char p0;
    char active;
    char p2[0x2DD - 2];
    char anim[4];
    char p2e1[0x2E8 - 0x2E1];
    Node *base;
    Node *parts[4][2];
    Node *extra;
} ItemStateView;
extern ItemStateView g_item_state;

typedef struct ObjPart2 {
    signed char f0;
    char p1;
    unsigned short flags; /* 0x02 */
    Vec3 pos; /* 0x04 */
    Rot3 rot; /* 0x10 */
    Vec3 scale; /* 0x1C */
    char p28[0x40 - 0x28];
    float alpha; /* 0x40 */
    Color3 col; /* 0x44 */
    char mat[0x40]; /* 0x50 */
    void *parent_mat; /* 0x90 */
    char p94[4];
    float f98; /* 0x98 */
    Node *node; /* 0x9C */
} ObjPart2;

typedef struct {
    signed char v[8];
} Order8;

extern struct {
    signed char id;
} g_stage_id;
extern float k_stage_corner_frame_alphas[];
extern Order8 k_draw_class_order;
extern struct {
    char pad[8];
    Node **p8;
} g_res_kyoutsuu;

extern void draw_set_layer_lighting(int layer);
extern void nlSelectMatrixStack(int n);
extern void nlUnitMatrix(void);
extern void nlLoadMatrix(void *m);
extern void nlStoreMatrix(void *m);
extern void nlMultiMatrix(void *m);
extern void nlSetTranslate(Vec3 *v);
extern void nlCalcPoint(Vec3 *in, Vec3 *out);
extern void nlObjPut(void *);
extern void nlObjPutTrnsl(void *, float);
extern void nlObjPutUseViewMatrix(void *);
extern void nlObjPutUseViewMatrixTrnsl(void *, float);
extern void nlSetLightColor(float r, float g, float b);
extern void nl_model_compute_env_map_uvs(Node *n);
extern void nlTranslate(float x, float y, float z);
extern void nlRotateAX(int a);
extern void nlRotateAY(int a);
extern void nlRotateAZ(int a);
extern void nlScale(float x, float y, float z);
extern ScreenFade g_screen_fade_rgb;
extern void pl_deform_apply(Fighter *f);
extern void pl_weld_model_seams(Fighter *f);
extern void ui_sprite_queue_clear_count(void);
extern void gfx_set_background_color(int, int, int);
extern void nlPerspective(int ang, float aspect, float n, float f);
#ifdef PS1_DC_PORT
extern void dc_port_perspective(int ang, float aspect, float n, float f); /* dc/port/dc_port.c */
#define nlPerspective dc_port_perspective
#endif
extern void nl_set_user_clip_lists(int, int, int, int, int);
extern void nl_set_user_clip_mode(int, int);
extern void ui_draw_no_intro_bar(void);
extern void ui_draw_hud(void);
extern void stage_draw_lights(void);
extern void ui_sprite_queue_flush(void);
extern void ui_fade_draw(void);

void dbg_text_history_draw(void)
{
    int index = g_dbg_text_history_index;

    dbg_set_text_color(-1);
    dbg_set_cell_size(8, 8);
    if (g_dbg_text_history_on) {
        int line;
        for (line = 40; line > 0; --line) {
            --index;
            if (index < 0)
                index = 39;
            dbg_set_cursor_cell(40, line);
            dbg_printf(k_fmt_text_history_s, g_dbg_text_history[index]);
        }
    }
}

void dbg_text_history_draw_secondary(void)
{
    int index = g_dbg_text_history2_index;

    dbg_set_text_color(-1);
    dbg_set_cell_size(8, 8);
    if (g_dbg_text_history2_on) {
        int line;
        for (line = 40; line > 0; --line) {
            --index;
            if (index < 0)
                index = 39;
            dbg_set_cursor_cell(30, line);
            dbg_printf(k_fmt_text_history_06x, g_dbg_text_history2[index]);
        }
    }
}

void mdl_set_mesh_clip_side(Node *n)
{
    Node *p;

    if (g_cam_split_flag) {
        n = (Node *)((char *)n + 24);
        while (n->flags < 0) {
            n->flags &= 0xFFFCFFFF;
            n->flags |= g_mdl_mesh_clip_side << 16;
            p = n;
            n = (Node *)((char *)p + p->size / 4 * 4 + 80);
        }
    }
}

void draw_set_cull_scale_from_matrix(void *m)
{
    float s;
    float t;

    s = math_mat_row0_length(m);
    t = math_mat_row1_length(m);
    if (t > s)
        s = t;
    t = math_mat_row2_length(m);
    if (t > s)
        s = t;
    nl_set_cull_radius_scale(s);
}

void draw_stage_models(void)
{
    int i;

    draw_set_layer_lighting(25);
    if (g_item_state.active != 0) {
        nlSelectMatrixStack(1);
        nlUnitMatrix();
        mdl_set_mesh_clip_side(g_item_state.base);
        nlObjPutUseViewMatrix(g_item_state.base);
        for (i = 0; i < 4; i++) {
            if (g_item_state.parts[i][g_item_state.anim[i]]->flags >= 0) {
                mdl_set_mesh_clip_side(g_item_state.parts[i][g_item_state.anim[i]]);
                nlObjPutUseViewMatrix(g_item_state.parts[i][g_item_state.anim[i]]);
            }
        }
        if (g_item_state.extra->flags >= 0) {
            mdl_set_mesh_clip_side(g_item_state.extra);
            nlObjPutUseViewMatrix(g_item_state.extra);
        }
    }
}

void mdl_apply_transform(short flags, Vec3 *pos, Rot3 *rot, Vec3 *scale)
{
    if (flags & 1)
        nlTranslate(pos->x, pos->y, pos->z);
    if (flags & 8)
        nlRotateAZ(rot->z);
    if (flags & 4)
        nlRotateAY(rot->y);
    if (flags & 2)
        nlRotateAX(rot->x);
    if (flags & 16)
        nlScale(scale->x, scale->y, scale->z);
}

void mdl_setup_part_matrices(GameObject *arg)
{
    GameObject *o;
    Vec3 v;
    signed char i;

    if (1) {
        o = arg;
        nlSelectMatrixStack(1);
        if (((unsigned short)o->flags) & 0x1BF) {
            nlUnitMatrix();
            if (((unsigned short)o->flags) & 0x20) {
                mdl_apply_transform(((unsigned short)o->flags) & ~1, &o->pos, &o->rot, &o->scale);
                nlStoreMatrix(((char *)o->mtx));
                nlLoadMatrix(((char *)g_cam_records[0].inv_matrix));
                nlSetTranslate(&o->pos);
                nlMultiMatrix(((char *)o->mtx));
            } else {
                if (0U) {
                    (void)o->attach_mtx;
                    o->rot.x = 32;
                    o->rot.y = -2;
                }
                if (o->attach_mtx != 0)
                    nlLoadMatrix(o->attach_mtx);
                mdl_apply_transform(((unsigned short)o->flags), &o->pos, &o->rot, &o->scale);
            }
            nlStoreMatrix(((char *)o->mtx));
        }
    }
    i = 0;
    for (; i < o->nparts; i++) {
        ObjPart2 *p = ((ObjPart2 **)o->part)[i];
        if (p->flags & 0x1BF) {
            if (p->parent_mat != 0)
                nlLoadMatrix(p->parent_mat);
            else
                nlLoadMatrix(((char *)o->mtx));
            if (p->flags & 0x20) {
                nlCalcPoint(&p->pos, &v);
                nlUnitMatrix();
                mdl_apply_transform(p->flags & ~1, &p->pos, &p->rot, &p->scale);
                nlStoreMatrix(p->mat);
                nlLoadMatrix(((char *)g_cam_records[0].inv_matrix));
                nlSetTranslate(&v);
                nlMultiMatrix(p->mat);
            } else {
                mdl_apply_transform(p->flags, &p->pos, &p->rot, &p->scale);
            }
            nlStoreMatrix(p->mat);
        }
    }
}

void draw_object_shadow(GameObject *o, float s, float t)
{
    nlUnitMatrix();
    nlTranslate(o->pos.x, o->ground_height + 1.0f, o->pos.z);
    nlScale(s, s, s);
    nlObjPutUseViewMatrixTrnsl(*g_res_kyoutsuu.p8, t);
}

void draw_object_classes(void)
{
    signed char order[8];
    signed char *op = order;
    float alpha;
    signed char c;
    signed char i;
    register GameObject *o;
    register ObjPart2 *p;

    *(Order8 *)&order = k_draw_class_order;
    alpha = k_stage_corner_frame_alphas[g_stage_id.id];
    if (g_res_kyoutsuu.p8 != 0)
        mdl_set_mesh_clip_side(*g_res_kyoutsuu.p8);
    c = 0;
    nlSelectMatrixStack(1);
    for (; op[c] != -1; c++) {
        if (0) {
            draw_object_shadow(0, 1.0f, alpha);
            draw_object_shadow(0, 0.75f, alpha);
            draw_object_shadow(0, 1.5f, alpha);
        }
        for (o = g_obj_class_head[op[c]]; o != 0; o = o->next) {
            if (((signed char)o->active) && ((signed char)o->visible) &&
                !(((unsigned short)o->flags) & 0x80)) {
                draw_set_layer_lighting(((signed char)o->prio));
                if (((unsigned short)o->flags) & 0x200)
                    nlSetLightColor(o->tint.x, o->tint.y, o->tint.z);
                for (i = 0; i < o->nparts; i++) {
                    p = ((ObjPart2 **)o->part)[i];
                    if (p->f0) {
                        nlLoadMatrix(p->mat);
                        if (p->node != 0) {
                            if (p->node->flags >= 0) {
                                if (p->flags & 0x1000)
                                    nl_set_cull_radius_scale(p->f98);
                                mdl_set_mesh_clip_side(p->node);
                                if (p->flags & 0x100) {
                                    if (p->flags & 0x800)
                                        nl_model_compute_env_map_uvs(p->node);
                                    if (p->flags & 0x200)
                                        nlSetLightColor(p->col.r, p->col.g, p->col.b);
                                    if (p->flags & 0x400)
                                        nlObjPutTrnsl(p->node, p->alpha);
                                    else if (((unsigned short)o->flags) & 0x400)
                                        nlObjPutTrnsl(p->node, o->alpha);
                                    else
                                        nlObjPut(p->node);
                                } else {
                                    if (p->flags & 0x800)
                                        nl_model_compute_env_map_uvs(p->node);
                                    if (p->flags & 0x200)
                                        nlSetLightColor(p->col.r, p->col.g, p->col.b);
                                    if (p->flags & 0x400)
                                        nlObjPutUseViewMatrixTrnsl(p->node, p->alpha);
                                    else if (((unsigned short)o->flags) & 0x400)
                                        nlObjPutUseViewMatrixTrnsl(p->node, o->alpha);
                                    else
                                        nlObjPutUseViewMatrix(p->node);
                                }
                            }
                        }
                    }
                }
                if (c >= 0 && c <= 1) {
                    switch (o->f30f) {
                    case 1:
                        draw_object_shadow(o, 0.25f, alpha);
                        break;
                    case 2:
                        draw_object_shadow(o, 0.75f, alpha);
                        break;
                    case 3:
                        draw_object_shadow(o, 1.0f, alpha);
                        break;
                    case 4:
                        draw_object_shadow(o, 1.5f, alpha);
                        break;
                    }
                }
            }
        }
    }
}

void draw_fighter(Fighter *f)
{
    short i;
    short j;
    short n;
    Joint *m;

    if (!((signed char)f->active) || !((signed char)f->visible))
        return;
    nlSelectMatrixStack(1);
    draw_set_layer_lighting(((signed char)f->prio));
    if (((unsigned short)f->flags) & 0x200)
        nlSetLightColor(f->tint.x, f->tint.y, f->tint.z);
    pl_deform_apply(f);
    pl_weld_model_seams(f);
    for (i = 0; i < 5; i++) {
        switch (i) {
        case 0:
            m = f->body[f->power_form];
            n = f->nbody[f->power_form];
            break;
        case 1:
            m = f->face[f->power_form];
            n = f->nface[f->power_form];
            break;
        case 2:
            if (f->effect_flag_a < 2) {
                m = &f->hand_r[f->power_form][f->effect_flag_a];
            } else {
                m = &f->hand_r[f->power_form][0];
            }
            n = 1;
            break;
        case 3:
            if (f->effect_flag_a < 4) {
                m = &f->hand_l[f->power_form][f->effect_flag_b];
            } else {
                m = f->hand_l[f->power_form];
            }
            n = 1;
            break;
        case 4:
            if (f->effect_flag_a < 4) {
                m = &f->extra[f->power_form][f->effect_flag_c];
            } else {
                m = f->extra[f->power_form];
            }
            n = 1;
            break;
        }
        for (j = 0; j < n; j++, m++) {
            if (0U) {
                j = 0;
            }
            if (m->active) {
                if (i == 1) {
                    if (m->kind == 2) {
                        if (m->sub != f->effect_flag_a)
                            continue;
                    } else if (m->kind == 3) {
                        if (m->sub == f->effect_flag_b) {
                        } else
                            continue;
                    } else if (m->kind == 4) {
                        if (m->sub != f->effect_flag_c)
                            continue;
                    }
                }
                nlLoadMatrix(m);
                if (1U) {
                } else
                    return;
                if (((Node *)m->node) != 0) {
                    if (((Node *)m->node)->flags >= 0) {
                        if (f->chara == 1 && f->power_form == 1)
                            nl_model_compute_env_map_uvs(((Node *)m->node));
                        mdl_set_mesh_clip_side(((Node *)m->node));
                        nlObjPutUseViewMatrix(((Node *)m->node));
                    }
                }
            }
        }
    }
}

void draw_world(void)
{
    signed char i;
    Fighter *f;

    draw_stage_models();
    f = g_players;
    for (i = 0; i < 2; f++, i++) {
        if (((signed char)f->active) && ((signed char)f->visible))
            draw_fighter(f);
    }
    draw_object_classes();
}

int draw_frame_should_skip(void)
{
    if (g_render_frame_skip_on) {
        if (1U) {
        } else
            return 0;
        if (g_render_frame_skip_on && !g_render_vsync_missed)
            return 0;
        if (!g_render_frame_wait)
            return -1;
    }
    return 0;
}

void game_draw_frame(void)
{
    if (draw_frame_should_skip()) {
        ui_sprite_queue_clear_count();
        return;
    }
    if (g_screen_fade_rgb.mode) {
        if (!g_game_work.f12b && !g_game_work.f12e && !g_hud_draw_off)
            g_screen_fade_rgb.count--;
        switch (g_screen_fade_rgb.mode) {
        case 1:
            gfx_set_background_color(0xFFC0C0C0, 0xFFC0C0C0, 0xFFC0C0C0);
            break;
        case 2:
            gfx_set_background_color(0xFFFF0000, 0xFFFF0000, 0xFFFF0000);
            break;
        }
        if (g_screen_fade_rgb.count <= 0) {
            g_screen_fade_rgb.count = 0;
            g_screen_fade_rgb.mode = 0;
        }
    } else {
        gfx_set_background_color(g_screen_fade_rgb.rgb[0], g_screen_fade_rgb.rgb[1],
                                 g_screen_fade_rgb.rgb[2]);
        if (!g_cam_split_flag) {
            g_mdl_mesh_clip_side = 0;
            nlSelectMatrixStack(3);
            nlUnitMatrix();
            nlPerspective(7464, 1.3333333f, 0.29999998f, 12000.0f);
            nlSelectMatrixStack(2);
            nlLoadMatrix(((char *)g_cam_records[0].matrix));
            draw_world();
        } else {
            nl_set_user_clip_lists(0, 0, 9, 14, 5);
            nlSelectMatrixStack(3);
            nlUnitMatrix();
            nlTranslate(-0.5f, 0.0f, 0.0f);
            nlPerspective(7464, 2.6666665f, 0.29999998f, 12000.0f);
            nlSelectMatrixStack(2);
            nlLoadMatrix(((char *)g_cam_records[0].matrix));
            g_mdl_mesh_clip_side = 2;
            draw_world();
            nl_set_user_clip_mode(15, 2);
            nl_set_user_clip_lists(0, 0, 9, 14, 5);
            nlSelectMatrixStack(3);
            nlUnitMatrix();
            nlTranslate(0.5f, 0.0f, 0.0f);
            nlPerspective(7464, 2.6666665f, 0.29999998f, 12000.0f);
            nlSelectMatrixStack(2);
            nlLoadMatrix(((char *)g_cam_records[1].matrix));
            g_mdl_mesh_clip_side = 3;
            draw_world();
            nl_set_user_clip_mode(15, 3);
            nl_set_user_clip_lists(0, 0, 9, 14, 5);
            g_mdl_mesh_clip_side = 0;
            ui_draw_no_intro_bar();
            nl_set_user_clip_mode(15, 0);
        }
    }
    if (g_game_work.step[0] == 4 && ((signed char *)&g_game_state)[0] >= 1)
        if (!g_game_work.f23)
            if (!g_game_work.f12b && !g_game_work.f12e && !g_hud_draw_off)
                ui_draw_hud();
    nlSetLightColor(1.0f, 1.0f, 1.0f);
    stage_draw_lights();
    ui_sprite_queue_flush();
    ui_fade_draw();
}

void draw_debug_viewer_frame(void)
{
    if (!draw_frame_should_skip()) {
        stage_draw_lights();
        draw_object_classes();
        ui_sprite_queue_flush();
        dbg_text_history_draw();
        dbg_text_history_draw_secondary();
    }
}
