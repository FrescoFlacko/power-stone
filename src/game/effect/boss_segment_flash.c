/* @unit 0c041820-0c0419a8 -extra=a=400 */

#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void fx_follow_owner_boss_segment_flash(GameObject *o);
extern int fx_is_owner_ending_boss_segment_flash(GameObject *o);

void fx_tick_boss_segment_flash(GameObject *o);

void fx_spawn_boss_segment_flash(GameObject *owner)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_boss_segment_flash;
        o->pos = k_boss_segment_flash_pos;
        o->scale = k_boss_segment_flash_scale;
        o->rot = k_boss_segment_flash_rot;
        o->attach_mtx = 0;
        o->owner = owner;
        part = o->part[0];
        part->active = 1;
        obj_part_set_model(part, ((char *)g_spr_bank_player_fx) + (signed char)(o->slot * 24), 11);
        part->flags = 31;
    }
}

void fx_tick_boss_segment_flash(GameObject *o)
{
    ObjPart *part;

    fx_follow_owner_boss_segment_flash(o);
    part = o->part[0];
    if (o->timer) {
        part->active = 1;
        switch (o->state) {
        case 0:
            o->state++;
            part->scale.x = 0.25f;
            break;
        case 1:
            part->scale.x += 0.25f;
            if (part->scale.x >= 1.0f) {
                o->state++;
                part->scale.x = 1.0f;
            }
            break;
        case 2:
            part->scale.x -= 0.25f;
            if (part->scale.x <= 0.5f) {
                o->state++;
            }
            break;
        case 3:
            part->scale.x += 0.25f;
            if (part->scale.x >= 1.0f) {
                o->state++;
            }
            break;
        }
        part->scale.z = part->scale.x;
    } else {
        part->active = 0;
        o->state = 0;
    }
    if (fx_is_owner_ending_boss_segment_flash(o)) {
        obj_destroy(o);
    }
}
