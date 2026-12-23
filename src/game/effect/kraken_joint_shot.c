/* @unit 0c0c571c-0c0c6094 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#define OWN_obj_set_record_char
#define OWN_pl_get_hit_count_of_opponent
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    signed char state;
    char pad[3];
    float dist;
} Work;
typedef struct {
    char p0[0x300];
    signed char f300;
    char p301[0x350 - 0x301];
    int f350;
    char p354[0x400 - 0x354];
    int f400;
    char p404[0x14A0 - 0x404];
} PlSubA;
typedef struct {
    char p0[0x90];
    int f90;
    char p94[0x6E0 - 0x94];
} PlSubB;
typedef struct Pl Pl;
struct Pl {
    char p0[3];
    signed char id; /* 0x003 */
    signed char kind; /* 0x004 */
    char p5[0x1C - 5];
    Pl *link; /* 0x01C */
    Vec3 pos; /* 0x020 */
    Rot3 rot; /* 0x02C */
    char p38[0x300 - 0x38];
    Joint mats[2][20]; /* 0x300 */
    PlSubA subA[2]; /* 0x1E80 */
    char p47c0[0x5580 - 0x1E80 - 2 * 0x14A0];
    PlSubB subB[2]; /* 0x5580 */
    char p6340[0x71F1 - 0x5580 - 2 * 0x6E0];
    signed char f71f1; /* 0x71F1 */
};
extern char g_players[];
#define PLAYER(n) ((Pl *)(g_players + (unsigned short)((n)*0x72D0)))
extern ResModel g_spr_bank_player_fx[2];
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_set_record_char(GameObject *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void fx_spawn_kraken_spin_rings(void *, char);
extern void fx_spawn_kraken_spinners(GameObject *, int);
extern char pl_get_hit_count_of_opponent(void *);


GameObject *fx_spawn_kraken_hook(Pl *pl, signed char kind)
{
    GameObject *o;
    ObjPart *p;
    Work *w;
    int i;

    if ((o = obj_create(1, 1, 3, 0)) != 0) {
        o->active = 1;
        o->slot = pl->id;
        o->visible = 1;
        o->flags = 31;
        if (pl->id)
            o->prio = 4;
        else
            o->prio = 2;
        o->update = fx_update_kraken_hook;
        thunk_math_mat_get_translate(&PLAYER(pl->id)->mats[PLAYER(pl->id)->f71f1][8], &o->pos);
        o->rot = pl->rot;
        o->owner = (GameObject *)pl;
        o->kind = kind;
        o->hit_a = 1;
        o->hit_b = 1;
        obj_set_record_char(o, o->kind * 3 + 120);
        for (i = 0; i < 3; i++) {
            p = o->part[i];
            p->active = 1;
            p->flags = 31;
            obj_part_set_model(p, &g_spr_bank_player_fx[pl->id], 0);
            o->part[i]->scale.x = o->part[i]->scale.y = o->part[i]->scale.z = 1.0f;
            switch (i) {
            case 0:
                p->model = pl->subA[pl->f71f1].f350;
                break;
            case 1:
                p->model = pl->subA[pl->f71f1].f400;
                break;
            case 2:
                p->model = pl->subB[pl->f71f1].f90;
                break;
            }
        }
        w = &(*(Work *)&o->rec);
        w->state = 1;
        return o;
    }
    return 0;
}

int fx_kraken_hook_has_hit_opponent(GameObject *o)
{
    int i;

    if (o->ncontacts) {
        for (i = 0; i < 5; i++) {
            if (o->contacts[i] == o->owner->owner)
                return 0;
        }
        return 1;
    }
    return 0;
}

void fx_kraken_hook_start_retract(GameObject *o, Work *w)
{
    w->state = 3;
    o->sub = 2;
    o->step = 0;
    o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 1;
}

void fx_update_kraken_hook(GameObject *o)
{
    Pl *pl = (Pl *)o->owner;
    Work *w = &(*(Work *)&o->rec);
    Vec3 v;
    int i, n;

    switch (o->state) {
    case 0:
        o->timer = 33;
        o->vel.y = 0.0f;
        o->vel.x = math_cos_angle16(0x14000 - o->rot.y) * 30.0f;
        o->vel.z = math_sin_angle16(0x14000 - o->rot.y) * 30.0f;
        o->scale.x = o->scale.y = o->scale.z = 2.0f;
        o->part[0]->rot.x = -0x4000;
        o->part[1]->rot.x = -0x4000;
        o->part[0]->rot.z = 0x4000;
        o->part[1]->rot.z = 0x4000;
        o->part[2]->rot.z = 0x4000;
        o->part[2]->pos.x += -10.0f;
        o->part[2]->pos.z += -5.0f;
        o->part[0]->rot.x += -0x4000;
        o->part[1]->rot.x += 0x4000;
        fx_spawn_kraken_spin_rings(o, 1);
        for (i = 0; i < 10; i++)
            fx_spawn_kraken_spinners(o, i);
        o->state++;
    case 1:
        if (pl->subA[pl->f71f1].f300 == 1) {
            w->state = 0;
            o->visible = 0;
            o->state = 2;
            o->step = 0;
            o->sub = 0;
            break;
        }
        switch (o->sub) {
        case 0:
            if (o->hit_count) {
                if (pl_get_hit_count_of_opponent(o)) {
                    o->sub = 3;
                    break;
                }
                o->hit_count = 0;
            }
            if (o->nwalls || fx_kraken_hook_has_hit_opponent(o)) {
                w->state = 2;
                o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 1;
                o->sub = 1;
                break;
            } else if (o->timer == 0) {
                fx_kraken_hook_start_retract(o, w);
                break;
            }
            o->pos.x += o->vel.x;
            o->pos.y += o->vel.y;
            o->pos.z += o->vel.z;
            o->timer--;
            break;
        case 1:
            if (w->state == 9) {
                fx_kraken_hook_start_retract(o, w);
                break;
            }
            switch (o->step) {
            case 0:
                o->timer = 4;
                o->step++;
            case 1:
                o->part[0]->rot.x += 0x1000;
                o->part[1]->rot.x += -0x1000;
                if (--o->timer == 0)
                    o->step++;
                break;
            }
            break;
        case 2:
            switch (o->step) {
            case 0:
                o->part[0]->rot.x = -0x4000;
                o->part[1]->rot.x = -0x4000;
                thunk_math_mat_get_translate(&PLAYER(pl->id)->mats[PLAYER(pl->id)->f71f1][8], &v);
                v.x -= o->pos.x;
                v.y -= o->pos.y;
                v.z -= o->pos.z;
                w->dist = _builtin_sqrtf(math_pow_float(v.x, 2.0f) + math_pow_float(v.z, 2.0f));
                w->dist = _builtin_sqrtf(math_pow_float(v.y, 2.0f) + math_pow_float(w->dist, 2.0f));
                o->rot.y = -math_atan2_angle16(v.z, v.x) - 0x4000;
                if ((o->timer = (short)(w->dist / 40.0f)) == 0) {
                    thunk_math_mat_get_translate(&PLAYER(pl->id)->mats[PLAYER(pl->id)->f71f1][8],
                                                 &o->pos);
                    w->state = 0;
                    o->state = 2;
                    o->step = 0;
                    o->sub = 0;
                    break;
                }
                o->vel.x = v.x / (float)o->timer;
                o->vel.y = v.y / (float)o->timer;
                o->vel.z = v.z / (float)o->timer;
                o->step++;
            case 1:
                if (--o->timer == 0) {
                    thunk_math_mat_get_translate(&PLAYER(pl->id)->mats[PLAYER(pl->id)->f71f1][8],
                                                 &o->pos);
                    w->state = 0;
                    o->state = 2;
                    o->step = 0;
                    o->sub = 0;
                    break;
                }
                o->pos.x += o->vel.x;
                o->pos.y += o->vel.y;
                o->pos.z += o->vel.z;
                break;
            }
            break;
        case 3:
            if (w->state == 9) {
                fx_kraken_hook_start_retract(o, w);
                break;
            }
            switch (o->step) {
            case 0:
                o->hit_count = 0;
                o->timer = 60;
                o->count_a = 15;
                o->count_b = 1;
                o->count_c = 0;
                o->scale.x = o->scale.y = o->scale.z = 4.0f;
                {
                    ObjPart **parts = o->part;
                    ObjPart *p0, *p1, *p2;

                    p0 = parts[0];
                    p1 = parts[1];
                    p2 = parts[2];
                    p0->scale.x = p0->scale.y = p0->scale.z = p1->scale.x = p1->scale.y =
                        p1->scale.z = p2->scale.x = p2->scale.y = p2->scale.z = 0.5f;
                    if (0U) {
                        if (p0 == p1 || p1 == p2) {
                            return;
                        }
                        if (p0 && parts) {
                            return;
                        }
                    }
                }
                if (pl->link->kind != 10) {
                    thunk_math_mat_get_translate(
                        &PLAYER(pl->link->id)->mats[PLAYER(pl->link->id)->f71f1][0], &v);
                    v.x -= math_sin_angle16(o->rot.y) * 60.0f;
                    v.z -= math_cos_angle16(o->rot.y) * 60.0f;
                    v.x -= o->pos.x;
                    v.y -= o->pos.y;
                    v.z -= o->pos.z;
                    pl->link->pos.x -= v.x;
                    pl->link->pos.y -= v.y;
                    pl->link->pos.z -= v.z;
                }
                o->step++;
            case 1:
                if (--o->count_a == 0) {
                    obj_set_record_char(o, o->kind * 3 + (signed char)o->count_b + 120);
                    o->count_a = 15;
                    o->count_b++;
                    if (o->count_b >= 3)
                        o->step++;
                }
                break;
            default:
                if (pl_get_hit_count_of_opponent(o))
                    fx_kraken_hook_start_retract(o, w);
                break;
            }
            n = o->count_c;
            if (n > 7)
                n = 15 - n;
            o->part[0]->rot.x = -0x4000 - n * 0x888;
            o->part[1]->rot.x = -0x4000 + n * 0x888;
            if (--o->count_c < 0)
                o->count_c = 14;
            if (--o->timer <= 0)
                fx_kraken_hook_start_retract(o, w);
            break;
        }
        thunk_math_mat_get_translate(&PLAYER(pl->id)->mats[PLAYER(pl->id)->f71f1][8], &v);
        v.x -= o->pos.x;
        v.y -= o->pos.y;
        v.z -= o->pos.z;
        w->dist = _builtin_sqrtf(math_pow_float(v.x, 2.0f) + math_pow_float(v.z, 2.0f));
        w->dist = _builtin_sqrtf(math_pow_float(v.y, 2.0f) + math_pow_float(w->dist, 2.0f));
        break;
    case 2:
        w->state = 0;
        o->state++;
        o->visible = 0;
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}
