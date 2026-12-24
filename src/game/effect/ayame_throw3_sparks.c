/* @unit 0c039c6c-0c039ed8 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern int math_rand_next(void);
void fx_spawn_ayame_throw3_sparks(Vec3 *pos, Rot3 *rot, signed char id, signed char delay);
void fx_tick_ayame_throw3_sparks(GameObject *o);

/* Calls fx_spawn_ayame_throw3_sparks with the default size 10 */
void fx_spawn_ayame_throw3_sparks_default(Vec3 *pos, Rot3 *rot, signed char slot)
{
    fx_spawn_ayame_throw3_sparks(pos, rot, slot, 10);
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U)
        pos = 0;
}

void fx_spawn_ayame_throw3_sparks(Vec3 *pos, Rot3 *rot, signed char slot, signed char delay)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = slot;
        obj->flags = DRAW_POS | DRAW_ROT_Y;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = delay;
        obj->pos = *pos;
        obj->rot = *rot;
        obj->scale = k_ayame_throw3_sparks_scale;
        obj->attach_mtx = 0;
        obj->update = fx_tick_ayame_throw3_sparks;
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            obj_part_set_model(
                part, ((char *)g_spr_bank_player_fx) + (signed char)(slot * SPR_BANK_SIZE), 20);
            part->active = 0;
            part->flags = DRAW_POS | DRAW_ROT_X | DRAW_SCALE;
        }
    }
}

void fx_tick_ayame_throw3_sparks(GameObject *obj)
{
    ObjPart *part;
    int i;

    switch (obj->state) {
    case 0:
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            part->pos.x = math_rand_next() % 100 - 50;
            part->pos.y = math_rand_next() % 100 + 150;
            part->pos.z = math_rand_next() % 100;
            part->rot.x = ANGLE_45;
        }
        obj->state++;
        break;
    case 1:
        obj->timer++;
        for (i = 0; i < 10; i++) {
            if (obj->timer > obj->count_a + i + 5) {
                obj->part[i]->active = 0;
            } else if (obj->timer > obj->count_a + i) {
                part = obj->part[i];
                part->active = 1;
                part->pos.y += 30.0f;
                part->pos.z += 30.0f;
                part->scale.x -= 0.14999999f;
                part->scale.y += 0.5f;
                part->scale.z -= 0.14999999f;
            }
        }
        if (obj->timer > obj->count_a + 15) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
