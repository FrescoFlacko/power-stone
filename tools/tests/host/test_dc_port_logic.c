/*
 * dc/port/dc_port_logic.c on the host: the L+R+D-pad combos, the 16:9 arithmetic, the frame meter.
 * Built and run by `make check` (tools/check.py), -std=c17 -Wall -Wextra -Werror.
 */
#include <string.h>
#include "check.h"
#include "dc_port_logic.h"

#define TRIGGERS DC_PAD_TRIGGERS
#define BUTTON_A 0x0004

static void test_combos(void)
{
    DcPortOptions o = {0};
    int i;

    /* boot state: faithful 4:3, no meter, nothing hidden */
    CHECK(dc_port_options_update(&o, 0) == 0);
    CHECK(o.wide == 0 && o.meter == DC_METER_OFF);

    /* the D-pad or the triggers on their own belong to the game */
    CHECK(dc_port_options_update(&o, DC_PAD_RIGHT) == 0);
    dc_port_options_update(&o, 0);
    CHECK(dc_port_options_update(&o, DC_PAD_L | DC_PAD_RIGHT) == 0);
    dc_port_options_update(&o, 0);
    CHECK(dc_port_options_update(&o, DC_PAD_R | DC_PAD_UP) == 0);
    dc_port_options_update(&o, 0);
    CHECK(dc_port_options_update(&o, TRIGGERS) == 0);
    CHECK(o.wide == 0 && o.meter == DC_METER_OFF);

    /* one switch per tap, however long it is held; hidden from the game all that time */
    for (i = 0; i < 100; i++) {
        CHECK(dc_port_options_update(&o, TRIGGERS | DC_PAD_RIGHT) == DC_PAD_RIGHT);
        CHECK(o.wide == 1);
    }
    /* still hidden when the triggers go first, back to the game once the direction is let go */
    CHECK(dc_port_options_update(&o, DC_PAD_RIGHT) == DC_PAD_RIGHT);
    CHECK(dc_port_options_update(&o, 0) == 0);
    CHECK(dc_port_options_update(&o, DC_PAD_RIGHT) == 0);
    CHECK(o.wide == 1);

    /* a direction held before the triggers were pulled is a player running, not a combo */
    CHECK(dc_port_options_update(&o, TRIGGERS | DC_PAD_RIGHT) == 0);
    CHECK(o.wide == 1);
    dc_port_options_update(&o, TRIGGERS);
    CHECK(dc_port_options_update(&o, TRIGGERS | DC_PAD_RIGHT) == DC_PAD_RIGHT);
    CHECK(o.wide == 0);

    /* diagonals, Left and Down do nothing */
    dc_port_options_update(&o, TRIGGERS);
    CHECK(dc_port_options_update(&o, TRIGGERS | DC_PAD_RIGHT | DC_PAD_UP) == 0);
    dc_port_options_update(&o, TRIGGERS);
    CHECK(dc_port_options_update(&o, TRIGGERS | DC_PAD_LEFT) == 0);
    dc_port_options_update(&o, TRIGGERS);
    CHECK(dc_port_options_update(&o, TRIGGERS | DC_PAD_DOWN) == 0);
    CHECK(o.wide == 0 && o.meter == DC_METER_OFF);

    /* Up: off -> FPS -> detailed -> off, leaving the aspect alone; another button does not get in the way */
    dc_port_options_update(&o, TRIGGERS);
    CHECK(dc_port_options_update(&o, TRIGGERS | BUTTON_A | DC_PAD_UP) == DC_PAD_UP);
    CHECK(o.meter == DC_METER_FPS);
    dc_port_options_update(&o, TRIGGERS);
    dc_port_options_update(&o, TRIGGERS | DC_PAD_UP);
    CHECK(o.meter == DC_METER_DETAIL);
    dc_port_options_update(&o, TRIGGERS);
    dc_port_options_update(&o, TRIGGERS | DC_PAD_UP);
    CHECK(o.meter == DC_METER_OFF && o.wide == 0);
}

static void test_widescreen(void)
{
    float x;

    /* 4:3 is the identity, bit for bit: the port draws what the game draws */
    for (x = -700.0f; x <= 1340.0f; x += 0.37f) {
        CHECK(dc_port_squeeze_x(x, 0) == x);
        CHECK(dc_port_unsqueeze_x(x, 0) == x);
        CHECK(dc_port_unsqueeze_width(x, 0) == x);
    }
    CHECK(dc_port_aspect(4.0f / 3.0f, 0) == 4.0f / 3.0f);

    CHECK_NEAR(dc_port_aspect(4.0f / 3.0f, 1), 16.0 / 9.0, 1e-6);
    CHECK(dc_port_squeeze_x(320.0f, 1) == 320.0f);
    CHECK(dc_port_squeeze_x(0.0f, 1) == 80.0f);
    CHECK(dc_port_squeeze_x(640.0f, 1) == 560.0f);
    for (x = -700.0f; x <= 1340.0f; x += 0.37f)
        CHECK_NEAR(dc_port_unsqueeze_x(dc_port_squeeze_x(x, 1), 1), x, 2e-4);

    /* proportions: a 32x32 sprite covers 24 columns, which a 16:9 display shows 4/3 as wide: square again */
    CHECK_NEAR((dc_port_squeeze_x(132.0f, 1) - dc_port_squeeze_x(100.0f, 1)) * DC_WIDE_RATIO, 32.0, 1e-4);
    CHECK_NEAR(dc_port_unsqueeze_width(24.0f, 1), 32.0, 1e-5);
}

static void test_timing(void)
{
    DcPortTiming t = {0};
    int i;

    CHECK(dc_port_timing_fps_tenths(&t) == 0); /* no reading yet: no division by zero */
    for (i = 0; i < DC_METER_FRAMES - 1; i++)
        dc_port_timing_add(&t, 16683, 9000);
    CHECK(t.frame_us == 0);
    dc_port_timing_add(&t, 16683, 9000);
    CHECK(t.frame_us == 16683 && t.cpu_us == 9000);
    CHECK(dc_port_timing_fps_tenths(&t) == 599);

    /* the shown value moves only when the next 16 frames are in, and is their average */
    for (i = 0; i < DC_METER_FRAMES; i++) {
        CHECK(t.frame_us == 16683);
        dc_port_timing_add(&t, i & 1 ? 33366 : 16683, 1000);
    }
    CHECK(t.frame_us == 25025 && t.cpu_us == 1000);
    CHECK(dc_port_timing_fps_tenths(&t) == 400);

    /* a disc load is capped, so sixteen of them cannot overflow the sum */
    for (i = 0; i < DC_METER_FRAMES; i++)
        dc_port_timing_add(&t, 0xffffffffu, 0xffffffffu);
    CHECK(t.frame_us == DC_METER_FRAME_MAX && t.cpu_us == DC_METER_FRAME_MAX);
    CHECK(dc_port_timing_fps_tenths(&t) == 10);
}

static void test_meter_text(void)
{
    char lines[2][DC_METER_LINE];
    DcPortTiming t = {0};
    DcPortCounts c = {2, 13, 27}, most = {2, 400, 200};

    t.frame_us = 16683;
    t.cpu_us = 8449;
    CHECK(dc_port_meter_text(lines, DC_METER_OFF, 1, &t, &c) == 0);
    CHECK(lines[0][0] == 0 && lines[1][0] == 0);
    CHECK(dc_port_meter_text(lines, DC_METER_FPS, 0, &t, &c) == 1);
    CHECK(strcmp(lines[0], " 59.9 FPS  16.7 MS") == 0);
    CHECK(dc_port_meter_text(lines, DC_METER_DETAIL, 0, &t, &c) == 2);
    CHECK(strcmp(lines[0], " 59.9 FPS  16.7 MS  CPU   8.4 MS") == 0);
    CHECK(strcmp(lines[1], "FIGHTERS 2  OBJECTS 13  FX 27  4:3") == 0);
    dc_port_meter_text(lines, DC_METER_DETAIL, 1, &t, &c);
    CHECK(strcmp(lines[1], "FIGHTERS 2  OBJECTS 13  FX 27  16:9") == 0);

    /* the longest lines fit their buffers */
    t.frame_us = t.cpu_us = DC_METER_FRAME_MAX;
    dc_port_meter_text(lines, DC_METER_DETAIL, 1, &t, &most);
    CHECK(strlen(lines[0]) < DC_METER_LINE && strlen(lines[1]) < DC_METER_LINE);
    t.frame_us = 1;
    dc_port_meter_text(lines, DC_METER_DETAIL, 1, &t, &most);
    CHECK(strlen(lines[0]) < DC_METER_LINE);
}

int main(void)
{
    test_combos();
    test_widescreen();
    test_timing();
    test_meter_text();
    return check_report("dc_port_logic");
}
