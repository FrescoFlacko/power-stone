/* @unit 0c0b33fc-0c0b3d30 -extra=a=400 */
/* Gimmick 28: a heavy roller. When a fighter is thrown against its holder, it comes loose, rolls along X, drops
   off the edge, bounces once and breaks into five pieces. */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    signed char type, f1, model, f3, hit_a, hit_b, rec_index, gimmick, f8;
} StageRecView;
typedef struct Obj Obj;
struct Obj {
    unsigned char active; /* 0x000 */
    unsigned char visible; /* 0x001 */
    unsigned char cls;
    signed char slot; /* 0x003 */
    signed char kind; /* 0x004 */
    unsigned char prio; /* 0x005 */
    short flags; /* 0x006 */
    signed char state; /* 0x008 */
    signed char sub, step, step2;
    char pc[4];
    void (*update)(Obj *); /* 0x010 */
    char p14[0x1C - 0x14];
    Obj *owner; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    Vec3 vel; /* 0x038 */
    Vec3 acc; /* 0x044 */
    Vec3 scale; /* 0x050 */
    char p5c[0xEC - 0x5C];
    short timer, count_a, count_b, count_c; /* 0x0EC */
    char pf4[0x101 - 0xF4];
    signed char hit_a, hit_b, f103, f104, f105, f106, f107;
    char p108[0x118 - 0x108];
    int f118; /* 0x118 */
    char p11c[0x2D9 - 0x11C];
    signed char special_flag; /* 0x2D9 */
    char p2da[0x2E0 - 0x2DA];
    ObjPart *part[10]; /* 0x2E0 */
    StageRecView *rec; /* 0x308 */
    char p30c;
    signed char mode;
    signed char f30e; /* 0x30E */
    char p30f[0x315 - 0x30F];
    signed char f315; /* 0x315 */
};
typedef struct {
    char m[4];
} ModelBank;
typedef struct {
    float y, z;
} BouncePos;
extern void stage_gimmick_28_update_b(Obj *o);
extern int g_res_stage_c;
extern BouncePos k_gimmick_28_update_child_pos_b[];
void stage_gimmick_28_update_c(Obj *o);
void stage_gimmick_28_spawn_c(Obj *a);

void stage_gimmick_28_spawn_b(Obj *a, int n);
void stage_gimmick_28_update(Obj *o);

/* Gimmick 28: creates the invisible holder, which only waits for the hit, and the roller on it. */
void stage_gimmick_28_spawn(StageRecView *rec)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_GIMMICK, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->visible = 0;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS | DRAW_ROT_X;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_28_update;
        obj->kind = 15;
        obj->rec = rec;
        obj->f30e = rec->f1;
        obj->hit_a = rec->hit_a;
        obj->hit_b = rec->hit_b;
        obj->f105 = 1;
        obj->f106 = 1;
        obj->f107 = 0;
        stage_obj_load_layout_pos((GameObject *)obj);
        obj->scale = k_gimmick_28_scale;
        obj->vel = k_gimmick_28_vel;
        stage_gimmick_28_spawn_b(obj, 2);
        obj->pos = k_gimmick_28_pos[rec->model - 8];
        obj->rot = k_gimmick_28_rot;
    }
}

/* Gimmick 28: the holder. Its state 1 tells the roller to start (it looks at its owner). */
void stage_gimmick_28_update(Obj *obj)
{
    switch (obj->state) {
    case 0:
        if (obj_find_hitting_player((GameObject *)obj)) {
            obj->state++;
        }
        break;
    case 1:
        obj_destroy((GameObject *)obj);
        break;
    }
}

/* Gimmick 28: creates the roller. While it rests it is solid and hurts nobody. */
void stage_gimmick_28_spawn_b(Obj *parent, int index)
{
    Obj *obj;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_STAGE, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->update = stage_gimmick_28_update_b;
        obj->kind = 16;
        obj->f315 = 1;
        obj->rec = parent->rec;
        obj->f30e = parent->f30e;
        obj->hit_a = 49;
        obj->hit_b = 112;
        obj->f105 = 1;
        obj->f106 = 0;
        obj->f107 = 0;
        obj->special_flag = parent->rec->f8;
        obj->pos = parent->pos;
        obj->rot = parent->rot;
        obj->scale = k_gimmick_28_scale;
        obj->vel.x = 4.0f;
        obj->vel.y = -2.0f;
        obj->timer = 30;
        obj->count_b = 0;
        obj->owner = parent;
        obj_part_set_model(obj->part[0], &g_res_stage_b, parent->rec->model);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT | DRAW_ALPHA;
        obj->part[0]->color.a = 1.0f;
    }
}

/* Gimmick 28: rolls faster and moves along X */
void stage_gimmick_28_roll(Obj *obj)
{
    ObjPart *part;

    part = obj->part[0];
    part->rot.z -= (int)((unsigned char)(obj->count_a >> 8) * ANGLE_TURN / DEGREES_TURN);
    obj->pos.x +=
        628.318481f *
        ((int)((unsigned char)(obj->count_a >> 8) * ANGLE_TURN / DEGREES_TURN) / 65536.0f);
    if ((unsigned char)(obj->count_a >> 8) < 3) {
        obj->count_a += 32;
    }
}

/* Gimmick 28: spawns the impact rings */
void stage_gimmick_28_spawn_break_fx(Obj *obj)
{
    Vec3 pos;

    pos = obj->pos;
    pos.y -= 80.0f;
    fx_spawn_spark_rings(obj->slot, &pos, 2.0f, 150.0f);
}

/* Gimmick 28: the roller. Modes 0 to 2 rest until the holder was hit. In mode 20 it waits 60 frames, gets its
   attack record and rolls until x = -480 with growing speed. There it falls; the first impact shakes the camera
   and makes it bounce, at the second one it bursts. States 6 and later fade it out instead,
   but nothing leads there. */
void stage_gimmick_28_update_b(Obj *obj)
{
    Obj *owner;

    switch (obj->mode) {
    case 1:
    case 2:
        obj->mode = 0;
    case 0:
        owner = obj->owner;
        if (owner->state) {
            obj->mode = 20;
            obj->f106 = 1;
        }
        break;
    case 20:
        switch (obj->state) {
        case 0:
            obj->state++;
            obj->timer = 60;
        case 1:
            if (--obj->timer == 0) {
                obj->state++;
                obj_set_record((GameObject *)obj, 47);
                obj->f105 = 0;
                obj->count_a = 256;
                break;
            }
            break;
        case 2:
            stage_gimmick_28_roll(obj);
            if (obj->pos.x > -480.0f) {
                obj->state++;
            }
            break;
        case 3:
        case 4:
            if (obj->timer == 0) {
                stage_gimmick_28_roll(obj);
                obj->pos.y += obj->vel.y;
                obj->vel.y -= 1.0f;
                if (obj->pos.y + -80.0f <= 60.0f && obj->vel.y < 0.0f) {
                    obj->vel.y = 0.0f;
                    obj->pos.y = 140.0f;
                    stage_gimmick_28_spawn_break_fx(obj);
                    if (++obj->state == 4) {
                        cam_set_shake_ramp(30, 20);
                        obj->vel.y = 10.0f;
                        obj->timer = 1;
                    } else {
                        obj->timer = 60;
                    }
                }
            } else {
                obj->timer--;
            }
            break;
        case 5:
            stage_gimmick_28_spawn_c(obj);
            obj_destroy((GameObject *)obj);
            break;
        case 6:
            if ((obj->part[0]->color.a = obj->timer / 8.0f) <= 0.0f) {
                obj->part[0]->color.a = 0.0f;
                obj->part[0]->active = 0;
                obj->state++;
            }
            obj->timer--;
            break;
        default:
            obj_destroy((GameObject *)obj);
            break;
        }
        break;
    }
}

/* Gimmick 28: creates the five pieces, if the layout record names a debris model. */
void stage_gimmick_28_spawn_c(Obj *obj_a)
{
    Obj *obj;
    ObjPart *part;
    int i;

    if (obj_a->rec->f3 == -1) {
        return;
    }
    if ((obj = (Obj *)obj_create(OBJ_CLASS_FX, 1, 5, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = SLOT_NONE;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->step = 0;
        obj->step2 = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->pos = obj_a->pos;
        obj->rot = k_gimmick_28_rot;
        obj->scale = k_gimmick_28_scale;
        obj->f118 = 0;
        obj->update = stage_gimmick_28_update_c;
        for (i = 0; i < 5; i++) {
            part = obj->part[i];
            obj_part_set_model(part, &g_res_stage_c, obj_a->rec->f3 * 5 + i);
            part->active = 1;
            part->flags = DRAW_POS_ROT;
        }
        snd_play_stage_obj_se(g_stage_id, obj->slot, 4);
    }
}

/* Gimmick 28: the pieces fly apart in random directions while they turn, then disappear. */
void stage_gimmick_28_update_c(Obj *obj)
{
    ObjPart *part;
    ObjPart **parts;
    int i;
    int unused = 5;
    int z = 0;

    switch (obj->state) {
    case 0:
        for (i = z, parts = obj->part; i < 5; i++) {
            part = *parts++;
            part->vel.x = math_rand_next() % 10 - 5;
            part->vel.y = math_rand_next() % 5;
            part->vel.z = math_rand_next() % 10 - 5;
            math_vec3_normalize_fast(&part->vel);
            part->vel.x *= 10.0f;
            part->vel.y *= 10.0f;
            part->vel.z *= 10.0f;
            part->rot = k_gimmick_28_rot;
            part->rvel.y = 0x71C;
            continue;
        }
        obj->state++;
        break;
    case 1:
        for (i = z, parts = obj->part; i < 5; i++) {
            part = *parts++;
            part->pos.x += part->vel.x;
            part->pos.y += part->vel.y;
            part->pos.z += part->vel.z;
            if (0U) { /* no effect: steers SHC's registers */
                i++;
            }
            part->rot.y += part->rvel.y;
            continue;
        }
        if (++obj->timer > 15) {
            obj->state++;
        }
        break;
    default:
        obj_destroy((GameObject *)obj);
        break;
    }
}

/* Moves the texture of a model by a speed that grows by 0.1 a frame. Part 1 is the copy from which the texture is
   taken. */
void mdl_scroll_uv_by_speed(Obj *obj)
{
    ObjPart **parts;
    float u, v;

    mdl_vtx_iter_begin(((void *)parts[1]->model), ((void *)(parts = obj->part)[0]->model));
    obj->vel.x += 0.099999994f;
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_uv(&u, &v);
        v += obj->vel.x;
        mdl_vtx_set_uv(&u, &v);
    }
}

/* Gimmick 28: child part that follows a path, waits and fades */
void stage_gimmick_28_update_child(Obj *obj)
{
    Obj *owner = obj->owner;
    ObjPart *part;

    if (owner->state && obj->state != 5) {
        obj->state = 5;
    }
    mdl_scroll_uv_by_speed(obj);
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 30;
        part = obj->part[0];
        part->pos.z = *(float *)((char *)k_gimmick_28_update_child_pos_a +
                                 (signed char)((owner->rec->model - 8) * 12));
        part->rot.x = part->rot.y = 0;
        part->rot.z = ANGLE_90;
        part->scale.x = part->scale.z = 1.0f;
        part->scale.y = 0.5f;
        part->active = 1;
        part->color.a = 0.7f;
    case 1:
        part = obj->part[0];
        part->pos.x = k_gimmick_28_update_child_pos_b[30 - obj->timer].y;
        part->pos.y = k_gimmick_28_update_child_pos_b[30 - obj->timer].z;
        part->rot.z -= 546.13330f;
        part->scale.y += 0.016666666f;
        if (--obj->timer < 0) {
            obj->state += 2;
            obj->timer = 540;
        }
        break;
    case 3:
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 4:
        part = obj->part[0];
        if ((part->color.a -= 0.016666666f) <= 0.0f) {
            obj->state++;
        }
        break;
    case 5:
        obj_destroy((GameObject *)obj);
        break;
    }
}
