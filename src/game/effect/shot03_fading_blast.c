/* @unit 0c0b6368-0c0b6568 -extra=a=400 */
#define OWN_fx_spawn_03
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"


/* Sets off a blast (shot 3) at pos with the given hit record. size sets how large it grows: the
   model stops at two thirds of it. */
void fx_spawn_03(Vec3 *pos, char slot, char rec, float size)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = slot;
        obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->step = 0;
        obj->step2 = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->alpha = 1.0f;
        obj->acc.x = size * 2.0f / 3.0f;
        obj->pos = *pos;
        obj->rot = k_fx_spawn_03_rot;
        obj->scale = k_fx_spawn_03_scale;
        obj->hit_a = 9;
        obj->hit_b = 0;
        obj_set_record(obj, rec);
        obj->attach_mtx = 0;
        obj->update = fx_update_03;
        part = obj->part[0];
        obj_part_set_model(part, g_res_kyoutsuu, 88);
        part->active = 1;
        part->flags = DRAW_POS_ROT;
    }
}

/* Plays the small or large blast sound, grows the blast to full size and then fades it out over 16
   frames. After ten frames it can no longer hit fighters. */
void fx_update_03(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->acc.y = obj->acc.x / 5.0f;
        snd_play_side_se(obj->slot, obj->acc.x <= 0.29999998f ? 33 : 34);
        obj->timer = 10;
    case 1:
        obj->rot.y += 109;
        obj->scale.x += obj->acc.y;
        obj->scale.y += obj->acc.y;
        obj->scale.z += obj->acc.y;
        if (!--obj->timer)
            obj->hit_on[0] = 1;
        switch (obj->sub) {
        case 0:
            if (obj->scale.x >= obj->acc.x)
                obj->sub++;
            break;
        case 1:
            if ((obj->alpha -= 0.0625f) <= 0.0f)
                obj->state++;
            break;
        }
        break;
    case 2:
    case 3:
        obj_destroy(obj);
        break;
    }
}
