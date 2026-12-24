/* @unit 0c03af38-0c03b1ec -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern int math_rand_next(void);
void fx_tick_ayame_move2_petal_spin(GameObject *o);

/* Spawns ten petals at pos for player slot. The tick function scatters them on its first frame. */
void fx_spawn_ayame_move2_petal_spin(Vec3 *pos, char slot)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = slot;
        obj->flags = DRAW_POS | DRAW_ROT_Y | DRAW_ALPHA;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->alpha = 1.0f;
        obj->pos = *pos;
        obj->rot = k_ayame_move2_petal_spin_rot;
        obj->scale = k_ayame_move2_petal_spin_scale;
        obj->attach_mtx = 0;
        obj->update = fx_tick_ayame_move2_petal_spin;
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            obj_part_set_model(
                part, ((char *)g_spr_bank_player_fx) + (signed char)(slot * SPR_BANK_SIZE), 0);
            part->active = 1;
            part->flags = DRAW_POS | DRAW_ROT_X | DRAW_ROT_Y;
        }
    }
}

/* Scatters the petals in a tall column, then spins them outwards while they sink and the whole
   effect grows. The timer advances twice per frame: the petals fade from count 30 and are
   destroyed at 60. */
void fx_tick_ayame_move2_petal_spin(GameObject *obj)
{
    ObjPart *part;
    int i;

    obj->scale.x *= 1.04999995f;
    obj->scale.y *= 1.04999995f;
    obj->scale.z *= 1.04999995f;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 0;
        for (i = 0; i < 10; i++) {
            obj->part[i]->pos.x = (float)(math_rand_next() % 50) + -25.0f;
            obj->part[i]->pos.y = (float)(math_rand_next() % 200) + 0.0f;
            obj->part[i]->pos.z = (float)(math_rand_next() % 50) + -25.0f;
        }
        break;
    case 1:
        obj->rot.y += 910;
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            part->pos.x *= 1.0999999f;
            part->pos.y -= 0.5f;
            part->pos.z *= 1.0999999f;
            part->rot.x += 2731;
            part->rot.y += 5461;
        }
        obj->timer++;
        if (obj->timer >= 30) {
            obj->alpha -= 0.0333333313f;
            if (obj->alpha <= 0.0f) {
                obj->alpha = 0.0f;
            }
        }
        if (++obj->timer >= 60) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
