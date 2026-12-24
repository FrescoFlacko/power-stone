/* @unit 0c0dd0d0-0c0dd1b0 @fill 00 -align16 */
/* Brings the light vector into the space of the model */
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
    Vec4 *light;
    nlTransposeMatrix();
    light = g_cc80.light;
    TRANSFORM_VEC(&nl_light_vector, &light[1]);
    TRANSFORM_VEC(&nl_light_target, light);
    math_vec3_resize((float *)light, (const float *)light, 436.5f);
    nlTransposeMatrix();
}

void nlInvLightVectorUseViewMatrix(void)
{
    Vec4 *light;
    nlSelectMatrixStack(2);
    nlTransposeMatrix();
    TRANSFORM_VEC(&nl_light_direction, (light = g_cc80.light));
    nlTransposeMatrix();
    nlSelectMatrixStack(1);
    nlTransposeMatrix();
    TRANSFORM_VEC(&nl_light_vector, &light[1]);
    light->x += nl_light_vector.x;
    light->y += nl_light_vector.y;
    light->z += nl_light_vector.z;
    TRANSFORM_VEC(light, light);
    math_vec3_resize((float *)light, (const float *)light, 436.5f);
    nlTransposeMatrix();
}
