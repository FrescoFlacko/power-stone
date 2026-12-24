/* @unit 0c03ed0c-0c03ef18 -extra=a=400 */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void fx_update_trail_chain(GameObject *);

void fx_tick_valgas_trail_afterglow(GameObject *o);

/* Spawns ten hidden sprites 200 units apart in front of the owner, each starting two frames after
   the one before. */
void fx_spawn_valgas_trail_afterglow(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_valgas_trail_afterglow;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->scale = k_valgas_trail_afterglow_scale_one;
        obj->attach_mtx = 0;
        obj->owner = owner;
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            part->active = 0;
            obj_part_set_model(
                part, ((char *)g_spr_bank_player_fx) + (signed char)(obj->slot * SPR_BANK_SIZE),
                25);
            part->flags = DRAW_POS | DRAW_SCALE | DRAW_ALPHA;
            part->vel.x = (float)(i * 2);
            part->scale = k_valgas_trail_afterglow_scale_zero;
            part->pos.z = (float)i * 200.0f;
            part->color.a = 1.0f;
        }
    }
}

/* Shows each sprite when its delay runs out, but only if the owner is still the beam and already
   reaches that far. A sprite grows to full size, then fades out over eight frames. */
void fx_tick_valgas_trail_afterglow(GameObject *obj)
{
    GameObject *owner;
    ObjPart *part;
    int i;
    int alive;

    switch (obj->state) {
    case 0:
        alive = 0;
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            if (part->vel.x != 0.0f || part->active != 0) {
                alive++;
                if (part->vel.x) {
                    if (--part->vel.x == 0.0f) {
                        owner = obj->owner;
                        if (owner->update == fx_update_trail_chain &&
                            (*((float *)&owner->count_b)) >= part->pos.z) {
                            part->active = 1;
                        }
                    }
                }
                if (part->vel.x == 0.0f && part->active != 0) {
                    part->scale.x += 0.099999994f;
                    part->scale.y += 0.099999994f;
                    if ((part->scale.z += 0.099999994f) >= 1.0f) {
                        if ((part->color.a -= 0.125f) <= 0.0f) {
                            part->active = 0;
                        }
                    }
                }
            }
        }
        if (alive == 0) {
            obj->state++;
        }
        break;
    case 1:
        obj_destroy(obj);
        break;
    }
}
