/* @unit 0c0b0a30-0c0b0ca4 @fill 00 -macsave=1 -extra=a=400 */

#define OWN_g_res_stage_b
#include "game/globals.h"
#include "game/protos.h"


extern char g_res_stage_b;


void stage_gimmick_17_spawn(void)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 5, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->count_a = 0;
        o->update = stage_gimmick_17_update;
        o->kind = 13;
        (*(Vec3 *)&o->rot) = k_stage_gimmick_17_rot_zero;
        o->scale = k_gimmick_17_scale;
        for (i = 0; i < 5; i++) {
            obj_part_set_model(o->part[i], &g_res_stage_b, 14);
            o->part[i]->active = 1;
            o->part[i]->flags = 15;
            o->part[i]->pos = k_gimmick_17_pos[i];
            o->part[i]->rot.y = k_gimmick_17_rot[i];
        }
    }
}

void stage_gimmick_17_update(GameObject *o)
{
    int i;
    ObjPart *part;

    switch (o->state) {
    case 0:
        o->state++;
        for (i = 0; i < 5; i++) {
            part = o->part[i];
            part->rvel.y = ((unsigned int)(math_rand_float() * 255.0f) % 5 + 5) * 60;
            *(int *)&part->vel.x = 0;
        }
    case 1:
        for (i = 0; i < 5; i++) {
            part = o->part[i];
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
                        part->rvel.y = ((unsigned int)(math_rand_float() * 255.0f) % 5 + 5) * 60;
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
