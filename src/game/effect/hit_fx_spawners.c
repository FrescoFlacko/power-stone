/* @unit 0c04b6b8-0c04bfd0 -macsave=1 -extra=a=400 */
#define OWN_fx_spawn_hit_effect
#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "game/protos.h"

extern int g_res_kyoutsuu;

void fx_spawn_hit_spark_anim(GameObject *src, int unused, Vec3 *pos, Rot3 *rot)
{
    GameObject *o;
    ObjPart *part;

    if (src == 0) {
        if (pos == 0 || rot == 0) {
            return;
        }
    }
    if ((o = obj_create(5, 1, 1, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->visible = 1;
    o->state = 0;
    o->timer = 0;
    o->kind = 0;
    o->flags = 1;
    o->prio = 25;
    o->update = fx_tick_hit_spark_anim;
    o->attach_mtx = 0;
    if (src != 0) {
        o->slot = src->slot;
        o->pos = src->hit_pos;
        o->rot = src->rot;
    } else {
        o->slot = 2;
        o->pos = *pos;
        o->rot = *rot;
    }
    o->rot.z = math_rand_next() % 0x10000;
    part = o->part[0];
    part->active = 1;
    part->flags = 0x238;
    part->color.r = 1.0f;
    part->color.g = 1.0f;
    part->color.b = 1.0f;
}

void fx_tick_hit_spark_anim(GameObject *o)
{
    ObjPart *part;

    switch (o->state) {
    case 0:
        part = o->part[0];
        obj_part_set_model(part, &g_res_kyoutsuu, k_hit_fx_model_frames[o->timer]);
        part->scale.x = 0.199999988f;
        part->scale.y = 0.199999988f;
        part->scale.z = 0.199999988f;
        part->rot.z = o->rot.z;
        o->timer++;
        if (k_hit_fx_model_frames[o->timer] == -1) {
            o->state++;
            o->timer = 0;
        }
        if (o->timer >= 7) {
            part->color.r -= 0.199999988f;
            part->color.g -= 0.199999988f;
            part->color.b -= 0.199999988f;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void fx_spawn_random_offset_task(GameObject *src, int unused, Vec3 *pos, Rot3 *rot,
                                 signed char flag)
{
    GameObject *o;
    ObjPart *part;
    int i;

    if (src == 0) {
        if (pos == 0 || rot == 0) {
            return;
        }
    }
    if ((o = obj_create(5, 1, 8, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->visible = 1;
    o->state = 0;
    o->timer = 0;
    o->kind = 0;
    o->flags = 5;
    o->prio = 25;
    o->update = fx_tick_random_offset_task;
    o->attach_mtx = 0;
    if (src != 0) {
        o->slot = src->slot;
        o->pos = src->hit_pos;
        o->rot = src->rot;
    } else {
        o->slot = 2;
        o->pos = *pos;
        o->rot = *rot;
    }
    for (i = 0; i < 8; i++) {
        part = o->part[i];
        obj_part_set_model(part, &g_res_kyoutsuu, 25);
        part->active = 1;
        part->flags = 0x231;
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

void fx_tick_random_offset_task(GameObject *o)
{
    ObjPart *p;
    int i;

    switch (o->state) {
    case 0:
        o->timer++;
        for (i = 0; i < 8; i++) {
            p = o->part[i];
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y;
            p->pos.z += p->vel.z;
            if (o->timer >= 16)
                o->state++;
            if (o->timer >= 8) {
                p->color.r -= 0.125f;
                p->color.g -= 0.125f;
                p->color.b -= 0.125f;
            }
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void fx_spawn_hit_debris(GameObject *owner, int unused, Vec3 *pos, int k)
{
    GameObject *o;
    ObjPart *p;
    int i;

    if (owner == 0 && (pos == 0 || k == 0))
        return;
    if ((o = obj_create(5, 1, 8, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->state = 0;
        o->timer = 0;
        o->kind = 0;
        o->flags = 1;
        o->prio = 25;
        o->update = fx_tick_hit_debris;
        o->attach_mtx = 0;
        o->owner = owner;
        if (owner) {
            o->slot = owner->slot;
            o->pos = owner->hit_pos;
        } else {
            o->slot = 2;
            o->pos = *pos;
        }
        for (i = 0; i < 8; i++) {
            p = o->part[i];
            obj_part_set_model(p, &g_res_kyoutsuu, 26);
            p->active = 1;
            p->flags = 542;
            p->rot.x = math_rand_next() % 65536;
            p->rot.y = math_rand_next() % 65536;
            p->rot.z = math_rand_next() % 65536;
            p->scale.x = 0.199999988f;
            p->scale.y = 0.199999988f;
            p->scale.z = 0.199999988f;
            p->color.r = 1.0f;
            p->color.g = 1.0f;
            p->color.b = 1.0f;
        }
    }
}

void fx_tick_hit_debris(GameObject *o)
{
    ObjPart *p;
    int i;

    switch (o->state) {
    case 0:
        o->timer++;
        for (i = 0; i < 8; i++) {
            p = o->part[i];
            p->rot.x += 4096;
            if (o->timer >= 8)
                o->state++;
            if (o->timer >= 4) {
                p->color.r -= 0.099999994f;
                p->color.g -= 0.099999994f;
                p->color.b -= 0.099999994f;
            }
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void fx_spawn_hit_flash(GameObject *src, int unused, Vec3 *pos, Rot3 *rot)
{
    GameObject *o;
    ObjPart *part;

    if (src == 0) {
        if (pos == 0 || rot == 0) {
            return;
        }
    }
    if ((o = obj_create(5, 1, 1, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->visible = 1;
    o->state = 0;
    o->timer = 0;
    o->kind = 0;
    o->flags = 5;
    o->prio = 25;
    o->update = fx_tick_hit_flash;
    o->attach_mtx = 0;
    if (src != 0) {
        o->slot = src->slot;
        o->pos = src->hit_pos;
        o->rot = src->rot;
    } else {
        o->slot = 2;
        o->pos = *pos;
        o->rot = *rot;
    }
    o->scale = k_hit_fx_spawners_scale;
    part = o->part[0];
    obj_part_set_model(part, &g_res_kyoutsuu, 27);
    part->active = 1;
    part->flags = 0x211;
    part->color.r = 1.0f;
    part->color.g = 1.0f;
    part->color.b = 1.0f;
    part->scale.x = 0.0399999991f;
    part->scale.y = 0.0399999991f;
    part->scale.z = 0.0399999991f;
}

void fx_tick_hit_flash(GameObject *o)
{
    ObjPart *part = o->part[0];

    switch (o->state) {
    case 0:
        o->timer++;
        part->scale.x += 0.0399999991f;
        part->scale.y += 0.0399999991f;
        part->scale.z += 0.0399999991f;
        if (o->timer >= 8) {
            o->state++;
        }
        if (o->timer >= 4) {
            part->color.r -= 0.199999988f;
            part->color.g -= 0.199999988f;
            part->color.b -= 0.199999988f;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}

void fx_spawn_hit_effect_set(GameObject *o, char kind)
{
    if (kind >= 10) {
        return;
    }
    switch (kind) {
    case 0:
        fx_spawn_hit_spark_anim(o, 0, 0, 0);
        break;
    case 1:
    case 6:
        fx_spawn_hit_spark_anim(o, 0, 0, 0);
        break;
    case 2:
    case 5:
    case 7:
        fx_spawn_hit_spark_anim(o, 0, 0, 0);
        fx_spawn_random_offset_task(o, 0, 0, 0, 0);
        break;
    case 3:
    case 8:
        fx_spawn_hit_spark_anim(o, 0, 0, 0);
        fx_spawn_hit_debris(o, 0, 0, 0);
        break;
    case 4:
        fx_spawn_hit_spark_anim(o, 0, 0, 0);
        fx_spawn_random_offset_task(o, 0, 0, 0, 1);
        fx_spawn_random_offset_task(o, 0, 0, 0, 1);
        fx_spawn_hit_flash(o, 0, 0, 0);
        break;
    default:
        return;
    case 9:
        fx_spawn_hit_spark_anim(o, 0, 0, 0);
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
