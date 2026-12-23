/*
 * The 16:9 view of the Dreamcast port, on the game's own code. dc/port/dc_port.c, the library's projection setup
 * (nlPerspective) and sphere tests, and the game's projected sprites are compiled for the host with -DPS1_DC_PORT; the
 * sprites again as the matching build compiles them (game_retail_sprites.c). This file supplies the matrix
 * routines and the state they use.
 */
#include <stdlib.h>
#include <string.h>
#include "check.h"
#include "dc_port_logic.h"

#define FOV 7464 /* the game's view: sys_init_all, game_draw_frame */
#define NEAR_Z 0.29999998f
#define FAR_Z 12000.0f
#define TURN 65536.0

typedef struct {
    float x, y, z, w;
} Plane;
typedef struct {
    int header[2];
    float x, y, z, radius;
} Sphere;
typedef struct {
    int kind;
    float x, y, z, width, height, u0, v0, u1, v1;
    int angle;
    float alpha;
    int space, flags;
} Sprite;

/* ---- the state the game code works on ---- */
extern int dc_port_wide;
float g_nl_proj_scale_x, g_nl_proj_scale_y, g_nl_proj_max_scale; /* projection scales: across, up, the larger */
float g_nl_proj_abs_shift_x, g_nl_proj_abs_shift_y;                /* view shift for a split screen */
float g_cf68, g_nl_proj_half_scale_y;                       /* cull margins: across, up */
float g_6ac4 = 640.0f, g_6ac8 = 480.0f, g_d648 = 1.0f, g_cca4 = NEAR_Z;
Plane g_nl_frustum_planes[4];
float g_w620[256], g_cc80[256]; /* the clip planes: near and far at [9] and [10] of the second */
char g_cf80[64];

/* dc_port.c's own needs: a pad that is not there, an empty object pool */
struct { int connected, type; short on, old, press, release; unsigned char axis[4]; } g_pad_state[4];
int k_pad_port_ids[4];
unsigned int *g_kamui_list_write_ptrs;
void *g_obj_class_head[10];
char g_players[2 * 0x72D0];
int g_dbg_cell_w, g_dbg_cell_h, g_dbg_cursor_x, g_dbg_cursor_y, g_dbg_line_start_x, g_dbg_text_color;
void *pdGetPeripheral(int port) { (void)port; return 0; }
int nlSysMetricsReadTimer(void) { return 0; }
int nlSysMetricsDiffTime(int start, int current) { return start - current; }
void dbg_set_cell_size(int width, int height) { (void)width, (void)height; }
void dbg_print_string(signed char *text) { (void)text; }
void _builtin_prefetch(void *address) { (void)address; }

extern void nlPerspective(int angle, float aspect, float near_z, float far_z);
extern void dc_port_perspective(int angle, float aspect, float near_z, float far_z);
extern void dc_port_sprite_draw(Sprite *sprite);
extern int nl_model_is_visible(void *sphere); /* in front of the near plane and inside the four sides */
extern int nl_model_is_visible_near_far(void *sphere); /* the same, and not beyond the far plane */
extern void draw_project_point_sprite(Sprite *sprite), draw_project_point_sprite_z01(Sprite *sprite);
extern void retail_project_point_sprite(Sprite *sprite), retail_project_point_sprite_z01(Sprite *sprite);

/* ---- the library routines around it ---- */
static float projection[4][4];
static int stack = 1; /* 2: world -> view (here the identity), 3: projection, 1: the renderer's packed screen form */

float _builtin_fabsf(float x) { return fabsf(x); }
float math_tan_angle16(int a) { return (float)tan(a * 2 * M_PI / TURN); }
float math_cos_angle16(int a) { return (float)cos(a * 2 * M_PI / TURN); }
float math_sin_angle16(int a) { return (float)sin(a * 2 * M_PI / TURN); }
int math_atan_angle16(float x) { return (int)lround(atan(x) * TURN / (2 * M_PI)); }
void nlMultiMatrix(void *m) { memcpy(projection, m, sizeof projection); }
void nl_projection_commit_matrix(void) {}
void nlUnitMatrix(void) {}
void nlPushMatrix(void *m) { (void)m; }
void nlPopMatrix(int n) { (void)n; }
void nlMultiMatrixRevOrder8(void *m) { (void)m; }
void nlSelectMatrixStack(int n) { stack = n; }

void nlCalcPoint44(const float *p, float *out)
{
    float in[4] = {p[0], p[1], p[2], 1.0f};
    int r, c;

    for (c = 0; c < 4; c++)
        for (out[c] = 0, r = 0; r < 4; r++)
            out[c] += in[r] * projection[r][c];
}

/* On stack 1 the renderer's layout: (depth, column * depth, row * depth), columns 0..640 and rows 0..480. */
void nlCalcPoint(const float *p, float *out)
{
    float clip[4], in[3] = {p[0], p[1], p[2]};

    if (stack != 1) {
        memcpy(out, in, sizeof in);
        return;
    }
    nlCalcPoint44(in, clip);
    out[0] = clip[3];
    out[1] = 320.0f * (clip[3] + clip[0]);
    out[2] = 240.0f * (clip[3] - clip[1]);
}

/* What reaches the frame: nl_sprite_draw() turns the corners around the sprite's position in layout
   coordinates, then scales them by viewport / virtual screen (src/lib/naomi, 0c0e3c54). */
static float virtual_width = 640.0f, virtual_height = 480.0f;
static Sprite drawn, retail_drawn;
static float corner[4][2];

void nl_set_virtual_screen(float w, float h) { virtual_width = w, virtual_height = h; }
void nl_sprite_draw(Sprite *s)
{
    double sn = sin(s->angle * 2 * M_PI / TURN), cs = cos(s->angle * 2 * M_PI / TURN);
    int i;

    drawn = *s;
    for (i = 0; i < 4; i++) {
        double dx = s->width * (i & 1), dy = s->height * (i >> 1);
        corner[i][0] = (float)((s->x + dx * cs + dy * sn) * (g_6ac4 / virtual_width));
        corner[i][1] = (float)((s->y - dx * sn + dy * cs) * (g_6ac8 / virtual_height));
    }
}
void retail_sprite_draw(Sprite *s) { retail_drawn = *s; }

static void set_view(int wide)
{
    dc_port_wide = wide;
    dc_port_perspective(FOV, 4.0f / 3.0f, NEAR_Z, FAR_Z);
    g_cc80[9] = NEAR_Z;
    g_cc80[10] = FAR_Z;
}

/* ---- tests ---- */

static void test_4x3_is_the_retail_projection(void)
{
    float want_matrix[4][4], want[5];
    Plane planes[4];

    nlPerspective(FOV, 4.0f / 3.0f, NEAR_Z, FAR_Z);
    memcpy(want_matrix, projection, sizeof projection);
    memcpy(planes, g_nl_frustum_planes, sizeof planes);
    want[0] = g_nl_proj_scale_x, want[1] = g_nl_proj_scale_y, want[2] = g_nl_proj_max_scale, want[3] = g_cf68, want[4] = g_nl_proj_half_scale_y;
    memset(projection, 0, sizeof projection);
    memset(g_nl_frustum_planes, 0, sizeof planes);
    set_view(0);
    CHECK(memcmp(want_matrix, projection, sizeof projection) == 0);
    CHECK(memcmp(planes, g_nl_frustum_planes, sizeof planes) == 0);
    CHECK(want[0] == g_nl_proj_scale_x && want[1] == g_nl_proj_scale_y && want[2] == g_nl_proj_max_scale);
    CHECK(want[3] == g_cf68 && want[4] == g_nl_proj_half_scale_y);
}

static void test_16x9_projection(void)
{
    float narrow[4][4], tan_x, tan_y;
    int r, c;

    set_view(0);
    memcpy(narrow, projection, sizeof narrow);
    set_view(1);
    /* only the horizontal scale changes: the view is wider, not taller, nearer or farther */
    for (r = 0; r < 4; r++)
        for (c = 0; c < 4; c++)
            if (r || c)
                CHECK(projection[r][c] == narrow[r][c]);
    CHECK_NEAR(projection[0][0] / narrow[0][0], 0.75, 1e-6);
    /* no stretching: on a 16:9 display one unit is as wide as it is high */
    CHECK_NEAR(projection[0][0] * 16.0 / (projection[1][1] * 9.0), 1.0, 1e-6);
    /* the side planes follow the wider view, the top and bottom ones stay */
    tan_x = g_nl_frustum_planes[0].z / g_nl_frustum_planes[0].x;
    tan_y = g_nl_frustum_planes[2].z / g_nl_frustum_planes[2].y;
    CHECK_NEAR(tan_x / tan_y, 16.0 / 9.0, 2e-3);
    CHECK_NEAR(1.0 / projection[0][0], tan_x, 1e-3);
}

static float between(float low, float high)
{
    return low + (high - low) * (float)(rand() / (double)RAND_MAX);
}

/* A sphere that reaches into the view must be drawn; one that is well outside must not be. */
static void test_culling(int wide)
{
    int i, inside_count = 0, culled = 0, retail_pops = 0;
    float half_height = (float)tan(FOV / 2 * 2 * M_PI / TURN), half_width = half_height * (wide ? 16.0f / 9 : 4.0f / 3);

    set_view(wide);
    srand(2);
    for (i = 0; i < 200000; i++) {
        float depth = between(1.0f, 400.0f), inside, side, height, margin = g_cf68;
        Sphere s = {{0, 0}, 0, 0, 0, 0};
        int port, retail;

        s.radius = between(0.1f, 30.0f);
        s.x = between(-2.0f, 2.0f) * depth * half_width;
        s.y = between(-2.0f, 2.0f) * depth * half_height;
        s.z = -depth;
        /* signed distance to the nearest side plane; positive inside */
        side = (depth * half_width - fabsf(s.x)) / sqrtf(1 + half_width * half_width);
        height = (depth * half_height - fabsf(s.y)) / sqrtf(1 + half_height * half_height);
        inside = side < height ? side : height;
        port = nl_model_is_visible_near_far(&s);
        CHECK(port == nl_model_is_visible(&s));
        g_cf68 = g_6ac4 * g_nl_proj_scale_x; /* the margin nlPerspective() leaves */
        retail = nl_model_is_visible_near_far(&s);
        g_cf68 = margin;
        if (inside > -0.99f * s.radius) {
            CHECK(port == 1); /* no pop-in at any edge */
            retail_pops += !retail;
            inside_count++;
        } else if (inside < -2.0f * s.radius) {
            CHECK(port == 0);
            culled++;
        }
        if (!wide)
            CHECK(port == retail); /* 4:3 draws exactly the retail set */
    }
    CHECK(inside_count > 20000 && culled > 20000);
    /* the retail test takes its top and bottom margin from the horizontal scale: too small at 16:9 */
    CHECK(wide ? retail_pops > 0 : retail_pops == 0);
}

/* A sprite of the 640x480 layout: untouched at 4:3, narrowed around column 320 at 16:9, turned or not. */
static void test_layout_sprites(void)
{
    int wide, i, k;

    for (i = 0; i < 1000; i++) {
        Sprite s = {0};
        float narrow[4][2];

        s.x = between(-100, 740), s.y = between(-100, 580);
        s.width = between(1, 300), s.height = between(1, 300);
        s.angle = i & 1 ? (int)between(0, 65535) : 0;
        for (wide = 0; wide < 2; wide++) {
            Sprite copy = s;
            dc_port_wide = wide;
            dc_port_sprite_draw(&copy);
            CHECK(virtual_width == 640.0f && virtual_height == 480.0f); /* left as the game set it */
            if (!wide) {
                CHECK(memcmp(&drawn, &s, sizeof s) == 0);
                memcpy(narrow, corner, sizeof narrow);
            }
        }
        for (k = 0; k < 4; k++) {
            CHECK_NEAR(corner[k][0], dc_port_squeeze_x(narrow[k][0], 1), 2e-3);
            CHECK(corner[k][1] == narrow[k][1]);
        }
    }
}

/* A sprite pinned to a point of the world must land where the 3D view puts that point, at the right size. */
static void test_world_sprites(void)
{
    int wide, i;

    for (wide = 0; wide < 2; wide++) {
        set_view(wide);
        for (i = 0; i < 1000; i++) {
            Sprite s = {0};
            float clip[4], p[3];

            s.x = p[0] = between(-60, 60);
            s.y = p[1] = between(-40, 40);
            s.z = p[2] = between(-200, -20);
            s.width = s.height = 1.0f;
            nlCalcPoint44(p, clip);
            (i & 1 ? draw_project_point_sprite : draw_project_point_sprite_z01)(&s);
            CHECK_NEAR(corner[0][0], 320.0 + 320.0 * clip[0] / clip[3], 0.01);
            CHECK_NEAR(corner[0][1], 240.0 - 240.0 * clip[1] / clip[3], 0.01);
            CHECK_NEAR((corner[3][0] - corner[0][0]) / 320.0, projection[0][0] / clip[3], 1e-4);
            CHECK_NEAR((corner[3][1] - corner[0][1]) / 240.0, projection[1][1] / clip[3], 1e-4);
            if (!wide) {
                (i & 1 ? retail_project_point_sprite : retail_project_point_sprite_z01)(&s);
                CHECK(memcmp(&drawn, &retail_drawn, sizeof drawn) == 0); /* bit for bit the matching build's */
            }
        }
    }
}

int main(void)
{
    test_4x3_is_the_retail_projection();
    test_16x9_projection();
    test_culling(0);
    test_culling(1);
    test_layout_sprites();
    test_world_sprites();
    return check_report("dc_port_view");
}
