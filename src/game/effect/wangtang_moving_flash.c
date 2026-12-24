/* @unit 0c036fe4-0c0372a8 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *part, void *res, char id);
extern int game_should_end_effects(GameObject *o);
extern void snd_play_char_voice(Fighter *, int);
void fx_tick_wangtang_moving_flash(GameObject *o);

/* Spawns one of the characters that fly onto the screen in Wang-Tang's special move, placed in
   front of the camera. k picks the model and the order. */
void fx_spawn_wangtang_moving_flash(GameObject *owner, unsigned char k)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->count_c = k;
        obj->update = fx_tick_wangtang_moving_flash;
        obj->owner = owner;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
        obj->prio = LIGHTS_DEFAULT;
        obj->pos.x = -3.0f + (float)k * 2.0f;
        obj->pos.y = 0.0f;
        obj->pos.z = -8.0f;
        obj->rot.x = 0;
        obj->rot.y = 0;
        obj->rot.z = 0;
        obj->vel.x = 0.0f;
        obj->vel.y = 0.0f;
        obj->vel.z = 0.0f;
        obj->scale.x = 0.0199999996f;
        obj->scale.y = 0.0199999996f;
        obj->scale.z = 0.0199999996f;
        obj->owner = owner;
        obj_part_set_model(
            obj->part[0],
            ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), k + 11);
        obj->part[0]->active = 0;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW;
    }
}

/* Waits 40 frames plus 15 for each character before it, shows the character in the middle of the
   screen for ten frames, slides it to its place in five, plays a voice clip and holds it until all
   of them end together. */
void fx_tick_wangtang_moving_flash(GameObject *obj)
{
    if (game_should_end_effects(obj)) {
        obj->state = 6;
    }
    switch (obj->state) {
    case 0:
        obj->timer = obj->count_c * 15 + 40;
        obj->state++;
    case 1:
        if (--obj->timer == 0) {
            obj->part[0]->active = 1;
            obj->pos.x = -0.0f;
            obj->pos.y = -0.0f;
            obj->pos.z = -3.0f;
            obj->timer = 10;
            obj->state++;
        }
        break;
    case 2:
        if (--obj->timer == 0) {
            obj->timer = 5;
            obj->state++;
        }
        break;
    case 3:
        obj->pos.x += (k_wangtang_moving_flash_pos[(signed char)obj->count_c].x + -0.0f) / 5.0f;
        obj->pos.y += (k_wangtang_moving_flash_pos[(signed char)obj->count_c].y + -0.0f) / 5.0f;
        obj->pos.z += (k_wangtang_moving_flash_pos[(signed char)obj->count_c].z + 3.0f) / 5.0f;
        if (--obj->timer == 0) {
            obj->pos.x = k_wangtang_moving_flash_pos[(signed char)obj->count_c].x;
            obj->pos.y = k_wangtang_moving_flash_pos[(signed char)obj->count_c].y;
            obj->pos.z = k_wangtang_moving_flash_pos[(signed char)obj->count_c].z;
            snd_play_char_voice((Fighter *)obj->owner, 52);
            obj->timer = 80 - obj->count_c * 15;
            obj->state++;
        }
        break;
    case 4:
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 5:
    case 6:
        obj_destroy(obj);
        break;
    }
}
