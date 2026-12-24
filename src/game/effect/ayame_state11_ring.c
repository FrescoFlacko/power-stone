/* @unit 0c03b1ec-0c03b384 -extra=a=400 */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int math_rand_next(void);

void fx_tick_ayame_state11_ring(GameObject *o);

/* Spawns a small billboard ring at pos with a random roll. */
void fx_spawn_ayame_state11_ring(Vec3 *pos, signed char slot)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = slot;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->pos = *pos;
        obj->rot = k_ayame_state11_ring_rot;
        obj->scale = k_ayame_state11_ring_scale;
        obj->update = fx_tick_ayame_state11_ring;
        part = obj->part[0];
        obj_part_set_model(
            part, ((char *)g_spr_bank_player_fx) + (signed char)(slot * SPR_BANK_SIZE), 23);
        part->active = 1;
        part->flags = DRAW_POS | DRAW_ROT_Z | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        part->rot.z =
            (int)((float)(math_rand_next() % 180) * ANGLE_TURN / DEGREES_TURN + 0.5f) & 0xffff;
        part->scale.x = 0.19999999f;
        part->scale.y = 0.19999999f;
        part->scale.z = 0.19999999f;
        part->color.r = 1.0f;
        part->color.g = 1.0f;
        part->color.b = 1.0f;
    }
}

/* Grows the ring and darkens it for nine frames, then destroys it. */
void fx_tick_ayame_state11_ring(GameObject *obj)
{
    ObjPart *part;

    switch (obj->state) {
    case 0:
        if (++obj->timer > 8) {
            obj->state++;
        }
        part = obj->part[0];
        part->scale.x += 0.19999999f;
        part->scale.y += 0.19999999f;
        part->scale.z += 0.19999999f;
        part->color.r -= 0.099999994f;
        part->color.g -= 0.099999994f;
        part->color.b -= 0.099999994f;
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
