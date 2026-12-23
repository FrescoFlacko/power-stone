/* @unit 0c045f9c-0c046360 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#include "game/globals.h"

typedef struct {
    signed char f0;
    signed char f1;
    signed char f2;
    signed char f3;
    signed char f4;
    signed char f5;
    char pad[20 - 6];
} FxWork;

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_part_change_model(ObjPart *, void *, int);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void *memset(void *dst, int c, unsigned int n);
extern int g_res_kyoutsuu;
extern Fighter g_players[2];

void fx_tick_pickup_spin_rings(GameObject *o);

void fx_spawn_pickup_spin_rings(GameObject *owner)
{
    GameObject *o;
    ObjPart *part;
    signed char i;

    if ((o = obj_create(6, 1, 4, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = owner->slot;
        o->flags = 15;
        o->prio = 32;
        o->update = fx_tick_pickup_spin_rings;
        o->pos = k_pickup_spin_rings_pos;
        o->attach_mtx = 0;
        o->rot = k_pickup_spin_rings_rot;
        o->scale = k_pickup_spin_rings_scale;
        o->owner = owner;
        part = o->part[0];
        obj_part_set_model(part, &g_res_kyoutsuu, 124);
        part->active = 1;
        part->flags = 31;
        part->rot = owner->rot;
        part->scale.x = part->scale.y = 1.0f;
        part->scale.z = 0.099999994f;
        for (i = 1; i < 4; i++) {
            part = o->part[i];
            obj_part_set_model(part, &g_res_kyoutsuu, 124);
            part->active = 0;
            part->flags = 0x21F;
        }
    }
}

void fx_tick_pickup_spin_rings(GameObject *o)
{
    FxWork *w;
    ObjPart *part;
    int alive;
    int i;

    w = &(*(FxWork *)&o->rec);
    alive = 0;
    switch (o->state) {
    case 0:
        o->state++;
        memset(w, 0, sizeof(FxWork));
        w->f0 = 0;
        w->f1 = 4;
        o->timer = 4;
        o->count_a = 3;
    case 1:
        part = o->part[0];
        if (((signed char)part->active) != 0) {
            alive++;
            thunk_math_mat_get_translate(&g_players[o->slot].body[g_players[o->slot].power_form][3],
                                         &part->pos);
            part->rot = o->owner->rot;
            part->rot.x += -10922;
            part->scale.z += 0.125f;
            part->scale.x -= 0.099999994f;
            part->scale.y -= 0.099999994f;
            if (--w->f1 == 0) {
                w->f1 = 4;
                w->f0 ^= 1;
                obj_part_change_model(part, &g_res_kyoutsuu, w->f0 + 124);
            }
            if (part->scale.x <= 0.0f) {
                part->active = 0;
                w->f5 = 1;
            }
        }
        if (--o->timer == 0 && o->count_a != 0) {
            o->timer = 1;
            part = o->part[w->f2 + 1];
            if (((signed char)part->active) == 0) {
                o->timer = 4;
                o->count_a--;
                part->active = 1;
                obj_part_change_model(part, &g_res_kyoutsuu, w->f2 * 2 + 112);
                part->scale.x = part->scale.y = part->scale.z = 0.125f;
                part->color.r = part->color.g = part->color.b = 1.0f;
                thunk_math_mat_get_translate(
                    &g_players[o->slot].body[g_players[o->slot].power_form][2], &part->pos);
                part->rot = o->owner->rot;
                part->rot.x += -10922;
                w->f2 = (w->f2 + 1) % 3;
            }
        }
        for (i = 1; i < 4; i++) {
            part = o->part[i];
            if (((signed char)part->active) != 0) {
                part->scale.x += 0.049999997f;
                part->scale.y += 0.049999997f;
                part->scale.z += 0.049999997f;
                part->color.r -= 0.099999994f;
                part->color.g -= 0.099999994f;
                part->color.b -= 0.099999994f;
                alive++;
                if (part->color.r <= 0.0f) {
                    part->active = 0;
                }
            }
        }
        if (alive == 0) {
            o->state++;
        }
        break;
    case 2:
        o->state++;
        break;
    case 3:
        obj_destroy(o);
        break;
    }
}
