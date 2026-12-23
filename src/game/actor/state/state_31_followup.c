/* @unit 0c0a10b6-0c0a11f4 @fill 00 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"


signed char pl_is_moving_toward_obj(Fighter *p, Fighter *o)
{
    Vec3 v;
    float x1, z1, x2, z2;
    float len;

    v.x = o->pos.x - p->pos.x;
    v.z = o->pos.z - p->pos.z;
    v.y = 0.0f;
    math_vec3_normalize(&v);
    len = math_signed_sqrt((x1 = p->vel.x) * x1 + (z1 = p->vel.z) * z1) *
          math_signed_sqrt((x2 = v.x) * x2 + (z2 = v.z) * z2);
    if (len == 0.0f)
        len = 9.9999994e-8f;
    len = (p->vel.x * v.x + p->vel.z * v.z) / len;
    return len > 0.76604396f;
}

int pl_is_running_at_vault_obj(Fighter *p)
{
    signed char hit;
    float d;

    if ((hit = hit_find_interactable_contact(p, 5)) != 0) {
        d = hit_get_body_top_or_bottom(p->contacts[hit - 1], 1) - p->pos.y;
        if (d < 8.0f) {
            if (d > -8.0f) {
                if (pl_is_moving_toward_obj(p, p->contacts[hit - 1]))
                    return 1;
            }
        }
    }
    return 0;
}
