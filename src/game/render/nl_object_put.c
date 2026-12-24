/* @unit 0c0dcae0-0c0dcdb0 @fill 00:0009 -align16 */
/* Game-side Ninja layer: draws a model with a matrix mode and a translucency, and sets the
 * light */
#include "game/globals.h"
#include "../include/ps1_constants.h"

typedef struct {
    float x, y, z, w;
} Vec4;

extern Vec4 nl_light_vector;
extern Vec4 nl_light_target;
extern Vec4 nl_light_direction;


void nlStoreMatrix8(int m);
void nlMultiMatrixRevOrder8(int m);
void nlLoadMatrix8(int m);
void nlPushMatrix(int a);
void nlInvLightVector(void);
void nlInvLightVectorUseViewMatrix(void);
void nlMakeModelViewProjectMatrix_objput(void);
void nlobjput_sub(void *c);
void nlobjput_sub_trnsl(void *c, float f);
void nl_set_light_direction_offset(float x, float y, float z);
static void nl_light_set_position(float x, float y, float z);

void nlObjPutInit(void)
{
    int i;
    int j;
    int k;
    float x;
    float power;

    nl_light_falloff_intensity = nl_light_intensity;
    nl_material_palette_source = 0;
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 128; j++) {
            x = (float)j * 0.29289305f / 127.0f + 0.70710695f;
            power = 1.0f;
            nl_light_falloff_table[i][j] = 0.0f;
            x *= x;
            x += x;
            x -= 1.0f;
            x *= x;
            if (i < 2) {
                nl_light_falloff_table[i][j] = x;
            } else {
                for (k = 0; k < i; k++) {
                    power *= x;
                }
                nl_light_falloff_table[i][j] = power;
            }
        }
    }
}

void nlObjPutWorldMatrixMode(void)
{
    int saved = (int)nl_light_saved_bank;

    nlStoreMatrix8(saved);
    nlMultiMatrixRevOrder8((int)nl_light_column_matrix);
    nlStoreMatrix8((int)g_cf80);
    nlLoadMatrix8(saved);
}

void nlObjPut(void *model)
{
    int flags = ((int *)model)[1];

    if ((flags & DRAW_ROT_X) == 0) {
        nlInvLightVector();
    }
    nlPushMatrix(0);
    nlMultiMatrixRevOrder8((int)g_cf80);
    nlobjput_sub(model);
}

void nlObjPutUseViewMatrix(void *model)
{
    if ((((int *)model)[1] & 2) == 0) {
        nlInvLightVectorUseViewMatrix();
    }
    nlMakeModelViewProjectMatrix_objput();
    nlobjput_sub(model);
}

void nlObjPutTrnsl(void *model, float alpha)
{
    if ((((int *)model)[1] & 2) == 0) {
        nlInvLightVector();
    }
    nlPushMatrix(0);
    nlMultiMatrixRevOrder8((int)g_cf80);
    nlobjput_sub_trnsl(model, alpha);
}

void nlObjPutUseViewMatrixTrnsl(void *model, float alpha)
{
    if ((((int *)model)[1] & 2) == 0) {
        nlInvLightVectorUseViewMatrix();
    }
    nlMakeModelViewProjectMatrix_objput();
    nlobjput_sub_trnsl(model, alpha);
}

void nlObjPutSetGlobalAmbience(float ambience)
{
    nl_light_intensity = ambience;
    nl_light_falloff_intensity = ambience;
}

/* Sets the light target to the light vector plus an xyz offset */
void nl_set_light_direction_offset(float x, float y, float z)
{
    nl_light_target.x = nl_light_vector.x + x;
    nl_light_target.y = nl_light_vector.y + y;
    nl_light_target.z = nl_light_vector.z + z;
    nl_light_direction.x = x;
    nl_light_direction.y = y;
    nl_light_direction.z = z;
}

/* Vector-argument version of nl_set_light_direction_offset */
void nl_set_light_direction_offset_vector(Vec4 *vec)
{
    nl_set_light_direction_offset(vec->x, vec->y, vec->z);
}

void nlSetLightDirection(Vec4 *vec)
{
    nl_light_set_position(vec->x, vec->y, vec->z);
}

static void nl_light_set_position(float x, float y, float z)
{
    nl_light_vector.x = x;
    nl_light_vector.y = y;
    nl_light_vector.z = z;
    nl_light_vector.w = z + 1.0f;
    nl_light_target.x = x;
    nl_light_target.y = y;
    nl_light_target.z = z + 1.0f;
    nl_light_direction.x = 0.0f;
    nl_light_direction.y = 0.0f;
    nl_light_direction.z = 1.0f;
}

void nlSetLightColor(float x, float y, float z)
{
    nl_color_scale.x = x;
    nl_color_scale.y = y;
    nl_color_scale.z = z;
    nl_color_scale_secondary = nl_color_scale;
}
