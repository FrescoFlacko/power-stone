/* @unit 0c0cb994-0c0cc064 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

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

/* Spawns the slanted beam that starts at body part 18 of the boss */
void fx_spawn_boss_slant_beam(GameObject *owner, char k)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_update_boss_slant_beam;
        obj->scale = k_fx_spawn_boss_slant_beam_scale;
        obj->rot = owner->rot;
        obj->rot.x += 0x3555;
        obj->count_c = k;
        obj->owner = owner;
        obj->attach_mtx = 0;
        *(Vec3 *)((char *)&obj->tint) = k_fx_spawn_boss_slant_beam_scale;
        obj->pos.x = 0.0f;
        obj->pos.y = -100.0f;
        obj->pos.z = 0.0f;
        math_mat_transform_point(&obj->pos, (Joint *)((char *)owner + 0xF60));
        obj->hit_a = 4;
        obj->hit_b = 0;
        obj_set_record_char(obj, 115);
        part = obj->part[0];
        part->active = 1;
        obj_part_set_model(
            part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE), 19);
        part->flags = DRAW_POS_ROT;
    }
}

/* Lengthens the slanted boss beam until it hits */
void fx_update_boss_slant_beam(GameObject *obj)
{
    if (game_should_end_effects())
        obj->state = 3;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->scale.z = 0.0f;
        obj->vel.x = math_sin_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 30.0f;
        obj->vel.z = math_cos_angle16(obj->rot.y) * math_cos_angle16(obj->rot.x) * 30.0f;
        obj->vel.y = -(math_sin_angle16(obj->rot.x) * 30.0f);
    case 1:
        obj->pos.x += obj->vel.x;
        obj->pos.z += obj->vel.z;
        obj->pos.y += obj->vel.y;
        obj->vel.y += -(math_sin_angle16(obj->rot.x) * 1.0f);
        if (obj->nwalls) {
            obj->state++;
            obj->vel.y = -(obj->scale.z / 10.0f);
            obj->timer = 0;
            if (obj->ground_contact > 0.0f) {
                obj->timer = 1;
                fx_boss_slant_beam_spawn_ground(obj);
            }
        } else {
            obj->scale.z += 0.0555555522f;
        }
        break;
    case 2:
        obj->scale.z += obj->vel.y;
        if (obj->scale.z <= 0.0f)
            obj->state++;
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}

void fx_boss_slant_beam_spawn_ground(GameObject *source)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) == 0)
        return;
    obj->active = 1;
    obj->slot = source->slot;
    obj->visible = 1;
    obj->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = fx_update_boss_slant_beam_ground;
    obj->scale = k_fx_boss_slant_beam_spawn_ground_scale;
    obj->scale.y = 1.0f;
    obj->rot = source->owner->rot;
    obj->owner = source->owner;
    obj->attach_mtx = 0;
    obj->alpha = 1.0f;
    obj->pos = source->pos;
    obj->pos.y = 0.0f;
    obj->pos.x -= math_sin_angle16(obj->rot.y) * 100.0f;
    obj->pos.z -= math_cos_angle16(obj->rot.y) * 100.0f;
    obj->hit_on[0] = 1;
    obj->hit_on[1] = 1;
    obj->hit_on[2] = 1;
    obj->part[0]->active = 1;
    obj_part_set_model(obj->part[0],
                       ((char *)g_spr_bank_player_fx) + (signed char)(obj->slot * SPR_BANK_SIZE),
                       20);
    obj->part[0]->flags = DRAW_POS_ROT | DRAW_CULL_RADIUS;
    obj->part[0]->size = 2.0f;
    obj->work_c = 0;
    obj->work_d = 0;
    if (fx_swirl_create(obj, 0))
        obj->work_d++;
    if (fx_swirl_create(obj, 1))
        obj->work_d++;
    if (fx_swirl_create(obj, 2))
        obj->work_d++;
    if (fx_swirl_create(obj, 3))
        obj->work_d++;
}

/* Spreads and flattens the ground effect of the slanted boss beam */
void fx_update_boss_slant_beam_ground(GameObject *obj)
{
    GameObject *segment;
    int i;

    if ((segment = obj->next) != 0) {
        for (i = 0; i < obj->work_d; i++) {
            if (segment->update == fx_swirl_update && segment->hit_count) {
                obj->work_c = 1;
                break;
            }
            segment = segment->next;
        }
    }
    if (game_should_end_effects())
        obj->state = 3;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 60;
    case 1:
        obj->scale.x += 0.0333333313f;
        obj->scale.z += 0.0333333313f;
        if (--obj->timer == 0)
            obj->state++;
        break;
    case 2:
        obj->scale.x += 0.0333333313f;
        obj->scale.z += 0.0333333313f;
        obj->scale.y -= 0.099999994f;
        obj->alpha -= 0.099999994f;
        if (obj->alpha <= 0.0f)
            obj->state++;
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}

GameObject *fx_swirl_create(GameObject *owner, char k)
{
    GameObject *obj;
    Swirl *swirl;

    if ((obj = obj_create_beside(OBJ_CLASS_FIGHTER_FX, owner, 1, 0, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 0;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_swirl_update;
        obj->scale = k_fx_spawn_boss_slant_beam_scale;
        obj->rot = owner->owner->rot;
        obj->owner = owner;
        obj->attach_mtx = 0;
        obj->hit_a = 15;
        obj->hit_b = 0;
        obj_set_record_char(obj, 116);
        obj->hit_on[0] = 0;
        obj->hit_on[1] = 1;
        obj->hit_on[2] = 1;
        swirl = &k_boss_swirl_defs[k];
        obj->vel = swirl->vel;
        obj->acc.x = swirl->speed;
    }
    return obj;
}

void fx_swirl_update(GameObject *obj)
{
    if (game_should_end_effects())
        obj->state = 1;
    if (obj->owner->work_c)
        obj->state = 1;
    obj->pos = obj->owner->pos;
    obj->rot = obj->owner->rot;
    obj->scale.x = obj->scale.y = obj->scale.z = obj->acc.x * obj->owner->scale.x;
    switch (obj->state) {
    case 0:
        if (obj->owner->state >= 2)
            obj->state = 1;
        obj->pos.x += (math_sin_angle16(obj->rot.y) * obj->vel.z +
                       math_cos_angle16(obj->rot.y) * obj->vel.x) *
                      obj->scale.x;
        obj->pos.z += (math_cos_angle16(obj->rot.y) * obj->vel.z -
                       math_sin_angle16(obj->rot.y) * obj->vel.x) *
                      obj->scale.x;
        obj->pos.y += obj->vel.y * obj->scale.x;
        break;
    case 1:
        obj->state++;
    case 2:
        obj->owner->work_d--;
        obj_destroy(obj);
        break;
    }
}
