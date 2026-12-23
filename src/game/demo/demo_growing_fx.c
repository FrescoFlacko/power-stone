/* @unit 0c029268-0c029660 @data 0c148e14-0c148e1c -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    int f0, f4;
    int *models; /* 0x08 */
} Res;
#define DEG(d) ((int)((float)(d)*65536.0f / 360.0f))
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))

void demo_tick_effect_actor(GameObject *o)
{
    ObjPart *part;
    int i;
    Vec3 *start;

    switch (o->state) {
    case 0:
        o->state++;
        o->count_b = 0;
        switch (o->kind) {
        case 0:
            start = k_demo_actor_start_pos;
            for (i = 0; i < o->nparts; i++) {
                part = o->part[i];
                part->pos = *start;
                part->vel.x = 960.0f / o->count_a * math_sin_angle16(DEG((o->count_c + i * 2) * 5));
                part->vel.y = 832.0f / o->count_a * math_cos_angle16(DEG((o->count_c + i * 2) * 5));
                part->vel.z = 0.0f;
                part->scale.x = part->scale.y = 1.0f;
                part->rot.z = -DEG(i * (o->count_c + 1) * 5);
            }
            break;
        default:
            part = o->part[0];
            part->pos = k_demo_tick_effect_actor_pos[0];
            part->scale.x = part->scale.y = part->scale.z = 1.0f;
            o->count_c = 10;
            break;
        }
        break;
    }
    switch (o->kind) {
    case 0:
        for (i = 0; i < o->nparts; i++) {
            part = o->part[i];
            math_vec3_add(&part->pos, &part->pos, &part->vel);
            part->scale.y += 2.0f / o->count_a;
            part->scale.x = part->scale.y;
        }
        break;
    default:
        if (o->count_c) {
            o->part[0]->pos.x += (k_demo_tick_effect_actor_pos[1].x - k_demo_tick_effect_actor_pos[0].x) / 10.0f;
            o->count_c--;
            if (!o->count_c)
                o->part[0]->pos.x = k_demo_tick_effect_actor_pos[1].x;
        }
        break;
    }
    if (o->timer & 1) {
        o->count_b++;
        o->count_b &= 7;
        for (i = 0; i < o->nparts; i++) {
            part = o->part[i];
            part->model = (*(Res *)g_res_syukyaku).models[k_demo_growing_fx_models[o->count_b]];
        }
    }
    part->size = part->scale.x;
    if (part->size < 1.0f)
        part->size = 1.0f;
    if (part->size < part->scale.y)
        part->size = part->scale.y;
    if (--o->timer <= 0)
        obj_destroy(o);
}

void demo_spawn_effect_actors(int kind, int time)
{
    int tbl[2] = {10, 1};
    int i, j;
    int parts, count;
    GameObject *o;
    ObjPart *p;

    if (g_render_frame_skip_on) {
        time = time * 0.8333333f;
    }
    parts = tbl[kind];
    if (kind == 0) {
        count = 2;
    } else {
        count = 1;
    }
    for (i = 0; i < count; i++) {
        if ((o = obj_create(5, 1, parts, 0)) != 0) {
            o->update = (void (*)(GameObject *))demo_tick_effect_actor;
            o->active = 1;
            o->slot = 2;
            o->visible = 1;
            o->kind = kind;
            o->flags = 15;
            o->prio = 0;
            o->pos.x = o->pos.y = o->pos.z = 0.0f;
            o->rot.x = o->rot.y = o->rot.z = 0;
            for (j = 0; j < parts; j++) {
                p = o->part[j];
                p->active = 1;
                p->f01 = 0;
                p->flags = 0x101F;
                obj_part_set_model(p, &(*(Res *)g_res_syukyaku), 28);
            }
            o->timer = o->count_a = time;
            o->count_c = i;
        }
    }
}
