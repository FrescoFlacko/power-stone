/* @unit 0c049e68-0c04a13c */
#include "game/globals.h"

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

void item_spawn_pickup_popup(GameObject *owner, char k)
{
    GameObject *o;

    if (!g_save_options.f18 && !g_save_options.f19) {
        if ((o = obj_create(5, 1, 1, 0)) != 0) {
            o->active = 1;
            o->slot = owner->slot;
            o->visible = 0;
            o->update = item_tick_pickup_popup;
            o->scale.x = 0.199999988f;
            o->pos = owner->pos;
            o->timer = 10;
            o->vel.x = k_item_spawn_pickup_popup_vel[owner->kind];
            o->vel.y = 30.0f;
            o->step2 = k;
            o->owner = owner;
        }
    }
}

void item_tick_pickup_popup(GameObject *o)
{
    char s[12];

    if (o->state == 0) {
        switch (o->sub) {
        case 0:
            o->scale.x += (-o->scale.x + 1.19999993f) / (float)o->timer;
            o->vel.y += (-o->vel.y + 55.0f) / (float)o->timer;
            if (--o->timer <= 0) {
                o->timer = 5;
                o->sub++;
            }
            break;
        case 1:
            o->scale.x += (-o->scale.x + 1.0f) / (float)o->timer;
            o->vel.y += (-o->vel.y + 50.0f) / (float)o->timer;
            if (--o->timer <= 0) {
                o->timer = 5;
                o->sub++;
            }
            break;
        case 2:
            o->scale.x += (-o->scale.x + 1.19999993f) / (float)o->timer;
            o->vel.y += (-o->vel.y + 55.0f) / (float)o->timer;
            if (--o->timer <= 0) {
                o->timer = 5;
                o->sub++;
            }
            break;
        case 3:
            o->scale.x += (-o->scale.x + 1.0f) / (float)o->timer;
            o->vel.y += (-o->vel.y + 50.0f) / (float)o->timer;
            if (--o->timer <= 0) {
                o->timer = 40;
                o->sub++;
            }
            break;
        case 4:
            o->vel.y = 50.0f;
            if (--o->timer <= 0) {
                o->state++;
            }
            break;
        }
        o->pos.x = o->owner->pos.x;
        o->pos.z = o->owner->pos.z;
        o->pos.y = o->owner->pos.y + o->vel.x + o->vel.y;
        switch (o->step2) {
        case 0:
            sprintf(s, k_txt_power_up);
            break;
        case 1:
            sprintf(s, k_txt_life_up);
            break;
        }
        ui_draw_world_text(&o->pos, s, o->scale.x, 1);
    } else {
        obj_destroy(o);
    }
}
