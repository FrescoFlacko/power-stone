/* @unit 0c027c74-0c027d50 @fill 00 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    Vec3 a;
    Vec3 b;
} FadeEnt;
typedef struct {
    float r, g, b, a;
} Col4;
extern FadeEnt g_363290[50];
extern Col4 g_363748[50];

void stage_bind_light_texture(void)
{
    nl_model_bind_textures(g_1437b8, g_321050);
}

void stage_clear_lights(void)
{
    memset(g_363290, 0, 1200);
    memset(g_363748, 0, 200);
    g_363740 = 0;
    g_363744 = 0;
}

int light_line_queue_push(Vec3 *a, Vec3 *b, float r, float g, float bl, float al)
{
    if (g_363740 < 50) {
        g_363290[g_363740].a = *a;
        g_363290[g_363740].b = *b;
        g_363748[g_363740].r = r;
        g_363748[g_363740].g = g;
        g_363748[g_363740].b = bl;
        g_363748[g_363740].a = al;
        g_363740++;
    } else {
        return -1;
    }
}
