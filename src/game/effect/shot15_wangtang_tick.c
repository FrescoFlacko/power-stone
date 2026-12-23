/* @unit 0c0b9c54-0c0b9ee0 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

extern void fx_spawn_wangtang_shot_trail(GameObject *o, int k);

void fx_update_15(GameObject *o)
{
    float dx, dy, dz;
    GameObject *q, *p;
    int i, a;

    if (game_should_end_effects())
        o->state = 3;
    switch (o->state) {
    case 0:
        q = o->owner;
        p = q->owner;
        dx = p->pos.x - q->pos.x;
        dy = p->pos.y - q->pos.y;
        dz = p->pos.z - q->pos.z;
        if (dx == 0.0f)
            dx = 9.99999997e-07f;
        if (dy == 0.0f)
            dy = 9.99999997e-07f;
        if (dz == 0.0f)
            dz = 9.99999997e-07f;
        a = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (dy < 0.0f)
            a += 0x8000;
        a += 0x4000;
        a = (unsigned short)a;
        o->rot.x = -a;
        o->vel.x =
            math_sin_angle16(0x14000 - o->rot.x) * math_cos_angle16(0x14000 - o->rot.y) * 50.0f;
        o->vel.y = math_cos_angle16(0x14000 - o->rot.x) * 50.0f;
        o->vel.z =
            math_sin_angle16(0x14000 - o->rot.x) * math_sin_angle16(0x14000 - o->rot.y) * 50.0f;
        obj_spawn_wangtang_shot_impact(o, 1);
        o->special_flag = 2;
        o->timer = 60;
        o->count_a = 0;
        o->state++;
    case 1:
        for (i = 0; i < 2; i++)
            o->part[i]->rot.z += 3094;
        if (o->nwalls || --o->timer == 0) {
            o->pos.x -= o->vel.x;
            o->pos.y += o->vel.y;
            o->pos.z -= o->vel.z;
            o->hit_a = 0;
            o->hit_b = 0;
            o->timer = 10;
            o->state++;
        } else {
            o->pos.x += o->vel.x;
            o->pos.y -= o->vel.y;
            o->pos.z += o->vel.z;
            if (++o->count_a % 3 == 0)
                fx_spawn_wangtang_shot_trail(o, 0);
        }
        break;
    case 2:
        o->scale.x += 0.399999976f;
        o->scale.y += 0.399999976f;
        o->scale.z -= 0.099999994f;
        if (--o->timer == 0)
            o->state++;
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}
