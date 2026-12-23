/* @unit 0c0c6094-0c0c6658 -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"

typedef struct {
    char p0[0x840];
    Joint m;
    char p8f0[0xDC0 - 0x8F0];
} FormMats;

typedef struct {
    char p0[0x300];
    FormMats forms[8];
    char p7100[0x71F1 - 0x300 - 8 * 0xDC0];
    signed char form;
    char p71f2[0x72D0 - 0x71F2];
} Player;

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void mdl_slot_set_model(void *, void *, int);
extern void obj_set_record_char(GameObject *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern float math_rand_float(void);
extern void fx_spawn_03(Vec3 *, signed char, int, float);

extern char g_players[];
#define PLAYER(n) ((Player *)(g_players + (unsigned short)((n)*0x72D0)))

void fx_update_kraken_bomb(GameObject *o);
void item_bomb_init_fuse_parts(GameObject *o, signed char kind);
void item_bomb_update_fuse(GameObject *o, signed char mode, signed char kind, float t);

void fx_spawn_kraken_bomb(GameObject *owner, signed char kind)
{
    GameObject *o;
    ObjPart *p;
    GameObject *ow;
    float dist, dy, y, vy, ay;

    if ((o = obj_create(1, 1, 3, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->kind = kind;
        o->visible = 1;
        o->flags = 31;
        if (owner->slot) {
            o->prio = 4;
        } else {
            o->prio = 2;
        }
        o->update = fx_update_kraken_bomb;
        thunk_math_mat_get_translate(&PLAYER(owner->slot)->forms[PLAYER(owner->slot)->form].m,
                                     &o->pos);
        o->pos.y += 30.0f;
        o->rot = owner->rot;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->owner = owner;
        o->hit_a = 2;
        o->hit_b = 2;
        obj_set_record_char(o, kind + 114);
        p = o->part[0];
        p->active = 1;
        p->flags = 15;
        obj_part_set_model(p, &g_res_item, 9);
        item_bomb_init_fuse_parts(o, 0);

        dist = g_fighter_distance - 80.0f;
        if (dist < 100.0f) {
            dist = 100.0f;
        }
        ow = owner->owner;
        dy = o->pos.y - ow->pos.y;
        if (dy < -100.0f) {
            dy = -100.0f;
        }
        if (dy > 200.0f) {
            dy = 200.0f;
        }
        o->vel.y = (200.0f - dy) / 10.0f + dist / 40.0f - 20.0f;
        if (o->vel.y < 0.0f) {
            o->vel.y = 0.0f;
        }
        if (o->vel.y > 30.0f) {
            o->vel.y = 30.0f;
        }
        o->acc.y = -0.75f;
        y = o->pos.y - ow->pos.y;
        if (y < -100.0f) {
            y = -100.0f;
        }
        vy = o->vel.y;
        ay = o->acc.y;
        o->count_b = 0;
        do {
            y += vy;
            vy += ay;
            o->count_b++;
        } while (vy > 0.0f || y > 0.0f);
        o->timer = o->count_b;
        o->vel.x = math_sin_angle16(o->rot.y) * (dist / (float)o->count_b);
        o->vel.z = math_cos_angle16(o->rot.y) * (dist / (float)o->count_b);
        o->acc.x = 0.0f;
        o->acc.z = 0.0f;
    }
}

void fx_update_kraken_bomb(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->pos.x += o->vel.x;
        o->pos.y += o->vel.y;
        o->pos.z += o->vel.z;
        o->vel.x += o->acc.x;
        o->vel.y += o->acc.y;
        o->vel.z += o->acc.z;
        item_bomb_update_fuse(o, 0, 1, (float)o->timer / (float)o->count_b);
        if (--o->timer == 0 || o->hit_count || o->ncontacts || o->nwalls) {
            o->state++;
            o->visible = 0;
            fx_spawn_03(&o->pos, o->slot, o->kind + 85, 0.5f);
        }
        break;
    case 1:
        o->state++;
    case 2:
        obj_destroy(o);
        break;
    }
}

void item_bomb_init_fuse_parts(GameObject *o, signed char kind)
{
    ObjPart *p;

    p = o->part[1];
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->active = 1;
    p->flags = 15;
    obj_part_set_model(p, &g_res_item, k_bomb_fuse_models[kind * 2]);

    p = o->part[2];
    p->vel.x = p->vel.y = p->vel.z = 0.0f;
    p->active = 0;
    p->flags = 0x21f;
    obj_part_set_model(p, &g_res_item, 15);
}

void item_bomb_update_fuse(GameObject *o, signed char mode, signed char kind, float t)
{
    ObjPart *p;
    float s;

    switch (mode) {
    case 1:
        o->part[1]->pos.y = (t + -1.0f) * 12.0f + 12.0f;
        break;
    case 2:
        o->part[1]->pos.y = (t + -1.0f) * 30.0f + -25.0f;
        break;
    case 0:
        o->part[1]->pos.y = (t + -1.0f) * 30.0f;
        break;
    }
    if (kind) {
        p = o->part[1];
        switch ((int)p->vel.x) {
        case 0:
            mdl_slot_set_model(&p->model, &g_res_item, k_bomb_fuse_models[mode * 2 + kind]);
            p->vel.x += 1.0f;
            break;
        }
        p = o->part[2];
        switch ((int)p->vel.x) {
        case 0:
            p->active = 1;
            if (mode == 0) {
                p->scale.x = p->scale.y = p->scale.z = 0.0f;
            } else {
                p->scale.x = p->scale.y = p->scale.z = 0.0f;
            }
            p->color.r = p->color.g = p->color.b = 1.0f;
            p->vel.y = 5.0f;
            p->vel.x += 1.0f;
        case 1:
            p->pos = o->part[1]->pos;
            if (mode == 1) {
                p->pos.y += 35.1999969f;
            } else {
                p->pos.y += 93.0f;
            }
            if (mode == 0) {
                s = 0.5f;
            } else {
                s = 0.299999982f;
            }
            p->scale.x += s;
            p->scale.y += s;
            p->scale.z += s;
            p->color.r += -0.199999988f;
            p->color.g += -0.199999988f;
            p->color.b += -0.199999988f;
            p->vel.y -= 1.0f;
            if (p->vel.y <= 0.0f) {
                p->active = 0;
                p->vel.x += 1.0f;
            }
            break;
        default:
            p->rot.y += ((unsigned int)(math_rand_float() * 255.0f) % 32) << 11;
            p->rot.y &= 0xFFFF;
            p->vel.x = 0.0f;
            break;
        }
    } else {
        (void)o->part[1]->vel.x;
        o->part[2]->active = 0;
    }
}
