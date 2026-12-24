/* @unit 0c0b9c54-0c0b9ee0 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

extern void fx_spawn_wangtang_shot_trail(GameObject *o, int k);

/* Aims the large ball at the opponent's height, spawns the ring in front of it and flies it at 50
   units a frame, leaving a ring behind every third frame. At a wall or after 60 frames it stops
   hitting, flattens for ten frames and disappears. */
void fx_update_15(GameObject *obj)
{
    float dx, dy, dz;
    GameObject *owner, *fighter;
    int i, angle;

    if (game_should_end_effects())
        obj->state = 3;
    switch (obj->state) {
    case 0:
        owner = obj->owner;
        fighter = owner->owner;
        dx = fighter->pos.x - owner->pos.x;
        dy = fighter->pos.y - owner->pos.y;
        dz = fighter->pos.z - owner->pos.z;
        if (dx == 0.0f)
            dx = 9.99999997e-07f;
        if (dy == 0.0f)
            dy = 9.99999997e-07f;
        if (dz == 0.0f)
            dz = 9.99999997e-07f;
        angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (dy < 0.0f)
            angle += ANGLE_180;
        angle += ANGLE_90;
        angle = (unsigned short)angle;
        obj->rot.x = -angle;
        obj->vel.x = math_sin_angle16(HEADING_BASE - obj->rot.x) *
                     math_cos_angle16(HEADING_BASE - obj->rot.y) * 50.0f;
        obj->vel.y = math_cos_angle16(HEADING_BASE - obj->rot.x) * 50.0f;
        obj->vel.z = math_sin_angle16(HEADING_BASE - obj->rot.x) *
                     math_sin_angle16(HEADING_BASE - obj->rot.y) * 50.0f;
        obj_spawn_wangtang_shot_impact(obj, 1);
        obj->special_flag = 2;
        obj->timer = 60;
        obj->count_a = 0;
        obj->state++;
    case 1:
        for (i = 0; i < 2; i++)
            obj->part[i]->rot.z += 3094;
        if (obj->nwalls || --obj->timer == 0) {
            obj->pos.x -= obj->vel.x;
            obj->pos.y += obj->vel.y;
            obj->pos.z -= obj->vel.z;
            obj->hit_a = 0;
            obj->hit_b = 0;
            obj->timer = 10;
            obj->state++;
        } else {
            obj->pos.x += obj->vel.x;
            obj->pos.y -= obj->vel.y;
            obj->pos.z += obj->vel.z;
            if (++obj->count_a % 3 == 0)
                fx_spawn_wangtang_shot_trail(obj, 0);
        }
        break;
    case 2:
        obj->scale.x += 0.399999976f;
        obj->scale.y += 0.399999976f;
        obj->scale.z -= 0.099999994f;
        if (--obj->timer == 0)
            obj->state++;
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}
