/*
 * dc/port/dc_port_logic.h - the decisions behind the Dreamcast port's options, with no game or hardware access.
 *
 * Plain C89 on plain values: dc/port/dc_port.c connects it to the game, tools/tests/host/test_dc_port_logic.c runs
 * the same file on the host (`make check`).
 */
#ifndef DC_PORT_LOGIC_H
#define DC_PORT_LOGIC_H

/* ---- pad bits: the D-pad's as the pad reports them; dc_port.c adds the triggers, which are analog only ---- */
#define DC_PAD_UP 0x0010
#define DC_PAD_DOWN 0x0020
#define DC_PAD_LEFT 0x0040
#define DC_PAD_RIGHT 0x0080
#define DC_PAD_R 0x0100
#define DC_PAD_L 0x0200
#define DC_PAD_TRIGGERS (DC_PAD_L | DC_PAD_R)
#define DC_PAD_DIRECTIONS (DC_PAD_UP | DC_PAD_DOWN | DC_PAD_LEFT | DC_PAD_RIGHT)

/* ---- options (all zero at boot: 4:3, meter off) ---- */
enum {
    DC_METER_OFF,
    DC_METER_FPS,
    DC_METER_DETAIL,
    DC_METER_MODES
};

typedef struct {
    unsigned short previous; /* D-pad and buttons of the last frame, before anything is hidden */
    unsigned short hidden; /* D-pad bits of a combo that is still held down */
    unsigned char wide; /* 0 = 4:3, 1 = 16:9 */
    unsigned char meter; /* DC_METER_* */
} DcPortOptions;

/*
 * One frame of controller 1. `digital` holds the buttons and the D-pad without the analog stick. With both
 * triggers held, a tap of Right switches the aspect and a tap of Up steps the meter; a direction that was
 * already down when the triggers were pulled, or a diagonal, does nothing. Returns the D-pad bits to hide
 * from the game: the tapped direction, until it is let go.
 */
unsigned int dc_port_options_update(DcPortOptions *options, unsigned int digital);

/* ---- 16:9 on a 640x480 frame ----
   The frame keeps its 640 columns; a 16:9 display shows each of them 4/3 as wide. So the 3D view takes a 16:9
   aspect, and anything placed in 640x480 screen coordinates is narrowed to 3/4 around the centre column. */
#define DC_WIDE_RATIO (4.0f / 3.0f) /* (16/9) / (4/3) */
#define DC_WIDE_SQUEEZE 0.75f
#define DC_SCREEN_CENTRE_X 320.0f

float dc_port_aspect(float aspect,
                     int wide); /* projection aspect for a view authored at `aspect` */
float dc_port_squeeze_x(float x, int wide); /* 640x480 layout column -> frame column */
float dc_port_unsqueeze_x(float x, int wide); /* frame column -> layout column (its inverse) */
float dc_port_unsqueeze_width(float width, int wide);

/* ---- frame meter ---- */
#define DC_METER_FRAMES 16 /* frames averaged for one reading, and frames a reading stays up */
#define DC_METER_FRAME_MAX 999999u /* longest frame counted, in us (a disc load) */

typedef struct {
    unsigned int frame_sum, cpu_sum; /* us, of the readings being collected */
    int count;
    unsigned int frame_us, cpu_us; /* the averages shown */
} DcPortTiming;

typedef struct {
    int fighters, objects, effects;
} DcPortCounts;

void dc_port_timing_add(DcPortTiming *timing, unsigned int frame_us, unsigned int cpu_us);
unsigned int
dc_port_timing_fps_tenths(const DcPortTiming *timing); /* 599 = 59.9 FPS; 0 before a reading */

#define DC_METER_LINE 48 /* room a meter line needs, terminator included */
/* The meter's text; returns how many of the two lines are used (0 with the meter off). */
int dc_port_meter_text(char lines[2][DC_METER_LINE], int mode, int wide, const DcPortTiming *timing,
                       const DcPortCounts *counts);

#endif /* DC_PORT_LOGIC_H */
