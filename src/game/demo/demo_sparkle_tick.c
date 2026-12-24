/* @unit 0c029ec4-0c02a1f4 -extra=a=400 */
/* Attract demo: the jittering sparkles and the spawner of the falling debris */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


/* Spawns five groups of falling debris */
void demo_spawn_falling_debris(void)
{
    GameObject *obj;
    ObjPart *part;
    int i, j;

    for (j = 0; j < 5; j++) {
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
            obj->update = demo_tick_falling_debris;
            obj->active = 1;
            obj->slot = 2;
            obj->visible = 1;
            obj->flags = DRAW_POS_ROT;
            obj->prio = 0;
            obj->pos.z = 0.0f;
            obj->pos.y = 0.0f;
            obj->pos.x = 0.0f;
            obj->rot.x = obj->rot.y = obj->rot.z = 0;
            for (i = 0; i < obj->nparts; i++) {
                part = obj->part[i];
                part->active = 1;
                part->timer = 0;
                part->flags = DRAW_POS_ROT_SCALE;
                obj_part_set_model(part, g_res_syukyaku, 73);
            }
        }
    }
}

void demo_tick_jitter_sparkle(GameObject *obj)
{
    ObjPart *part;
    int i;
    float unused_f;
    unsigned int unused_n;

    switch (obj->state) {
    case 0:
        obj->flags |= DRAW_TINT;
        obj->state++;
        break;
    }
    if (obj->count_a > 0) {
        obj->count_a--;
        if (obj->count_a == 0) {
            for (i = 0; i < obj->nparts; i++) {
                part = obj->part[i];
                part->rot.z = part->rvel.y;
                part->pos.y = (float)(obj->timer % 3 - 1) *
                              ((unsigned int)(math_rand_float() * RAND_SPAN) % 3);
                part->pos.x = (float)(obj->timer % 3 - 1) *
                              ((unsigned int)(math_rand_float() * RAND_SPAN) % 2);
            }
        } else {
            for (i = 0; i < obj->nparts; i++) {
                part = obj->part[i];
                part->rot.z += part->rvel.z;
                part->pos.y = (float)(obj->timer % 3 - 1) *
                              ((unsigned int)(math_rand_float() * RAND_SPAN) % 3);
                part->pos.x = (float)(obj->timer % 3 - 1) *
                              ((unsigned int)(math_rand_float() * RAND_SPAN) % 2);
            }
        }
    }
    if (!((unsigned int)(math_rand_float() * RAND_SPAN) % 8)) {
        obj->tint.x = obj->tint.y = obj->tint.z = 0.5f;
    } else {
        obj->tint.x = obj->tint.y = obj->tint.z = 1.0f;
    }
    if (--obj->timer <= 0)
        obj_destroy(obj);
}
