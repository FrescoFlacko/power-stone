/* @unit 0c03598c-0c035c84 -extra=a=400 */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *p, void *res, int id);
extern void math_vec3_add(Vec3 *out, Vec3 *a, Vec3 *b);
extern void math_vec3_sub(Vec3 *out, Vec3 *a, Vec3 *b);
extern void math_vec3_mul_xyz(Vec3 *v, float x, float y, float z);
void fx_tick_ryoma_spinning_triplet(GameObject *o);

/* Spawns the three pieces that tumble through Ryoma's entrance; a table says which are shown
   first. */
void fx_spawn_ryoma_spinning_triplet(Fighter *owner)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->owner = (GameObject *)owner;
        if (owner->slot) {
            obj->prio = LIGHT_P2;
        } else {
            obj->prio = LIGHT_P1;
        }
        obj->update = fx_tick_ryoma_spinning_triplet;
        obj->pos = owner->pos;
        obj->rot = owner->rot;
        obj->timer = k_ryoma_spinning_triplet_timer_tbl[0];
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            part->active = k_ryoma_triplet_active[i];
            part->flags = DRAW_POS_ROT;
            obj_part_set_model(
                part, ((char *)g_spr_bank_player_fx) + (signed char)(owner->slot * SPR_BANK_SIZE),
                k_ryoma_triplet_models[i]);
            part->pos = k_ryoma_spinning_triplet_pos[i * 2];
        }
    }
}

/* Moves piece 0 between two table points while it tumbles, then swaps it for pieces 1 and 2, which
   fly apart to their own end points. It ends when Ryoma leaves the entrance state. */
void fx_tick_ryoma_spinning_triplet(GameObject *obj)
{
    ObjPart *part;
    float rate;

    switch (obj->state) {
    case 0:
        obj->state++;
        part = obj->part[0];
        math_vec3_sub(&part->vel, &k_ryoma_spinning_triplet_pos[1],
                      &k_ryoma_spinning_triplet_pos[0]);
        rate = 1.0f / k_ryoma_spinning_triplet_timer_tbl[0];
        math_vec3_mul_xyz(&part->vel, rate, rate, rate);
    case 1:
        switch (obj->sub) {
        case 0:
            part = obj->part[0];
            math_vec3_add(&part->pos, &part->pos, &part->vel);
            part->rot.x += 0x16C;
            part->rot.y += 0x222;
            part->rot.z += 0x2D8;
            obj->timer--;
            if (obj->timer == 0) {
                obj->sub++;
                obj->timer = k_ryoma_spinning_triplet_timer_tbl[1];
                part->active = 0;
                part = obj->part[1];
                part->active = 1;
                math_vec3_sub(&part->vel, &k_ryoma_spinning_triplet_pos[3],
                              &k_ryoma_spinning_triplet_pos[2]);
                rate = 1.0f / k_ryoma_spinning_triplet_timer_tbl[1];
                math_vec3_mul_xyz(&part->vel, rate, rate, rate);
                part = obj->part[2];
                part->active = 1;
                math_vec3_sub(&part->vel, &k_ryoma_spinning_triplet_pos[5],
                              &k_ryoma_spinning_triplet_pos[4]);
                rate = 1.0f / k_ryoma_spinning_triplet_timer_tbl[2];
                math_vec3_mul_xyz(&part->vel, rate, rate, rate);
            }
            break;
        default:
            part = obj->part[1];
            math_vec3_add(&part->pos, &part->pos, &part->vel);
            part->rot.x += 0x222;
            part->rot.y += 0x2D8;
            part->rot.z += 0x16C;
            part = obj->part[2];
            math_vec3_add(&part->pos, &part->pos, &part->vel);
            part->rot.x += 0x2D8;
            part->rot.y += 0x16C;
            part->rot.z += 0x222;
            obj->timer--;
            if (obj->timer == 0) {
                obj->state++;
            }
            break;
        }
        if (((Fighter *)obj->owner)->state_id != PL_STATE_ENTRANCE) {
            obj->state++;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
