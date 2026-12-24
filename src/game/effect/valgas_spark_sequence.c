/* @unit 0c03e918-0c03ed0c -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern int game_should_end_effects(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void fx_tick_valgas_spark_sequence(GameObject *o);

void fx_spawn_valgas_spark_sequence(GameObject *owner, unsigned char index)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 4, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_valgas_spark_sequence;
        obj->scale = k_valgas_spark_sequence_scale;
        obj->rot = k_valgas_spark_sequence_rot;
        obj->pos = k_valgas_spark_sequence_pos;
        obj->attach_mtx = 0;
        obj->owner = owner;
        obj->timer = 1;
        obj->count_a = index % 3;
        obj->count_b = 0;
        for (i = 0; i < 4; i++) {
            part = obj->part[i];
            part->active = 0;
            obj_part_set_model(part, SPR(owner->slot), 27);
            part->flags = DRAW_POS_ROT_SCALE;
        }
    }
}

void fx_spawn_next_spark(GameObject *obj)
{
    ObjPart *part;
    Fighter *fighter;

    if (--obj->timer != 0) {
        return;
    }
    part = obj->part[obj->count_b];
    if (part->active) {
        obj->timer = 1;
    } else {
        obj->timer = 30;
        obj->count_b = (obj->count_b + 1) % 4;
        fighter = (Fighter *)obj->owner;
        part->active = 1;
        part->scale = k_valgas_spark_sequence_scale;
        part->scale.z = 0.099999994f;
        part->pos = fighter->pos;
        part->rot = fighter->rot;
        part->rot.x += k_fx_spawn_next_spark_rot[obj->count_a];
        part->pos.x += math_sin_angle16(part->rot.y) * k_fx_spawn_next_spark_pos[obj->count_a].z +
                       math_cos_angle16(part->rot.y) * k_fx_spawn_next_spark_pos[obj->count_a].x;
        part->pos.z += math_cos_angle16(part->rot.y) * k_fx_spawn_next_spark_pos[obj->count_a].z -
                       math_sin_angle16(part->rot.y) * k_fx_spawn_next_spark_pos[obj->count_a].x;
        part->pos.y += math_cos_angle16(part->rot.x) * k_fx_spawn_next_spark_pos[obj->count_a].y;
        part->vel.x = -(math_sin_angle16(fighter->rot.y) * math_cos_angle16(part->rot.x) * 4.0f);
        part->vel.z = -(math_cos_angle16(fighter->rot.y) * math_cos_angle16(part->rot.x) * 4.0f);
        part->vel.y = math_sin_angle16(part->rot.x) * 4.0f;
        part->rvel.x = 0;
    }
}

/* Grows then shrinks the parts of this effect and counts the live ones */
signed char fx_pulse_parts_valgas_spark_sequence(GameObject *obj)
{
    int i;
    int alive;
    ObjPart *part;

    alive = 0;
    for (i = 0; i < 4; i++) {
        part = obj->part[i];
        if (part->active) {
            part->pos.x += part->vel.x;
            part->pos.y += part->vel.y;
            part->pos.z += part->vel.z;
            alive++;
            switch (part->rvel.x) {
            case 0:
                if ((part->scale.z += 0.049999997f) >= 1.0f) {
                    part->rvel.x++;
                }
                break;
            case 1:
                part->scale.z -= 0.049999997f;
                if (part->scale.z <= 0.0f) {
                    part->active = 0;
                }
                break;
            }
        }
    }
    return alive;
}

void fx_tick_valgas_spark_sequence(GameObject *obj)
{
    Fighter *fighter;

    fighter = (Fighter *)obj->owner;
    if (fighter->state_id != PL_STATE_SPECIAL && obj->state <= 0) {
        obj->state = 1;
    }
    if (game_should_end_effects()) {
        obj->state = 2;
    }
    switch (obj->state) {
    case 0:
        fx_spawn_next_spark(obj);
        fx_pulse_parts_valgas_spark_sequence(obj);
        if (fighter->count_a != 0) {
            obj->state++;
        }
        break;
    case 1:
        fx_pulse_parts_valgas_spark_sequence(obj);
        if (fx_pulse_parts_valgas_spark_sequence(obj) == 0) {
            obj->state++;
        }
        break;
    case 2:
        obj_destroy(obj);
        break;
    }
}
