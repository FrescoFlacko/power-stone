/* @unit 0c038b98-0c039090 -extra=a=400 */
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void obj_part_set_model(ObjPart *part, void *res, char id);
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))

/* Spawns a rising debris burst at the owner: one large model and nine smaller ones placed at
   random around it. */
void fx_spawn_gunrock_debris_burst(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->owner = owner;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->scale = k_gunrock_debris_burst_scale;
        obj->acc = k_gunrock_debris_burst_acc;
        obj->attach_mtx = 0;
        obj->update = fx_tick_gunrock_debris_burst;
        part = obj->part[0];
        obj_part_set_model(part, SPR(owner->slot), 2);
        part->active = 1;
        part->flags = DRAW_POS | DRAW_ROT_Y | DRAW_SCALE | DRAW_TINT;
        part->pos.y = 100.0f;
        part->color.r = 1.0f;
        part->color.g = 1.0f;
        part->color.b = 1.0f;
        for (i = 1; i < 10; i++) {
            part = obj->part[i];
            obj_part_set_model(part, SPR(owner->slot), 1);
            *(char *)part = 1;
            part->flags = DRAW_POS | DRAW_ROT_Y | DRAW_SCALE | DRAW_TINT;
            part->pos.x = (float)(math_rand_next() % 100) + -50.0f;
            part->pos.y = (float)(math_rand_next() % 200) + 0.0f;
            part->pos.z = (float)(math_rand_next() % 100) + -50.0f;
            part->rot.y =
                (int)((float)(math_rand_next() % 360) * ANGLE_TURN / DEGREES_TURN + 0.5f) &
                ANGLE_MASK;
            part->scale.y = math_rand_float() * 2.0f + 0.5f;
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
        }
    }
}

/* Grows and spins the large model, which darkens after frame 17, while the smaller ones spread and
   darken after frame 21. From frame 30 one tall, narrowing flash replaces them all, until frame
   40. */
void fx_tick_gunrock_debris_burst(GameObject *obj)
{
    int i;

    obj->timer++;
    switch (obj->state) {
    case 0:
        obj->part[0]->rot.y += 0x71C;
        obj->part[0]->scale.x += 0.19999999f;
        obj->part[0]->scale.y += 0.19999999f;
        obj->part[0]->scale.z += 0.19999999f;
        if (obj->timer >= 17) {
            obj->state++;
        }
        break;
    case 1:
        obj->part[0]->rot.y += 0x71C;
        obj->part[0]->color.r -= 0.17999999f;
        obj->part[0]->color.g -= 0.17999999f;
        obj->part[0]->color.b -= 0.17999999f;
        if (obj->part[0]->color.r <= 0.0f) {
            obj->part[0]->color.r = 0.0f;
        }
        if (obj->part[0]->color.g <= 0.0f) {
            obj->part[0]->color.g = 0.0f;
        }
        if (obj->part[0]->color.b <= 0.0f) {
            obj->part[0]->color.b = 0.0f;
        }
        if (obj->timer >= 22) {
            obj->part[0]->active = 0;
            obj->state++;
        }
        break;
    }
    switch (obj->sub) {
    case 0:
        for (i = 1; i < 10; i++) {
            obj->part[i]->rot.y += 0xAAB;
            obj->part[i]->scale.x += 0.049999997f;
            obj->part[i]->scale.z += 0.049999997f;
        }
        if (obj->timer >= 21) {
            for (i = 1; i < 10; i++) {
                obj->part[i]->color.r -= 0.099999994f;
                obj->part[i]->color.g -= 0.099999994f;
                obj->part[i]->color.b -= 0.099999994f;
                if (obj->part[i]->color.r <= 0.0f) {
                    obj->part[i]->color.r = 0.0f;
                }
                if (obj->part[i]->color.g <= 0.0f) {
                    obj->part[i]->color.g = 0.0f;
                }
                if (obj->part[i]->color.b <= 0.0f) {
                    obj->part[i]->color.b = 0.0f;
                }
            }
        }
        if (obj->timer >= 30) {
            obj->sub++;
            for (i = 0; i < 10; i++) {
                obj->part[i]->active = 0;
            }
            obj_part_set_model(obj->part[0], SPR(obj->slot), 8);
            obj->part[0]->active = 1;
            obj->part[0]->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD;
            obj->part[0]->pos.x = 0.0f;
            obj->part[0]->pos.y = 100.0f;
            obj->part[0]->pos.z = 0.0f;
        }
        break;
    default:
        obj->part[0]->scale.x -= 0.099999994f;
        obj->part[0]->scale.y += 0.5f;
        break;
    }
    if (40 <= obj->timer) {
        obj_destroy(obj);
    }
}
