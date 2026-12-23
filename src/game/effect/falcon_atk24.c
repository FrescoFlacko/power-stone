/* @unit 0c03202c-0c032fd4 @fill 00 -macsave=1 -extra=a=400 */
/* Charge-up particles circling a player: spawn, per-frame update and the particle reset. */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

typedef struct {
    Vec3 scale;
    int angle;
    float y;
} Ring;
extern ResModel g_spr_bank_player_fx[2];
extern Ring k_fx_spawn_falcon_whirl_pos[4];
extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern int game_should_end_effects(void);
extern float math_rand_float(void);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
void fx_tick_falcon_whirl(GameObject *o);

#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
#define OWNER(o) ((Fighter *)(o)->owner)
#define PART_AT(ofs) (*(ObjPart **)((char *)o->part + (ofs)))

void fx_randomize_particle(ObjPart *p)
{
    p->vel.x = 10.0f * (float)RAND(10) + 20.0f;
    p->vel.z = p->vel.x + 10.0f * (float)RAND(10) + 1.0f;
    p->rot.y = (int)((float)(360 / (RAND(36) + 1)) * 65536.0f / 360.0f);
    p->pos.x = math_cos_angle16(0x10000 - p->rot.y) * p->vel.x;
    p->pos.z = math_sin_angle16(0x10000 - p->rot.y) * p->vel.x;
    p->pos.y = 10.0f * (float)RAND(10) + 10.0f;
    p->scale.x = p->scale.y = p->scale.z = p->vel.x / 100.0f + 1.0f;
    p->rvel.y = (int)((float)(RAND(20) + 15) * 65536.0f / 360.0f);
    p->vel.y = (float)RAND(8) + 3.5f;
    p->color.g = p->color.b = p->color.r = 0.00999999978f;
}

void fx_spawn_falcon_whirl(GameObject *src, char kind)
{
    GameObject *o;
    int i, ofs;
    float k;

    switch (kind) {
    case 0:
        if ((o = obj_create(5, 1, 10, 0)) == 0)
            return;
        o->active = 1;
        o->slot = src->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_tick_falcon_whirl;
        o->pos = src->pos;
        o->rot = src->rot;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        for (i = 0; i < 10; i++) {
            o->part[i]->active = 1;
            o->part[i]->flags = 543;
            obj_part_set_model(o->part[i], &g_spr_bank_player_fx[src->slot],
                               k_falcon_whirl_models[RAND(100) % 3]);
            fx_randomize_particle(o->part[i]);
            if (0U) {
                math_rand_float();
            }
            if (0U) {
                continue;
            }
        }
        break;
    case 1:
        if ((o = obj_create(5, 1, 4, 0)) == 0)
            return;
        o->active = 1;
        o->slot = src->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_tick_falcon_whirl;
        o->pos = src->pos;
        o->rot = src->rot;
        o->scale.z = o->scale.y = o->scale.x = 1.0f;
        for (i = 0; i < 4; i++) {
            o->part[i]->active = 1;
            o->part[i]->flags = 31;
            obj_part_set_model(o->part[i], &g_spr_bank_player_fx[src->slot], 7);
            o->part[i]->pos.x = o->part[i]->pos.z = 0.0f;
            o->part[i]->pos.y = k_fx_spawn_falcon_whirl_pos[i].y;
            o->part[i]->scale = k_fx_spawn_falcon_whirl_pos[i].scale;
            o->part[i]->rot.y = k_fx_spawn_falcon_whirl_pos[i].angle;
            if (0U) {
                continue;
            }
            continue;
        }
        break;
    case 2:
        if ((o = obj_create(5, 1, 10, 0)) == 0)
            return;
        o->active = 1;
        o->slot = src->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_tick_falcon_whirl;
        o->pos = src->pos;
        o->rot = src->rot;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        i = 0;
        ofs = 0;
        k = 360.0f;
        for (; i < 10; i++, ofs += 4) {
            PART_AT(ofs)->active = 1;
            PART_AT(ofs)->flags = 31;
            obj_part_set_model(PART_AT(ofs), &g_spr_bank_player_fx[src->slot], RAND(3) + 8);
            PART_AT(ofs)->vel.x = 10.0f * (float)RAND(20) + 50.0f;
            PART_AT(ofs)->rot.y = (int)((float)(360 / (RAND(36) + 1)) * 65536.0f / k);
            PART_AT(ofs)->pos.x =
                math_cos_angle16(0x10000 - PART_AT(ofs)->rot.y) * PART_AT(ofs)->vel.x;
            PART_AT(ofs)->pos.z =
                math_sin_angle16(0x10000 - PART_AT(ofs)->rot.y) * PART_AT(ofs)->vel.x;
            PART_AT(ofs)->pos.y = 0.0f;
            PART_AT(ofs)->scale.x = PART_AT(ofs)->scale.y = PART_AT(ofs)->scale.z = 1.5f;
            PART_AT(ofs)->rvel.y = (int)((float)(RAND(5) + 5) * 65536.0f / k);
            PART_AT(ofs)->vel.y = (float)RAND(8) + 0.5f;
            if (0U) {
                continue;
            }
            continue;
        }
        break;
    default:
        return;
    }
    o->state = kind;
    o->owner = src;
    o->timer = 300;
}

#define TURN(p)                \
    (p)->rot.y += (p)->rvel.y; \
    (p)->pos.y += (p)->vel.y
#define PLACE(p)                                                      \
    (p)->pos.x = math_cos_angle16(0x10000 - (p)->rot.y) * (p)->vel.x; \
    (p)->pos.z = math_sin_angle16(0x10000 - (p)->rot.y) * (p)->vel.x

void fx_tick_falcon_whirl(GameObject *o)
{
    int i;

    if (game_should_end_effects())
        o->state = 5;
    switch (o->state) {
    case 0:
        switch (o->sub) {
        case 0:
            for (i = 0; i < 10; i++) {
                TURN(o->part[i]);
                PLACE(o->part[i]);
                if (o->part[i]->vel.x > o->part[i]->vel.z)
                    o->part[i]->vel.x += 5.0f;
                if (o->part[i]->color.r < 1.0f) {
                    o->part[i]->color.r += ((float)RAND(10) + 1.0f) / 30.0f;
                    if (o->part[i]->color.r > 1.0f)
                        o->part[i]->color.r = 1.0f;
                    o->part[i]->color.g = o->part[i]->color.b = o->part[i]->color.r;
                }
                if (OWNER(o)->pos.y + 300.0f < o->part[i]->pos.y)
                    fx_randomize_particle(o->part[i]);
            }
            if (--o->timer == 0 || OWNER(o)->state_id != 11 ||
                (OWNER(o)->attack_kind != 2 && OWNER(o)->attack_kind != 4) || OWNER(o)->step > 2) {
                o->sub++;
                o->timer = 20;
            }
            break;
        case 1:
            for (i = 0; i < 10; i++) {
                if (o->part[i]->active) {
                    if (!RAND(10))
                        o->part[i]->active = 0;
                    TURN(o->part[i]);
                    o->part[i]->vel.x += (float)RAND(3) + 3.0f;
                    PLACE(o->part[i]);
                    if (o->part[i]->color.r > 0.0f) {
                        o->part[i]->color.r -= ((float)RAND(10) + 1.0f) / 30.0f;
                        if (o->part[i]->color.r < 0.0f) {
                            o->part[i]->color.r = 0.0f;
                            o->part[i]->active = 0;
                        }
                        o->part[i]->color.g = o->part[i]->color.b = o->part[i]->color.r;
                    }
                }
            }
            if (--o->timer == 0)
                o->state = 5;
            break;
        }
        break;
    case 1:
        if (OWNER(o)->state_id == 11 ||
            (OWNER(o)->attack_kind != 2 && OWNER(o)->attack_kind != 4)) {
            o->state = 5;
            break;
        }
        switch (o->sub) {
        case 0:
            o->rot.y = (unsigned short)(o->rot.y + 0x5B0);
            if (--o->timer == 0 || OWNER(o)->step > 2) {
                o->flags |= 0x200;
                o->tint.y = o->tint.z = o->tint.x = 1.0f;
                o->timer = 20;
                o->sub++;
            }
            break;
        case 1:
            o->tint.y = o->tint.z = o->tint.x *= 0.899999976f;
            o->rot.y = (unsigned short)(o->rot.y + (*(short *)&OWNER(o)->target_yaw) * 2);
            if (--o->timer == 0)
                o->state = 5;
            break;
        }
        break;
    case 2:
        switch (o->sub) {
        case 0:
            for (i = 0; i < 10; i++) {
                TURN(o->part[i]);
                PLACE(o->part[i]);
                if (OWNER(o)->pos.y + 300.0f < o->part[i]->pos.y)
                    o->part[i]->pos.y = o->pos.y;
            }
            if (--o->timer == 0 || OWNER(o)->state_id != 11 ||
                (OWNER(o)->attack_kind != 2 && OWNER(o)->attack_kind != 4)) {
                o->sub++;
                o->timer = 20;
            }
            break;
        case 1:
            for (i = 0; i < 10; i++) {
                if (o->part[i]->active) {
                    if (!RAND(10))
                        o->part[i]->active = 0;
                    TURN(o->part[i]);
                    o->part[i]->vel.x += (float)RAND(3) + 3.0f;
                    PLACE(o->part[i]);
                }
            }
            if (--o->timer == 0)
                o->state = 5;
            break;
        }
        break;
    case 4:
    case 5:
        obj_destroy(o);
        break;
    }
}
