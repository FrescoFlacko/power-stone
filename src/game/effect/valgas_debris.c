/* @unit 0c03dfd0-0c03e354 -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    short timer;
} PartWork;

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void math_vec3_add(Vec3 *out, Vec3 *a, Vec3 *b);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern float math_rand_float(void);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern char g_players[];

#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

void fx_tick_valgas_debris(GameObject *o);

void fx_spawn_valgas_debris(GameObject *owner, short timer)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS | DRAW_BILLBOARD;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_valgas_debris;
        obj->pos = owner->pos;
        obj->scale = k_valgas_debris_scale;
        obj->rot = k_valgas_debris_rot;
        obj->attach_mtx = 0;
        obj->owner = owner;
        obj->timer = timer;
        obj->count_a = 1;
        obj->count_b = 0;
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            part->active = 0;
            obj_part_set_model(
                part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE),
                24);
            part->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD;
        }
    }
}

/* Moves and shrinks the parts of this effect and counts the live ones */
signed char fx_shrink_parts_valgas_debris(GameObject *obj)
{
    int i;
    int count = 0;
    ObjPart *part;
    PartWork *work;

    for (i = 0; i < obj->nparts; i++) {
        part = obj->part[i];
        if (part->active) {
            work = (PartWork *)((char *)&part->rvel);
            if (--work->timer == 0) {
                part->active = 0;
                continue;
            }
            count++;
            math_vec3_add(&part->pos, &part->pos, &part->vel);
            part->scale.x -= 0.08333332837f;
            part->scale.y -= 0.08333332837f;
        }
    }
    return count;
}

void fx_tick_valgas_debris(GameObject *obj)
{
    ObjPart *part;
    PartWork *work;
    int ang;

    part = obj->part[0];
    part->scale.z += 0.5f;
    if (((Fighter *)obj->owner)->state_id != PL_STATE_SPECIAL) {
        obj->state = 2;
    }
    thunk_math_mat_get_translate(&PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form][0],
                                 &obj->pos);
    switch (obj->state) {
    case 0:
        if (--obj->count_a == 0) {
            part = obj->part[obj->count_b];
            if (part->active) {
                obj->count_a = 1;
            } else {
                obj->count_a = 1;
                obj->count_b = (obj->count_b + 1) % 10;
                part->active = 1;
                part->scale = k_valgas_debris_scale;
                part->pos.z = 100.0f;
                ang = (int)((float)(((unsigned int)(math_rand_float() * RAND_SPAN) % 32) * 2048U) *
                            ANGLE_TURN / DEGREES_TURN);
                part->pos.x = math_cos_angle16(ang) * 100.0f;
                part->pos.y = math_sin_angle16(ang) * 100.0f;
                work = (PartWork *)((char *)&part->rvel);
                work->timer = 10;
                part->vel.x = -(part->pos.x / 10.0f);
                part->vel.y = -(part->pos.y / 10.0f);
                part->vel.z = -(part->pos.z / 10.0f);
            }
        }
        fx_shrink_parts_valgas_debris(obj);
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 1:
        if (!fx_shrink_parts_valgas_debris(obj)) {
            obj->state++;
        }
        break;
    case 2:
        obj_destroy(obj);
        break;
    }
}
