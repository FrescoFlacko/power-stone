/* @unit 0c027c74-0c027d50 @fill 00 */
/* Queue of the stage's light lines, emptied every frame */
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

/* Binds the texture of the stage light-line model */
void stage_bind_light_texture(void)
{
    nl_model_bind_textures(g_1437b8, g_321050);
}

/* Clears the stage light-line list */
void stage_clear_lights(void)
{
    memset(g_363290, 0, 1200);
    memset(g_363748, 0, 200);
    g_363740 = 0;
    g_363744 = 0;
}

int light_line_queue_push(Vec3 *start, Vec3 *end, float red, float green, float blue, float alpha)
{
    if (g_363740 < 50) {
        g_363290[g_363740].a = *start;
        g_363290[g_363740].b = *end;
        g_363748[g_363740].r = red;
        g_363748[g_363740].g = green;
        g_363748[g_363740].b = blue;
        g_363748[g_363740].a = alpha;
        g_363740++;
    } else {
        return -1;
    }
}
