/* @unit 0c0e2590-0c0e2e90 @fill 00:0009 @shc 5.1r13 -align16 */
/*
 * ps2_math.h - canonical vector, angle and colour layouts.
 *
 * C89 / SHC 5.x safe. These are the layouts the game uses everywhere in
 * its task objects and model parts (see include/ps2_actor.h and
 * include/ps2_effect.h for where they sit). Counted over src/ at the time
 * of writing:
 *
 *   Vec3   float x, y, z        727 local copies (716 float, 11 legacy int)
 *   Ang3   int   x, y, z        174 local copies, all int
 *   Ang3s  short x, y, z         19 copies (named `Angles` locally)
 *   Vec3i  int   x, y, z         Int3 / Vec3i / Vec / Vector int copies
 *   Vec2   float x, y            screen points / 2-D table rows
 *   Vec4   float x, y, z, w
 *   Rgba   float alpha, red, green, blue   (ARGB order, as in the
 *          model/sprite colour block at +0x14)
 *
 * Angles are 32-bit binary angle words in game objects (0x10000 = 360
 * degrees, wrapping at 32 bits). A few UI/camera tables store 16-bit
 * angles; those use Ang3s. Never substitute one for the other: the size
 * and signedness decide mov.l versus mov.w + exts.w.
 *
 * Struct tags equal the typedef names so `struct Vec3` also works. Tags
 * and typedef names have no effect on SHC code generation.
 */
#ifndef PS2_MATH_H
#define PS2_MATH_H

/* 12 bytes: +0x0 x, +0x4 y, +0x8 z. */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

/* 12 bytes: +0x0 x, +0x4 y, +0x8 z (32-bit binary angles). */
typedef struct Ang3 {
    int x, y, z;
} Ang3;

/* 6 bytes: +0x0 x, +0x2 y, +0x4 z (16-bit binary angles). */
typedef struct Ang3s {
    short x, y, z;
} Ang3s;

/* 12 bytes: integer triple (fixed-point positions, counters per axis). */
typedef Ang3 Vec3i;

/* 8 bytes: +0x0 x, +0x4 y (screen/text points, 2-D table rows). */
typedef struct Vec2 {
    float x, y;
} Vec2;

/* 16 bytes: +0x0 x, +0x4 y, +0x8 z, +0xc w. */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

/* 16 bytes: +0x0 alpha, +0x4 red, +0x8 green, +0xc blue (0.0 .. 1.0). */
typedef struct Rgba {
    float alpha, red, green, blue;
} Rgba;

/* 64 bytes: 4x4 float matrix, 16 consecutive floats (m[row][col]). */
typedef struct Mat4x4 {
    float m[4][4];
} Mat4x4;

#endif /* PS2_MATH_H */

/*
 * ps2_render.h - model part, colour and model bank layouts used by the
 * renderer, the model/animation code and most object handlers.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 * A model part is 0x90 bytes: the model-part pools are arrays with a
 * 0x90 stride (effect_owner_part_attachment.c indexes one: part 79 at
 * +0x2c80). Sprite and fighter-limb parts extend it to 0xa4 bytes with
 * four floats at +0x94 (EffectPart in include/ps2_effect.h: width,
 * height, scale_x, scale_y; ModelBlend below: blend weights).
 * EffectPart is the effect handlers' view of the same memory (colour as a
 * word/float union, rotation as three named ints); ModelPart is the view
 * most model, UI and stage code uses, with the colour as four floats and
 * the rotation as an Ang3. Fields (128 local views adopt it):
 *
 *   +0x00 active   +0x06 flags   +0x14 alpha/red/green/blue
 *   +0x28 transform[16] (local world matrix)   +0x68 anchor
 *   +0x6c position  +0x78 rotation  +0x84 scale
 *
 * The actor animation code reads +0x8c and +0x94..+0xa0 of an extended
 * part as an animation frame and four blend weights (ModelBlend).
 *
 * Keep each view's accessed signedness/width when adopting: `active` is
 * `signed char` everywhere, `flags` a signed `short`.
 */
#ifndef PS2_RENDER_H
#define PS2_RENDER_H



/* Model part, 0x90 bytes. */
typedef struct ModelPart {
    signed char active; /* +0x00 */
    char pad1[5];
    short flags; /* +0x06 */
    char pad8[12];
    float alpha; /* +0x14 */
    float red; /* +0x18 */
    float green; /* +0x1c */
    float blue; /* +0x20 */
    char pad24[4];
    float transform[16]; /* +0x28 */
    void *anchor; /* +0x68 */
    Vec3 position; /* +0x6c */
    Ang3 rotation; /* +0x78 */
    Vec3 scale; /* +0x84 */
} ModelPart;

/*
 * The same model part with the colour block as one Rgba, 0x90 bytes: the
 * view of code that copies or interpolates the whole colour
 * (interp_float4_linear, struct assignment from a colour table).
 */
typedef struct ModelPartRgba {
    signed char active; /* +0x00 */
    char pad1[5];
    short flags; /* +0x06 */
    char pad8[12];
    Rgba color; /* +0x14 alpha, red, green, blue */
    char pad24[4];
    float transform[16]; /* +0x28 */
    void *anchor; /* +0x68 */
    Vec3 position; /* +0x6c */
    Ang3 rotation; /* +0x78 */
    Vec3 scale; /* +0x84 */
} ModelPartRgba;

/*
 * A model part that carries its own velocity, 0x9c bytes (debris, sparks
 * and other particle effects move their parts with it each frame).
 */
typedef struct ModelPartMotion {
    signed char active; /* +0x00 */
    char pad1[5];
    short flags; /* +0x06 */
    char pad8[12];
    Rgba color; /* +0x14 alpha, red, green, blue */
    char pad24[4];
    float transform[16]; /* +0x28 */
    void *anchor; /* +0x68 */
    Vec3 position; /* +0x6c */
    Ang3 rotation; /* +0x78 */
    Vec3 scale; /* +0x84 */
    Vec3 velocity; /* +0x90 */
} ModelPartMotion;

/* Animation view of an extended (0xa4-byte) part (actor code), 0xa4 bytes. */
typedef struct ModelBlend {
    char reserved[0x8c];
    float frame; /* +0x8c animation frame */
    char pad90[4];
    float blend94; /* +0x94 blend weights */
    float blend98; /* +0x98 */
    float blend9c; /* +0x9c */
    float blenda0; /* +0xa0 */
} ModelBlend;

/* Light / direction part (render and stage lighting), 0x84 bytes. */
typedef struct LightPart {
    char pad0[6];
    short flags; /* +0x06 */
    char pad8[112];
    Vec3 direction; /* +0x78 */
} LightPart;

/* Colour as four floats in A, R, G, B order (16 bytes). */
typedef struct ColorArgb {
    float a, r, g, b;
} ColorArgb;

/* Colour as four floats in R, G, B, A order (16 bytes). */
typedef struct ColorRgba {
    float r, g, b, a;
} ColorRgba;

/* Colour block as raw words (16 bytes; see EffectColor for the union). */
typedef struct ColorWords {
    unsigned int word[4];
} ColorWords;

/*
 * Texture surface record, 0x3c bytes: the entries of the texture slot
 * table (tex_surfaces) and tex_default_surface; head..addr are the Kamui
 * surface descriptor, bound/loaded/link the game's slot bookkeeping.
 */
typedef struct TextureSurface {
    unsigned int head[2]; /* +0x00 */
    unsigned int flags; /* +0x08 */
    int width; /* +0x0c */
    int height; /* +0x10 */
    unsigned int pad14;
    unsigned int type; /* +0x18 */
    unsigned int addr; /* +0x1c */
    unsigned int pad20[2];
    int bound; /* +0x28 */
    int loaded; /* +0x2c */
    unsigned int tsp; /* +0x30 */
    unsigned int tcw; /* +0x34 */
    int link; /* +0x38 */
} TextureSurface;

/* Texture slot table entry (tex_slots[], 8 bytes): users of a texture and its tex_surfaces index. */
typedef struct TextureSlot {
    unsigned int used; /* +0x00 reference count */
    int surface; /* +0x04 index into tex_surfaces, -1 when free */
} TextureSlot;

/* Model bank reference, 8 bytes. */
typedef struct ModelBankRef {
    int bank; /* +0x00 model bank id */
    int extra; /* +0x04 */
} ModelBankRef;

/* Clip/depth constants the frustum setup keeps in g_cc80 (44 bytes). */
typedef struct RenderClipPlanes {
    float unused0[3];
    float neg_near; /* +0x0c -near */
    float unused10[4];
    float inv_near; /* +0x20 1 / near */
    float near_z; /* +0x24 */
    float far_z; /* +0x28 */
} RenderClipPlanes;

/*
 * 48-byte render block g_cc80 with three users (Phase 4 union):
 * the frustum setup stores the clip constants that the cull helpers compare
 * against, render_basis_projection transforms the two light vectors into it,
 * and model_draw_object_submit builds a polygon packet header in its first
 * words. 48 bytes.
 */
typedef union RenderSharedScratch {
    RenderClipPlanes clip; /* +0x00 frustum setup / cull helpers */
    Vec4 light[2]; /* +0x00 light vectors in view space */
    unsigned int header[3]; /* +0x00 polygon packet header words */
    float value[12]; /* +0x00 the clip constants as an array (cull helpers) */
} RenderSharedScratch;

#endif /* PS2_RENDER_H */

#ifndef PS2_RENDER_DISPLAY_H
#define PS2_RENDER_DISPLAY_H

/*
 * Current display mode (12 bytes): render_set_display_mode stores the mode
 * table's width/height and the wide/interlace flags it passes to
 * kmSetDisplayMode; the viewport, clip-tile and debug text code read them.
 */
typedef struct DisplayScreenInfo {
    int reserved; /* +0x00 */
    short width; /* +0x04 pixels */
    short height; /* +0x06 lines */
    short wide; /* +0x08 antialias / wide flag */
    short interlace; /* +0x0a 1 when the mode is interlaced */
} DisplayScreenInfo;

/*
 * Palette allocator record (8 bytes; palette_records[], and the table that
 * g_w620.palettes points at). render_palette_block_allocator.c
 * owns it; the texture binders and sprite renderer read it through their own
 * record views (signed/unsigned bytes at +0x02/+0x03).
 */
typedef struct RenderPaletteRecord {
    short id; /* +0x00 also: value */
    char tag; /* +0x02 also: bank, kind, mode */
    unsigned char blocks; /* +0x03 16-colour blocks in use */
    short refs; /* +0x04 also: users, used */
    short next; /* +0x06 also: id, index */
} RenderPaletteRecord;

/*
 * Render state block that render_kamui_init_system points GBR at
 * (g_w620, 0x48 bytes). Each user touches its own members:
 *   +0x00 palette upload pending flag (render_palette_updates.c)
 *   +0x04/+0x18 palette table count and records (palette allocator,
 *         texture binders, sprite renderer)
 *   +0x1c..+0x24 depth range of the current projection (frustum setup,
 *         projection/viewport)
 *   +0x28/+0x44 set to 1.0 / 0 by the Kamui init
 */
typedef struct RenderViewState {
    signed char palette_dirty; /* +0x00 */
    char pad01[3];
    short palette_count; /* +0x04 also: count */
    char pad06[0x18 - 0x06];
    RenderPaletteRecord *palettes; /* +0x18 also: records, entries */
    float near_z; /* +0x1c */
    float far_z; /* +0x20 */
    float inv_near; /* +0x24 1 / near_z */
    float bank_scale; /* +0x28 also: scale */
    char pad2c[0x44 - 0x2c];
    int bank_count; /* +0x44 also: count */
} RenderViewState;

/*
 * Material control words (render_material_control, 8 bytes): state bits
 * ORed into each strip's ISP/TSP state word and format bits ORed into its
 * texture control word; render_material_control_setters.c sets the fields.
 */
typedef struct RenderMaterialControl {
    unsigned int state; /* +0x00 also: low */
    unsigned int format; /* +0x04 also: high */
} RenderMaterialControl;

/*
 * Kamui strip context that render_strip_context points at (the scene
 * context's strip block, 0x9c bytes). Kamui display code fills the list,
 * clip, colour, alpha and texture modes from render_strip_presets[] and
 * patches the ISP/TSP words; the primitive queue binds a texture surface and
 * palette and ORs in render_material_control. Names follow the Kamui view;
 * the primitive queue's names are listed after "also".
 */
typedef struct RenderStripContext {
    unsigned int control; /* +0x00 */
    unsigned int pad04; /* +0x04 the primitive queue's debug fill writes 0x12345678 */
    unsigned int listType; /* +0x08 also: mode */
    unsigned int userClip; /* +0x0c also: color */
    unsigned int pad10[4];
    unsigned int colorType; /* +0x20 also: blending */
    unsigned int pad24[7];
    unsigned int textureMode; /* +0x40 also: depth */
    unsigned int alphaMode; /* +0x44 also: alpha */
    unsigned int pad48[3];
    unsigned int filterMode; /* +0x54 */
    unsigned int pad58[4];
    unsigned int palette; /* +0x68 */
    struct TextureSurface *source; /* +0x6c */
    unsigned int pad70[8];
    unsigned int state; /* +0x90 */
    unsigned int ispTsp; /* +0x94 */
    unsigned int tsp; /* +0x98 also: format */
} RenderStripContext;

/*
 * Attachment effect colour (16 bytes, one word per channel) that the
 * attachment spawners pass to render_effect_allocate:
 * render_attachment_colors[], render_model_attachment_color,
 * render_owner_attachment_color, render_owner_attachment_colors[].
 */
typedef struct RenderAttachmentColor {
    unsigned int r, g, b, a;
} RenderAttachmentColor;

#endif /* PS2_RENDER_DISPLAY_H */

typedef Mat4x4 Matrix44;
typedef float Matrix[4][4];
typedef struct {
    unsigned int reserved[2];
    Matrix *matrix;
} MatrixSetup;

typedef struct {
    float v;
} F1;

extern float g_nl_proj_scale_x, g_nl_proj_scale_y, g_nl_proj_max_scale;
extern float g_nl_proj_abs_shift_x, g_nl_proj_abs_shift_y;
extern float g_6ac4;
#define g_6ac4 (*(F1 *)&g_6ac4) /* this unit's view */
extern float g_6ac8;
#define g_6ac8 (*(F1 *)&g_6ac8) /* this unit's view */
extern float g_cf68, g_nl_proj_half_scale_y;
extern MatrixSetup g_nl_proj_matrix_stack[];
extern int g_cccc[];
#define g_cccc ((MatrixSetup *)g_cccc) /* this unit's view */
extern Matrix g_nl_view_screen_matrix, g_nl_view_proj_screen_matrix;
extern Vec4 g_nl_frustum_planes[4];
extern RenderViewState g_w620;
extern RenderSharedScratch g_cc80;

extern float _builtin_fabsf(float);
extern float math_tan_angle16(int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern int math_atan_angle16(float);
extern void nlMultiMatrix(const void *m);
extern void nlPushMatrix(Matrix *m);
extern void nl_matrix_multiply_by_previous_entry(void);
extern void nlPopMatrix(int n);
extern void nlStoreMatrix(Matrix m);
extern void nlStoreMatrix8(Matrix m);
extern void nlTranslate(float x, float y, float z);
extern void nl_projection_commit_matrix(void);

void nl_frustum_rh(float left, float right, float bottom, float top,
                                      float near_z, float far_z)
{
    Matrix44 m;

    m.m[0][0] = (2.0f * near_z) / (right - left);
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = (2.0f * near_z) / (top - bottom);
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = (right + left) / (right - left);
    m.m[2][1] = (top + bottom) / (top - bottom);
    m.m[2][2] = (-near_z - far_z) / (far_z - near_z);
    m.m[2][3] = -1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = -(near_z * far_z * 2.0f) / (far_z - near_z);
    m.m[3][3] = 0.0f;
    g_w620.near_z = near_z;
    g_w620.far_z = far_z;
    g_w620.inv_near = 1.0f / near_z;
    g_cc80.clip.near_z = near_z;
    g_cc80.clip.neg_near = -near_z;
    g_cc80.clip.far_z = far_z;
    g_cc80.clip.inv_near = 1.0f / near_z;
    nlMultiMatrix(&m);
    nl_projection_commit_matrix();
}

void nl_frustum_lh(float left, float right, float bottom, float top,
                                      float near_z, float far_z)
{
    Matrix44 m;

    m.m[0][0] = (2.0f * near_z) / (right - left);
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = (2.0f * near_z) / (top - bottom);
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = (right + left) / (right - left);
    m.m[2][1] = (top + bottom) / (top - bottom);
    m.m[2][2] = (-near_z - far_z) / (far_z - near_z);
    m.m[2][3] = 1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = (near_z * far_z * 2.0f) / (far_z - near_z);
    m.m[3][3] = 0.0f;
    g_w620.near_z = near_z;
    g_w620.far_z = far_z;
    g_w620.inv_near = 1.0f / near_z;
    g_cc80.clip.near_z = near_z;
    g_cc80.clip.neg_near = -near_z;
    g_cc80.clip.far_z = far_z;
    g_cc80.clip.inv_near = 1.0f / near_z;
    nlMultiMatrix(&m);
    nl_projection_commit_matrix();
}

void nl_projection_update_proj_screen_matrix(void)
{
    nlPushMatrix(g_nl_proj_matrix_stack[0].matrix);
    nl_matrix_multiply_by_previous_entry();
    nlStoreMatrix8(g_nl_view_proj_screen_matrix);
    nlPopMatrix(1);
}

void nl_projection_update_view_proj_screen_matrix(void)
{
    nlPushMatrix(g_nl_proj_matrix_stack[0].matrix);
    nlMultiMatrix(g_cccc[0].matrix);
    nl_matrix_multiply_by_previous_entry();
    nlStoreMatrix8(g_nl_view_proj_screen_matrix);
    nlPopMatrix(1);
}

void nl_projection_update_view_screen_matrix(void)
{
    nlPushMatrix(g_cccc[0].matrix);
    nl_matrix_multiply_by_previous_entry();
    nlStoreMatrix(g_nl_view_screen_matrix);
    nlPopMatrix(1);
}

void nl_projection_set_view_shift(float x, float y)
{
    g_nl_proj_abs_shift_x = _builtin_fabsf(x);
    g_nl_proj_abs_shift_y = _builtin_fabsf(y);
    nlTranslate(x, y, 0.0f);
}

void nlPerspective(int angle, float aspect, float near_z, float far_z)
{
    Matrix44 m;
    float cot, ha, sx, sy, x;
    int a, b;

    cot = 1.0f / math_tan_angle16(angle >> 1);
    if (g_nl_proj_abs_shift_x != 0.0f) {
        b = math_atan_angle16(aspect / cot);
        a = math_atan_angle16(math_tan_angle16(b) * (g_nl_proj_abs_shift_x + 1.0f));
        sx = 1.0f / math_cos_angle16(a);
    } else
        sx = 1.0f / math_cos_angle16(math_atan_angle16(aspect / cot));
    if (g_nl_proj_abs_shift_y != 0.0f) {
        a = math_atan_angle16(math_tan_angle16(angle >> 1) * (g_nl_proj_abs_shift_y + 1.0f));
        sy = 1.0f / math_cos_angle16(a);
    } else
        sy = 1.0f / math_cos_angle16(angle >> 1);
    g_nl_proj_abs_shift_x = 0.0f;
    g_nl_proj_abs_shift_y = 0.0f;
    g_nl_proj_scale_x = (x = cot / aspect) * sx * 0.5f;
    g_nl_proj_scale_y = cot * sy * 0.5f;
    g_cf68 = g_6ac4.v * g_nl_proj_scale_x;
    g_nl_proj_half_scale_y = g_6ac8.v * g_nl_proj_scale_y;
    if (g_cf68 > g_nl_proj_half_scale_y)
        g_nl_proj_max_scale = g_cf68;
    else
        g_nl_proj_max_scale = g_nl_proj_half_scale_y;
    ha = (float)math_atan_angle16(math_tan_angle16(angle >> 1) * aspect);
    g_nl_frustum_planes[0].y = g_nl_frustum_planes[1].y = 0.0f;
    g_nl_frustum_planes[2].x = g_nl_frustum_planes[3].x = 0.0f;
    g_nl_frustum_planes[0].x = math_cos_angle16((int)ha);
    g_nl_frustum_planes[1].x = -g_nl_frustum_planes[0].x;
    g_nl_frustum_planes[0].z = g_nl_frustum_planes[1].z = math_sin_angle16((int)ha);
    g_nl_frustum_planes[2].y = math_cos_angle16(angle >> 1);
    g_nl_frustum_planes[3].y = -g_nl_frustum_planes[2].y;
    g_nl_frustum_planes[2].z = g_nl_frustum_planes[3].z = math_sin_angle16(angle >> 1);
    g_nl_frustum_planes[0].w = g_nl_frustum_planes[1].w = 0.0f;
    g_nl_frustum_planes[2].w = g_nl_frustum_planes[3].w = 0.0f;
    m.m[0][0] = x;
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = cot;
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = 0.0f;
    m.m[2][1] = 0.0f;
    m.m[2][2] = (near_z + far_z) / (near_z - far_z);
    m.m[2][3] = -1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = (near_z * far_z * 2.0f) / (near_z - far_z);
    m.m[3][3] = 0.0f;
    g_w620.near_z = near_z;
    g_w620.far_z = far_z;
    g_w620.inv_near = 1.0f / near_z;
    g_cc80.clip.near_z = near_z;
    g_cc80.clip.neg_near = -near_z;
    g_cc80.clip.far_z = far_z;
    g_cc80.clip.inv_near = 1.0f / near_z;
    nlMultiMatrix(&m);
    nl_projection_commit_matrix();
}

void nlPerspectiveX(int angle, float aspect, float near_z, float far_z)
{
    Matrix44 m;
    float cot, y, sx, sy, ha;
    int a, b;

    cot = 1.0f / math_tan_angle16(angle >> 1);
    if (g_nl_proj_abs_shift_x != 0.0f) {
        a = math_atan_angle16(math_tan_angle16(angle >> 1) * (g_nl_proj_abs_shift_x + 1.0f));
        sx = 1.0f / math_cos_angle16(a);
    } else
        sx = 1.0f / math_cos_angle16(angle >> 1);
    if ((y = aspect * cot, g_nl_proj_abs_shift_y != 0.0f)) {
        b = math_atan_angle16(1.0f / y);
        a = math_atan_angle16(math_tan_angle16(b) * (g_nl_proj_abs_shift_y + 1.0f));
        sy = 1.0f / math_cos_angle16(a);
    } else
        sy = 1.0f / math_cos_angle16(math_atan_angle16(1.0f / y));
    g_nl_proj_abs_shift_x = 0.0f;
    g_nl_proj_abs_shift_y = 0.0f;
    g_nl_proj_scale_x = cot * sx * 0.5f;
    g_nl_proj_scale_y = y * sy * 0.5f;
    g_cf68 = g_6ac4.v * g_nl_proj_scale_x;
    g_nl_proj_half_scale_y = g_6ac8.v * g_nl_proj_scale_y;
    if (g_cf68 > g_nl_proj_half_scale_y)
        g_nl_proj_max_scale = g_cf68;
    else
        g_nl_proj_max_scale = g_nl_proj_half_scale_y;
    ha = (float)math_atan_angle16(math_tan_angle16(angle >> 1) / aspect);
    g_nl_frustum_planes[0].y = g_nl_frustum_planes[1].y = 0.0f;
    g_nl_frustum_planes[2].x = g_nl_frustum_planes[3].x = 0.0f;
    g_nl_frustum_planes[0].x = math_cos_angle16(angle >> 1);
    g_nl_frustum_planes[1].x = -g_nl_frustum_planes[0].x;
    g_nl_frustum_planes[0].z = g_nl_frustum_planes[1].z = math_sin_angle16(angle >> 1);
    g_nl_frustum_planes[2].y = math_cos_angle16((int)ha);
    g_nl_frustum_planes[3].y = -g_nl_frustum_planes[2].y;
    g_nl_frustum_planes[2].z = g_nl_frustum_planes[3].z = math_sin_angle16((int)ha);
    g_nl_frustum_planes[0].w = g_nl_frustum_planes[1].w = 0.0f;
    g_nl_frustum_planes[2].w = g_nl_frustum_planes[3].w = 0.0f;
    m.m[0][0] = cot;
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = y;
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = 0.0f;
    m.m[2][1] = 0.0f;
    m.m[2][2] = (near_z + far_z) / (near_z - far_z);
    m.m[2][3] = -1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = (near_z * far_z * 2.0f) / (near_z - far_z);
    m.m[3][3] = 0.0f;
    g_w620.near_z = near_z;
    g_w620.far_z = far_z;
    g_w620.inv_near = 1.0f / near_z;
    g_cc80.clip.near_z = near_z;
    g_cc80.clip.neg_near = -near_z;
    g_cc80.clip.far_z = far_z;
    g_cc80.clip.inv_near = 1.0f / near_z;
    nlMultiMatrix(&m);
    nl_projection_commit_matrix();
}

void nlPerspective_L(int angle, float aspect, float near_z, float far_z)
{
    Matrix44 m;
    float cot, x, sx, sy;
    int a, b;

    cot = 1.0f / math_tan_angle16(angle >> 1);
    if (g_nl_proj_abs_shift_x != 0.0f) {
        b = math_atan_angle16(aspect / cot);
        a = math_atan_angle16(math_tan_angle16(b) * (g_nl_proj_abs_shift_x + 1.0f));
        sx = 1.0f / math_cos_angle16(a);
    } else
        sx = 1.0f / math_cos_angle16(math_atan_angle16(aspect / cot));
    if (g_nl_proj_abs_shift_y != 0.0f) {
        a = math_atan_angle16(math_tan_angle16(angle >> 1) * (g_nl_proj_abs_shift_y + 1.0f));
        sy = 1.0f / math_cos_angle16(a);
    } else
        sy = 1.0f / math_cos_angle16(angle >> 1);
    g_nl_proj_abs_shift_x = 0.0f;
    g_nl_proj_abs_shift_y = 0.0f;
    g_nl_proj_scale_x = (x = cot / aspect) * sx * 0.5f;
    g_nl_proj_scale_y = cot * sy * 0.5f;
    g_cf68 = g_6ac4.v * g_nl_proj_scale_x;
    g_nl_proj_half_scale_y = g_6ac8.v * g_nl_proj_scale_y;
    if (g_cf68 > g_nl_proj_half_scale_y)
        g_nl_proj_max_scale = g_cf68;
    else
        g_nl_proj_max_scale = g_nl_proj_half_scale_y;
    m.m[0][0] = x;
    m.m[0][1] = 0.0f;
    m.m[0][2] = 0.0f;
    m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f;
    m.m[1][1] = cot;
    m.m[1][2] = 0.0f;
    m.m[1][3] = 0.0f;
    m.m[2][0] = 0.0f;
    m.m[2][1] = 0.0f;
    m.m[2][2] = (near_z + far_z) / (near_z - far_z);
    m.m[2][3] = 1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = -(near_z * far_z * 2.0f) / (near_z - far_z);
    m.m[3][3] = 0.0f;
    g_w620.near_z = near_z;
    g_w620.far_z = far_z;
    g_w620.inv_near = 1.0f / near_z;
    g_cc80.clip.near_z = near_z;
    g_cc80.clip.neg_near = -near_z;
    g_cc80.clip.far_z = far_z;
    g_cc80.clip.inv_near = 1.0f / near_z;
    nlMultiMatrix(&m);
    nl_projection_commit_matrix();
}
