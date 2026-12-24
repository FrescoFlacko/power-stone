/* @unit 0c0b0a30-0c0b0ca4 @fill 00 -macsave=1 -extra=a=400 */
/* Gimmick 17: five parts that nod now and then. */

#define OWN_g_res_stage_b
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"


extern char g_res_stage_b;


/* Gimmick 17: creates the five parts. */
void stage_gimmick_17_spawn(void)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 5, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->update = stage_gimmick_17_update;
        obj->kind = 13;
        (*(Vec3 *)&obj->rot) = k_stage_gimmick_17_rot_zero;
        obj->scale = k_gimmick_17_scale;
        for (i = 0; i < 5; i++) {
            obj_part_set_model(obj->part[i], &g_res_stage_b, 14);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT;
            obj->part[i]->pos = k_gimmick_17_pos[i];
            obj->part[i]->rot.y = k_gimmick_17_rot[i];
        }
    }
}

/* Gimmick 17: each part waits 5 to 9 seconds, then tips by 20 degrees and back, twice. */
void stage_gimmick_17_update(GameObject *obj)
{
    int i;
    ObjPart *part;

    switch (obj->state) {
    case 0:
        obj->state++;
        for (i = 0; i < 5; i++) {
            part = obj->part[i];
            part->rvel.y = ((unsigned int)(math_rand_float() * RAND_SPAN) % 5 + 5) * 60;
            *(int *)&part->vel.x = 0;
        }
    case 1:
        for (i = 0; i < 5; i++) {
            part = obj->part[i];
            switch (*(int *)&part->vel.x) {
            case 0:
                if (--part->rvel.y == 0) {
                    (*(int *)&part->vel.x)++;
                    part->vel.y = 20.0f;
                }
                break;
            case 1:
            case 3:
                part->rot.x += 0xb6;
                if (--part->vel.y == 0.0f) {
                    (*(int *)&part->vel.x)++;
                    part->vel.y = 20.0f;
                }
                break;
            case 2:
            case 4:
                part->rot.x -= 0xb6;
                if (--part->vel.y == 0.0f) {
                    part->rot.x = 0;
                    if (*(int *)&part->vel.x == 4) {
                        part->rvel.y = ((unsigned int)(math_rand_float() * RAND_SPAN) % 5 + 5) * 60;
                        *(int *)&part->vel.x = 0;
                    } else {
                        (*(int *)&part->vel.x)++;
                        part->vel.y = 20.0f;
                    }
                }
                break;
            }
        }
        break;
    }
}
