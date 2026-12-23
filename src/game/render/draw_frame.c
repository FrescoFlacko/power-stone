/* scene render per frame (cameras, split screen), then HUD (0c02ca74-0c02d774) */

/* named globals (symbols.txt) */
int game_draw_frame(void);
int draw_fighter(int a4, int a5, int a6, int a7);
extern char g_cam_split_flag[];
int dbg_set_cell_size(int, int);
int dbg_set_cursor_cell(int, int);
int dbg_set_text_color(int);
int dbg_printf(int, ...);
float math_mat_row0_length(int, float);
float math_mat_row1_length(int);
float math_mat_row2_length(int, float);
int nl_set_cull_radius_scale(float);
struct o4_float {
    char p[0x4];
    float v;
};
struct o8_float {
    char p[0x8];
    float v;
};
int nlRotateAX(int);
int nlRotateAY(int);
int nlRotateAZ(int);
int nlScale(float, float, float);
int nlTranslate(float, float, float);
struct o20_float {
    char p[0x20];
    float v;
};
struct o28_float {
    char p[0x28];
    float v;
};
struct o2D4_float {
    char p[0x2D4];
    float v;
};
int nlObjPutUseViewMatrixTrnsl(int, float);
int nlUnitMatrix(void);
struct o60_float {
    char p[0x60];
    float v;
};
struct o64_float {
    char p[0x64];
    float v;
};
struct o68_float {
    char p[0x68];
    float v;
};
int pl_deform_apply(int);
int pl_weld_model_seams(int);
int draw_set_layer_lighting(int);
int nlSetLightColor(float, float, float);
int nlSelectMatrixStack(int);
struct o0_int {
    int v;
};
struct o4_int {
    char p[0x4];
    int v;
};
struct o14_uchar {
    char p[0x14];
    unsigned char v;
};
struct o15_uchar {
    char p[0x15];
    unsigned char v;
};
struct o8_int {
    char p[0x8];
    int v;
};
int ui_sprite_queue_clear_count(void);
int draw_world(void);
int ui_draw_no_intro_bar(void);
int nl_set_user_clip_lists(int, int, int, int, int);
int nl_set_user_clip_mode(int, int);
int gfx_set_background_color(int, int, int);
int nlLoadMatrix(int);
int nlPerspective(int, float, float, float);
int stage_draw_lights(void);
int ui_sprite_queue_flush(void);
int draw_object_classes(void);

int dbg_text_history_draw(void);
int dbg_text_history_draw_secondary(void);
int draw_frame_should_skip(void);

int dbg_text_history_draw(void)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;

    t0 = *(int *)0xC4CF9B8;
    dbg_set_text_color(0xFFFFFFFF);
    t1 = *(signed char *)0xC4CF9BC;
    t2 = (dbg_set_cell_size(0x8, 0x8));
    if (t1 != 0) {
        t1 = 0x28;
        t3 = t0;
        for (;;) {
            t3 = (t3 - 1);
            if ((int)t3 < 0) {
                t3 = 0x27;
            }
            dbg_set_cursor_cell(0x28, t1);
            t0 = dbg_printf(0xC149240);
            t1 = (t1 - 1);
            if ((int)t1 <= 0) {
                break;
            }
        }
        t2 = t0;
    }
    return t2;
}

int dbg_text_history_draw_secondary(void)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;

    t0 = *(int *)0xC4CFA60;
    dbg_set_text_color(0xFFFFFFFF);
    t1 = *(signed char *)0xC4CFA64;
    t2 = (dbg_set_cell_size(0x8, 0x8));
    if (t1 != 0) {
        t1 = 0x28;
        t3 = t0;
        for (;;) {
            t3 = (t3 - 1);
            if ((int)t3 < 0) {
                t3 = 0x27;
            }
            dbg_set_cursor_cell(0x1E, t1);
            *(volatile int *)((0xC4CF9C0 + (t3 << 2)));
            t0 = dbg_printf(0xC149244);
            t1 = (t1 - 1);
            if ((int)t1 <= 0) {
                break;
            }
        }
        t2 = t0;
    }
    return t2;
}

/* Walks a chain of records starting at base+24 while their flag word is negative: replaces bits 16-17 of the word with the low bits of a global (shifted by 16) and steps to the next record at rec + 80 + (word at rec+76)/4*4. */
void mdl_set_mesh_clip_side(int *base)
{
    int *rec;
    int masked;

    if (*(signed char *)g_cam_split_flag != 0) {
        rec = (int *)((char *)base + 24);
        while (*rec < 0) {
            masked = *rec & 0xFFFCFFFF;
            *rec = masked;
            *rec = masked | (*(int *)0xC321190 << 16);
            rec = (int *)((char *)rec + *(int *)((char *)rec + 76) / 4 * 4 + 80);
        }
    }
}

int draw_set_cull_scale_from_matrix(int a4, float f4)
{
    register float u0;
    register float u1;
    register float u2;

    u0 = math_mat_row0_length(a4, f4);
    u1 = math_mat_row1_length(a4);
    u2 = u0;
    if (u1 > u0) {
        u2 = u1;
    }
    u0 = math_mat_row2_length(a4, u1);
    u1 = u2;
    if (u0 > u2) {
        u1 = u0;
    }
    return nl_set_cull_radius_scale(u1);
}

int mdl_apply_transform(int a4, int a5, int a6, int a7)
{
    register int t0;
    register int t1;

    if ((0x1 & (short)a4) != 0) {
        t0 = (nlTranslate((*(float *)((a5 + 0x0))), ((((struct o4_float *)(a5))->v)),
                          ((((struct o8_float *)(a5))->v))));
    }
    t1 = t0;
    if ((0x8 & (short)a4) != 0) {
        t1 = (nlRotateAZ((*(int *)((a6 + 0x8)))));
    }
    t0 = t1;
    if ((0x4 & (short)a4) != 0) {
        t0 = (nlRotateAY((*(int *)((a6 + 0x4)))));
    }
    t1 = t0;
    if ((0x2 & (short)a4) != 0) {
        t1 = (nlRotateAX((*(int *)((a6 + 0x0)))));
    }
    if (((short)a4 & 0x10) != 0) {
        return nlScale((*(float *)((a7 + 0x0))), ((((struct o4_float *)(a7))->v)),
                       ((((struct o8_float *)(a7))->v)));
    }
    return t1;
}

int draw_object_shadow(int a4, float f4, float f5)
{
    nlUnitMatrix();
    nlTranslate(((((struct o20_float *)(a4))->v)), (((((struct o2D4_float *)(a4))->v)) + 1.0f),
                ((((struct o28_float *)(a4))->v)));
    nlScale(f4, f4, f4);
    return nlObjPutUseViewMatrixTrnsl((*(int *)(((*(int *)0xC4CFA70) + 0x0))), f5);
}


int draw_frame_should_skip(void)
{
    register int t0;
    register int t1;
    int t2;

    t0 = (((struct o0_int *)0xC386830)->v);
    if ((t0 != 0) && (((t0 == 0) || (t1 = (((struct o4_int *)0xC386830)->v), t1 != 0)) &&
                      (t2 = *(int *)0xC4CD1B4, t2 == 0))) {
        return 0xFFFFFFFF;
    }
    return 0x0;
}


int draw_debug_viewer_frame(void)
{
    register int t0;

    t0 = draw_frame_should_skip();
    if (t0 == 0) {
        stage_draw_lights();
        draw_object_classes();
        ui_sprite_queue_flush();
        dbg_text_history_draw();
        return dbg_text_history_draw_secondary();
    }
    return t0;
}
