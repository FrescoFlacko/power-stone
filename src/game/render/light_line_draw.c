/* @unit 0c027d50-0c027f90 */
/* Draws the light lines the frame queued */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    int a, b, c, d;
} Col16;
typedef struct {
    Vec3 a, b;
} LightLine;
typedef struct {
    char p00[8];
    Vec3 center; /* 0x08 */
    float radius; /* 0x14 */
    char p18[0x28 - 0x18];
    Vec3 center2; /* 0x28 */
    float radius2; /* 0x34 */
    char p38[0x44 - 0x38];
    Col16 color; /* 0x44 */
    char p54[0x70 - 0x54];
    struct {
        Vec3 pos;
        char pad[0x20 - 12];
    } vtx[4]; /* 0x70 */
} LightModel;

extern LightLine g_363290[50];
extern Col16 g_363748[];
extern void nlObjPutUseViewMatrix(LightModel *m, float len);

#define V(o) (*(Vec3 *)(m + (o)))
#define C(o) (*(Col16 *)(m + (o)))
#define F(o) (*(float *)(m + (o)))

/* Draws the light lines queued this frame. Each one reuses a single line model: its end points,
   colour, centre and radius are written into it before it is drawn. While the game is paused the
   lines of the last frame are drawn again. */
void stage_draw_lights(void)
{
    int i;
    char *mesh, *vertices;
    LightLine *line;
    Vec3 start, end, mid;
    float len;

    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        if (*(int *)(mesh + 208))
            return;
    }
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        if (*(int *)(vertices + 176))
            return;
    }
    if (g_game_work.debug_pause || g_game_work.update_off || g_hud_draw_off)
        g_363740 = g_363744;
    nlSelectMatrixStack(1);
    nlUnitMatrix();
    mesh = (char *)&g_1437b8;
    vertices = (char *)&g_1437b8;
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        if (*(int *)(vertices + 8))
            return;
    }
    for (i = 0; i < g_363740; i++) {
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            g_363740 = i;
        }
        start = g_363290[i].a;
        *(int *)&start |= 1;
        (*(Vec3 *)(mesh + 112)) = start;
        start.x += 1.0f;
        start.y += 1.0f;
        start.z += 1.0f;
        *(int *)&start |= 1;
        (*(Vec3 *)(vertices + 144)) = start;
        end = g_363290[i].b;
        *(int *)&end |= 1;
        (*(Vec3 *)(vertices + 176)) = end;
        end.x += 1.0f;
        end.y += 1.0f;
        end.z += 1.0f;
        *(int *)&end |= 1;
        (*(Vec3 *)(vertices + 208)) = end;
        (*(Col16 *)(mesh + 68)) = g_363748[i];
        math_vec3_add(&mid, &start, &end);
        math_vec3_mul_xyz(&mid, 0.5f, 0.5f, 0.5f);
        (*(Vec3 *)(mesh + 8)) = mid;
        (*(Vec3 *)(vertices + 40)) = mid;
        math_vec3_sub(&mid, &start, &end);
        len = math_vec3_length(&mid);
        (*(float *)(vertices + 20)) = len * 2.0f;
        (*(float *)(vertices + 52)) = len * 2.0f;
        nlObjPutUseViewMatrix((LightModel *)mesh, len);
    }
    g_363744 = g_363740;
    g_363740 = 0;
}
