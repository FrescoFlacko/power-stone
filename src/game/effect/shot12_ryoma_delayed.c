/* @unit 0c0b9288-0c0b9694 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))

/* Creates one pillar of Ryoma's ground wave (shot 12), dist units ahead of the owner and hidden at
   first. kind counts the pillars still to come and picks the height, and delay limits how many
   hidden steps the wave may take. */
void fx_spawn_12(GameObject *owner, int kind, float dist, signed char delay)
{
    register GameObject *obj;
    ObjPart *part;
    int heading;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 0;
        obj->kind = kind;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_12;
        obj->rot = owner->rot;
        obj->pos = owner->pos;
        obj->owner = owner;
        heading = -obj->rot.y + HEADING_BASE;
        obj->pos.x += dist * math_cos_angle16(heading);
        obj->pos.z += dist * math_sin_angle16(heading);
        obj->pos.y += 300.0f;
        obj->vel.x = obj->pos.x;
        obj->vel.z = obj->pos.z;
        obj->timer = delay;
        obj->scale.x = obj->scale.z = 1.0f;
        obj->scale.y = 0.0f;
        obj->hit_a = 0;
        obj->hit_b = 1;
        obj->hit_on[0] = 1;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 0;
        obj_set_record_char(obj, 120);
        for (i = 0; i < 2; i++) {
            part = obj->part[i];
            part->active = 1;
            part->flags = DRAW_POS_ROT_SCALE;
            obj_part_set_model(part, SPR(owner->slot), 5);
            part->rot.y = k_fx_spawn_12_rot[i] + -ANGLE_90;
            part->scale.x = part->scale.z = 3.0f;
        }
    }
}

/* Moves the pillar onto the ground and shoots it up over three frames. On the first of them it
   starts the next pillar 225 units ahead; if there is something in the way, it retries with one
   step fewer and removes itself. The pillar then sinks over 12 frames and can hit for the first
   half of them. */
void fx_update_12(GameObject *obj)
{
    int i;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->count_a = 0;
        obj->count_b = 0;
    case 1:
        obj->count_b++;
        if (obj->count_b & 1) {
            obj->part[0]->scale.y += 0.099999994f;
        } else {
            obj->part[0]->scale.y -= 0.099999994f;
        }
        if ((obj->count_b + 1) & 1) {
            obj->part[1]->scale.y += 0.099999994f;
        } else {
            obj->part[1]->scale.y -= 0.099999994f;
        }
        switch (obj->sub) {
        case 0:
            obj->sub++;
            break;
        case 1:
            obj->visible = 1;
            obj->pos.y = obj->ground_height;
            obj->sub++;
            obj->count_a = 0;
            if (k_ryoma_shot12_scales[obj->kind] <= 2.0f) {
                obj->hit_a = 5;
            } else {
                obj->hit_a = 6;
            }
            obj->hit_b = 0;
            obj->special_flag = 2;
            obj->hit_on[0] = 0;
            obj->hit_on[1] = 1;
            obj->hit_on[2] = 1;
        case 2:
            obj->special_flag = 2;
            obj->scale.y += k_ryoma_shot12_scales[obj->kind] / 3.0f;
            obj->count_a++;
            if (obj->count_a == 1) {
                if (obj->contact_x == 0.0f && obj->contact_z == 0.0f) {
                    if (obj->kind != 0) {
                        fx_spawn_12(obj, obj->kind - 1, 225.0f, obj->timer);
                    }
                } else {
                    if (obj->timer != 0) {
                        fx_spawn_12(obj, obj->kind - 1, 225.0f, obj->timer - 1);
                    }
                    obj_destroy(obj);
                    return;
                }
            }
            if (obj->count_a >= 3) {
                obj->sub++;
                obj->count_a = 0;
            }
            break;
        case 3:
            obj->scale.y -= k_ryoma_shot12_scales[obj->kind] / 12.0f;
            obj->count_a++;
            for (i = 0; i < 2; i++) {
                obj->part[i]->rot.z += k_fx_update_12_rot[i];
            }
            if (obj->count_a >= 12) {
                obj->state++;
            }
            if (obj->count_a >= 6) {
                obj->hit_a = 0;
                obj->hit_b = 0;
                obj->hit_on[0] = 1;
                obj->hit_on[1] = 1;
                obj->hit_on[2] = 1;
            }
            break;
        }
        if (game_should_end_effects()) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
