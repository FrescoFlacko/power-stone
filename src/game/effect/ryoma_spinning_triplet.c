/* @unit 0c03598c-0c035c84 -extra=a=400 */
#include "game/globals.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void math_vec3_add(Vec3 *out, Vec3 *a, Vec3 *b);
extern void math_vec3_sub(Vec3 *out, Vec3 *a, Vec3 *b);
extern void math_vec3_mul_xyz(Vec3 *v, float x, float y, float z);
void fx_tick_ryoma_spinning_triplet(GameObject *o);

void fx_spawn_ryoma_spinning_triplet(Fighter *owner)
{
    GameObject *o;
    ObjPart *part;
    int i;

    if ((o = obj_create(5, 1, 3, 0)) != 0) {
        o->active = 1;
        o->slot = owner->slot;
        o->visible = 1;
        o->flags = 15;
        o->owner = (GameObject *)owner;
        if (owner->slot) {
            o->prio = 4;
        } else {
            o->prio = 2;
        }
        o->update = fx_tick_ryoma_spinning_triplet;
        o->pos = owner->pos;
        o->rot = owner->rot;
        o->timer = k_ryoma_spinning_triplet_timer_tbl[0];
        for (i = 0; i < o->nparts; i++) {
            part = o->part[i];
            part->active = k_ryoma_triplet_active[i];
            part->flags = 15;
            obj_part_set_model(part,
                               ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * 24),
                               k_ryoma_triplet_models[i]);
            part->pos = k_ryoma_spinning_triplet_pos[i * 2];
        }
    }
}

void fx_tick_ryoma_spinning_triplet(GameObject *o)
{
    ObjPart *part;
    float s;

    switch (o->state) {
    case 0:
        o->state++;
        part = o->part[0];
        math_vec3_sub(&part->vel, &k_ryoma_spinning_triplet_pos[1], &k_ryoma_spinning_triplet_pos[0]);
        s = 1.0f / k_ryoma_spinning_triplet_timer_tbl[0];
        math_vec3_mul_xyz(&part->vel, s, s, s);
    case 1:
        switch (o->sub) {
        case 0:
            part = o->part[0];
            math_vec3_add(&part->pos, &part->pos, &part->vel);
            part->rot.x += 0x16C;
            part->rot.y += 0x222;
            part->rot.z += 0x2D8;
            o->timer--;
            if (o->timer == 0) {
                o->sub++;
                o->timer = k_ryoma_spinning_triplet_timer_tbl[1];
                part->active = 0;
                part = o->part[1];
                part->active = 1;
                math_vec3_sub(&part->vel, &k_ryoma_spinning_triplet_pos[3], &k_ryoma_spinning_triplet_pos[2]);
                s = 1.0f / k_ryoma_spinning_triplet_timer_tbl[1];
                math_vec3_mul_xyz(&part->vel, s, s, s);
                part = o->part[2];
                part->active = 1;
                math_vec3_sub(&part->vel, &k_ryoma_spinning_triplet_pos[5], &k_ryoma_spinning_triplet_pos[4]);
                s = 1.0f / k_ryoma_spinning_triplet_timer_tbl[2];
                math_vec3_mul_xyz(&part->vel, s, s, s);
            }
            break;
        default:
            part = o->part[1];
            math_vec3_add(&part->pos, &part->pos, &part->vel);
            part->rot.x += 0x222;
            part->rot.y += 0x2D8;
            part->rot.z += 0x16C;
            part = o->part[2];
            math_vec3_add(&part->pos, &part->pos, &part->vel);
            part->rot.x += 0x2D8;
            part->rot.y += 0x16C;
            part->rot.z += 0x222;
            o->timer--;
            if (o->timer == 0) {
                o->state++;
            }
            break;
        }
        if (((Fighter *)o->owner)->state_id != 22) {
            o->state++;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
