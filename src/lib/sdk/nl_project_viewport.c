/* @unit 0c0e2e90-0c0e3470 @fill 00:0009 @shc 5.1r13 -align16 */
typedef struct { float x, y; } Vec2;
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct { float m[4][4]; } Matrix44;
typedef float Matrix[4][4];

typedef struct {
    float v;
} F1;

typedef struct {
    unsigned int pad[7];
    float near_z;
    float far_z;
    float inv_near;
} RenderViewState;

typedef struct {
    unsigned int pad0[3];
    float neg_near;
    unsigned int pad1[4];
    float inv_near;
    float near_z;
    float far_z;
} RenderSharedScratch;

extern float g_nl_proj_scale_x;
extern float g_nl_proj_scale_y;
extern float g_nl_proj_max_scale;
extern float g_nl_proj_abs_shift_x;
extern float g_nl_proj_abs_shift_y;
extern F1 g_6ac4;
extern F1 g_6ac8;
extern float g_nl_screen_center_y;
extern float g_nl_screen_center_x;
extern float g_cf68;
extern float g_nl_proj_half_scale_y;
extern RenderViewState g_w620;
extern RenderSharedScratch g_cc80;
extern Matrix g_nl_view_proj_screen_matrix;
extern Matrix g_nl_view_screen_matrix;

extern float math_tan_angle16(int);
extern float math_cos_angle16(int);
extern int math_atan_angle16(float);
extern void nlMultiMatrix(const Matrix44 *m);
extern void nlPushMatrix(Matrix m);
extern void nlPopMatrix(int n);
extern void nl_projection_commit_matrix(void);
extern void nlCalcPoint44(Vec3 *in, Vec4 *out);
extern void nlCalcPoint(Vec3 *in, Vec3 *out);

void nl_perspective_x_lh(int angle, float aspect, float near_z, float far_z)
{
    Matrix44 m;
    float cot, y, sx, sy;
    int a;

    cot = 1.0f / math_tan_angle16(angle >> 1);
    if (g_nl_proj_abs_shift_x != 0.0f) {
        a = math_atan_angle16(math_tan_angle16(angle >> 1) * (g_nl_proj_abs_shift_x + 1.0f));
        sx = 1.0f / math_cos_angle16(a);
    } else {
        sx = 1.0f / math_cos_angle16(angle >> 1);
    }
    if ((y = aspect * cot, g_nl_proj_abs_shift_y != 0.0f)) {
        angle = math_atan_angle16(1.0f / y);
        a = math_atan_angle16(math_tan_angle16(angle) * (g_nl_proj_abs_shift_y + 1.0f));
        sy = 1.0f / math_cos_angle16(a);
    } else {
        sy = 1.0f / math_cos_angle16(math_atan_angle16(1.0f / y));
    }
    g_nl_proj_abs_shift_x = 0.0f;
    g_nl_proj_abs_shift_y = 0.0f;
    g_nl_proj_scale_x = cot * sx * 0.5f;
    g_nl_proj_scale_y = y * sy * 0.5f;
    g_cf68 = g_6ac4.v * g_nl_proj_scale_x;
    g_nl_proj_half_scale_y = g_6ac8.v * g_nl_proj_scale_y;
    if (g_cf68 > g_nl_proj_half_scale_y) {
        g_nl_proj_max_scale = g_cf68;
    } else {
        g_nl_proj_max_scale = g_nl_proj_half_scale_y;
    }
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
    m.m[2][3] = 1.0f;
    m.m[3][0] = 0.0f;
    m.m[3][1] = 0.0f;
    m.m[3][2] = -(near_z * far_z * 2.0f) / (near_z - far_z);
    m.m[3][3] = 0.0f;
    g_w620.near_z = near_z;
    g_w620.far_z = far_z;
    g_w620.inv_near = 1.0f / near_z;
    g_cc80.near_z = near_z;
    g_cc80.neg_near = -near_z;
    g_cc80.far_z = far_z;
    g_cc80.inv_near = 1.0f / near_z;
    nlMultiMatrix(&m);
    nl_projection_commit_matrix();
}

void nlProjectScreen(Vec3 *in, Vec2 *screen)
{
    Vec4 out;
    float inv;

    nlPushMatrix(g_nl_view_proj_screen_matrix);
    nlCalcPoint44(in, &out);
    inv = 1.0f / out.w;
    out.x = out.x * inv;
    out.y = out.y * inv;
    screen->x = g_nl_screen_center_x + 0.5f * ((out.x + 1.0f) * g_6ac4.v);
    screen->y = g_nl_screen_center_y + 0.5f * ((-out.y + 1.0f) * g_6ac8.v);
    nlPopMatrix(1);
}

void nlProjectScreen3D(Vec3 *in, Vec3 *out)
{
    nlPushMatrix(g_nl_view_screen_matrix);
    nlCalcPoint(in, out);
    nlPopMatrix(1);
}

void nlMakeProjConvMat(float *m)
{
    m[0] = g_6ac4.v * 0.5f;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = -(g_6ac8.v * 0.5f);
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = -0.5f;
    m[11] = 0.0f;
    m[12] = g_nl_screen_center_y + 0.5f * g_6ac4.v;
    m[13] = g_nl_screen_center_x + 0.5f * g_6ac8.v;
    m[14] = 0.5f;
    m[15] = 1.0f;
}

extern float g_nl_viewport_w;
extern float g_nl_viewport_h;
extern float g_nl_viewport_x;
extern float g_nl_viewport_y;
extern short g_nl_viewport_swap_flag;
extern int g_nl_display_format;
extern Matrix g_nl_proj_screen_matrix;
extern void kmSetPixelClipping(int left, int top, int right, int bottom);
extern void nlLoadMatrix(Matrix m);

/* Set the view window, rebuild the screen scale and clip to it. The clip
   rectangle's right and bottom edges are exclusive in display mode 4. */
void nlSetViewport(float x, float y, float width, float height)
{
    g_nl_viewport_x = x;
    g_nl_viewport_y = y;
    g_nl_viewport_w = width;
    g_nl_viewport_h = height;
    g_nl_screen_center_x = y;
    g_6ac8.v = height;
    if (g_nl_viewport_swap_flag) {
        g_nl_screen_center_y = x * 2.0f;
        g_6ac4.v = width * 2.0f;
    } else {
        g_nl_screen_center_y = x;
        g_6ac4.v = width;
    }
    g_cf68 = g_6ac4.v * g_nl_proj_scale_x;
    g_nl_proj_half_scale_y = g_6ac8.v * g_nl_proj_scale_y;
    if (g_cf68 > g_nl_proj_half_scale_y) {
        g_nl_proj_max_scale = g_cf68;
    } else {
        g_nl_proj_max_scale = g_nl_proj_half_scale_y;
    }
    nlMakeProjConvMat(&g_nl_proj_screen_matrix[0][0]);
    if (g_nl_display_format == 4) {
        kmSetPixelClipping((int)x, (int)y, (int)(x + width), (int)(y + height));
    } else {
        kmSetPixelClipping((int)x, (int)y, (int)(x + width - 1.0f), (int)(y + height - 1.0f));
    }
}

void nl_project_point_to_screen(float x, float y, float z, float *sx, float *sy, float *depth)
{
    Vec3 v;
    Vec4 out;
    float inv;

    nlPushMatrix(g_nl_proj_screen_matrix);
    nlMultiMatrix((const Matrix44 *)g_nl_view_proj_screen_matrix);
    v.x = x;
    v.y = y;
    v.z = z;
    nlCalcPoint44(&v, &out);
    inv = 1.0f / out.w;
    *sx = out.x * inv;
    *sy = out.y * inv;
    *depth = inv;
    nlPopMatrix(1);
}

void nl_load_projection_for_screen(void)
{
    nlLoadMatrix(g_nl_proj_screen_matrix);
    nlMultiMatrix((const Matrix44 *)g_nl_view_proj_screen_matrix);
}

void nl_project_current_point(Vec3 *in, float *screen)
{
    Vec4 out;
    float inv;

    nlCalcPoint44(in, &out);
    inv = 1.0f / out.w;
    screen[0] = out.x * inv;
    screen[1] = out.y * inv;
    screen[2] = inv;
}

/* A matrix stack: depth, capacity, base and the current matrix. */
typedef struct {
    unsigned int reserved[2];
    Matrix *matrix;
} MatrixSetup;
extern MatrixSetup g_nl_proj_matrix_stack[];

/* All three pieces share the incoming bank and the live R5 cursor. */
#pragma inline_asm(matrix_load_paired_columns)
static void matrix_load_paired_columns(const Matrix *matrix, Matrix work)
{
    FMOV.S FR15,@-R15
    FMOV.S FR14,@-R15
    FMOV.S FR13,@-R15
    FMOV.S FR12,@-R15
    FSCHG
    FMOV @R4+,DR0
    FMOV @R4+,DR2
    FMOV @R4+,DR4
    FMOV @R4+,DR6
    FMOV @R4+,DR8
    FMOV @R4+,DR10
    FMOV @R4+,DR12
    FMOV @R4+,DR14
    FSCHG
    FRCHG
    MOV R5,R4
}

#pragma inline_asm(matrix_load_work_columns)
static void matrix_load_work_columns(void)
{
    PREF @R4
    FTRV XMTRX,FV0
    ADD #32,R4
    FTRV XMTRX,FV4
    FTRV XMTRX,FV8
    FTRV XMTRX,FV12
    PREF @R4
    FRCHG
    FMOV.S @R5+,FR0
    FMOV.S @R5+,FR1
    FMOV.S @R5+,FR2
    FMOV.S @R5+,FR3
    FMOV.S @R5+,FR4
    FMOV.S @R5+,FR5
    FMOV.S @R5+,FR6
    FMOV.S @R5+,FR7
}

#pragma inline_asm(matrix_finish_work_product)
static void matrix_finish_work_product(void)
{
    FMOV.S @R5+,FR8
    FMOV.S @R5+,FR9
    FMOV.S @R5+,FR10
    FMOV.S @R5+,FR11
    FMOV.S @R5+,FR12
    FMOV.S @R5+,FR13
    FMOV.S @R5+,FR14
    FMOV.S @R5+,FR15
    FRCHG
    FTRV XMTRX,FV0
    FTRV XMTRX,FV4
    FTRV XMTRX,FV8
    FTRV XMTRX,FV12
    FRCHG
    FMOV.S @R15+,FR12
    FMOV.S @R15+,FR13
    FMOV.S @R15+,FR14
    FMOV.S @R15+,FR15
}

void nl_compose_projection_viewport(void)
{
    matrix_load_paired_columns(g_nl_proj_matrix_stack[0].matrix, g_nl_proj_screen_matrix);
    matrix_load_work_columns();
    matrix_finish_work_product();
}
