/* @unit 0c027d50-0c027f90 */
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

void stage_draw_lights(void)
{
    int i;
    char *m, *n;
    LightLine *line;
    Vec3 a, b, mid;
    float len;

    if (0U) {
        if (*(int *)(m + 208))
            return;
    }
    if (0U) {
        if (*(int *)(n + 176))
            return;
    }
    if (g_game_work.f12b || g_game_work.f12e || g_hud_draw_off)
        g_363740 = g_363744;
    nlSelectMatrixStack(1);
    nlUnitMatrix();
    m = (char *)&g_1437b8;
    n = (char *)&g_1437b8;
    if (0U) {
        if (*(int *)(n + 8))
            return;
    }
    for (i = 0; i < g_363740; i++) {
        if (0U) {
            g_363740 = i;
        }
        a = g_363290[i].a;
        *(int *)&a |= 1;
        (*(Vec3 *)(m + 112)) = a;
        a.x += 1.0f;
        a.y += 1.0f;
        a.z += 1.0f;
        *(int *)&a |= 1;
        (*(Vec3 *)(n + 144)) = a;
        b = g_363290[i].b;
        *(int *)&b |= 1;
        (*(Vec3 *)(n + 176)) = b;
        b.x += 1.0f;
        b.y += 1.0f;
        b.z += 1.0f;
        *(int *)&b |= 1;
        (*(Vec3 *)(n + 208)) = b;
        (*(Col16 *)(m + 68)) = g_363748[i];
        math_vec3_add(&mid, &a, &b);
        math_vec3_mul_xyz(&mid, 0.5f, 0.5f, 0.5f);
        (*(Vec3 *)(m + 8)) = mid;
        (*(Vec3 *)(n + 40)) = mid;
        math_vec3_sub(&mid, &a, &b);
        len = math_vec3_length(&mid);
        (*(float *)(n + 20)) = len * 2.0f;
        (*(float *)(n + 52)) = len * 2.0f;
        nlObjPutUseViewMatrix((LightModel *)m, len);
    }
    g_363744 = g_363740;
    g_363740 = 0;
}
