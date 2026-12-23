/* @unit 0c0cb994-0c0cc064 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
typedef struct {
    float speed;
    Vec3 vel;
} Swirl;
extern GameObject *obj_create_beside(int a, GameObject *b, int c, int d, int e);
extern void obj_set_record_char(GameObject *o, int c);
extern void math_mat_transform_point(Vec3 *, Joint *);
extern Swirl k_boss_swirl_defs[];
extern int game_should_end_effects(void);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
void fx_swirl_update(GameObject *o);

void fx_update_boss_slant_beam(GameObject *o);
void fx_boss_slant_beam_spawn_ground(GameObject *o);
void fx_update_boss_slant_beam_ground(GameObject *o);
GameObject *fx_swirl_create(GameObject *owner, char k);

void fx_spawn_boss_slant_beam(GameObject *owner, char k)
{
    GameObject *o;
    ObjPart *p;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_boss_slant_beam;
        o->scale = k_fx_spawn_boss_slant_beam_scale;
        o->rot = owner->rot;
        o->rot.x += 0x3555;
        o->count_c = k;
        o->owner = owner;
        o->attach_mtx = 0;
        *(Vec3 *)((char *)&o->tint) = k_fx_spawn_boss_slant_beam_scale;
        o->pos.x = 0.0f;
        o->pos.y = -100.0f;
        o->pos.z = 0.0f;
        math_mat_transform_point(&o->pos, (Joint *)((char *)owner + 0xF60));
        o->hit_a = 4;
        o->hit_b = 0;
        obj_set_record_char(o, 115);
        p = o->part[0];
        p->active = 1;
        obj_part_set_model(p, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24), 19);
        p->flags = 15;
    }
}

void fx_update_boss_slant_beam(GameObject *o)
{
    if (game_should_end_effects())
        o->state = 3;
    switch (o->state) {
    case 0:
        o->state++;
        o->scale.z = 0.0f;
        o->vel.x = math_sin_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 30.0f;
        o->vel.z = math_cos_angle16(o->rot.y) * math_cos_angle16(o->rot.x) * 30.0f;
        o->vel.y = -(math_sin_angle16(o->rot.x) * 30.0f);
    case 1:
        o->pos.x += o->vel.x;
        o->pos.z += o->vel.z;
        o->pos.y += o->vel.y;
        o->vel.y += -(math_sin_angle16(o->rot.x) * 1.0f);
        if (o->nwalls) {
            o->state++;
            o->vel.y = -(o->scale.z / 10.0f);
            o->timer = 0;
            if (o->ground_contact > 0.0f) {
                o->timer = 1;
                fx_boss_slant_beam_spawn_ground(o);
            }
        } else {
            o->scale.z += 0.0555555522f;
        }
        break;
    case 2:
        o->scale.z += o->vel.y;
        if (o->scale.z <= 0.0f)
            o->state++;
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}

void fx_boss_slant_beam_spawn_ground(GameObject *src)
{
    GameObject *o;

    if ((o = obj_create(1, 1, 1, 0)) == 0)
        return;
    o->active = 1;
    o->slot = src->slot;
    o->visible = 1;
    o->flags = 0x41F;
    o->prio = 25;
    o->update = fx_update_boss_slant_beam_ground;
    o->scale = k_fx_boss_slant_beam_spawn_ground_scale;
    o->scale.y = 1.0f;
    o->rot = src->owner->rot;
    o->owner = src->owner;
    o->attach_mtx = 0;
    o->alpha = 1.0f;
    o->pos = src->pos;
    o->pos.y = 0.0f;
    o->pos.x -= math_sin_angle16(o->rot.y) * 100.0f;
    o->pos.z -= math_cos_angle16(o->rot.y) * 100.0f;
    o->hit_on[0] = 1;
    o->hit_on[1] = 1;
    o->hit_on[2] = 1;
    o->part[0]->active = 1;
    obj_part_set_model(o->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(o->slot * 24),
                       20);
    o->part[0]->flags = 0x100F;
    o->part[0]->size = 2.0f;
    o->f0e = 0;
    o->f0f = 0;
    if (fx_swirl_create(o, 0))
        o->f0f++;
    if (fx_swirl_create(o, 1))
        o->f0f++;
    if (fx_swirl_create(o, 2))
        o->f0f++;
    if (fx_swirl_create(o, 3))
        o->f0f++;
}

void fx_update_boss_slant_beam_ground(GameObject *o)
{
    GameObject *q;
    int i;

    if ((q = o->next) != 0) {
        for (i = 0; i < o->f0f; i++) {
            if (q->update == fx_swirl_update && q->hit_count) {
                o->f0e = 1;
                break;
            }
            q = q->next;
        }
    }
    if (game_should_end_effects())
        o->state = 3;
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 60;
    case 1:
        o->scale.x += 0.0333333313f;
        o->scale.z += 0.0333333313f;
        if (--o->timer == 0)
            o->state++;
        break;
    case 2:
        o->scale.x += 0.0333333313f;
        o->scale.z += 0.0333333313f;
        o->scale.y -= 0.099999994f;
        o->alpha -= 0.099999994f;
        if (o->alpha <= 0.0f)
            o->state++;
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}

GameObject *fx_swirl_create(GameObject *owner, char k)
{
    GameObject *o;
    Swirl *s;

    if ((o = obj_create_beside(1, owner, 1, 0, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 0;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_swirl_update;
        o->scale = k_fx_spawn_boss_slant_beam_scale;
        o->rot = owner->owner->rot;
        o->owner = owner;
        o->attach_mtx = 0;
        o->hit_a = 15;
        o->hit_b = 0;
        obj_set_record_char(o, 116);
        o->hit_on[0] = 0;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        s = &k_boss_swirl_defs[k];
        o->vel = s->vel;
        o->acc.x = s->speed;
    }
    return o;
}

void fx_swirl_update(GameObject *o)
{
    if (game_should_end_effects())
        o->state = 1;
    if (o->owner->f0e)
        o->state = 1;
    o->pos = o->owner->pos;
    o->rot = o->owner->rot;
    o->scale.x = o->scale.y = o->scale.z = o->acc.x * o->owner->scale.x;
    switch (o->state) {
    case 0:
        if (o->owner->state >= 2)
            o->state = 1;
        o->pos.x +=
            (math_sin_angle16(o->rot.y) * o->vel.z + math_cos_angle16(o->rot.y) * o->vel.x) *
            o->scale.x;
        o->pos.z +=
            (math_cos_angle16(o->rot.y) * o->vel.z - math_sin_angle16(o->rot.y) * o->vel.x) *
            o->scale.x;
        o->pos.y += o->vel.y * o->scale.x;
        break;
    case 1:
        o->state++;
    case 2:
        o->owner->f0f--;
        obj_destroy(o);
        break;
    }
}
