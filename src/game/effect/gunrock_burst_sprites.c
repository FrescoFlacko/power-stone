/* @unit 0c0bd078-0c0bd4fc -extra=a=400 */
#define OWN_game_should_end_effects
#define OWN_g_spr_bank_player_fx
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#define OWN_obj_set_record_char
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern ResModel g_spr_bank_player_fx[2];
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void obj_set_record_char(GameObject *o, int id);
extern int game_should_end_effects(void);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
#define RND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Spawns ten pieces at the source, each with a random size and direction, flying out at 50 units a
   frame. */
void fx_spawn_random_burst_sprites(GameObject *source)
{
    GameObject *obj;
    int i;
    float speed;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->slot = source->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_burst_sprites;
        obj->pos = source->pos;
        obj->rot = source->rot;
        obj->vel.x = obj->vel.y = obj->vel.z = 0.0f;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->alpha = 1.0f;
        obj->owner = source;
        obj->timer = 8;
        for (i = 0; i < 10; i++) {
            obj_part_set_model(obj->part[i], &g_spr_bank_player_fx[source->slot], 2);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[i]->color.a = 1.0f;
            obj->part[i]->scale.x = obj->part[i]->scale.y = obj->part[i]->scale.z =
                k_fx_spawn_random_burst_sprites_scale[RND(8)] + 3.0f;
            obj->part[i]->rot.x += (int)((float)RND(360) * ANGLE_TURN / DEGREES_TURN);
            obj->part[i]->rot.y += (int)((float)RND(360) * ANGLE_TURN / DEGREES_TURN);
            obj->part[i]->rot.z += (int)((float)RND(360) * ANGLE_TURN / DEGREES_TURN);
            obj->part[i]->rot.x &= ANGLE_MASK;
            obj->part[i]->rot.y &= ANGLE_MASK;
            obj->part[i]->rot.z &= ANGLE_MASK;
            speed = 50.0f;
            obj->part[i]->vel.x = math_cos_angle16(-obj->part[i]->rot.y + HEADING_BASE) *
                                  math_sin_angle16(-obj->part[i]->rot.x + HEADING_BASE) * speed;
            obj->part[i]->vel.z = math_sin_angle16(-obj->part[i]->rot.y + HEADING_BASE) *
                                  math_sin_angle16(-obj->part[i]->rot.x + HEADING_BASE) * speed;
            obj->part[i]->vel.y = -(math_cos_angle16(-obj->part[i]->rot.x + HEADING_BASE) * speed);
        }
    }
}

/* Flies the pieces outwards for eight frames, then fades them out over four more. The burst never
   hits anything. */
void fx_update_burst_sprites(GameObject *obj)
{
    int i;

    if (game_should_end_effects() == 1)
        obj->state = -1;
    obj->hit_on[0] = obj->hit_on[1] = obj->hit_on[2] = 2;
    switch (obj->state) {
    case 0:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = 4;
                obj->sub++;
            }
            break;
        case 1:
            if (!((obj->alpha = obj->timer / 4.0f) > 0.0f))
                obj->state = 10;
            obj->timer--;
            break;
        }
        for (i = 0; i < 10; i++) {
            obj->part[i]->pos.x += obj->part[i]->vel.x;
            obj->part[i]->pos.z += obj->part[i]->vel.z;
            obj->part[i]->pos.y += obj->part[i]->vel.y;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
