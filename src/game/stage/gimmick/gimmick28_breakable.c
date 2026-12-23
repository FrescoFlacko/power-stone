/* @unit 0c0b33fc-0c0b3d30 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    signed char f0, f1, f2, f3, f4, f5, f6, f7, f8;
} StageRecView;
typedef struct Obj Obj;
struct Obj {
    unsigned char active; /* 0x000 */
    unsigned char visible; /* 0x001 */
    unsigned char cls;
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    unsigned char prio; /* 0x005 */
    short flags; /* 0x006 */
    signed char state; /* 0x008 */
    signed char f9, fa, fb;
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
    short fec, fee, ff0, ff2; /* 0x0EC */
    char pf4[0x101 - 0xF4];
    signed char f101, f102, f103, f104, f105, f106, f107;
    char p108[0x118 - 0x108];
    int f118; /* 0x118 */
    char p11c[0x2D9 - 0x11C];
    signed char f2d9; /* 0x2D9 */
    char p2da[0x2E0 - 0x2DA];
    ObjPart *part[10]; /* 0x2E0 */
    StageRecView *rec; /* 0x308 */
    char p30c;
    signed char f30d;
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

void stage_gimmick_28_spawn(StageRecView *rec)
{
    Obj *o;

    if ((o = (Obj *)obj_create(4, 1, 0, 0)) != 0) {
        o->active = 1;
        o->visible = 0;
        o->id = 2;
        o->flags = 3;
        o->prio = 25;
        o->state = 0;
        o->f9 = 0;
        o->update = stage_gimmick_28_update;
        o->kind = 15;
        o->rec = rec;
        o->f30e = rec->f1;
        o->f101 = rec->f4;
        o->f102 = rec->f5;
        o->f105 = 1;
        o->f106 = 1;
        o->f107 = 0;
        stage_obj_load_layout_pos((GameObject *)o);
        o->scale = k_gimmick_28_scale;
        o->vel = k_gimmick_28_vel;
        stage_gimmick_28_spawn_b(o, 2);
        o->pos = k_gimmick_28_pos[rec->f2 - 8];
        o->rot = k_gimmick_28_rot;
    }
}

void stage_gimmick_28_update(Obj *o)
{
    switch (o->state) {
    case 0:
        if (obj_find_hitting_player((GameObject *)o)) {
            o->state++;
        }
        break;
    case 1:
        obj_destroy((GameObject *)o);
        break;
    }
}

void stage_gimmick_28_spawn_b(Obj *a, int n)
{
    Obj *o;

    if ((o = (Obj *)obj_create(2, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->id = 2;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->f9 = 0;
        o->update = stage_gimmick_28_update_b;
        o->kind = 16;
        o->f315 = 1;
        o->rec = a->rec;
        o->f30e = a->f30e;
        o->f101 = 49;
        o->f102 = 112;
        o->f105 = 1;
        o->f106 = 0;
        o->f107 = 0;
        o->f2d9 = a->rec->f8;
        o->pos = a->pos;
        o->rot = a->rot;
        o->scale = k_gimmick_28_scale;
        o->vel.x = 4.0f;
        o->vel.y = -2.0f;
        o->fec = 30;
        o->ff0 = 0;
        o->owner = a;
        obj_part_set_model(o->part[0], &g_res_stage_b, a->rec->f2);
        o->part[0]->active = 1;
        o->part[0]->flags = 0x40F;
        o->part[0]->color.a = 1.0f;
    }
}

void stage_gimmick_28_roll(Obj *o)
{
    ObjPart *p;

    p = o->part[0];
    p->rot.z -= (int)((unsigned char)(o->fee >> 8) * 65536.0f / 360.0f);
    o->pos.x += 628.318481f * ((int)((unsigned char)(o->fee >> 8) * 65536.0f / 360.0f) / 65536.0f);
    if ((unsigned char)(o->fee >> 8) < 3) {
        o->fee += 32;
    }
}

void stage_gimmick_28_spawn_break_fx(Obj *o)
{
    Vec3 v;

    v = o->pos;
    v.y -= 80.0f;
    fx_spawn_spark_rings(o->id, &v, 2.0f, 150.0f);
}

void stage_gimmick_28_update_b(Obj *o)
{
    Obj *q;

    switch (o->f30d) {
    case 1:
    case 2:
        o->f30d = 0;
    case 0:
        q = o->owner;
        if (q->state) {
            o->f30d = 20;
            o->f106 = 1;
        }
        break;
    case 20:
        switch (o->state) {
        case 0:
            o->state++;
            o->fec = 60;
        case 1:
            if (--o->fec == 0) {
                o->state++;
                obj_set_record((GameObject *)o, 47);
                o->f105 = 0;
                o->fee = 256;
                break;
            }
            break;
        case 2:
            stage_gimmick_28_roll(o);
            if (o->pos.x > -480.0f) {
                o->state++;
            }
            break;
        case 3:
        case 4:
            if (o->fec == 0) {
                stage_gimmick_28_roll(o);
                o->pos.y += o->vel.y;
                o->vel.y -= 1.0f;
                if (o->pos.y + -80.0f <= 60.0f && o->vel.y < 0.0f) {
                    o->vel.y = 0.0f;
                    o->pos.y = 140.0f;
                    stage_gimmick_28_spawn_break_fx(o);
                    if (++o->state == 4) {
                        cam_set_shake_ramp(30, 20);
                        o->vel.y = 10.0f;
                        o->fec = 1;
                    } else {
                        o->fec = 60;
                    }
                }
            } else {
                o->fec--;
            }
            break;
        case 5:
            stage_gimmick_28_spawn_c(o);
            obj_destroy((GameObject *)o);
            break;
        case 6:
            if ((o->part[0]->color.a = o->fec / 8.0f) <= 0.0f) {
                o->part[0]->color.a = 0.0f;
                o->part[0]->active = 0;
                o->state++;
            }
            o->fec--;
            break;
        default:
            obj_destroy((GameObject *)o);
            break;
        }
        break;
    }
}

void stage_gimmick_28_spawn_c(Obj *a)
{
    Obj *o;
    ObjPart *p;
    int i;

    if (a->rec->f3 == -1) {
        return;
    }
    if ((o = (Obj *)obj_create(5, 1, 5, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->id = 2;
        o->flags = 1;
        o->prio = 25;
        o->state = 0;
        o->f9 = 0;
        o->fa = 0;
        o->fb = 0;
        o->fec = 0;
        o->fee = 0;
        o->pos = a->pos;
        o->rot = k_gimmick_28_rot;
        o->scale = k_gimmick_28_scale;
        o->f118 = 0;
        o->update = stage_gimmick_28_update_c;
        for (i = 0; i < 5; i++) {
            p = o->part[i];
            obj_part_set_model(p, &g_res_stage_c, a->rec->f3 * 5 + i);
            p->active = 1;
            p->flags = 15;
        }
        snd_play_stage_obj_se(g_stage_id, o->id, 4);
    }
}

void stage_gimmick_28_update_c(Obj *o)
{
    ObjPart *p;
    ObjPart **pp;
    int i;
    int n = 5;
    int z = 0;

    switch (o->state) {
    case 0:
        for (i = z, pp = o->part; i < 5; i++) {
            p = *pp++;
            p->vel.x = math_rand_next() % 10 - 5;
            p->vel.y = math_rand_next() % 5;
            p->vel.z = math_rand_next() % 10 - 5;
            math_vec3_normalize_fast(&p->vel);
            p->vel.x *= 10.0f;
            p->vel.y *= 10.0f;
            p->vel.z *= 10.0f;
            p->rot = k_gimmick_28_rot;
            p->rvel.y = 0x71C;
            continue;
        }
        o->state++;
        break;
    case 1:
        for (i = z, pp = o->part; i < 5; i++) {
            p = *pp++;
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y;
            p->pos.z += p->vel.z;
            if (0U) {
                i++;
            }
            p->rot.y += p->rvel.y;
            continue;
        }
        if (++o->fec > 15) {
            o->state++;
        }
        break;
    default:
        obj_destroy((GameObject *)o);
        break;
    }
}

void mdl_scroll_uv_by_speed(Obj *o)
{
    ObjPart **pp;
    float u, v;

    mdl_vtx_iter_begin(((void *)pp[1]->model), ((void *)(pp = o->part)[0]->model));
    o->vel.x += 0.099999994f;
    while (mdl_vtx_iter_next() == 0) {
        mdl_vtx_get_uv(&u, &v);
        v += o->vel.x;
        mdl_vtx_set_uv(&u, &v);
    }
}

void stage_gimmick_28_update_child(Obj *o)
{
    Obj *owner = o->owner;
    ObjPart *p;

    if (owner->state && o->state != 5) {
        o->state = 5;
    }
    mdl_scroll_uv_by_speed(o);
    switch (o->state) {
    case 0:
        o->state++;
        o->fec = 30;
        p = o->part[0];
        p->pos.z = *(float *)((char *)k_gimmick_28_update_child_pos_a + (signed char)((owner->rec->f2 - 8) * 12));
        p->rot.x = p->rot.y = 0;
        p->rot.z = 0x4000;
        p->scale.x = p->scale.z = 1.0f;
        p->scale.y = 0.5f;
        p->active = 1;
        p->color.a = 0.7f;
    case 1:
        p = o->part[0];
        p->pos.x = k_gimmick_28_update_child_pos_b[30 - o->fec].y;
        p->pos.y = k_gimmick_28_update_child_pos_b[30 - o->fec].z;
        p->rot.z -= 546.13330f;
        p->scale.y += 0.016666666f;
        if (--o->fec < 0) {
            o->state += 2;
            o->fec = 540;
        }
        break;
    case 3:
        if (--o->fec == 0) {
            o->state++;
        }
        break;
    case 4:
        p = o->part[0];
        if ((p->color.a -= 0.016666666f) <= 0.0f) {
            o->state++;
        }
        break;
    case 5:
        obj_destroy((GameObject *)o);
        break;
    }
}
