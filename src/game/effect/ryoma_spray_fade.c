/* @unit 0c034bfc-0c034dd0 -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern char g_spr_bank_player_fx[];
void fx_tick_ryoma_spray_fade(GameObject *o);

/* Leaves a small two-part billboard where the spray shot hit. */
void fx_spawn_ryoma_spray_fade(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS | DRAW_ROT_Y | DRAW_SCALE | DRAW_BILLBOARD | DRAW_ALPHA;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_ryoma_spray_fade;
        obj->scale.x = obj->scale.y = obj->scale.z = 0.19999999f;
        obj->alpha = 1.0f;
        obj->count_c = 0;
        obj->pos = owner->pos;
        obj->rot.y = ANGLE_180;
        part = obj->part[0];
        part->active = 1;
        part->flags = DRAW_POS_ROT;
        obj_part_set_model(part, g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE),
                           17);
        part = obj->part[1];
        part->active = 1;
        part->flags = DRAW_POS_ROT;
        obj_part_set_model(part, g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE),
                           18);
    }
}

/* Stretches the billboard sideways for six frames, then upwards for six, and then shrinks and
   fades it out. */
void fx_tick_ryoma_spray_fade(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
    case 1:
        obj->scale.z += 0.099999994f;
        switch (obj->sub) {
        case 0:
            obj->sub++;
            obj->timer = 6;
        case 1:
            obj->scale.x += 0.099999994f;
            obj->timer--;
            if (obj->timer == 0) {
                obj->sub++;
                obj->timer = 6;
            }
            break;
        case 2:
            obj->scale.x -= 0.099999994f;
            obj->scale.y += 0.099999994f;
            obj->timer--;
            if (obj->timer == 0)
                obj->sub++;
            break;
        case 3:
            obj->alpha -= 0.049999997f;
            if (obj->alpha < 0.0f)
                obj->alpha = 0.0f;
            obj->scale.x -= 0.099999994f;
            if (obj->scale.x < 0.19999999f)
                obj->scale.x = 0.19999999f;
            obj->scale.y -= 0.099999994f;
            if (obj->scale.y < 0.19999999f) {
                obj->scale.y = 0.19999999f;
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
