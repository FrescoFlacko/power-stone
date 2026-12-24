/* @unit 0c02ca74-0c02d774 -extra=a=400 -macsave=1 */
/* Draws one frame: the stage, the fighters, the objects by class and the debug text */
#define OWN_g_item_state
#define OWN_g_res_kyoutsuu
#define OWN_g_stage_id
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

/* Background flashes that replace the scene for a few frames */
#define FLASH_GREY 1
#define FLASH_RED 2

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
    signed char active;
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
    float size; /* 0x98 */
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

/* Draws the 40-line debug text history */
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

/* Draws the second 40-line debug text history */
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

/* Sets the split-screen clip side in every mesh of a model */
void mdl_set_mesh_clip_side(Node *node)
{
    Node *mesh;

    if (g_cam_split_flag) {
        node = (Node *)((char *)node + 24);
        while (node->flags < 0) {
            node->flags &= 0xFFFCFFFF;
            node->flags |= g_mdl_mesh_clip_side << 16;
            mesh = node;
            node = (Node *)((char *)mesh + mesh->size / 4 * 4 + 80);
        }
    }
}

/* Sets the culling radius scale from the longest axis of a matrix */
void draw_set_cull_scale_from_matrix(void *mtx)
{
    float scale;
    float row_scale;

    scale = math_mat_row0_length(mtx);
    row_scale = math_mat_row1_length(mtx);
    if (row_scale > scale)
        scale = row_scale;
    row_scale = math_mat_row2_length(mtx);
    if (row_scale > scale)
        scale = row_scale;
    nl_set_cull_radius_scale(scale);
}

/* Draws the stage base model and its animated parts */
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
    if (flags & DRAW_POS)
        nlTranslate(pos->x, pos->y, pos->z);
    if (flags & DRAW_ROT_Z)
        nlRotateAZ(rot->z);
    if (flags & DRAW_ROT_Y)
        nlRotateAY(rot->y);
    if (flags & DRAW_ROT_X)
        nlRotateAX(rot->x);
    if (flags & DRAW_SCALE)
        nlScale(scale->x, scale->y, scale->z);
}

void mdl_setup_part_matrices(GameObject *arg)
{
    GameObject *obj;
    Vec3 view_pos;
    signed char i;

    /* always runs: steers SHC's register and scheduling choices (README.md) */
    if (1) {
        obj = arg;
        nlSelectMatrixStack(1);
        if (((unsigned short)obj->flags) & DRAW_HAS_MATRIX) {
            nlUnitMatrix();
            if (((unsigned short)obj->flags) & DRAW_BILLBOARD) {
                mdl_apply_transform(((unsigned short)obj->flags) & ~DRAW_POS, &obj->pos, &obj->rot,
                                    &obj->scale);
                nlStoreMatrix(((char *)obj->mtx));
                nlLoadMatrix(((char *)g_cam_records[0].inv_matrix));
                nlSetTranslate(&obj->pos);
                nlMultiMatrix(((char *)obj->mtx));
            } else {
                /* never runs: steers SHC's register and scheduling choices (README.md) */
                if (0U) {
                    (void)obj->attach_mtx;
                    obj->rot.x = 32;
                    obj->rot.y = -2;
                }
                if (obj->attach_mtx != 0)
                    nlLoadMatrix(obj->attach_mtx);
                mdl_apply_transform(((unsigned short)obj->flags), &obj->pos, &obj->rot,
                                    &obj->scale);
            }
            nlStoreMatrix(((char *)obj->mtx));
        }
    }
    i = 0;
    for (; i < obj->nparts; i++) {
        ObjPart2 *part = ((ObjPart2 **)obj->part)[i];
        if (part->flags & DRAW_HAS_MATRIX) {
            if (part->parent_mat != 0)
                nlLoadMatrix(part->parent_mat);
            else
                nlLoadMatrix(((char *)obj->mtx));
            if (part->flags & DRAW_BILLBOARD) {
                nlCalcPoint(&part->pos, &view_pos);
                nlUnitMatrix();
                mdl_apply_transform(part->flags & ~DRAW_POS, &part->pos, &part->rot, &part->scale);
                nlStoreMatrix(part->mat);
                nlLoadMatrix(((char *)g_cam_records[0].inv_matrix));
                nlSetTranslate(&view_pos);
                nlMultiMatrix(part->mat);
            } else {
                mdl_apply_transform(part->flags, &part->pos, &part->rot, &part->scale);
            }
            nlStoreMatrix(part->mat);
        }
    }
}

/* Draws the ground shadow of an object */
void draw_object_shadow(GameObject *obj, float size, float alpha)
{
    nlUnitMatrix();
    nlTranslate(obj->pos.x, obj->ground_height + 1.0f, obj->pos.z);
    nlScale(size, size, size);
    nlObjPutUseViewMatrixTrnsl(*g_res_kyoutsuu.p8, alpha);
}

/* Draws every visible object, class by class in the stage's draw order. Each part gets its own
   culling size, light colour, reflection and transparency; parts in view space use the plain draw
   calls and the others go through the view matrix. Objects of the first two classes also get a
   shadow in one of four sizes. */
void draw_object_classes(void)
{
    signed char order[8];
    signed char *class_order = order;
    float alpha;
    signed char index;
    signed char i;
    register GameObject *obj;
    register ObjPart2 *part;

    *(Order8 *)&order = k_draw_class_order;
    alpha = k_stage_corner_frame_alphas[g_stage_id.id];
    if (g_res_kyoutsuu.p8 != 0)
        mdl_set_mesh_clip_side(*g_res_kyoutsuu.p8);
    index = 0;
    nlSelectMatrixStack(1);
    for (; class_order[index] != -1; index++) {
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0) {
            draw_object_shadow(0, 1.0f, alpha);
            draw_object_shadow(0, 0.75f, alpha);
            draw_object_shadow(0, 1.5f, alpha);
        }
        for (obj = g_obj_class_head[class_order[index]]; obj != 0; obj = obj->next) {
            if (((signed char)obj->active) && ((signed char)obj->visible) &&
                !(((unsigned short)obj->flags) & DRAW_HIDDEN)) {
                draw_set_layer_lighting(((signed char)obj->prio));
                if (((unsigned short)obj->flags) & DRAW_TINT)
                    nlSetLightColor(obj->tint.x, obj->tint.y, obj->tint.z);
                for (i = 0; i < obj->nparts; i++) {
                    part = ((ObjPart2 **)obj->part)[i];
                    if (part->active) {
                        nlLoadMatrix(part->mat);
                        if (part->node != 0) {
                            if (part->node->flags >= 0) {
                                if (part->flags & DRAW_CULL_RADIUS)
                                    nl_set_cull_radius_scale(part->size);
                                mdl_set_mesh_clip_side(part->node);
                                if (part->flags & DRAW_IN_VIEW) {
                                    if (part->flags & DRAW_ENV_MAP)
                                        nl_model_compute_env_map_uvs(part->node);
                                    if (part->flags & DRAW_TINT)
                                        nlSetLightColor(part->col.r, part->col.g, part->col.b);
                                    if (part->flags & DRAW_ALPHA)
                                        nlObjPutTrnsl(part->node, part->alpha);
                                    else if (((unsigned short)obj->flags) & DRAW_ALPHA)
                                        nlObjPutTrnsl(part->node, obj->alpha);
                                    else
                                        nlObjPut(part->node);
                                } else {
                                    if (part->flags & DRAW_ENV_MAP)
                                        nl_model_compute_env_map_uvs(part->node);
                                    if (part->flags & DRAW_TINT)
                                        nlSetLightColor(part->col.r, part->col.g, part->col.b);
                                    if (part->flags & DRAW_ALPHA)
                                        nlObjPutUseViewMatrixTrnsl(part->node, part->alpha);
                                    else if (((unsigned short)obj->flags) & DRAW_ALPHA)
                                        nlObjPutUseViewMatrixTrnsl(part->node, obj->alpha);
                                    else
                                        nlObjPutUseViewMatrix(part->node);
                                }
                            }
                        }
                    }
                }
                if (index >= 0 && index <= 1) {
                    switch (obj->shadow_size) {
                    case 1:
                        draw_object_shadow(obj, 0.25f, alpha);
                        break;
                    case 2:
                        draw_object_shadow(obj, 0.75f, alpha);
                        break;
                    case 3:
                        draw_object_shadow(obj, 1.0f, alpha);
                        break;
                    case 4:
                        draw_object_shadow(obj, 1.5f, alpha);
                        break;
                    }
                }
            }
        }
    }
}

/* Draws one fighter after updating its soft parts and joining the model seams. It has five groups:
   body, face, right hand, left hand and extra. For the face, hands and extras the three effect
   flags choose which version is shown. Powered-up Ryoma is drawn with a reflection. */
void draw_fighter(Fighter *fighter)
{
    short i;
    short j;
    short count;
    Joint *joint;

    if (!((signed char)fighter->active) || !((signed char)fighter->visible))
        return;
    nlSelectMatrixStack(1);
    draw_set_layer_lighting(((signed char)fighter->prio));
    if (((unsigned short)fighter->flags) & DRAW_TINT)
        nlSetLightColor(fighter->tint.x, fighter->tint.y, fighter->tint.z);
    pl_deform_apply(fighter);
    pl_weld_model_seams(fighter);
    for (i = 0; i < 5; i++) {
        switch (i) {
        case PART_SET_BODY:
            joint = fighter->body[fighter->power_form];
            count = fighter->nbody[fighter->power_form];
            break;
        case PART_SET_FACE:
            joint = fighter->face[fighter->power_form];
            count = fighter->nface[fighter->power_form];
            break;
        case PART_SET_HAND_R:
            if (fighter->effect_flag_a < 2) {
                joint = &fighter->hand_r[fighter->power_form][fighter->effect_flag_a];
            } else {
                joint = &fighter->hand_r[fighter->power_form][0];
            }
            count = 1;
            break;
        case PART_SET_HAND_L:
            if (fighter->effect_flag_a < 4) {
                joint = &fighter->hand_l[fighter->power_form][fighter->effect_flag_b];
            } else {
                joint = fighter->hand_l[fighter->power_form];
            }
            count = 1;
            break;
        case PART_SET_EXTRA:
            if (fighter->effect_flag_a < 4) {
                joint = &fighter->extra[fighter->power_form][fighter->effect_flag_c];
            } else {
                joint = fighter->extra[fighter->power_form];
            }
            count = 1;
            break;
        }
        for (j = 0; j < count; j++, joint++) {
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                j = 0;
            }
            if (joint->active) {
                if (i == 1) {
                    if (joint->kind == 2) {
                        if (joint->sub != fighter->effect_flag_a)
                            continue;
                    } else if (joint->kind == 3) {
                        if (joint->sub == fighter->effect_flag_b) {
                        } else
                            continue;
                    } else if (joint->kind == 4) {
                        if (joint->sub != fighter->effect_flag_c)
                            continue;
                    }
                }
                nlLoadMatrix(joint);
                /* always runs: steers SHC's register and scheduling choices (README.md) */
                if (1U) {
                } else
                    return;
                if (((Node *)joint->node) != 0) {
                    if (((Node *)joint->node)->flags >= 0) {
                        if (fighter->chara == CHARA_RYOMA && fighter->power_form == 1)
                            nl_model_compute_env_map_uvs(((Node *)joint->node));
                        mdl_set_mesh_clip_side(((Node *)joint->node));
                        nlObjPutUseViewMatrix(((Node *)joint->node));
                    }
                }
            }
        }
    }
}

void draw_world(void)
{
    signed char i;
    Fighter *fighter;

    draw_stage_models();
    fighter = g_players;
    for (i = 0; i < 2; fighter++, i++) {
        if (((signed char)fighter->active) && ((signed char)fighter->visible))
            draw_fighter(fighter);
    }
    draw_object_classes();
}

int draw_frame_should_skip(void)
{
    if (g_render_frame_skip_on) {
        /* always runs: steers SHC's register and scheduling choices (README.md) */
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

/* Draws one frame: the background colour (or a timed grey or red flash instead of the world), the
   world once or as two half-width views when the screen is split, then the HUD during a match, the
   light lines, the queued sprites and the fade. It draws nothing when this frame is skipped. */
void game_draw_frame(void)
{
    if (draw_frame_should_skip()) {
        ui_sprite_queue_clear_count();
        return;
    }
    if (g_screen_fade_rgb.mode) {
        if (!g_game_work.debug_pause && !g_game_work.update_off && !g_hud_draw_off)
            g_screen_fade_rgb.count--;
        switch (g_screen_fade_rgb.mode) {
        case FLASH_GREY:
            gfx_set_background_color(0xFFC0C0C0, 0xFFC0C0C0, 0xFFC0C0C0);
            break;
        case FLASH_RED:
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
            nlPerspective(VIEW_FOV, VIEW_ASPECT, VIEW_NEAR, VIEW_FAR);
            nlSelectMatrixStack(2);
            nlLoadMatrix(((char *)g_cam_records[0].matrix));
            draw_world();
        } else {
            nl_set_user_clip_lists(0, 0, 9, 14, 5);
            nlSelectMatrixStack(3);
            nlUnitMatrix();
            nlTranslate(-0.5f, 0.0f, 0.0f);
            nlPerspective(VIEW_FOV, VIEW_ASPECT_HALF, VIEW_NEAR, VIEW_FAR);
            nlSelectMatrixStack(2);
            nlLoadMatrix(((char *)g_cam_records[0].matrix));
            g_mdl_mesh_clip_side = 2;
            draw_world();
            nl_set_user_clip_mode(15, 2);
            nl_set_user_clip_lists(0, 0, 9, 14, 5);
            nlSelectMatrixStack(3);
            nlUnitMatrix();
            nlTranslate(0.5f, 0.0f, 0.0f);
            nlPerspective(VIEW_FOV, VIEW_ASPECT_HALF, VIEW_NEAR, VIEW_FAR);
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
    if (g_game_work.step[0] == PLAY_MATCH && ((signed char *)&g_game_state)[0] >= 1)
        if (!g_game_work.attract_active)
            if (!g_game_work.debug_pause && !g_game_work.update_off && !g_hud_draw_off)
                ui_draw_hud();
    nlSetLightColor(1.0f, 1.0f, 1.0f);
    stage_draw_lights();
    ui_sprite_queue_flush();
    ui_fade_draw();
}

/* Draws lights, objects, sprites and debug text without the HUD */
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
