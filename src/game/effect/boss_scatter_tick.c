/* @unit 0c040260-0c040550 -macsave=1 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Emits a part that flies from a random point to the centre */
void fx_emit_part_boss_scatter(GameObject *obj)
{
    ObjPart *part;

    if (--obj->timer == 0) {
        if (obj->part[obj->count_a]->active == 0) {
            obj->timer = 1;
            obj->count_b++;
            part = obj->part[obj->count_a];
            obj->count_a = (obj->count_a + 1) % 10;
            part->active = 1;
            (*(Vec3 *)&part->color.r) = k_boss_scatter_zero;
            part->pos.x = (float)(RAND(21U) * 50) - 500.0f;
            part->pos.y = (float)(RAND(21U) * 50) - 500.0f;
            part->pos.z = (float)(RAND(21U) * 50) - 500.0f;
            part->vel.x = -(part->pos.x / 20.0f);
            part->vel.y = -(part->pos.y / 20.0f);
            part->vel.z = -(part->pos.z / 20.0f);
            part->rot.x = 20;
        } else {
            obj->timer = 1;
        }
    }
}

/* Moves and brightens the parts of this effect and counts the live ones */
char fx_move_parts_boss_scatter(GameObject *obj)
{
    ObjPart *part;
    int i;

    for (i = 0; i < 10; i++) {
        if (obj->part[i]->active) {
            part = obj->part[i];
            if (part->color.r < 1.0f) {
                part->color.r += 0.125f;
                part->color.g += 0.125f;
                if ((part->color.b += 0.125f) >= 1.0f) {
                    (*(Vec3 *)&part->color.r) = k_boss_scatter_one;
                }
            }
            math_vec3_add(&part->pos, &part->pos, &part->vel);
            if (--part->rot.x == 0) {
                part->active = 0;
                obj->count_b--;
            }
        }
    }
    return obj->count_b;
}

void fx_tick_boss_scatter(GameObject *obj)
{
    if (((GameObject *)((Fighter *)obj->owner))->active == 0) {
        obj->state = 3;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 1;
        obj->count_a = 0;
        obj->count_b = 0;
    case 1:
        fx_emit_part_boss_scatter(obj);
        fx_move_parts_boss_scatter(obj);
        if (((GameObject *)((Fighter *)obj->owner))->count_c != 0) {
            obj->state++;
        }
        break;
    case 2:
        if (fx_move_parts_boss_scatter(obj) == 0) {
            obj->state++;
        }
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}
