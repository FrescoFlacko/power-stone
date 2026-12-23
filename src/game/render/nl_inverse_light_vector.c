/* @unit 0c0dd0d0-0c0dd1b0 @fill 00 -align16 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    float x, y, z, w;
} Vec4;
typedef union {
    Vec4 light[2];
    float value[12];
} RenderSharedScratch;
extern Vec4 nl_light_vector;
extern Vec4 nl_light_target;
extern Vec4 nl_light_direction;
extern RenderSharedScratch g_cc80;

#define TRANSFORM_VEC(input, output) \
    nlCalcVector((Vec3 *)((const float *)(input)), (Vec3 *)((float *)(output)))

void nlInvLightVector(void)
{
    Vec4 *m;
    nlTransposeMatrix();
    m = g_cc80.light;
    TRANSFORM_VEC(&nl_light_vector, &m[1]);
    TRANSFORM_VEC(&nl_light_target, m);
    math_vec3_resize((float *)m, (const float *)m, 436.5f);
    nlTransposeMatrix();
}

void nlInvLightVectorUseViewMatrix(void)
{
    Vec4 *m;
    nlSelectMatrixStack(2);
    nlTransposeMatrix();
    TRANSFORM_VEC(&nl_light_direction, (m = g_cc80.light));
    nlTransposeMatrix();
    nlSelectMatrixStack(1);
    nlTransposeMatrix();
    TRANSFORM_VEC(&nl_light_vector, &m[1]);
    m->x += nl_light_vector.x;
    m->y += nl_light_vector.y;
    m->z += nl_light_vector.z;
    TRANSFORM_VEC(m, m);
    math_vec3_resize((float *)m, (const float *)m, 436.5f);
    nlTransposeMatrix();
}
