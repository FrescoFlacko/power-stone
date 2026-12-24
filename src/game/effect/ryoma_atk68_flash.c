/* @unit 0c034530-0c034884 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern char g_spr_bank_player_fx[];
extern Fighter g_players[2];
void fx_tick_ryoma_atk68_flash(GameObject *o);

/* Spawns three transparent models at zero height for Ryoma's rising column. */
void fx_spawn_ryoma_atk68_flash(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_ryoma_atk68_flash;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->alpha = 1.0f;
        obj->count_c = 0;

        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj_part_set_model(obj->part[0],
                           g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE), 9);
        obj->part[0]->color.a = 1.0f;
        obj->part[0]->scale.y = 0.0f;

        obj->part[1]->active = 1;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj_part_set_model(obj->part[1],
                           g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE), 10);
        obj->part[1]->scale.x = obj->part[1]->scale.z = 0.0f;
        obj->part[1]->scale.y = 0.0f;
        obj->part[1]->color.a = 1.0f;

        obj->part[2]->active = 1;
        obj->part[2]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj_part_set_model(obj->part[2],
                           g_spr_bank_player_fx + (signed char)(obj->slot * SPR_BANK_SIZE), 24);
        obj->part[2]->color.a = 1.0f;
        obj->part[2]->scale.y = 0.0f;
    }
}

/* Places the column on the ground under the fighter and spins and widens its three parts. The
   column shoots up in four frames, then sinks slowly and fades out near the ground. */
void fx_tick_ryoma_atk68_flash(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 4;
        thunk_math_mat_get_translate(g_players[obj->slot].body[g_players[obj->slot].power_form],
                                     &obj->pos);
        obj->pos.y = g_players[obj->slot].ground_height;
    case 1:
        obj->part[1]->rot.y += 0x1555;
        obj->part[1]->scale.x += 0.099999994f;
        obj->part[1]->scale.z += 0.099999994f;
        obj->part[0]->rot.y -= 0xE38;
        obj->part[0]->scale.x += 0.049999997f;
        obj->part[0]->scale.z += 0.049999997f;
        obj->part[2]->rot.y += 0x71C;
        obj->part[2]->scale.x += 0.0599999987f;
        obj->part[2]->scale.z += 0.0599999987f;
        switch (obj->sub) {
        case 0:
            obj->part[0]->scale.y += 1.0f;
            if (obj->part[0]->scale.y > 3.0f)
                obj->sub++;
            obj->part[2]->scale.y = obj->part[0]->scale.y;
            obj->part[1]->scale.y += 0.299999982f;
            if (obj->part[1]->scale.y > 1.0f)
                obj->part[1]->scale.y = 1.0f;
            break;
        case 1:
            obj->part[0]->scale.y -= 0.199999988f;
            if (obj->part[0]->scale.y <= 0.0f) {
                obj->part[0]->scale.y = 0.0f;
                obj->state++;
            }
            obj->part[2]->scale.y = obj->part[0]->scale.y;
            if (obj->part[0]->scale.y < 1.0f) {
                obj->part[0]->color.a -= 0.099999994f;
                obj->part[1]->color.a -= 0.099999994f;
                obj->part[2]->color.a -= 0.099999994f;
            }
            break;
        }
        break;
    case 2:
        obj_destroy(obj);
        break;
    }
}
