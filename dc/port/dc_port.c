/*
 * dc/port/dc_port.c - the options of the Dreamcast gcc port: 16:9 widescreen and a frame meter.
 *
 *   L + R + D-pad Right   4:3 / 16:9
 *   L + R + D-pad Up      frame meter: off / FPS and frame time / detailed
 *
 * Controller 1 only. Every boot starts with both off, which draws exactly what the game draws without this
 * file. Built into the port with -DPS1_DC_PORT; the game calls it from `#ifdef PS1_DC_PORT` lines in src/game/,
 * which SHC never sees (the matching build does not define the macro):
 *
 *   sys_main_loop_step                  dc_port_frame() after the pad poll
 *   sys_main_loop                       dc_port_draw() last, before the frame is flipped: on every screen
 *   game_draw_frame                     dc_port_perspective() for the view's aspect and its cull scales
 *   draw_project_point_sprite, ui_sprite_queue_flush, testmode_draw_color_bars
 *                                       dc_port_sprite_draw() for 2D sprites and text, narrowed around the centre
 *   draw_project_point_sprite*, ui_project_*_to_screen
 *                                       projected points handed over in layout columns, so not narrowed twice
 *
 * The fades need no hook: their quads are wider than the 16:9 view. HUD pieces that are 3D models go through
 * the same projection and keep their proportions. dc_port_logic.c holds the rules, tested by `make check`.
 */
#include "dc_port_logic.h"

typedef struct {
    int connected, type;
    short on, old, press, release;
    unsigned char axis[4]; /* R, L, stick x, stick y */
} PadState;

typedef struct {
    int id, support;
    short on; /* the buttons and the D-pad, without the stick */
} Peripheral;

typedef struct {
    int kind;
    float x;
} Sprite;

typedef struct Object {
    char unused[0x18];
    struct Object *next;
} Object;

typedef struct {
    signed char active, visible;
    char unused[0x72D0 - 2];
} Fighter;

extern PadState g_pad_state[4];
extern int k_pad_port_ids[4]; /* the pads' port numbers */
extern Peripheral *pdGetPeripheral(int port);
extern Fighter g_players[2];
extern Object *g_obj_class_head[10];

extern int nlSysMetricsReadTimer(void);
extern int nlSysMetricsDiffTime(int start, int current);

extern void nlSelectMatrixStack(int stack);
extern void nlUnitMatrix(void);
extern void nlPerspective(int angle, float aspect, float near_z, float far_z);
extern float
    g_cf68; /* cull margin scale across the view; the sphere tests use it up and down too */
extern float g_nl_proj_max_scale; /* the larger of the two margin scales */

extern void nl_sprite_draw(Sprite *sprite);
extern void nl_set_virtual_screen(float width, float height);

extern void dbg_set_cell_size(int width, int height);
extern void dbg_print_string(signed char *text);
extern int g_dbg_cell_w, g_dbg_cell_h, g_dbg_cursor_x, g_dbg_cursor_y, g_dbg_line_start_x,
    g_dbg_text_color;
extern unsigned int
    *g_kamui_list_write_ptrs; /* the display lists' write addresses: [2] is the translucent one */

#define STICK_RANGE 15 /* pad_poll_all() replaces the D-pad by the stick beyond this */
#define TRIGGER_DOWN 10 /* game_pad_update()'s threshold */
#define POOL_SIZE 100
#define METER_X 24
#define METER_Y 136 /* below the fighters' names in a match */
#define METER_CHAR 8 /* at 16:9 too: a narrower glyph loses columns of the 8-column font */
#define METER_LINE_HEIGHT 16

int dc_port_wide; /* read by the hooks in src/ */
static DcPortOptions options;
static DcPortTiming timing;
static int frame_start, step_start, have_frame, in_step;

/* The timer that syTmr starts at boot counts 1.28 us ticks. (The game never sets nlSysMetricsScaleTime's scale.) */
static unsigned int microseconds(int start, int now)
{
    return (unsigned int)nlSysMetricsDiffTime(start, now) * 32u / 25u;
}

/* ---- the view ---- */

void dc_port_perspective(int angle, float aspect, float near_z, float far_z)
{
    nlPerspective(angle, dc_port_aspect(aspect, dc_port_wide), near_z, far_z);
    if (dc_port_wide)
        g_cf68 =
            g_nl_proj_max_scale; /* at 16:9 the scale across is too small a margin at the top and bottom */
}

/* x' = 320 + (x - 320) * 3/4 = (x + 320/3) * 3/4, for the finished corners of a turned sprite as well */
void dc_port_sprite_draw(Sprite *sprite)
{
    if (dc_port_wide) {
        sprite->x += DC_SCREEN_CENTRE_X * (DC_WIDE_RATIO - 1.0f);
        nl_set_virtual_screen(2.0f * DC_SCREEN_CENTRE_X * DC_WIDE_RATIO, 480.0f);
        nl_sprite_draw(sprite);
        nl_set_virtual_screen(2.0f * DC_SCREEN_CENTRE_X, 480.0f);
    } else {
        nl_sprite_draw(sprite);
    }
}

/* ---- once per game step, between the pad poll and the game's own reading of it ---- */

void dc_port_frame(void)
{
    PadState *pad = &g_pad_state[0];
    unsigned int digital = 0, hidden;
    int x = pad->axis[2] - 128, y = pad->axis[3] - 128;

    if (!in_step) { /* a frame that catches up runs two steps */
        step_start = nlSysMetricsReadTimer();
        in_step = 1;
    }
    if (pad->connected) {
        digital = (unsigned int)pdGetPeripheral(k_pad_port_ids[0])->on & DC_PAD_DIRECTIONS;
        digital |= (pad->axis[0] > TRIGGER_DOWN ? DC_PAD_R : 0) |
                   (pad->axis[1] > TRIGGER_DOWN ? DC_PAD_L : 0);
    }
    hidden = dc_port_options_update(&options, digital);
    if (hidden && x * x + y * y <= STICK_RANGE * STICK_RANGE) {
        pad->on &= ~hidden;
        pad->press &= ~hidden;
    }
    if (dc_port_wide != options.wide) {
        dc_port_wide = options.wide;
        /* sys_init_all's view: screens without game_draw_frame() keep it from boot on */
        nlSelectMatrixStack(3);
        nlUnitMatrix();
        dc_port_perspective(7464, 1.3333333f, 0.29999998f, 12000.0f);
        nlSelectMatrixStack(1);
    }
}

/* ---- the meter ---- */

static int list_length(int list)
{
    const Object *object = g_obj_class_head[list];
    int n = 0;

    while (object && n < POOL_SIZE) {
        object = object->next;
        n++;
    }
    return n;
}

static void count_objects(DcPortCounts *counts)
{
    int i;

    counts->fighters = 0;
    for (i = 0; i < 2; i++)
        if (g_players[i].active && g_players[i].visible)
            counts->fighters++;
    counts->objects = list_length(1) + list_length(2) + list_length(3) + list_length(4);
    counts->effects = list_length(5) + list_length(6);
}

/* A half transparent black box: one untextured PVR sprite, sent the way dbg_print_string() sends its glyphs. */
static void draw_box(float left, float top, float right, float bottom)
{
    unsigned int address = g_kamui_list_write_ptrs[2];
    volatile unsigned int *packet = (volatile unsigned int *)((address & 0x03ffffff) | 0xe0000000);
    volatile float *vertex = (volatile float *)packet;
    float z = 900.0f; /* 1/z: just behind the text's 1000 */

    *(volatile unsigned int *)0xff000038 = address >> 24;
    *(volatile unsigned int *)0xff00003c = address >> 24;
    packet[0] = 0xa2000000; /* sprite, translucent list, flat colour */
    packet[1] = 0x80000000; /* depth test: greater */
    packet[2] = 0x949004c0; /* source alpha over the frame, no fog */
    packet[3] = 0;
    packet[4] = 0x90000000;
    packet[5] = packet[6] = packet[7] = 0;
    _builtin_prefetch((void *)packet);
    packet += 8;
    vertex += 8;
    packet[0] = 0xffffffff;
    vertex[1] = left;
    vertex[2] = top;
    vertex[3] = z;
    vertex[4] = right;
    vertex[5] = top;
    vertex[6] = z;
    vertex[7] = right;
    _builtin_prefetch((void *)packet);
    packet += 8;
    vertex += 8;
    vertex[0] = bottom;
    vertex[1] = z;
    vertex[2] = left;
    vertex[3] = bottom;
    packet[4] = packet[5] = packet[6] = packet[7] = 0;
    _builtin_prefetch((void *)packet);
    packet += 8;
    g_kamui_list_write_ptrs[2] = (address & 0xfc000000) | ((unsigned int)packet & 0x03ffffff);
}

static void draw_meter(void)
{
    char lines[2][DC_METER_LINE];
    DcPortCounts counts;
    int rows, i, columns = 0, length;
    int cell_w = g_dbg_cell_w, cell_h = g_dbg_cell_h, color = g_dbg_text_color;
    int cursor_x = g_dbg_cursor_x, cursor_y = g_dbg_cursor_y, line_start = g_dbg_line_start_x;

    count_objects(&counts);
    rows = dc_port_meter_text(lines, options.meter, dc_port_wide, &timing, &counts);
    for (i = 0; i < rows; i++) {
        for (length = 0; lines[i][length]; length++)
            ;
        if (length > columns)
            columns = length;
    }
    draw_box((float)(METER_X - 6), (float)(METER_Y - 4),
             (float)(METER_X + columns * METER_CHAR + 6),
             (float)(METER_Y + rows * METER_LINE_HEIGHT + 4));
    dbg_set_cell_size(METER_CHAR, METER_LINE_HEIGHT);
    g_dbg_text_color = -1;
    for (i = 0; i < rows; i++) {
        g_dbg_cursor_x = METER_X;
        g_dbg_cursor_y = METER_Y + i * METER_LINE_HEIGHT;
        dbg_print_string((signed char *)lines[i]);
    }
    dbg_set_cell_size(cell_w, cell_h);
    g_dbg_text_color = color;
    g_dbg_cursor_x = cursor_x;
    g_dbg_cursor_y = cursor_y;
    g_dbg_line_start_x = line_start;
}

/* ---- once per frame, after everything the game draws ---- */

void dc_port_draw(void)
{
    int now = nlSysMetricsReadTimer();

    if (have_frame)
        dc_port_timing_add(&timing, microseconds(frame_start, now), microseconds(step_start, now));
    frame_start = now;
    have_frame = 1;
    in_step = 0;
    if (options.meter != DC_METER_OFF)
        draw_meter();
}
