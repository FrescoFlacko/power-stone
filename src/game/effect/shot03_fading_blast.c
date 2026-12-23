/* @unit 0c0b6368-0c0b6568 -extra=a=400 */
#define OWN_fx_spawn_03
#include "game/globals.h"
#include "game/protos.h"


void fx_spawn_03(Vec3 *pos, char id, char rec, float size)
{
    GameObject *o;
    ObjPart *p;

    if ((o = obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = id;
        o->flags = 1055;
        o->prio = 25;
        o->state = 0;
        o->sub = 0;
        o->step = 0;
        o->step2 = 0;
        o->timer = 0;
        o->count_a = 0;
        o->alpha = 1.0f;
        o->acc.x = size * 2.0f / 3.0f;
        o->pos = *pos;
        o->rot = k_fx_spawn_03_rot;
        o->scale = k_fx_spawn_03_scale;
        o->hit_a = 9;
        o->hit_b = 0;
        obj_set_record(o, rec);
        o->attach_mtx = 0;
        o->update = fx_update_03;
        p = o->part[0];
        obj_part_set_model(p, g_res_kyoutsuu, 88);
        p->active = 1;
        p->flags = 15;
    }
}

void fx_update_03(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->acc.y = o->acc.x / 5.0f;
        snd_play_side_se(o->slot, o->acc.x <= 0.29999998f ? 33 : 34);
        o->timer = 10;
    case 1:
        o->rot.y += 109;
        o->scale.x += o->acc.y;
        o->scale.y += o->acc.y;
        o->scale.z += o->acc.y;
        if (!--o->timer)
            o->hit_on[0] = 1;
        switch (o->sub) {
        case 0:
            if (o->scale.x >= o->acc.x)
                o->sub++;
            break;
        case 1:
            if ((o->alpha -= 0.0625f) <= 0.0f)
                o->state++;
            break;
        }
        break;
    case 2:
    case 3:
        obj_destroy(o);
        break;
    }
}
