/* @unit 0c0dcae0-0c0dcdb0 @fill 00:0009 -align16 */
#include "game/globals.h"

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
    float p;

    nl_light_falloff_intensity = nl_light_intensity;
    nl_material_palette_source = 0;
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 128; j++) {
            x = (float)j * 0.29289305f / 127.0f + 0.70710695f;
            p = 1.0f;
            nl_light_falloff_table[i][j] = 0.0f;
            x *= x;
            x += x;
            x -= 1.0f;
            x *= x;
            if (i < 2) {
                nl_light_falloff_table[i][j] = x;
            } else {
                for (k = 0; k < i; k++) {
                    p *= x;
                }
                nl_light_falloff_table[i][j] = p;
            }
        }
    }
}

void nlObjPutWorldMatrixMode(void)
{
    int m = (int)nl_light_saved_bank;

    nlStoreMatrix8(m);
    nlMultiMatrixRevOrder8((int)nl_light_column_matrix);
    nlStoreMatrix8((int)g_cf80);
    nlLoadMatrix8(m);
}

void nlObjPut(void *c)
{
    int flags = ((int *)c)[1];

    if ((flags & 2) == 0) {
        nlInvLightVector();
    }
    nlPushMatrix(0);
    nlMultiMatrixRevOrder8((int)g_cf80);
    nlobjput_sub(c);
}

void nlObjPutUseViewMatrix(void *c)
{
    if ((((int *)c)[1] & 2) == 0) {
        nlInvLightVectorUseViewMatrix();
    }
    nlMakeModelViewProjectMatrix_objput();
    nlobjput_sub(c);
}

void nlObjPutTrnsl(void *c, float f)
{
    if ((((int *)c)[1] & 2) == 0) {
        nlInvLightVector();
    }
    nlPushMatrix(0);
    nlMultiMatrixRevOrder8((int)g_cf80);
    nlobjput_sub_trnsl(c, f);
}

void nlObjPutUseViewMatrixTrnsl(void *c, float f)
{
    if ((((int *)c)[1] & 2) == 0) {
        nlInvLightVectorUseViewMatrix();
    }
    nlMakeModelViewProjectMatrix_objput();
    nlobjput_sub_trnsl(c, f);
}

void nlObjPutSetGlobalAmbience(float f)
{
    nl_light_intensity = f;
    nl_light_falloff_intensity = f;
}

void nl_set_light_direction_offset(float x, float y, float z)
{
    nl_light_target.x = nl_light_vector.x + x;
    nl_light_target.y = nl_light_vector.y + y;
    nl_light_target.z = nl_light_vector.z + z;
    nl_light_direction.x = x;
    nl_light_direction.y = y;
    nl_light_direction.z = z;
}

void nl_set_light_direction_offset_vector(Vec4 *v)
{
    nl_set_light_direction_offset(v->x, v->y, v->z);
}

void nlSetLightDirection(Vec4 *v)
{
    nl_light_set_position(v->x, v->y, v->z);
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
