/* @unit 0c04463c-0c044e38 -extra=a=400 -macsave=1 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct Obj Obj;
struct Obj {
    unsigned char active, visible, f2;
    signed char id;
    signed char kind;
    unsigned char prio;
    short flags;
    signed char phase, sub, step, fb, fc;
    char p0d[0x10 - 0x0D];
    void (*update)(Obj *);
    char p14[0x1C - 0x14];
    Obj *owner;
    Vec3 pos;
    Rot3 rot;
    Vec3 vel;
    Vec3 acc;
    Vec3 scale;
    float alpha;
    char p60[0x6C - 0x60];
    char f6c[0xEC - 0x6C];
    short timer, count_a, ff0, ff2;
    char pf4[0x101 - 0xF4];
    signed char f101, f102, f103, f104, f105, f106, f107, f108;
    char p109[0x118 - 0x109];
    int attach_mtx;
    char p11c[0x2D9 - 0x11C];
    signed char f2d9, f2da;
    char p2db[0x2E0 - 0x2DB];
    ObjPart *part[10];
    float y0;
    char p30c[0x314 - 0x30C];
    signed char f314;
};
typedef struct {
    float y0;
    signed char idx, timer;
} Emitter;
extern GameObject *obj_create(int, int, int, int);
extern GameObject *obj_create_beside(int, GameObject *, int, int, int);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void fx_tick_item_ring_column(Obj *o);
extern void fx_tick_item_light_column(Obj *o);
extern float math_rand_float(void);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void obj_destroy(GameObject *);

void fx_spawn_item_ring_column(Vec3 *pos)
{
    Obj *obj;
    signed char i;

    if ((obj = (Obj *)obj_create(OBJ_CLASS_DELAYED, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->id = 2;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_SCENE;
        obj->update = fx_tick_item_ring_column;
        obj->attach_mtx = 0;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->pos = *pos;
        obj->y0 = pos->y;
        obj->pos.y += 500.0f;
        obj->alpha = 1.0f;
        for (i = 0; i < 10; i++) {
            obj->part[i]->active = 0;
        }
    }
}

void fx_spawn_item_light_column(Obj *owner)
{
    Obj *obj;
    ObjPart *part;
    signed char i;

    if ((obj = (Obj *)obj_create_beside(OBJ_CLASS_DELAYED, (GameObject *)owner, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->id = 2;
        obj->flags = DRAW_POS | DRAW_BILLBOARD;
        obj->prio = LIGHT_SCENE;
        obj->update = fx_tick_item_light_column;
        obj->attach_mtx = 0;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->pos = owner->pos;
        obj->owner = owner;
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            obj_part_set_model(part, g_res_kyoutsuu, 109);
            part->active = 0;
            part->flags = DRAW_POS | DRAW_SCALE | DRAW_TINT | DRAW_CULL_RADIUS;
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
            part->size = 2.0f;
        }
    }
}

/* Grows and fades the four ring parts of this effect */
void fx_move_rings_item_ring_column(Obj *obj, Emitter *emitter)
{
    int i;
    ObjPart *part;

    for (i = 0; i < 4; i++) {
        part = obj->part[i + 6];
        if (part->active) {
            part->scale.x += part->vel.x;
            part->scale.y += part->vel.x;
            part->scale.z += part->vel.x;
            if (part->scale.x >= 1.0f) {
                part->color.r = part->vel.y / 8.0f;
                part->color.g = part->vel.y / 8.0f;
                part->color.b = part->vel.y / 8.0f;
                if (--part->vel.y == 0.0f)
                    part->active = 0;
            }
            if (part->color.r > obj->alpha) {
                part->color.r = obj->alpha;
                part->color.g = obj->alpha;
                part->color.b = obj->alpha;
            }
        }
    }
}

/* Emits the next ring part of this effect */
void fx_emit_ring_item_ring_column(Obj *obj, Emitter *emitter)
{
    ObjPart *part;

    if (!--emitter->timer) {
        part = obj->part[emitter->idx + 6];
        if (!part->active) {
            emitter->timer = 15;
            obj_part_set_model(part, g_res_kyoutsuu, 108);
            part->active = 1;
            part->scale.x = part->scale.y = part->scale.z = 0.0f;
            part->flags = DRAW_POS | DRAW_SCALE | DRAW_TINT | DRAW_CULL_RADIUS;
            part->color.r = 1.0f;
            part->color.g = 1.0f;
            part->color.b = 1.0f;
            part->vel.x = 0.049999997f;
            part->vel.y = 8.0f;
            part->size = 2.0f;
            emitter->idx = (emitter->idx + 1) % 4;
        } else {
            emitter->timer = 1;
        }
    }
}

/* Resets the ring emitter of this effect and emits the first ring */
void fx_restart_ring_emitter_item_ring_column(Obj *obj)
{
    Emitter *emitter = (Emitter *)&obj->y0;

    emitter->idx = 0;
    emitter->timer = 1;
    fx_emit_ring_item_ring_column(obj, emitter);
}

/* Runs the fall, impact and ring steps of this effect */
void fx_tick_item_ring_column_sequence(Obj *obj)
{
    ObjPart *ring;
    ObjPart *part;
    Emitter *emitter = (Emitter *)&obj->y0;

    switch (obj->sub) {
    case 0:
        ring = obj->part[9];
        switch (obj->step) {
        case 0:
            obj->step++;
            obj->vel.y = -30.0f;
            obj->acc.y = -1.0f;
            obj_part_set_model(ring, g_res_kyoutsuu, 107);
            ring->active = 1;
            ring->flags = DRAW_POS | DRAW_SCALE;
        case 1:
            obj->pos.y += obj->vel.y;
            obj->vel.y += obj->acc.y;
            if (obj->pos.y <= emitter->y0) {
                obj->step++;
                obj->pos.y = emitter->y0;
            }
            break;
        case 2:
            ring->scale.y -= 0.099999994f;
            if (ring->scale.y <= 0.0f) {
                obj->sub++;
                obj->step = 0;
                obj->timer = 60;
                fx_spawn_item_light_column(obj);
                ring->active = 0;
                fx_restart_ring_emitter_item_ring_column(obj);
            }
            break;
        }
        break;
    case 1:
        fx_emit_ring_item_ring_column(obj, emitter);
        fx_move_rings_item_ring_column(obj, emitter);
        if (--obj->timer == 0) {
            obj->sub++;
            obj->step = 0;
            part = obj->part[0];
            obj_part_set_model(part, g_res_kyoutsuu, 110);
            part->active = 1;
            part->scale.y = 1.0f;
            part->scale.z = 0.19999999f;
            part->scale.x = 0.19999999f;
            part->flags = DRAW_POS | DRAW_SCALE | DRAW_TINT | DRAW_CULL_RADIUS;
            part->color.r = obj->alpha;
            part->color.g = obj->alpha;
            part->color.b = obj->alpha;
            part->vel.y = 20.0f;
            part->size = 6.0f;
        }
        break;
    case 2:
        fx_emit_ring_item_ring_column(obj, emitter);
        fx_move_rings_item_ring_column(obj, emitter);
        part = obj->part[0];
        part->scale.x += 0.19999999f;
        part->scale.z += 0.19999999f;
        if (part->scale.x >= 4.0f)
            obj->sub++;
        break;
    case 3:
        fx_emit_ring_item_ring_column(obj, emitter);
        fx_move_rings_item_ring_column(obj, emitter);
        part = obj->part[0];
        part->scale.x += 0.099999994f;
        part->scale.z += 0.099999994f;
        part->color.r = obj->alpha;
        part->color.g = obj->alpha;
        part->color.b = obj->alpha;
        if ((obj->alpha -= 0.049999997f) <= 0.0f)
            obj->phase = 2;
        break;
    }
}

void fx_tick_item_ring_column(Obj *obj)
{
    switch (obj->phase) {
    case 0:
        obj->phase++;
    case 1:
        fx_tick_item_ring_column_sequence(obj);
        break;
    case 2:
        obj->phase++;
        break;
    case 3:
        obj_destroy((GameObject *)obj);
        break;
    }
}

void fx_tick_item_light_column(Obj *obj)
{
    ObjPart *part;
    int i;
    float amount;

    switch (obj->phase) {
    case 0:
        obj->phase++;
        obj->timer = 1;
        obj->count_a = 0;
    case 1:
        if (--obj->timer == 0) {
            obj->timer = 1;
            part = obj->part[obj->count_a];
            if (!part->active) {
                part->active = 1;
                part->color.a = 1.0f;
                part->pos = k_item_light_column_pos;
                part->rot.y = ((unsigned int)(math_rand_float() * RAND_SPAN) % 32) << 11;
                amount = ((unsigned int)(math_rand_float() * RAND_SPAN) % 16 + 5) / 10.0f;
                part->scale.x = part->scale.y = part->scale.z = amount;
                part->vel.y = (unsigned int)(math_rand_float() * RAND_SPAN) % 10 + 14.0f;
                part->rvel.y = -1;
                amount = (unsigned int)(math_rand_float() * RAND_SPAN) % 6 + 2;
                part->vel.x = math_cos_angle16(HEADING_BASE - part->rot.y) * amount;
                part->vel.z = math_sin_angle16(HEADING_BASE - part->rot.y) * amount;
                obj->timer = 6;
                obj->count_a = (obj->count_a + 1) % 10;
            }
        }
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            if (part->active) {
                part->pos.x += part->vel.x;
                part->pos.z += part->vel.z;
                part->pos.y += part->vel.y;
                part->vel.y += part->rvel.y;
                part->color.r = obj->owner->alpha;
                part->color.g = obj->owner->alpha;
                part->color.b = obj->owner->alpha;
                if (part->pos.y < 0.0f)
                    part->active = 0;
            }
        }
        if (obj->owner->phase >= 2)
            obj->phase++;
        break;
    case 2:
        obj->phase++;
    case 3:
        obj_destroy((GameObject *)obj);
        break;
    }
}
