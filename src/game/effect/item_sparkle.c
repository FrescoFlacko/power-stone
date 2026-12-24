/* @unit 0c047df4-0c048074 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern float math_rand_float(void);
extern void obj_part_change_model(ObjPart *part, void *res, char id);
void fx_tick_item_sparkle(GameObject *o);

#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Spawns one sparkle at a random offset around pos, with a random quarter-turn roll. */
void fx_spawn_item_sparkle(Vec3 *pos)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) == 0)
        return;
    obj->active = 1;
    obj->visible = 1;
    obj->slot = 2;
    obj->flags = DRAW_POS | DRAW_ROT_Z | DRAW_BILLBOARD;
    obj->prio = LIGHT_SCENE;
    obj->update = fx_tick_item_sparkle;
    obj->pos = *pos;
    obj->pos.x += ((float)RAND(5) + 1.0f) * 10.0f - 25.0f;
    obj->pos.y += ((float)RAND(4) + 1.0f) * 10.0f;
    obj->pos.z += ((float)RAND(5) + 1.0f) * 10.0f - 25.0f;
    obj->attach_mtx = 0;
    obj->rot = k_fx_spawn_item_sparkle_rot;
    obj->rot.z = (RAND(4) * ANGLE_90) & ANGLE_MASK;
    obj->scale = k_fx_spawn_item_sparkle_scale;
    obj->owner = 0;
    obj->timer = 4;
    obj->count_a = 0;
    part = obj->part[0];
    obj_part_set_model(part, g_res_kyoutsuu, obj->count_a + 128);
    part->active = 1;
    part->flags = DRAW_POS_ROT;
    part->pos.z = 50.0f;
}

/* Plays the four sparkle models at four frames each, then destroys the effect. */
void fx_tick_item_sparkle(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        if (--obj->timer == 0) {
            if (++obj->count_a >= 4) {
                obj->state++;
                obj->visible = 0;
            } else {
                obj->timer = 4;
                obj_part_change_model(obj->part[0], g_res_kyoutsuu, obj->count_a + 128);
            }
        }
        break;
    case 1:
        obj->state++;
        break;
    case 2:
        obj_destroy(obj);
        break;
    }
}
