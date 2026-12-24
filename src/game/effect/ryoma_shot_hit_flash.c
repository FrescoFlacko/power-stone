/* @unit 0c033990-0c033ba8 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
void fx_tick_ryoma_shot_hit_flash(GameObject *o);

/* Spawns the two-part lightning strike where Ryoma's shot hit. */
void fx_spawn_ryoma_shot_hit_flash(GameObject *owner)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_ryoma_shot_hit_flash;
        obj->pos = owner->pos;
        obj->scale.x = obj->scale.z = 2.0f;
        obj->scale.y = 1.0f;
        obj->alpha = 1.0f;
        for (i = 0; i < obj->nparts; i++) {
            ObjPart *part = obj->part[i];

            part->active = 1;
            part->flags = DRAW_POS_ROT;
            obj_part_set_model(
                part, ((char *)g_spr_bank_player_fx) + (signed char)(obj->slot * SPR_BANK_SIZE), i);
        }
    }
}

/* Drops the strike from 200 units up in eight frames while it flickers, then flattens, widens and
   fades it out over five. */
void fx_tick_ryoma_shot_hit_flash(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->pos.y += 200.0f;
        obj->timer = 8;
        obj->state++;
        obj->sub = 0;
    case 1:
        switch (obj->sub) {
        case 0:
            obj->pos.y -= 50.0f;
            if (obj->timer & 1) {
                obj->part[1]->rot.y = 0;
            } else {
                obj->part[1]->rot.y = ANGLE_90;
            }
            if (obj->timer & 2) {
                obj->scale.z = obj->scale.x += 0.19999999f;
            } else {
                obj->scale.z = obj->scale.x -= 0.19999999f;
            }
            obj->timer--;
            if (!obj->timer) {
                obj->timer = 5;
                obj->sub++;
            }
            break;
        case 1:
            if (obj->timer & 1) {
                obj->part[1]->rot.y = 0;
            } else {
                obj->part[1]->rot.y = ANGLE_90;
            }
            if (obj->timer & 2) {
                obj->scale.z = obj->scale.x += 0.19999999f;
            } else {
                obj->scale.z = obj->scale.x -= 0.19999999f;
            }
            obj->scale.z = obj->scale.x += 0.79999995f;
            obj->scale.y -= 0.099999994f;
            obj->alpha -= 0.19999999f;
            obj->timer--;
            if (obj->timer == 0) {
                obj->state++;
            }
            break;
        }
        break;
    case 2:
        obj_destroy(obj);
        break;
    }
}
