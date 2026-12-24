/* @unit 0c045f9c-0c046360 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    signed char frame;
    signed char frame_timer;
    signed char next_ring;
    signed char f3;
    signed char f4;
    signed char core_done;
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

/* Spawns the pickup effect: a core model turned like its owner and three hidden rings. */
void fx_spawn_pickup_spin_rings(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;
    signed char i;

    if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 4, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_STEADY;
        obj->update = fx_tick_pickup_spin_rings;
        obj->pos = k_pickup_spin_rings_pos;
        obj->attach_mtx = 0;
        obj->rot = k_pickup_spin_rings_rot;
        obj->scale = k_pickup_spin_rings_scale;
        obj->owner = owner;
        part = obj->part[0];
        obj_part_set_model(part, &g_res_kyoutsuu, 124);
        part->active = 1;
        part->flags = DRAW_POS_ROT_SCALE;
        part->rot = owner->rot;
        part->scale.x = part->scale.y = 1.0f;
        part->scale.z = 0.099999994f;
        for (i = 1; i < 4; i++) {
            part = obj->part[i];
            obj_part_set_model(part, &g_res_kyoutsuu, 124);
            part->active = 0;
            part->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
        }
    }
}

/* Stretches the core along its axis as it narrows, flickering between two models, and releases the
   three rings four frames apart from joint 2. Each ring grows and darkens; the effect ends when
   nothing is left to show. */
void fx_tick_pickup_spin_rings(GameObject *obj)
{
    FxWork *work;
    ObjPart *part;
    int alive;
    int i;

    work = &(*(FxWork *)&obj->rec);
    alive = 0;
    switch (obj->state) {
    case 0:
        obj->state++;
        memset(work, 0, sizeof(FxWork));
        work->frame = 0;
        work->frame_timer = 4;
        obj->timer = 4;
        obj->count_a = 3;
    case 1:
        part = obj->part[0];
        if (((signed char)part->active) != 0) {
            alive++;
            thunk_math_mat_get_translate(
                &g_players[obj->slot].body[g_players[obj->slot].power_form][3], &part->pos);
            part->rot = obj->owner->rot;
            part->rot.x += -10922;
            part->scale.z += 0.125f;
            part->scale.x -= 0.099999994f;
            part->scale.y -= 0.099999994f;
            if (--work->frame_timer == 0) {
                work->frame_timer = 4;
                work->frame ^= 1;
                obj_part_change_model(part, &g_res_kyoutsuu, work->frame + 124);
            }
            if (part->scale.x <= 0.0f) {
                part->active = 0;
                work->core_done = 1;
            }
        }
        if (--obj->timer == 0 && obj->count_a != 0) {
            obj->timer = 1;
            part = obj->part[work->next_ring + 1];
            if (((signed char)part->active) == 0) {
                obj->timer = 4;
                obj->count_a--;
                part->active = 1;
                obj_part_change_model(part, &g_res_kyoutsuu, work->next_ring * 2 + 112);
                part->scale.x = part->scale.y = part->scale.z = 0.125f;
                part->color.r = part->color.g = part->color.b = 1.0f;
                thunk_math_mat_get_translate(
                    &g_players[obj->slot].body[g_players[obj->slot].power_form][2], &part->pos);
                part->rot = obj->owner->rot;
                part->rot.x += -10922;
                work->next_ring = (work->next_ring + 1) % 3;
            }
        }
        for (i = 1; i < 4; i++) {
            part = obj->part[i];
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
            obj->state++;
        }
        break;
    case 2:
        obj->state++;
        break;
    case 3:
        obj_destroy(obj);
        break;
    }
}
