/* @unit 0c0c2a20-0c0c2e5c -macsave=1 -extra=a=400 */
#include "game/globals.h"

typedef struct {
    signed char timer, frame, gen;
} FxRec;
#define PLAYER(n) ((Fighter *)(((char *)g_players) + (unsigned short)((n)*0x72D0)))
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int pl_angle_to_opponent(Fighter *pl);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void obj_set_record_char(GameObject *o, int c);
extern void obj_part_change_model(ObjPart *p, void *res, int id);
extern void obj_destroy(GameObject *o);
extern void fx_update_29(GameObject *o);

void fx_spawn_29(owner, idx, k) GameObject *owner;
char idx;
char k;
{
    GameObject *o;
    int a;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->kind = idx;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_29;
        a = pl_angle_to_opponent(PLAYER(o->slot));
        o->pos.x =
            PLAYER(o->slot)->pos.x +
            math_sin_angle16((unsigned short)(o->kind * 0x2000 + a)) * (float)(k * 150 + 200);
        o->pos.z =
            PLAYER(o->slot)->pos.z +
            math_cos_angle16((unsigned short)(o->kind * 0x2000 + a)) * (float)(k * 150 + 200);
        o->pos.y = PLAYER(o->slot)->ground_height;
        o->scale = k_rouge_shot29_scale;
        o->timer = 0;
        o->hit_on[0] = 1;
        o->hit_on[2] = 1;
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_set_model(o->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(o->slot * 24),
                           29);
        o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 1.0f;
        o->hit_a = 5;
        o->hit_b = 5;
        {
            signed char *p = ((signed char *)&o->rec);
            p[0] = p[1] = 0;
            p[2] = k;
        }
        obj_set_record_char(o, 124);
    }
}

void fx29_spawn_burst8(GameObject *owner, signed char k)
{
    int i;

    for (i = 0; i < 8; i++)
        fx_spawn_29(owner, i, k);
}

void fx29_advance_kid_frame(GameObject *o)
{
    FxRec *rec = (FxRec *)((signed char *)&o->rec);

    if (--rec->timer) {
        rec->timer = 2;
        if (++rec->frame > 5)
            rec->frame = 0;
        o->part[0]->active = 1;
        o->part[0]->flags = 31;
        obj_part_change_model(o->part[0], ((char *)g_spr_bank_player_fx) + (signed char)(o->slot * 24),
                     rec->frame + 29);
    }
    if (0U)
        rec = 0;
}

void fx_update_29(GameObject *o)
{
    int n;
    ObjPart **pp;
    FxRec *rec = (FxRec *)((signed char *)&o->rec);
    int da = (int)((n * 60 + 120) * 65536.0f / 360.0f);

    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 1;
        o->timer = 10;
        o->hit_on[0] = 0;
    case 1:
        fx29_advance_kid_frame(o);
        o->scale.y += 0.099999994f;
        if (o->scale.y > 1.0f)
            o->scale.y = 1.0f;
        o->rot.y += da;
        o->rot.y &= 0xFFFF;
        if (--o->timer == 0) {
            o->state++;
            o->timer = 10;
            if (o->kind == 0 && rec->gen < 3)
                fx29_spawn_burst8(o, rec->gen + 1);
            o->part[0]->flags = 543;
            o->part[0]->color.a = 1.0f;
            o->part[0]->color.r = 1.0f;
            o->part[0]->color.g = 1.0f;
            o->part[0]->color.b = 1.0f;
        }
        break;
    case 2:
        if (--o->timer < 0)
            o->state++;
        o->rot.y += da;
        o->rot.y &= 0xFFFF;
        pp = o->part;
        o->part[0]->color.r -= 0.0799999982f;
        o->part[0]->color.g -= 0.0799999982f;
        o->part[0]->color.b -= 0.0799999982f;
        if (o->part[0]->color.r < 0.0f)
            o->part[0]->color.r = 0.0f;
        if (o->part[0]->color.g < 0.0f)
            (*pp)->color.g = 0.0f;
        if ((*pp)->color.b < 0.0f)
            (*pp)->color.b = 0.0f;
        o->scale.x -= 0.049999997f;
        if (o->scale.x < 9.99999975e-05f)
            o->scale.x = 9.99999975e-05f;
        o->scale.z -= 0.049999997f;
        if (o->scale.z < 9.99999975e-05f)
            o->scale.z = 9.99999975e-05f;
        break;
    default:
        obj_destroy(o);
        break;
    }
}
