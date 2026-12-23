/* @unit 0c048c18-0c049288 -macsave=1 -extra=a=400 */

#define OWN_g_res_kyoutsuu
#include "game/globals.h"

typedef struct {
    signed char f0;
    signed char f1;
    signed char f2;
    signed char f3;
} PartSub;

typedef struct {
    signed char count;
    signed char flag;
} FxMeta;

extern int g_res_kyoutsuu;
extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_part_change_model(ObjPart *, void *, signed char);
extern void snd_play_side_se(int, int);
extern float math_rand_float(void);

void fx_tick_impact_burst(GameObject *o);

void fx_spawn_impact_burst(Vec3 *pos, float scale, signed char flag)
{
    GameObject *o;
    FxMeta *meta;
    int i, count;

    if (g_game_state.f16b >= 4) {
        return;
    }
    g_game_state.f16b++;
    if (flag) {
        count = (unsigned int)(math_rand_float() * 255.0f) % 2 + 3;
    } else {
        count = (g_game_state.frame & 1) + 1;
    }
    if ((o = obj_create(5, 1, count + 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->flags = 49;
        o->prio = 1;
        o->update = fx_tick_impact_burst;
        o->slot = 2;
        o->pos = *pos;
        o->attach_mtx = 0;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->scale.x = o->scale.y = o->scale.z = scale * 1.0f;
        meta = &(*(FxMeta *)&o->rec);
        meta->count = count;
        meta->flag = flag;
        obj_part_set_model(o->part[0], &g_res_kyoutsuu, 72);
        o->part[0]->active = 1;
        o->part[0]->flags = 0x219;
        o->part[0]->color.a = 1.0f;
        o->part[0]->color.r = 1.0f;
        o->part[0]->color.g = 1.0f;
        o->part[0]->color.b = 1.0f;
        o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 1.0f;
        o->part[0]->rot.z = ((unsigned int)(math_rand_float() * 255.0f) % 16) << 12;
        o->part[0]->pos.z = 100.0f;
        for (i = 1; i < meta->count + 1; i++) {
            obj_part_set_model(o->part[i], &g_res_kyoutsuu, 33);
            o->part[i]->active = 0;
            o->part[i]->flags = 0x619;
            o->part[i]->color.a = 1.0f;
            o->part[i]->color.r = 0.0f;
            o->part[i]->color.g = 0.0f;
            o->part[i]->color.b = 0.0f;
            o->part[i]->scale.x = o->part[i]->scale.y = o->part[i]->scale.z = 0.099999994f;
            o->part[i]->rot.z = ((unsigned int)(math_rand_float() * 255.0f) % 16) << 12;
            o->part[i]->pos.z = 90.0f;
        }
    }
}

void fx_spawn_impact_burst_kind0(Vec3 *pos, float scale)
{
    fx_spawn_impact_burst(pos, scale, 0);
}

void fx_spawn_impact_burst_kind1(Vec3 *pos, float scale)
{
    fx_spawn_impact_burst(pos, scale, 1);
}

void fx_tick_impact_burst(register GameObject *o)
{
    FxMeta *meta;
    ObjPart *p;
    PartSub *st;
    int i;
    int alive;

    meta = &(*(FxMeta *)&o->rec);
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 4;
        o->count_a = 0;
        for (i = 1; i < meta->count + 1; i++) {
            p = o->part[i];
            st = &(*(PartSub *)&p->rot);
            p->pos.x +=
                (float)((unsigned int)(math_rand_float() * 255.0f) % 40 - 20.0f) * o->scale.x;
            p->pos.y +=
                (float)((unsigned int)(math_rand_float() * 255.0f) % 20 - 10.0f) * o->scale.y;
            st->f2 = (unsigned int)(math_rand_float() * 255.0f) % 4;
            st->f1 = 0;
            st->f0 = 2;
            st->f3 = 0;
        }
        if (meta->flag) {
            int se;
            if (o->scale.x <= 0.299999982f) {
                se = 32;
            } else if (o->scale.x <= 0.599999964f) {
                se = 33;
            } else {
                se = 34;
            }
            snd_play_side_se(o->slot, se);
        }
    case 1:
        p = o->part[0];
        alive = 0;
        if (p->active) {
            alive++;
            if (--o->timer == 0) {
                o->timer = 4;
                if (++o->count_a <= 7) {
                    obj_part_change_model(p, &g_res_kyoutsuu, o->count_a + 72);
                } else {
                    p->active = 0;
                }
            }
            if (p->active && o->count_a >= 4) {
                p->color.r -= 0.0625f;
                p->color.g -= 0.0625f;
                p->color.b -= 0.0625f;
            }
        }
        for (i = 1; i < meta->count + 1; i++) {
            p = o->part[i];
            st = &(*(PartSub *)&p->rot);
            if (!st->f2 && !st->f3) {
                p->scale.x += 0.049999997f;
                p->scale.y += 0.049999997f;
                p->scale.z += 0.049999997f;
                p->pos.y += 0.5f;
                alive++;
                if (--st->f0 == 0) {
                    st->f0 = 2;
                    if (++st->f1 <= 15) {
                        obj_part_change_model(p, &g_res_kyoutsuu, st->f1 + 33);
                    } else {
                        p->active = 0;
                        st->f3 = 1;
                    }
                }
                if (st->f1 <= 12) {
                    p->color.a = ((float)st->f1 * 2.0f - (float)st->f0 + 2.0f) / 24.0f;
                } else {
                    p->color.a = ((float)st->f0 + (16.0f - (float)st->f1) * 2.0f + -2.0f) / 8.0f;
                }
            } else if (!st->f3 && st->f2) {
                if (--st->f2 == 0) {
                    p->active = 1;
                }
            }
        }
        if (alive == 0) {
            o->state++;
        }
        break;
    case 2:
        g_game_state.f16b--;
        obj_destroy(o);
        break;
    }
}
