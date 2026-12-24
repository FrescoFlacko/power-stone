/* @unit 0c04aa24-0c04add0 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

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

/* Spawns an expanding shock ring at the source. Kind 0 adds a pair of flat spinning rings to the
   two billboards. */
void fx_spawn_hit_freeze_sprites(GameObject *source, signed char kind)
{
    GameObject *obj;
    ObjPartView *part;
    int count;

    if (kind) {
        count = 2;
    } else {
        count = 4;
    }
    if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, count, 0))) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = 2;
        obj->state = 0;
        obj->timer = 0;
        obj->kind = kind;
        obj->flags = DRAW_POS;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_hit_freeze_sprites;
        obj->attach_mtx = 0;
        obj->pos = source->pos;
        part = ((ObjPartView **)obj->part)[0];
        obj_part_set_model((ObjPart *)part, &g_res_kyoutsuu, 96);
        part->active = 1;
        part->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        part->g = 1.0f;
        part->b = 1.0f;
        part->a = 1.0f;
        part = ((ObjPartView **)obj->part)[1];
        obj_part_set_model((ObjPart *)part, &g_res_kyoutsuu, 96);
        part->active = 0;
        part->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        part->g = 1.0f;
        part->b = 1.0f;
        part->a = 1.0f;
        if (kind == 0) {
            part = ((ObjPartView **)obj->part)[2];
            obj_part_set_model((ObjPart *)part, &g_res_kyoutsuu, 97);
            part->active = 1;
            part->flags = DRAW_ROT_Y | DRAW_SCALE | DRAW_TINT;
            part->g = 1.0f;
            part->b = 1.0f;
            part->a = 1.0f;
            part = ((ObjPartView **)obj->part)[3];
            obj_part_set_model((ObjPart *)part, &g_res_kyoutsuu, 97);
            part->active = 0;
            part->flags = DRAW_ROT_Y | DRAW_SCALE | DRAW_TINT;
            part->g = 1.0f;
            part->b = 1.0f;
            part->a = 1.0f;
        }
    }
}

/* Expands the rings for 30 frames. The second of each pair starts ten frames after the first, and
   each darkens ten frames after it appears; the flat rings also sink as they spin. */
void fx_tick_hit_freeze_sprites(GameObject *obj)
{
    int i;
    int count;
    ObjPartView *part;

    if (obj->kind != 0) {
        count = 2;
    } else {
        count = 4;
    }
    switch (obj->state) {
    case 0:
        for (i = 0; i < count; i++) {
            part = ((ObjPartView **)obj->part)[i];
            switch (i) {
            case 0:
                part->scale.x += 2.0f;
                part->scale.y += 2.0f;
                if (obj->timer > 10) {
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
                if (obj->timer > 20) {
                    part->active = 0;
                }
                break;
            case 1:
                if (obj->timer > 10) {
                    part->active = 1;
                    part->scale.x += 2.0f;
                    part->scale.y += 2.0f;
                    if (obj->timer > 20) {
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
                if (obj->timer > 10) {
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
                if (obj->timer > 10) {
                    part->active = 1;
                    part->rot.y -= 0xE39;
                    part->scale.x += 0.199999988f;
                    part->scale.y -= 0.049999997f;
                    part->scale.z += 0.199999988f;
                    if (obj->timer > 20) {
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
        if (++obj->timer >= 30) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
