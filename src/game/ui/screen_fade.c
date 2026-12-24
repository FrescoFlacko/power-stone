/* @unit 0c03148c-0c0318e0 -extra=a=400 */
/* Full-screen fade: started by ui_fade_start and drawn over everything else */

#include "game/globals.h"

typedef struct {
    char p00[12];
    signed char mode; /* 0x0C */
    signed char dir; /* 0x0D */
    signed char duration; /* 0x0E */
    signed char counter; /* 0x0F */
    unsigned int colour; /* 0x10 */
} FadeStateView;

typedef struct {
    char p00[0x14];
    float f14;
    char p18[0x34 - 0x18];
    float f34;
    char p38[0x44 - 0x38];
    float col[4];
    char p54[0x70 - 0x54];
    struct {
        Vec3 v;
        char p0c[0x20 - 0x0C];
    } verts[4];
} FadeObj;

extern FadeStateView g_screen_fade_rgb;

extern void nl_model_bind_textures(void *obj, void *data);
extern void nlSelectMatrixStack(int mode);
extern void nlUnitMatrix(void);
extern void nlSetLightColor(float r, float g, float b);
extern void nlObjPut(void *obj);
extern void nlObjPutTrnsl(void *obj, float alpha);

typedef struct {
    int w[4];
} Word4;

void ui_fade_init(void)
{
    nl_model_bind_textures(g_ui_fade_obj, g_ui_fade_obj_data);
}

/* Starts a full-screen fade of `duration` frames: mode 0 flat, 1 bands; dir 0 (FADE_IN) clears
 * the colour away, 1 (FADE_OUT) fills the screen with it */
void ui_fade_start(unsigned int colour, signed char mode, signed char dir, signed char duration)
{
    g_screen_fade_rgb.colour = colour;
    g_screen_fade_rgb.mode = mode;
    g_screen_fade_rgb.dir = dir;
    g_screen_fade_rgb.duration = duration;
    g_screen_fade_rgb.counter = duration;
    if (g_render_frame_skip_on != 0 && dir != 0)
        g_screen_fade_rgb.counter--;
    if (mode != 0)
        g_screen_fade_rgb.counter++;
    if (g_screen_fade_rgb.duration == 0)
        g_screen_fade_rgb.duration = 1;
}

void ui_fade_reset(void)
{
    g_screen_fade_rgb.counter = 0;
}

/* Draws the current fade and counts it down. Mode 0 is one transparent rectangle over the whole
   screen at three quarters of the colour's brightness, and mode 1 is 24 horizontal bands that grow
   or shrink like a blind. Mode 2 only counts. A fade to a colour holds its last frame until
   ui_fade_reset or a new fade. The count stops while the game is paused. */
void ui_fade_draw(void)
{
    float alpha, y;

    nlSelectMatrixStack(1);
    nlUnitMatrix();
    if (g_screen_fade_rgb.counter != 0) {
        switch (g_screen_fade_rgb.mode) {
        case 0:
            if (g_screen_fade_rgb.dir == 0)
                alpha = (float)g_screen_fade_rgb.counter / (float)g_screen_fade_rgb.duration;
            else
                alpha =
                    -((float)(g_screen_fade_rgb.counter - 1) / (float)g_screen_fade_rgb.duration) +
                    1.0f;
            g_ui_fade_verts[0].x = g_ui_fade_verts[1].x = -320.0f;
            g_ui_fade_verts[2].x = g_ui_fade_verts[3].x = 320.0f;
            g_ui_fade_verts[0].y = g_ui_fade_verts[2].y = -240.0f;
            g_ui_fade_verts[1].y = g_ui_fade_verts[3].y = 240.0f;
            g_ui_fade_verts[0].z = g_ui_fade_verts[1].z = g_ui_fade_verts[2].z =
                g_ui_fade_verts[3].z = -1.0f;
            *(int *)&g_ui_fade_verts[0].x |= 1;
            *(int *)&g_ui_fade_verts[1].x |= 1;
            *(int *)&g_ui_fade_verts[2].x |= 1;
            *(int *)&g_ui_fade_verts[3].x |= 1;
            *(Vec3 *)(g_ui_fade_obj + 112) = g_ui_fade_verts[0];
            *(Vec3 *)(g_ui_fade_obj + 144) = g_ui_fade_verts[1];
            *(Vec3 *)(g_ui_fade_obj + 176) = g_ui_fade_verts[2];
            *(Vec3 *)(g_ui_fade_obj + 208) = g_ui_fade_verts[3];
            g_ui_fade_colour[1] =
                (float)((g_screen_fade_rgb.colour & 0x00FF0000) >> 16) / 255.0f * 0.75f;
            g_ui_fade_colour[2] =
                (float)((g_screen_fade_rgb.colour & 0x0000FF00) >> 8) / 255.0f * 0.75f;
            g_ui_fade_colour[3] = (float)(g_screen_fade_rgb.colour & 0xFF) / 255.0f * 0.75f;
            g_ui_fade_colour[0] = 1.0f;
            *(Word4 *)(g_ui_fade_obj + 68) = *(Word4 *)g_ui_fade_colour;
            *(float *)(g_ui_fade_obj + 20) = 640.0f;
            *(float *)(g_ui_fade_obj + 52) = 640.0f;
            nlSetLightColor(1.0f, 1.0f, 1.0f);
            nlObjPutTrnsl(g_ui_fade_obj, alpha);
            break;
        case 1:
            if (g_screen_fade_rgb.dir == 0)
                alpha = (float)g_screen_fade_rgb.counter / (float)g_screen_fade_rgb.duration;
            else
                alpha =
                    -((float)(g_screen_fade_rgb.counter - 1) / (float)g_screen_fade_rgb.duration) +
                    1.0f;
            g_ui_fade_verts[0].x = g_ui_fade_verts[1].x = -320.0f;
            g_ui_fade_verts[2].x = g_ui_fade_verts[3].x = 320.0f;
            g_ui_fade_verts[0].z = g_ui_fade_verts[1].z = g_ui_fade_verts[2].z =
                g_ui_fade_verts[3].z = -100.0f;
            *(int *)&g_ui_fade_verts[0].x |= 1;
            *(int *)&g_ui_fade_verts[1].x |= 1;
            *(int *)&g_ui_fade_verts[2].x |= 1;
            *(int *)&g_ui_fade_verts[3].x |= 1;
            g_ui_fade_colour[1] = (float)((g_screen_fade_rgb.colour & 0x00FF0000) >> 16) / 255.0f;
            g_ui_fade_colour[2] = (float)((g_screen_fade_rgb.colour & 0x0000FF00) >> 8) / 255.0f;
            g_ui_fade_colour[3] = (float)(g_screen_fade_rgb.colour & 0xFF) / 255.0f;
            *(Word4 *)(g_ui_fade_obj + 68) = *(Word4 *)g_ui_fade_colour;
            *(float *)(g_ui_fade_obj + 20) = 640.0f;
            *(float *)(g_ui_fade_obj + 52) = 640.0f;
            nlSetLightColor(1.0f, 1.0f, 1.0f);
            alpha *= 3.125f;
            for (y = -37.5f; y < 37.5f; y += 3.125f) {
                g_ui_fade_verts[0].y = g_ui_fade_verts[2].y = y;
                g_ui_fade_verts[1].y = g_ui_fade_verts[3].y = alpha + y;
                *(Vec3 *)(g_ui_fade_obj + 112) = g_ui_fade_verts[0];
                *(Vec3 *)(g_ui_fade_obj + 144) = g_ui_fade_verts[1];
                *(Vec3 *)(g_ui_fade_obj + 176) = g_ui_fade_verts[2];
                *(Vec3 *)(g_ui_fade_obj + 208) = g_ui_fade_verts[3];
                nlObjPut(g_ui_fade_obj);
            }
            break;
        case 2:
            if (!g_screen_fade_rgb.dir)
                alpha = (float)g_screen_fade_rgb.counter / (float)g_screen_fade_rgb.duration;
            else
                alpha =
                    -((float)(g_screen_fade_rgb.counter - 1) / (float)g_screen_fade_rgb.duration) +
                    1.0f;
            break;
        }
        if (!g_game_work.debug_pause && !g_game_work.update_off && !g_hud_draw_off)
            g_screen_fade_rgb.counter--;
        if (g_screen_fade_rgb.counter == 0 && g_screen_fade_rgb.dir != 0)
            g_screen_fade_rgb.counter = 1;
    }
}
