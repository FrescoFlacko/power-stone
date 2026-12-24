/* @unit 0c04b6b8-0c04bfd0 -macsave=1 -extra=a=400 */
#define OWN_fx_spawn_hit_effect
#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern int g_res_kyoutsuu;

void fx_spawn_hit_spark_anim(GameObject *source, int unused, Vec3 *pos, Rot3 *rot)
{
    GameObject *obj;
    ObjPart *part;

    if (source == 0) {
        if (pos == 0 || rot == 0) {
            return;
        }
    }
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->visible = 1;
    obj->state = 0;
    obj->timer = 0;
    obj->kind = 0;
    obj->flags = DRAW_POS;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = fx_tick_hit_spark_anim;
    obj->attach_mtx = 0;
    if (source != 0) {
        obj->slot = source->slot;
        obj->pos = source->hit_pos;
        obj->rot = source->rot;
    } else {
        obj->slot = 2;
        obj->pos = *pos;
        obj->rot = *rot;
    }
    obj->rot.z = math_rand_next() % 0x10000;
    part = obj->part[0];
    part->active = 1;
    part->flags = DRAW_ROT_Z | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
    part->color.r = 1.0f;
    part->color.g = 1.0f;
    part->color.b = 1.0f;
}

void fx_tick_hit_spark_anim(GameObject *obj)
{
    ObjPart *part;

    switch (obj->state) {
    case 0:
        part = obj->part[0];
        obj_part_set_model(part, &g_res_kyoutsuu, k_hit_fx_model_frames[obj->timer]);
        part->scale.x = 0.199999988f;
        part->scale.y = 0.199999988f;
        part->scale.z = 0.199999988f;
        part->rot.z = obj->rot.z;
        obj->timer++;
        if (k_hit_fx_model_frames[obj->timer] == -1) {
            obj->state++;
            obj->timer = 0;
        }
        if (obj->timer >= 7) {
            part->color.r -= 0.199999988f;
            part->color.g -= 0.199999988f;
            part->color.b -= 0.199999988f;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void fx_spawn_random_offset_task(GameObject *source, int unused, Vec3 *pos, Rot3 *rot,
                                 signed char flag)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if (source == 0) {
        if (pos == 0 || rot == 0) {
            return;
        }
    }
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 8, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->visible = 1;
    obj->state = 0;
    obj->timer = 0;
    obj->kind = 0;
    obj->flags = DRAW_POS | DRAW_ROT_Y;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = fx_tick_random_offset_task;
    obj->attach_mtx = 0;
    if (source != 0) {
        obj->slot = source->slot;
        obj->pos = source->hit_pos;
        obj->rot = source->rot;
    } else {
        obj->slot = 2;
        obj->pos = *pos;
        obj->rot = *rot;
    }
    for (i = 0; i < 8; i++) {
        part = obj->part[i];
        obj_part_set_model(part, &g_res_kyoutsuu, 25);
        part->active = 1;
        part->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        part->scale.x = 0.299999982f;
        part->scale.y = 0.299999982f;
        part->scale.z = 0.299999982f;
        part->color.r = 1.0f;
        part->color.g = 1.0f;
        part->color.b = 1.0f;
        if (flag == 0) {
            part->vel.x = math_rand_float() * 20.0f - 10.0f;
            part->vel.y = math_rand_float() * 10.0f;
            part->vel.z = -(math_rand_float() * 10.0f);
        } else {
            part->vel.x = math_rand_float() * 40.0f - 20.0f;
            part->vel.y = math_rand_float() * 20.0f;
            part->vel.z = -(math_rand_float() * 20.0f);
        }
    }
}

/* Moves and fades eight parts of the random offset effect */
void fx_tick_random_offset_task(GameObject *obj)
{
    ObjPart *part;
    int i;

    switch (obj->state) {
    case 0:
        obj->timer++;
        for (i = 0; i < 8; i++) {
            part = obj->part[i];
            part->pos.x += part->vel.x;
            part->pos.y += part->vel.y;
            part->pos.z += part->vel.z;
            if (obj->timer >= 16)
                obj->state++;
            if (obj->timer >= 8) {
                part->color.r -= 0.125f;
                part->color.g -= 0.125f;
                part->color.b -= 0.125f;
            }
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void fx_spawn_hit_debris(GameObject *owner, int unused, Vec3 *pos, int k)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if (owner == 0 && (pos == 0 || k == 0))
        return;
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 8, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->state = 0;
        obj->timer = 0;
        obj->kind = 0;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_hit_debris;
        obj->attach_mtx = 0;
        obj->owner = owner;
        if (owner) {
            obj->slot = owner->slot;
            obj->pos = owner->hit_pos;
        } else {
            obj->slot = 2;
            obj->pos = *pos;
        }
        for (i = 0; i < 8; i++) {
            part = obj->part[i];
            obj_part_set_model(part, &g_res_kyoutsuu, 26);
            part->active = 1;
            part->flags = DRAW_ROT_X | DRAW_ROT_Y | DRAW_ROT_Z | DRAW_SCALE | DRAW_TINT;
            part->rot.x = math_rand_next() % 65536;
            part->rot.y = math_rand_next() % 65536;
            part->rot.z = math_rand_next() % 65536;
            part->scale.x = 0.199999988f;
            part->scale.y = 0.199999988f;
            part->scale.z = 0.199999988f;
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
        }
    }
}

void fx_tick_hit_debris(GameObject *obj)
{
    ObjPart *part;
    int i;

    switch (obj->state) {
    case 0:
        obj->timer++;
        for (i = 0; i < 8; i++) {
            part = obj->part[i];
            part->rot.x += 4096;
            if (obj->timer >= 8)
                obj->state++;
            if (obj->timer >= 4) {
                part->color.r -= 0.099999994f;
                part->color.g -= 0.099999994f;
                part->color.b -= 0.099999994f;
            }
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void fx_spawn_hit_flash(GameObject *source, int unused, Vec3 *pos, Rot3 *rot)
{
    GameObject *obj;
    ObjPart *part;

    if (source == 0) {
        if (pos == 0 || rot == 0) {
            return;
        }
    }
    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->visible = 1;
    obj->state = 0;
    obj->timer = 0;
    obj->kind = 0;
    obj->flags = DRAW_POS | DRAW_ROT_Y;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = fx_tick_hit_flash;
    obj->attach_mtx = 0;
    if (source != 0) {
        obj->slot = source->slot;
        obj->pos = source->hit_pos;
        obj->rot = source->rot;
    } else {
        obj->slot = 2;
        obj->pos = *pos;
        obj->rot = *rot;
    }
    obj->scale = k_hit_fx_spawners_scale;
    part = obj->part[0];
    obj_part_set_model(part, &g_res_kyoutsuu, 27);
    part->active = 1;
    part->flags = DRAW_POS | DRAW_SCALE | DRAW_TINT;
    part->color.r = 1.0f;
    part->color.g = 1.0f;
    part->color.b = 1.0f;
    part->scale.x = 0.0399999991f;
    part->scale.y = 0.0399999991f;
    part->scale.z = 0.0399999991f;
}

void fx_tick_hit_flash(GameObject *obj)
{
    ObjPart *part = obj->part[0];

    switch (obj->state) {
    case 0:
        obj->timer++;
        part->scale.x += 0.0399999991f;
        part->scale.y += 0.0399999991f;
        part->scale.z += 0.0399999991f;
        if (obj->timer >= 8) {
            obj->state++;
        }
        if (obj->timer >= 4) {
            part->color.r -= 0.199999988f;
            part->color.g -= 0.199999988f;
            part->color.b -= 0.199999988f;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}

void fx_spawn_hit_effect_set(GameObject *obj, char kind)
{
    if (kind >= 10) {
        return;
    }
    switch (kind) {
    case 0:
        fx_spawn_hit_spark_anim(obj, 0, 0, 0);
        break;
    case 1:
    case 6:
        fx_spawn_hit_spark_anim(obj, 0, 0, 0);
        break;
    case 2:
    case 5:
    case 7:
        fx_spawn_hit_spark_anim(obj, 0, 0, 0);
        fx_spawn_random_offset_task(obj, 0, 0, 0, 0);
        break;
    case 3:
    case 8:
        fx_spawn_hit_spark_anim(obj, 0, 0, 0);
        fx_spawn_hit_debris(obj, 0, 0, 0);
        break;
    case 4:
        fx_spawn_hit_spark_anim(obj, 0, 0, 0);
        fx_spawn_random_offset_task(obj, 0, 0, 0, 1);
        fx_spawn_random_offset_task(obj, 0, 0, 0, 1);
        fx_spawn_hit_flash(obj, 0, 0, 0);
        break;
    default:
        return;
    case 9:
        fx_spawn_hit_spark_anim(obj, 0, 0, 0);
        break;
    }
}

void fx_spawn_hit_effect(Vec3 *pos, Rot3 *rot, int unused, char kind)
{
    if (kind >= 10) {
        return;
    }
    switch (kind) {
    case 0:
        fx_spawn_hit_spark_anim(0, 0, pos, rot);
        break;
    case 1:
    case 6:
        fx_spawn_hit_spark_anim(0, 0, pos, rot);
        break;
    case 2:
    case 5:
    case 7:
        fx_spawn_hit_spark_anim(0, 0, pos, rot);
        fx_spawn_random_offset_task(0, 0, pos, rot, 0);
        break;
    case 3:
    case 8:
        fx_spawn_hit_spark_anim(0, 0, pos, rot);
        fx_spawn_hit_debris(0, 0, pos, (int)rot);
        break;
    case 4:
        fx_spawn_hit_spark_anim(0, 0, pos, rot);
        fx_spawn_random_offset_task(0, 0, pos, rot, 1);
        fx_spawn_random_offset_task(0, 0, pos, rot, 1);
        fx_spawn_hit_flash(0, 0, pos, rot);
        break;
    default:
        return;
    case 9:
        fx_spawn_hit_spark_anim(0, 0, pos, rot);
        break;
    }
}
