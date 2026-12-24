/* @unit 0c0c6094-0c0c6658 -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    char p0[0x840];
    Joint m;
    char p8f0[0xDC0 - 0x8F0];
} FormMats;

typedef struct {
    char p0[0x300];
    FormMats forms[8];
    char p7100[0x71F1 - 0x300 - 8 * 0xDC0];
    signed char form;
    char p71f2[0x72D0 - 0x71F2];
} Player;

extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void mdl_slot_set_model(void *, void *, int);
extern void obj_set_record_char(GameObject *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern float math_rand_float(void);
extern void fx_spawn_03(Vec3 *, signed char, int, float);

extern char g_players[];
#define PLAYER(n) ((Player *)(g_players + (unsigned short)((n)*0x72D0)))

void fx_update_kraken_bomb(GameObject *o);
void item_bomb_init_fuse_parts(GameObject *o, signed char kind);
void item_bomb_update_fuse(GameObject *o, signed char mode, signed char kind, float t);

/* Spawns a bomb that Kraken throws at the opponent */
void fx_spawn_kraken_bomb(GameObject *owner, signed char kind)
{
    GameObject *obj;
    ObjPart *part;
    GameObject *fighter;
    float dist, dy, y, speed_y, gravity;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->kind = kind;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        if (owner->slot) {
            obj->prio = LIGHT_P2;
        } else {
            obj->prio = LIGHT_P1;
        }
        obj->update = fx_update_kraken_bomb;
        thunk_math_mat_get_translate(&PLAYER(owner->slot)->forms[PLAYER(owner->slot)->form].m,
                                     &obj->pos);
        obj->pos.y += 30.0f;
        obj->rot = owner->rot;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->owner = owner;
        obj->hit_a = 2;
        obj->hit_b = 2;
        obj_set_record_char(obj, kind + 114);
        part = obj->part[0];
        part->active = 1;
        part->flags = DRAW_POS_ROT;
        obj_part_set_model(part, &g_res_item, 9);
        item_bomb_init_fuse_parts(obj, 0);

        dist = g_fighter_distance - 80.0f;
        if (dist < 100.0f) {
            dist = 100.0f;
        }
        fighter = owner->owner;
        dy = obj->pos.y - fighter->pos.y;
        if (dy < -100.0f) {
            dy = -100.0f;
        }
        if (dy > 200.0f) {
            dy = 200.0f;
        }
        obj->vel.y = (200.0f - dy) / 10.0f + dist / 40.0f - 20.0f;
        if (obj->vel.y < 0.0f) {
            obj->vel.y = 0.0f;
        }
        if (obj->vel.y > 30.0f) {
            obj->vel.y = 30.0f;
        }
        obj->acc.y = -0.75f;
        y = obj->pos.y - fighter->pos.y;
        if (y < -100.0f) {
            y = -100.0f;
        }
        speed_y = obj->vel.y;
        gravity = obj->acc.y;
        obj->count_b = 0;
        do {
            y += speed_y;
            speed_y += gravity;
            obj->count_b++;
        } while (speed_y > 0.0f || y > 0.0f);
        obj->timer = obj->count_b;
        obj->vel.x = math_sin_angle16(obj->rot.y) * (dist / (float)obj->count_b);
        obj->vel.z = math_cos_angle16(obj->rot.y) * (dist / (float)obj->count_b);
        obj->acc.x = 0.0f;
        obj->acc.z = 0.0f;
    }
}

/* Moves Kraken's bomb until it hits or its fuse ends */
void fx_update_kraken_bomb(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        obj->vel.x += obj->acc.x;
        obj->vel.y += obj->acc.y;
        obj->vel.z += obj->acc.z;
        item_bomb_update_fuse(obj, 0, 1, (float)obj->timer / (float)obj->count_b);
        if (--obj->timer == 0 || obj->hit_count || obj->ncontacts || obj->nwalls) {
            obj->state++;
            obj->visible = 0;
            fx_spawn_03(&obj->pos, obj->slot, obj->kind + 85, 0.5f);
        }
        break;
    case 1:
        obj->state++;
    case 2:
        obj_destroy(obj);
        break;
    }
}

/* Sets the models of the bomb fuse and its flame */
void item_bomb_init_fuse_parts(GameObject *obj, signed char kind)
{
    ObjPart *part;

    part = obj->part[1];
    part->vel.x = part->vel.y = part->vel.z = 0.0f;
    part->active = 1;
    part->flags = DRAW_POS_ROT;
    obj_part_set_model(part, &g_res_item, k_bomb_fuse_models[kind * 2]);

    part = obj->part[2];
    part->vel.x = part->vel.y = part->vel.z = 0.0f;
    part->active = 0;
    part->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
    obj_part_set_model(part, &g_res_item, 15);
}

/* Shortens the bomb fuse and moves the flame with it */
void item_bomb_update_fuse(GameObject *obj, signed char mode, signed char kind, float fuse)
{
    ObjPart *part;
    float step;

    switch (mode) {
    case 1:
        obj->part[1]->pos.y = (fuse + -1.0f) * 12.0f + 12.0f;
        break;
    case 2:
        obj->part[1]->pos.y = (fuse + -1.0f) * 30.0f + -25.0f;
        break;
    case 0:
        obj->part[1]->pos.y = (fuse + -1.0f) * 30.0f;
        break;
    }
    if (kind) {
        part = obj->part[1];
        switch ((int)part->vel.x) {
        case 0:
            mdl_slot_set_model(&part->model, &g_res_item, k_bomb_fuse_models[mode * 2 + kind]);
            part->vel.x += 1.0f;
            break;
        }
        part = obj->part[2];
        switch ((int)part->vel.x) {
        case 0:
            part->active = 1;
            if (mode == 0) {
                part->scale.x = part->scale.y = part->scale.z = 0.0f;
            } else {
                part->scale.x = part->scale.y = part->scale.z = 0.0f;
            }
            part->color.r = part->color.g = part->color.b = 1.0f;
            part->vel.y = 5.0f;
            part->vel.x += 1.0f;
        case 1:
            part->pos = obj->part[1]->pos;
            if (mode == 1) {
                part->pos.y += 35.1999969f;
            } else {
                part->pos.y += 93.0f;
            }
            if (mode == 0) {
                step = 0.5f;
            } else {
                step = 0.299999982f;
            }
            part->scale.x += step;
            part->scale.y += step;
            part->scale.z += step;
            part->color.r += -0.199999988f;
            part->color.g += -0.199999988f;
            part->color.b += -0.199999988f;
            part->vel.y -= 1.0f;
            if (part->vel.y <= 0.0f) {
                part->active = 0;
                part->vel.x += 1.0f;
            }
            break;
        default:
            part->rot.y += ((unsigned int)(math_rand_float() * RAND_SPAN) % 32) << 11;
            part->rot.y &= ANGLE_MASK;
            part->vel.x = 0.0f;
            break;
        }
    } else {
        (void)obj->part[1]->vel.x;
        obj->part[2]->active = 0;
    }
}
