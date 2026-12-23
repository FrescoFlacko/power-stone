/* @unit 0c036fe4-0c0372a8 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern int game_should_end_effects(GameObject *o);
extern void snd_play_char_voice(Fighter *, int);
void fx_tick_wangtang_moving_flash(GameObject *o);

void fx_spawn_wangtang_moving_flash(GameObject *owner, unsigned char k)
{
    GameObject *o;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->count_c = k;
        o->update = fx_tick_wangtang_moving_flash;
        o->owner = owner;
        o->flags = 0x11F;
        o->prio = 25;
        o->pos.x = -3.0f + (float)k * 2.0f;
        o->pos.y = 0.0f;
        o->pos.z = -8.0f;
        o->rot.x = 0;
        o->rot.y = 0;
        o->rot.z = 0;
        o->vel.x = 0.0f;
        o->vel.y = 0.0f;
        o->vel.z = 0.0f;
        o->scale.x = 0.0199999996f;
        o->scale.y = 0.0199999996f;
        o->scale.z = 0.0199999996f;
        o->owner = owner;
        obj_part_set_model(
            o->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), k + 11);
        o->part[0]->active = 0;
        o->part[0]->flags = 0x11F;
    }
}

void fx_tick_wangtang_moving_flash(GameObject *o)
{
    if (game_should_end_effects(o)) {
        o->state = 6;
    }
    switch (o->state) {
    case 0:
        o->timer = o->count_c * 15 + 40;
        o->state++;
    case 1:
        if (--o->timer == 0) {
            o->part[0]->active = 1;
            o->pos.x = -0.0f;
            o->pos.y = -0.0f;
            o->pos.z = -3.0f;
            o->timer = 10;
            o->state++;
        }
        break;
    case 2:
        if (--o->timer == 0) {
            o->timer = 5;
            o->state++;
        }
        break;
    case 3:
        o->pos.x += (k_wangtang_moving_flash_pos[(signed char)o->count_c].x + -0.0f) / 5.0f;
        o->pos.y += (k_wangtang_moving_flash_pos[(signed char)o->count_c].y + -0.0f) / 5.0f;
        o->pos.z += (k_wangtang_moving_flash_pos[(signed char)o->count_c].z + 3.0f) / 5.0f;
        if (--o->timer == 0) {
            o->pos.x = k_wangtang_moving_flash_pos[(signed char)o->count_c].x;
            o->pos.y = k_wangtang_moving_flash_pos[(signed char)o->count_c].y;
            o->pos.z = k_wangtang_moving_flash_pos[(signed char)o->count_c].z;
            snd_play_char_voice((Fighter *)o->owner, 52);
            o->timer = 80 - o->count_c * 15;
            o->state++;
        }
        break;
    case 4:
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 5:
    case 6:
        obj_destroy(o);
        break;
    }
}
