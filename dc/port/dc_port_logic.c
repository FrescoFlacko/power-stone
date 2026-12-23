/*
 * dc/port/dc_port_logic.c - see dc_port_logic.h. C89, no library calls, no globals: built by sh-elf-gcc into
 * the Dreamcast image and by the host compiler for `make check`.
 */
#include "dc_port_logic.h"

unsigned int dc_port_options_update(DcPortOptions *options, unsigned int digital)
{
    unsigned int tapped = digital & ~(unsigned int)options->previous & DC_PAD_DIRECTIONS;

    options->previous = (unsigned short)digital;
    options->hidden &= (unsigned short)digital;
    if ((digital & DC_PAD_TRIGGERS) == DC_PAD_TRIGGERS && tapped == (digital & DC_PAD_DIRECTIONS)) {
        if (tapped == DC_PAD_RIGHT) {
            options->wide ^= 1;
            options->hidden |= DC_PAD_RIGHT;
        } else if (tapped == DC_PAD_UP) {
            options->meter = (unsigned char)((options->meter + 1) % DC_METER_MODES);
            options->hidden |= DC_PAD_UP;
        }
    }
    return options->hidden;
}

float dc_port_aspect(float aspect, int wide)
{
    return wide ? aspect * DC_WIDE_RATIO : aspect;
}

float dc_port_squeeze_x(float x, int wide)
{
    return wide ? DC_SCREEN_CENTRE_X + (x - DC_SCREEN_CENTRE_X) * DC_WIDE_SQUEEZE : x;
}

float dc_port_unsqueeze_x(float x, int wide)
{
    return wide ? DC_SCREEN_CENTRE_X + (x - DC_SCREEN_CENTRE_X) * DC_WIDE_RATIO : x;
}

float dc_port_unsqueeze_width(float width, int wide)
{
    return wide ? width * DC_WIDE_RATIO : width;
}

void dc_port_timing_add(DcPortTiming *timing, unsigned int frame_us, unsigned int cpu_us)
{
    if (frame_us > DC_METER_FRAME_MAX)
        frame_us = DC_METER_FRAME_MAX;
    if (cpu_us > DC_METER_FRAME_MAX)
        cpu_us = DC_METER_FRAME_MAX;
    timing->frame_sum += frame_us;
    timing->cpu_sum += cpu_us;
    if (++timing->count == DC_METER_FRAMES) {
        timing->frame_us = (timing->frame_sum + DC_METER_FRAMES / 2) / DC_METER_FRAMES;
        timing->cpu_us = (timing->cpu_sum + DC_METER_FRAMES / 2) / DC_METER_FRAMES;
        timing->frame_sum = timing->cpu_sum = 0;
        timing->count = 0;
    }
}

unsigned int dc_port_timing_fps_tenths(const DcPortTiming *timing)
{
    return timing->frame_us ? (10000000u + timing->frame_us / 2) / timing->frame_us : 0;
}

/* ---- text ---- */

static char *put_text(char *out, const char *text)
{
    while (*text)
        *out++ = *text++;
    *out = 0;
    return out;
}

static char *put_number(char *out, unsigned int value, int width)
{
    char digits[10];
    int n = 0;

    do {
        digits[n++] = (char)('0' + value % 10u);
        value /= 10u;
    } while (value);
    while (width-- > n)
        *out++ = ' ';
    while (n)
        *out++ = digits[--n];
    *out = 0;
    return out;
}

/* tenths = 167 -> " 16.7" */
static char *put_tenths(char *out, unsigned int tenths)
{
    out = put_number(out, tenths / 10u, 3);
    *out++ = '.';
    return put_number(out, tenths % 10u, 1);
}

int dc_port_meter_text(char lines[2][DC_METER_LINE], int mode, int wide, const DcPortTiming *timing,
                       const DcPortCounts *counts)
{
    char *out = lines[0];

    lines[0][0] = lines[1][0] = 0;
    if (mode == DC_METER_OFF)
        return 0;
    out = put_text(put_tenths(out, dc_port_timing_fps_tenths(timing)), " FPS ");
    out = put_text(put_tenths(out, (timing->frame_us + 50u) / 100u), " MS");
    if (mode == DC_METER_FPS)
        return 1;
    out = put_text(out, "  CPU ");
    put_text(put_tenths(out, (timing->cpu_us + 50u) / 100u), " MS");
    out = put_number(put_text(lines[1], "FIGHTERS "), (unsigned int)counts->fighters, 1);
    out = put_number(put_text(out, "  OBJECTS "), (unsigned int)counts->objects, 1);
    out = put_number(put_text(out, "  FX "), (unsigned int)counts->effects, 1);
    put_text(out, wide ? "  16:9" : "  4:3");
    return 2;
}
