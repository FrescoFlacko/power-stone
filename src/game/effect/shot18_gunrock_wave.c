/* @unit 0c0bcc64-0c0bce68 -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *, int);
extern ResModel g_spr_bank_player_fx[2];
extern int game_should_end_effects(void);
void fx_update_18(GameObject *o);

/* Spawns shot 18, a wave sprite 150 units up and 200 units ahead of Gunrock. Only kind 0 exists. */
void fx_spawn_18(GameObject *owner, char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD | DRAW_ALPHA;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_18;
        obj->pos = owner->pos;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->state = kind;
        obj->sub = 0;
        switch (kind) {
        case 0:
            obj_part_set_model(obj->part[0], &g_spr_bank_player_fx[owner->slot], 1);
            obj->part[0]->active = 0;
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[0]->color.a = 1.0f;
            obj->part[0]->scale.x = 0.0f;
            obj->part[0]->scale.y = 0.0f;
            obj->part[0]->scale.z = 0.0f;
            obj->part[0]->pos.y += 150.0f;
            obj->part[0]->pos.z += 200.0f;
            obj->owner = owner;
            obj->timer = 4;
            break;
        }
    }
}

/* Shows the wave after four frames, grows it for 30 and fades it out over ten. It never hits
   anything. */
void fx_update_18(GameObject *obj)
{
    if (game_should_end_effects() == 1)
        obj->state = -1;
    obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 2;
    switch (obj->state) {
    case 0:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->part[0]->active = 1;
                obj->timer = 30;
                obj->sub++;
            }
            break;
        case 1:
            obj->part[0]->scale.x += 0.06999999f;
            obj->part[0]->scale.y += 0.06999999f;
            obj->part[0]->scale.z += 0.06999999f;
            if (--obj->timer == 0) {
                obj->timer = 10;
                obj->sub++;
            }
            break;
        case 2:
            if ((obj->part[0]->color.a = (float)obj->timer / 10.0f) <= 0.0f)
                obj->state = 10;
            obj->timer--;
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
