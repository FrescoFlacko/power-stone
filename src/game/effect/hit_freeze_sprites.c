/* @unit 0c04aa24-0c04add0 -extra=a=400 */
#include "game/globals.h"

typedef struct {
    signed char active;
    unsigned char f1;
    short flags;
    Vec3 pos;
    Rot3 rot;
    Vec3 scale;
    Vec3 f28;
    Vec3 f34;
    float r, g, b, a;
} ObjPartView;

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);

void fx_tick_hit_freeze_sprites(GameObject *o);

void fx_spawn_hit_freeze_sprites(GameObject *src, signed char kind)
{
    GameObject *o;
    ObjPartView *part;
    int count;

    if (kind) {
        count = 2;
    } else {
        count = 4;
    }
    if ((o = obj_create(6, 1, count, 0))) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->state = 0;
        o->timer = 0;
        o->kind = kind;
        o->flags = 1;
        o->prio = 25;
        o->update = fx_tick_hit_freeze_sprites;
        o->attach_mtx = 0;
        o->pos = src->pos;
        part = ((ObjPartView **)o->part)[0];
        obj_part_set_model((ObjPart *)part, &g_res_kyoutsuu, 96);
        part->active = 1;
        part->flags = 0x231;
        part->g = 1.0f;
        part->b = 1.0f;
        part->a = 1.0f;
        part = ((ObjPartView **)o->part)[1];
        obj_part_set_model((ObjPart *)part, &g_res_kyoutsuu, 96);
        part->active = 0;
        part->flags = 0x231;
        part->g = 1.0f;
        part->b = 1.0f;
        part->a = 1.0f;
        if (kind == 0) {
            part = ((ObjPartView **)o->part)[2];
            obj_part_set_model((ObjPart *)part, &g_res_kyoutsuu, 97);
            part->active = 1;
            part->flags = 0x214;
            part->g = 1.0f;
            part->b = 1.0f;
            part->a = 1.0f;
            part = ((ObjPartView **)o->part)[3];
            obj_part_set_model((ObjPart *)part, &g_res_kyoutsuu, 97);
            part->active = 0;
            part->flags = 0x214;
            part->g = 1.0f;
            part->b = 1.0f;
            part->a = 1.0f;
        }
    }
}

void fx_tick_hit_freeze_sprites(GameObject *o)
{
    int i;
    int count;
    ObjPartView *part;

    if (o->kind != 0) {
        count = 2;
    } else {
        count = 4;
    }
    switch (o->state) {
    case 0:
        for (i = 0; i < count; i++) {
            part = ((ObjPartView **)o->part)[i];
            switch (i) {
            case 0:
                part->scale.x += 2.0f;
                part->scale.y += 2.0f;
                if (o->timer > 10) {
                    part->g -= 0.099999994f;
                    part->b -= 0.099999994f;
                    part->a -= 0.099999994f;
                    if (part->g <= 0.0f) {
                        part->g = 0.0f;
                    }
                    if (part->b <= 0.0f) {
                        part->b = 0.0f;
                    }
                    if (part->a <= 0.0f) {
                        part->a = 0.0f;
                    }
                }
                if (o->timer > 20) {
                    part->active = 0;
                }
                break;
            case 1:
                if (o->timer > 10) {
                    part->active = 1;
                    part->scale.x += 2.0f;
                    part->scale.y += 2.0f;
                    if (o->timer > 20) {
                        part->g -= 0.099999994f;
                        part->b -= 0.099999994f;
                        part->a -= 0.099999994f;
                        if (part->g <= 0.0f) {
                            part->g = 0.0f;
                        }
                        if (part->b <= 0.0f) {
                            part->b = 0.0f;
                        }
                        if (part->a <= 0.0f) {
                            part->a = 0.0f;
                        }
                    }
                }
                break;
            case 2:
                part->rot.y -= 0xE39;
                part->scale.x += 0.199999988f;
                part->scale.y -= 0.049999997f;
                part->scale.z += 0.199999988f;
                if (o->timer > 10) {
                    part->g -= 0.099999994f;
                    part->b -= 0.099999994f;
                    part->a -= 0.099999994f;
                    if (part->g <= 0.0f) {
                        part->g = 0.0f;
                    }
                    if (part->b <= 0.0f) {
                        part->b = 0.0f;
                    }
                    if (part->a <= 0.0f) {
                        part->a = 0.0f;
                    }
                }
                if (part->scale.y <= 0.0f) {
                    part->active = 0;
                }
                break;
            case 3:
                if (o->timer > 10) {
                    part->active = 1;
                    part->rot.y -= 0xE39;
                    part->scale.x += 0.199999988f;
                    part->scale.y -= 0.049999997f;
                    part->scale.z += 0.199999988f;
                    if (o->timer > 20) {
                        part->g -= 0.099999994f;
                        part->b -= 0.099999994f;
                        part->a -= 0.099999994f;
                        if (part->g <= 0.0f) {
                            part->g = 0.0f;
                        }
                        if (part->b <= 0.0f) {
                            part->b = 0.0f;
                        }
                        if (part->a <= 0.0f) {
                            part->a = 0.0f;
                        }
                    }
                    if (part->scale.y <= 0.0f) {
                        part->active = 0;
                    }
                }
                break;
            }
        }
        if (++o->timer >= 30) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
