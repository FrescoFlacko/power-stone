/* @unit 0c09da1c-0c09db78 */
/* Movement that is part of a motion. */

#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    short x, y, z;
} ShortVec3;


#define BSWAP16(v) ((short)((((v)&0xFF00) >> 8) | (((v)&0x00FF) << 8)))

/* Moves the fighter as the current motion key says. The key holds the way for all its frames in 1/16 units and in
   the fighter's own axes, big-endian. In a motion of the thrower it is scaled to that model. */
void pl_apply_motion_translation(Fighter *fighter)
{
    Vec3 move;
    float scale_or_sin;
    float cos_yaw;
    short raw;

    raw = ((short *)fighter->key_data)[0];
    raw = BSWAP16(raw);
    move.x = ((float)raw / 16.0f) * (1.0f / (float)((unsigned char)fighter->key_length));
    raw = ((short *)fighter->key_data)[1];
    raw = BSWAP16(raw);
    move.y = ((float)raw / 16.0f) * (1.0f / (float)((unsigned char)fighter->key_length));
    raw = ((short *)fighter->key_data)[2];
    raw = BSWAP16(raw);
    move.z = ((float)raw / 16.0f) * (1.0f / (float)((unsigned char)fighter->key_length));
    if (fighter->use_owner_motion) {
        scale_or_sin = g_model_scale_tab[fighter->opponent->chara][fighter->opponent->power_form];
        scale_or_sin /= g_model_scale_tab[fighter->chara][fighter->power_form];
        math_vec3_mul_xyz(&move, scale_or_sin, scale_or_sin, scale_or_sin);
    }
    scale_or_sin = math_sin_angle16(fighter->rot.y);
    cos_yaw = math_cos_angle16(fighter->rot.y);
    fighter->pos.x += move.x * cos_yaw + move.z * scale_or_sin;
    fighter->pos.y += move.y;
    fighter->pos.z += -move.x * scale_or_sin + move.z * cos_yaw;
}
