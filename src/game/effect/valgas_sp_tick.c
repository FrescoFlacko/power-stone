/* @unit 0c03f434-0c03fab4 -macsave=1 -extra=a=400 */
#define OWN_g_res_kyoutsuu
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

typedef struct {
    char p0[0xDC0];
} Seg;
typedef struct {
    char p0[0x300];
    Seg seg[7]; /* 0x0300 */
    char p6340[0x71F3 - 0x6340];
    signed char f71f3; /* 0x71F3 */
} Player;
extern char g_res_kyoutsuu[];
extern void math_mat_transform_point(Vec3 *, Joint *);
extern void obj_destroy(GameObject *o);
typedef struct {
    short a, b;
    unsigned short c;
} Entry;
extern ResModel g_spr_bank_player_fx[2];
extern Entry k_valgas_sp_defs[6];
extern void obj_part_change_model(ObjPart *part, void *res, char id);
extern float math_rand_float(void);
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void fx_emit_part_valgas_sp(GameObject *o)
{
    ObjPart *p;
    signed char n;
    int r;

    if (--o->count_a != 0)
        return;
    p = o->part[o->timer];
    if (p->active) {
        o->count_a = 1;
        return;
    } else {
    }
    o->count_a = o->count_b;
    p->active = 1;
    n = 0;
    if (!RAND(4))
        n = 1;
    r = RAND(16);
    if (k_valgas_sp_defs[o->rot.x].c > r)
        n += 2;
    obj_part_change_model(p, &g_spr_bank_player_fx[o->slot], n + 34);
    p->flags = 31;
    if (n & 1) {
        p->flags |= 0x200;
        *(Vec3 *)&p->color.r = k_valgas_sp_burst_color[RAND(4)];
    }
    p->scale = k_valgas_sp_init_scale_one;
    p->rot.z = (int)((float)RAND(16) * 1474560.0f / 360.0f);
    o->timer = (o->timer + 1) % 9;
    p->rvel.x = n;
    p->vel.y = 0.0f;
    p->rvel.z = (RAND(4) + 1) * 182;
    if (RAND(2))
        p->rvel.z = -p->rvel.z;
}

int fx_shrink_parts_valgas_sp(GameObject *o)
{
    ObjPart *p;
    int i, cnt;

    cnt = 0;
    for (i = 0; i < 9; i++) {
        p = o->part[i];
        if (p->active) {
            cnt++;
            if (p->rvel.x & 1) {
                *(Vec3 *)&p->color.r = k_valgas_sp_burst_color[RAND(4)];
            }
            p->scale.x -= 0.099999994f;
            p->scale.y -= 0.099999994f;
            if (p->scale.y <= 0.0f)
                p->active = 0;
        }
    }
    return cnt;
}

void fx_tick_valgas_sp(GameObject *o)
{
    ObjPart *p;
    Player *pl = (Player *)o->owner;

    o->pos.x = 0.0f;
    o->pos.y = 30.0f;
    o->pos.z = 30.0f;
    math_mat_transform_point(&o->pos, (Joint *)&pl->seg[pl->f71f3]);
    switch (o->state) {
    case 0:
        fx_emit_part_valgas_sp(o);
        fx_shrink_parts_valgas_sp(o);
        if (--o->count_c == 0) {
            o->rot.x++;
            if ((o->count_c = k_valgas_sp_defs[o->rot.x].a) == 0)
                o->state++;
            else
                o->count_b = k_valgas_sp_defs[o->rot.x].b;
        }
        p = o->part[9];
        *(Vec3 *)&p->color.r = k_valgas_sp_burst_color[RAND(4)];
        if (p->rvel.x == 0) {
            p->scale.x += 0.049999997f;
            if ((p->scale.y += 0.049999997f) >= p->vel.x) {
                p->scale.x = p->scale.y = p->vel.x;
                p->rvel.x ^= 1;
                p->vel.x -= 0.389999986f;
            }
        } else {
            p->scale.x -= 0.049999997f;
            if ((p->scale.y -= 0.049999997f) <= p->vel.x) {
                p->scale.x = p->scale.y = p->vel.x;
                p->rvel.x ^= 1;
                p->vel.x += 0.399999976f;
                if (p->vel.x >= 1.0f)
                    p->vel.x = 1.0f;
            }
        }
        break;
    case 1:
        p = o->part[9];
        if (p->active) {
            *(Vec3 *)&p->color.r = k_valgas_sp_burst_color[RAND(4)];
            p->scale.x -= 0.099999994f;
            p->scale.y -= 0.099999994f;
            if (p->scale.y <= 0.0f) {
                p->scale.x = p->scale.y = 0.0f;
                p->active = 0;
            }
        }
        if (fx_shrink_parts_valgas_sp(o) == 0 && p->active == 0) {
            o->state++;
            o->timer = 8;
        }
        break;
    case 2:
        if (--o->timer == 0) {
            o->state++;
            o->timer = 0;
            p = o->part[9];
            p->scale = k_valgas_sp_init_scale_zero;
            p->active = 1;
            p->flags = 0x211;
            *(Vec3 *)&p->color.r = k_valgas_sp_init_scale_one;
            obj_part_change_model(p, &g_res_kyoutsuu, o->timer + 112);
            o->timer = (o->timer + 1) % 3;
        }
        break;
    case 3:
        p = o->part[9];
        obj_part_change_model(p, &g_res_kyoutsuu, o->timer * 2 + 112);
        o->timer = (o->timer + 1) % 3;
        p->scale.x += 0.099999994f;
        p->scale.y += 0.099999994f;
        p->color.r -= 0.099999994f;
        p->color.g -= 0.099999994f;
        p->color.b -= 0.099999994f;
        if (p->color.b <= 0.0f)
            o->state++;
        break;
    case 4:
        obj_destroy(o);
        break;
    }
}
