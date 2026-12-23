/* @unit 0c03e918-0c03ed0c -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*24))
extern int game_should_end_effects(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void fx_tick_valgas_spark_sequence(GameObject *o);

void fx_spawn_valgas_spark_sequence(GameObject *owner, unsigned char n)
{
    GameObject *o;
    ObjPart *p;
    int i;

    if ((o = obj_create(5, 1, 4, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 15;
        o->prio = 25;
        o->update = fx_tick_valgas_spark_sequence;
        o->scale = k_valgas_spark_sequence_scale;
        o->rot = k_valgas_spark_sequence_rot;
        o->pos = k_valgas_spark_sequence_pos;
        o->attach_mtx = 0;
        o->owner = owner;
        o->timer = 1;
        o->count_a = n % 3;
        o->count_b = 0;
        for (i = 0; i < 4; i++) {
            p = o->part[i];
            p->active = 0;
            obj_part_set_model(p, SPR(owner->slot), 27);
            p->flags = 31;
        }
    }
}

void fx_spawn_next_spark(GameObject *o)
{
    ObjPart *p;
    Fighter *pl;

    if (--o->timer != 0) {
        return;
    }
    p = o->part[o->count_b];
    if (p->active) {
        o->timer = 1;
    } else {
        o->timer = 30;
        o->count_b = (o->count_b + 1) % 4;
        pl = (Fighter *)o->owner;
        p->active = 1;
        p->scale = k_valgas_spark_sequence_scale;
        p->scale.z = 0.099999994f;
        p->pos = pl->pos;
        p->rot = pl->rot;
        p->rot.x += k_fx_spawn_next_spark_rot[o->count_a];
        p->pos.x += math_sin_angle16(p->rot.y) * k_fx_spawn_next_spark_pos[o->count_a].z +
                    math_cos_angle16(p->rot.y) * k_fx_spawn_next_spark_pos[o->count_a].x;
        p->pos.z += math_cos_angle16(p->rot.y) * k_fx_spawn_next_spark_pos[o->count_a].z -
                    math_sin_angle16(p->rot.y) * k_fx_spawn_next_spark_pos[o->count_a].x;
        p->pos.y += math_cos_angle16(p->rot.x) * k_fx_spawn_next_spark_pos[o->count_a].y;
        p->vel.x = -(math_sin_angle16(pl->rot.y) * math_cos_angle16(p->rot.x) * 4.0f);
        p->vel.z = -(math_cos_angle16(pl->rot.y) * math_cos_angle16(p->rot.x) * 4.0f);
        p->vel.y = math_sin_angle16(p->rot.x) * 4.0f;
        p->rvel.x = 0;
    }
}

signed char fx_pulse_parts_valgas_spark_sequence(GameObject *o)
{
    int i;
    int n;
    ObjPart *p;

    n = 0;
    for (i = 0; i < 4; i++) {
        p = o->part[i];
        if (p->active) {
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y;
            p->pos.z += p->vel.z;
            n++;
            switch (p->rvel.x) {
            case 0:
                if ((p->scale.z += 0.049999997f) >= 1.0f) {
                    p->rvel.x++;
                }
                break;
            case 1:
                p->scale.z -= 0.049999997f;
                if (p->scale.z <= 0.0f) {
                    p->active = 0;
                }
                break;
            }
        }
    }
    return n;
}

void fx_tick_valgas_spark_sequence(GameObject *o)
{
    Fighter *pl;

    pl = (Fighter *)o->owner;
    if (pl->state_id != 11 && o->state <= 0) {
        o->state = 1;
    }
    if (game_should_end_effects()) {
        o->state = 2;
    }
    switch (o->state) {
    case 0:
        fx_spawn_next_spark(o);
        fx_pulse_parts_valgas_spark_sequence(o);
        if (pl->count_a != 0) {
            o->state++;
        }
        break;
    case 1:
        fx_pulse_parts_valgas_spark_sequence(o);
        if (fx_pulse_parts_valgas_spark_sequence(o) == 0) {
            o->state++;
        }
        break;
    case 2:
        obj_destroy(o);
        break;
    }
}
