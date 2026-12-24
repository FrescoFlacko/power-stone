/* @unit 0c049e68-0c04a13c */
/* The name that pops up over a fighter who picks up an item. */
#include "game/globals.h"
#include "../include/ps1_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
typedef struct {
    char p00[0x18];
    signed char f18;
    signed char f19;
} SaveOptionsView;
extern SaveOptionsView g_save_options;
extern int sprintf(char *out, const char *fmt, ...);
extern void ui_draw_world_text(Vec3 *, char *, float, signed char);
void item_tick_pickup_popup(GameObject *o);

/* Creates the popup for item kind `k`, unless either of two options is set. */
void item_spawn_pickup_popup(GameObject *owner, char k)
{
    GameObject *obj;

    if (!g_save_options.f18 && !g_save_options.f19) {
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
            obj->active = 1;
            obj->slot = owner->slot;
            obj->visible = 0;
            obj->update = item_tick_pickup_popup;
            obj->scale.x = 0.199999988f;
            obj->pos = owner->pos;
            obj->timer = 10;
            obj->vel.x = k_item_spawn_pickup_popup_vel[owner->kind];
            obj->vel.y = 30.0f;
            obj->step2 = k;
            obj->owner = owner;
        }
    }
}

/* Animates the popup above its fighter: it grows with two bounces between 1.2 and 1.0 (10, then three times 5
   frames), stays for 40 and is gone. scale.x is the text size and vel.y the height above the fighter; both ease to
   the target of each step. */
void item_tick_pickup_popup(GameObject *obj)
{
    char text[12];

    if (obj->state == 0) {
        switch (obj->sub) {
        case 0:
            obj->scale.x += (-obj->scale.x + 1.19999993f) / (float)obj->timer;
            obj->vel.y += (-obj->vel.y + 55.0f) / (float)obj->timer;
            if (--obj->timer <= 0) {
                obj->timer = 5;
                obj->sub++;
            }
            break;
        case 1:
            obj->scale.x += (-obj->scale.x + 1.0f) / (float)obj->timer;
            obj->vel.y += (-obj->vel.y + 50.0f) / (float)obj->timer;
            if (--obj->timer <= 0) {
                obj->timer = 5;
                obj->sub++;
            }
            break;
        case 2:
            obj->scale.x += (-obj->scale.x + 1.19999993f) / (float)obj->timer;
            obj->vel.y += (-obj->vel.y + 55.0f) / (float)obj->timer;
            if (--obj->timer <= 0) {
                obj->timer = 5;
                obj->sub++;
            }
            break;
        case 3:
            obj->scale.x += (-obj->scale.x + 1.0f) / (float)obj->timer;
            obj->vel.y += (-obj->vel.y + 50.0f) / (float)obj->timer;
            if (--obj->timer <= 0) {
                obj->timer = 40;
                obj->sub++;
            }
            break;
        case 4:
            obj->vel.y = 50.0f;
            if (--obj->timer <= 0) {
                obj->state++;
            }
            break;
        }
        obj->pos.x = obj->owner->pos.x;
        obj->pos.z = obj->owner->pos.z;
        obj->pos.y = obj->owner->pos.y + obj->vel.x + obj->vel.y;
        switch (obj->step2) {
        case 0:
            sprintf(text, k_txt_power_up);
            break;
        case 1:
            sprintf(text, k_txt_life_up);
            break;
        }
        ui_draw_world_text(&obj->pos, text, obj->scale.x, 1);
    } else {
        obj_destroy(obj);
    }
}
