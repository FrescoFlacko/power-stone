/* @unit 0c0b7998-0c0b8460 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern float math_rand_float(void);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern int math_atan_angle16(float t);
extern float math_signed_sqrt(float v);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void obj_set_record_char(GameObject *o, int n);
extern int game_should_end_effects(void);
extern void fx_spawn_impact_burst_kind1(Vec3 *pos, float size);
void fx_update_08(GameObject *o);

void fx08_init_charge_particle(ObjPart *q)
{
    float r;

    q->rot.x = (int)((float)((unsigned)(math_rand_float() * 255.0f) % 36 * 10) * 65536.0f / 360.0f);
    q->rot.y = (int)((float)((unsigned)(math_rand_float() * 255.0f) % 36 * 10) * 65536.0f / 360.0f);
    q->rot.z = 0;
    r = (float)((unsigned)(math_rand_float() * 255.0f) % 200) + 50.0f;
    q->pos.x = -(math_cos_angle16(0x14000 - q->rot.y) * math_sin_angle16(0x14000 - q->rot.x) * r);
    q->pos.z = -(math_sin_angle16(0x14000 - q->rot.y) * math_sin_angle16(0x14000 - q->rot.x) * r);
    q->pos.y = math_cos_angle16(0x14000 - q->rot.x) * r;
    q->frame = (unsigned)(math_rand_float() * 255.0f) % 10 + 10;
    q->vel.x = -q->pos.x / q->frame;
    q->vel.z = -q->pos.z / q->frame;
    q->vel.y = -q->pos.y / q->frame;
    q->scale.x = 1.0f;
    q->scale.y = 1.0f;
    q->scale.z = 1.0f;
}

void fx_spawn_08(GameObject *owner, signed char kind)
{
    GameObject *o;
    int i, j;
    signed char *w;
    Vec3 unused;

    switch (kind) {
    case 0:
        if ((o = obj_create(5, 1, 10, 0)) != 0) {
            o->active = 1;
            o->slot = owner->slot;
            o->visible = 1;
            o->flags = 15;
            o->prio = 25;
            o->update = fx_update_08;
            o->rot = owner->rot;
            thunk_math_mat_get_translate(PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form],
                                         &o->pos);
            for (i = 0; i < 10; i++) {
                o->part[i]->active = 1;
                o->part[i]->flags = 31;
                obj_part_set_model(o->part[i], SPR(owner->slot), 4);
                fx08_init_charge_particle(o->part[i]);
            }
            o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 1;
            o->owner = owner;
            o->timer = 65;
        }
        break;
    case 1:
    case 2:
        for (i = 0; i < 20; i++) {
            if ((o = obj_create(1, 1, 2, 0)) != 0) {
                o->active = 1;
                o->slot = owner->slot;
                o->visible = 1;
                o->flags = 15;
                o->prio = 25;
                o->update = fx_update_08;
                o->scale.x = o->scale.y = o->scale.z = 2.0f;
                thunk_math_mat_get_translate(
                    PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form], &o->pos);
                for (j = 0; j < 2; j++) {
                    if (j == 0) {
                        o->part[j]->active = 1;
                    } else {
                        o->part[j]->active = 0;
                    }
                    o->part[j]->flags = 31;
                    obj_part_set_model(o->part[j], SPR(owner->slot), j);
                    o->part[j]->scale.x = o->part[j]->scale.y = o->part[j]->scale.z = 1.0f;
                }
                o->owner = owner;
                if (kind == 1) {
                    if (i < 10) {
                        o->rot.x = 0;
                        o->rot.y = (int)((float)(i * 36) * 65536.0f / 360.0f);
                    } else if (i < 16) {
                        o->rot.x = -5461;
                        o->rot.y = (int)((float)((i - 10) * 60) * 65536.0f / 360.0f);
                    } else {
                        o->rot.x = -9102;
                        o->rot.y = (int)((float)((i - 16) * 90) * 65536.0f / 360.0f);
                    }
                } else {
                    if (i < 6) {
                        o->rot.x = 0;
                        o->rot.y = (int)((float)(i * 60) * 65536.0f / 360.0f);
                    } else if (i < 10) {
                        o->rot.x = -5461;
                        o->rot.y = (int)((float)((i - 6) * 90) * 65536.0f / 360.0f);
                    } else if (i < 13) {
                        o->rot.x = -9102;
                        o->rot.y = (int)((float)((i - 10) * 120) * 65536.0f / 360.0f);
                    } else if (i < 17) {
                        o->rot.x = 5461;
                        o->rot.y = (int)((float)((i - 13) * 90) * 65536.0f / 360.0f);
                    } else {
                        o->rot.x = 9102;
                        o->rot.y = (int)((float)((i - 17) * 120) * 65536.0f / 360.0f);
                    }
                }
                o->rot.z = 0;
                o->vel.x = math_cos_angle16(0x14000 - o->rot.y) *
                           math_sin_angle16(0x14000 - o->rot.x) * 35.0f;
                o->vel.z = math_sin_angle16(0x14000 - o->rot.y) *
                           math_sin_angle16(0x14000 - o->rot.x) * 35.0f;
                o->vel.y = -(math_cos_angle16(0x14000 - o->rot.x) * 35.0f);
                o->hit_a = 1;
                o->hit_b = 1;
                obj_set_record_char(o, 116);
                o->timer = 0;
                w = ((signed char *)&o->rec);
                w[0] = 15;
                w[1] = 0;
                o->count_c = i;
                o->state = kind;
            }
        }
        break;
    }
}

void fx08_gather_particles(GameObject *o)
{
    int i;

    thunk_math_mat_get_translate(PLAYER(o->slot)->body[PLAYER(o->slot)->power_form], &o->pos);
    for (i = 0; i < 10; i++) {
        if (--o->part[i]->frame < 0.0f) {
            fx08_init_charge_particle(o->part[i]);
        }
        o->part[i]->pos.x += o->part[i]->vel.x;
        o->part[i]->pos.z += o->part[i]->vel.z;
        o->part[i]->pos.y += o->part[i]->vel.y;
    }
    if (--o->timer == 0 || ((Fighter *)o->owner)->state_id != 11) {
        o->state = 5;
    }
}

void fx08_fly_to_opponent(GameObject *o)
{
    Vec3 d;
    float x, z;
    int a;
    signed char *w;

    w = ((signed char *)&o->rec);
    if (w[0]) {
        if ((w[0] + o->count_c) % 10 == 0) {
            o->part[1]->active = 1;
            o->part[1]->scale.x += 0.099999994f;
            o->part[1]->scale.y += 0.099999994f;
            o->part[1]->scale.z += 0.099999994f;
        } else {
            o->part[1]->active = 0;
        }
        if (--w[0] == 0) {
            o->part[1]->scale.x = 1.1999999f;
            o->part[1]->scale.y = 1.1999999f;
            o->part[1]->scale.z = 0.7f;
        }
    } else {
        if ((++w[1] + o->count_c) & 3) {
            o->part[1]->active = 0;
        } else {
            o->part[1]->active = 1;
        }
    }
    if (o->timer >= 7 && o->timer < 40) {
        thunk_math_mat_get_translate(PLAYER(1 - o->slot)->body[PLAYER(1 - o->slot)->power_form],
                                     &d);
        d.x -= o->pos.x;
        d.y -= o->pos.y;
        d.z -= o->pos.z;
        if (d.x == 0.0f) {
            d.x = 1e-6f;
        }
        a = math_atan_angle16(-d.z / d.x) & 0xFFFF;
        if (d.x < 0.0f) {
            a += 0x8000;
        }
        a = (unsigned short)(a + 0x4000);
        a = (unsigned short)(a - o->rot.y);
        if (a & 0x8000) {
            a |= 0xFFFF0000;
        }
        if (a > 0) {
            a = 546;
        } else {
            a = -546;
        }
        o->rot.y = (unsigned short)(o->rot.y + a);
        a = math_atan_angle16(-math_signed_sqrt((x = d.x) * x + (z = d.z) * z) / d.y);
        if (d.y < 0.0f) {
            a += 0x8000;
        }
        a = (unsigned short)(a + 0x4000);
        a = -a;
        a = (unsigned short)(a - o->rot.x);
        if (a & 0x8000) {
            a |= 0xFFFF0000;
        }
        if (a > 0) {
            a = 546;
        } else {
            a = -546;
        }
        o->rot.x = (unsigned short)(o->rot.x + a);
    }
    o->vel.x = math_cos_angle16(0x14000 - o->rot.y) * math_sin_angle16(0x14000 - o->rot.x) * 20.0f;
    o->vel.z = math_sin_angle16(0x14000 - o->rot.y) * math_sin_angle16(0x14000 - o->rot.x) * 20.0f;
    o->vel.y = -(math_cos_angle16(0x14000 - o->rot.x) * 20.0f);
    o->pos.x += o->vel.x;
    o->pos.z += o->vel.z;
    o->pos.y += o->vel.y;
    o->part[0]->rot.z = (unsigned short)(o->part[0]->rot.z + 910);
    if (++o->timer >= 180 || o->hit_count || o->nwalls || game_should_end_effects()) {
        o->timer = 10;
        o->scale.x = o->scale.z = o->scale.y = 1.0f;
        o->state = 4;
        fx_spawn_impact_burst_kind1(&o->pos, 2.0f);
        obj_destroy(o);
    }
}

void fx08_burst(GameObject *o)
{
    fx_spawn_impact_burst_kind1(&o->pos, 2.0f);
    o->state++;
}

void fx08_destroy(GameObject *o)
{
    obj_destroy(o);
}

void fx_update_08(GameObject *o)
{
    switch (o->state) {
    case 0:
        fx08_gather_particles(o);
        break;
    case 1:
    case 2:
        fx08_fly_to_opponent(o);
        break;
    case 4:
        fx08_burst(o);
        break;
    case 5:
        fx08_destroy(o);
        break;
    }
}
