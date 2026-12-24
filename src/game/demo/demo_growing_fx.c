/* @unit 0c029268-0c029660 @data 0c148e14-0c148e1c -macsave=1 -extra=a=400 */
/* Attract demo: actors of the effect cues */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    int f0, f4;
    int *models; /* 0x08 */
} Res;
#define DEG(d) ((int)((float)(d)*ANGLE_TURN / DEGREES_TURN))
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))

/* Moves the scaling effect sprites of the demo */
void demo_tick_effect_actor(GameObject *obj)
{
    ObjPart *part;
    int i;
    Vec3 *start;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->count_b = 0;
        switch (obj->kind) {
        case 0:
            start = k_demo_actor_start_pos;
            for (i = 0; i < obj->nparts; i++) {
                part = obj->part[i];
                part->pos = *start;
                part->vel.x =
                    960.0f / obj->count_a * math_sin_angle16(DEG((obj->count_c + i * 2) * 5));
                part->vel.y =
                    832.0f / obj->count_a * math_cos_angle16(DEG((obj->count_c + i * 2) * 5));
                part->vel.z = 0.0f;
                part->scale.x = part->scale.y = 1.0f;
                part->rot.z = -DEG(i * (obj->count_c + 1) * 5);
            }
            break;
        default:
            part = obj->part[0];
            part->pos = k_demo_tick_effect_actor_pos[0];
            part->scale.x = part->scale.y = part->scale.z = 1.0f;
            obj->count_c = 10;
            break;
        }
        break;
    }
    switch (obj->kind) {
    case 0:
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            math_vec3_add(&part->pos, &part->pos, &part->vel);
            part->scale.y += 2.0f / obj->count_a;
            part->scale.x = part->scale.y;
        }
        break;
    default:
        if (obj->count_c) {
            obj->part[0]->pos.x +=
                (k_demo_tick_effect_actor_pos[1].x - k_demo_tick_effect_actor_pos[0].x) / 10.0f;
            obj->count_c--;
            if (!obj->count_c)
                obj->part[0]->pos.x = k_demo_tick_effect_actor_pos[1].x;
        }
        break;
    }
    if (obj->timer & 1) {
        obj->count_b++;
        obj->count_b &= 7;
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            part->model = (*(Res *)g_res_syukyaku).models[k_demo_growing_fx_models[obj->count_b]];
        }
    }
    part->size = part->scale.x;
    if (part->size < 1.0f)
        part->size = 1.0f;
    if (part->size < part->scale.y)
        part->size = part->scale.y;
    if (--obj->timer <= 0)
        obj_destroy(obj);
}

void demo_spawn_effect_actors(int kind, int time)
{
    int part_counts[2] = {10, 1};
    int i, j;
    int parts, count;
    GameObject *obj;
    ObjPart *part;

    if (g_render_frame_skip_on) {
        time = time * 0.8333333f;
    }
    parts = part_counts[kind];
    if (kind == 0) {
        count = 2;
    } else {
        count = 1;
    }
    for (i = 0; i < count; i++) {
        if ((obj = obj_create(OBJ_CLASS_FX, 1, parts, 0)) != 0) {
            obj->update = (void (*)(GameObject *))demo_tick_effect_actor;
            obj->active = 1;
            obj->slot = 2;
            obj->visible = 1;
            obj->kind = kind;
            obj->flags = DRAW_POS_ROT;
            obj->prio = 0;
            obj->pos.x = obj->pos.y = obj->pos.z = 0.0f;
            obj->rot.x = obj->rot.y = obj->rot.z = 0;
            for (j = 0; j < parts; j++) {
                part = obj->part[j];
                part->active = 1;
                part->timer = 0;
                part->flags = DRAW_POS_ROT_SCALE | DRAW_CULL_RADIUS;
                obj_part_set_model(part, &(*(Res *)g_res_syukyaku), 28);
            }
            obj->timer = obj->count_a = time;
            obj->count_c = i;
        }
    }
}
