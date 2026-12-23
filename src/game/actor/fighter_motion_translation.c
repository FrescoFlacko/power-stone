/* @unit 0c09da1c-0c09db78 */

#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    short x, y, z;
} ShortVec3;


#define BSWAP16(v) ((short)((((v)&0xFF00) >> 8) | (((v)&0x00FF) << 8)))

void pl_apply_motion_translation(Fighter *p)
{
    Vec3 v;
    float s;
    float c;
    short t;

    t = ((short *)p->key_data)[0];
    t = BSWAP16(t);
    v.x = ((float)t / 16.0f) * (1.0f / (float)((unsigned char)p->key_length));
    t = ((short *)p->key_data)[1];
    t = BSWAP16(t);
    v.y = ((float)t / 16.0f) * (1.0f / (float)((unsigned char)p->key_length));
    t = ((short *)p->key_data)[2];
    t = BSWAP16(t);
    v.z = ((float)t / 16.0f) * (1.0f / (float)((unsigned char)p->key_length));
    if (p->f71b4) {
        s = g_model_scale_tab[p->opponent->chara][p->opponent->power_form];
        s /= g_model_scale_tab[p->chara][p->power_form];
        math_vec3_mul_xyz(&v, s, s, s);
    }
    s = math_sin_angle16(p->rot.y);
    c = math_cos_angle16(p->rot.y);
    p->pos.x += v.x * c + v.z * s;
    p->pos.y += v.y;
    p->pos.z += -v.x * s + v.z * c;
}
