/* @unit 0c0bd078-0c0bd4fc -extra=a=400 */
#define OWN_game_should_end_effects
#define OWN_g_spr_bank_player_fx
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#define OWN_obj_set_record_char
#include "game/globals.h"
#include "game/protos.h"

extern ResModel g_spr_bank_player_fx[2];
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void obj_set_record_char(GameObject *o, int id);
extern int game_should_end_effects(void);
extern void obj_part_set_model(ObjPart *part, void *res, int id);
#define RND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void fx_spawn_random_burst_sprites(GameObject *src)
{
    GameObject *o;
    int i;
    float spd;

    if ((o = obj_create(1, 1, 10, 0)) != 0) {
        o->active = 1;
        o->slot = src->slot;
        o->visible = 1;
        o->flags = 0x41F;
        o->prio = 25;
        o->update = fx_update_burst_sprites;
        o->pos = src->pos;
        o->rot = src->rot;
        o->vel.x = o->vel.y = o->vel.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->alpha = 1.0f;
        o->owner = src;
        o->timer = 8;
        for (i = 0; i < 10; i++) {
            obj_part_set_model(o->part[i], &g_spr_bank_player_fx[src->slot], 2);
            o->part[i]->active = 1;
            o->part[i]->flags = 0x41F;
            o->part[i]->color.a = 1.0f;
            o->part[i]->scale.x = o->part[i]->scale.y = o->part[i]->scale.z =
                k_fx_spawn_random_burst_sprites_scale[RND(8)] + 3.0f;
            o->part[i]->rot.x += (int)((float)RND(360) * 65536.0f / 360.0f);
            o->part[i]->rot.y += (int)((float)RND(360) * 65536.0f / 360.0f);
            o->part[i]->rot.z += (int)((float)RND(360) * 65536.0f / 360.0f);
            o->part[i]->rot.x &= 0xFFFF;
            o->part[i]->rot.y &= 0xFFFF;
            o->part[i]->rot.z &= 0xFFFF;
            spd = 50.0f;
            o->part[i]->vel.x = math_cos_angle16(-o->part[i]->rot.y + 0x14000) *
                                math_sin_angle16(-o->part[i]->rot.x + 0x14000) * spd;
            o->part[i]->vel.z = math_sin_angle16(-o->part[i]->rot.y + 0x14000) *
                                math_sin_angle16(-o->part[i]->rot.x + 0x14000) * spd;
            o->part[i]->vel.y = -(math_cos_angle16(-o->part[i]->rot.x + 0x14000) * spd);
        }
    }
}

void fx_update_burst_sprites(GameObject *o)
{
    int i;

    if (game_should_end_effects() == 1)
        o->state = -1;
    o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 2;
    switch (o->state) {
    case 0:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = 4;
                o->sub++;
            }
            break;
        case 1:
            if (!((o->alpha = o->timer / 4.0f) > 0.0f))
                o->state = 10;
            o->timer--;
            break;
        }
        for (i = 0; i < 10; i++) {
            o->part[i]->pos.x += o->part[i]->vel.x;
            o->part[i]->pos.z += o->part[i]->vel.z;
            o->part[i]->pos.y += o->part[i]->vel.y;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
