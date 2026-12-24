/* @unit 0c05d4e4-0c05d8c4 @fill 00 -extra=a=400 -macsave=1 */
/* Treasure chest: appears, waits for a hit, opens. */

#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    char f0;
    Vec3 pos;
    int f10;
    char pad14[0x1c - 0x14];
    Vec3 scale;
    Vec3 vel;
} Node;

extern int game_should_end_effects(GameObject *o);


/* Tick of the treasure chest */
void item_chest_tick(GameObject *obj)
{
    if (game_should_end_effects(obj)) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        item_chest_appear(obj);
        break;
    case 1:
        item_chest_wait_and_open(obj);
        break;
    case 2:
        thunk_obj_destroy(obj);
        return;
    }
    g_item_player_flags[obj->work_b] = 1;
}

/* Chest: appears */
void item_chest_appear(GameObject *obj)
{
    float scale = ((Node *)obj->part[6])->scale.x;
    int i;

    scale += 0.049999997f;
    if (scale >= 1.0f) {
        scale = 1.0f;
        for (i = 0; i < 6; i++) {
            ((Node **)obj->part)[i]->f0 = 1;
        }
        obj->hit_on[1] = 0;
        ((Node **)obj->part)[5]->f0 = 1;
        ((Node *)obj->part[6])->f0 = 0;
        obj->state++;
        obj->sub = 0;
        obj->count_a = 0;
    }
    ((Node *)obj->part[6])->scale.x = scale;
    ((Node *)obj->part[6])->scale.z = scale;
}

/* Chest: waits and opens when hit */
void item_chest_wait_and_open(GameObject *obj)
{
    int i;

    switch (obj->sub) {
    case 0:
        if (++obj->count_a >= 300) {
            obj->sub++;
            obj->timer = 0;
            obj->hit_on[1] = 1;
            obj->hit_on[2] = 1;
            ((Node **)obj->part)[5]->f0 = 0;
            return;
        }
        if (obj->mode || obj_find_contact_player(obj)) {
            obj->sub++;
            obj->timer = 0;
            obj->hit_on[1] = 1;
            obj->hit_on[2] = 1;
            ((Node **)obj->part)[5]->f0 = 0;
            return;
        }
        return;
    case 1:
        if (obj->timer % 4 == 0) {
            obj->pos.x += 5.0f;
        } else if (obj->timer % 4 == 2) {
            obj->pos.x -= 5.0f;
        }
        if (++obj->timer >= 6) {
            obj->sub++;
            obj->timer = 0;
            for (i = 2; i < 5; i++) {
                ((Node **)obj->part)[i]->vel.x = math_rand_next() % 10 - 10;
                ((Node **)obj->part)[i]->vel.y = math_rand_next() % 10 + 40;
                ((Node **)obj->part)[i]->vel.z = -(float)(math_rand_next() % 20);
                math_vec3_normalize_fast(&((Node **)obj->part)[i]->vel);
                ((Node **)obj->part)[i]->vel.x *= 10.0f;
                ((Node **)obj->part)[i]->vel.y *= 10.0f;
                ((Node **)obj->part)[i]->vel.z *= 10.0f;
                continue;
            }
            snd_play_side_se(obj->slot, SE_CHEST_OPEN);
        }
        break;
    case 2:
        ((Node **)obj->part)[0]->f10 += 728;
        for (i = 2; i < 5; i++) {
            ((Node **)obj->part)[i]->vel.y += -1.0f;
            ((Node **)obj->part)[i]->pos.x += ((Node **)obj->part)[i]->vel.x;
            ((Node **)obj->part)[i]->pos.y += ((Node **)obj->part)[i]->vel.y;
            ((Node **)obj->part)[i]->pos.z += ((Node **)obj->part)[i]->vel.z;
            if (((Node **)obj->part)[i]->pos.y > -40.0f) {
                continue;
            } else {
                ((Node **)obj->part)[i]->pos.y = -40.0f;
                ((Node **)obj->part)[i]->vel.x = 0.0f;
                ((Node **)obj->part)[i]->vel.y = 0.0f;
                ((Node **)obj->part)[i]->vel.z = 0.0f;
            }
        }
        if (++obj->timer >= 30) {
            obj->sub++;
            obj->timer = 0;
            item_spawn_weapon(obj->work_b, obj->item_kind);
        }
        break;
    default:
        obj->visible = obj->timer % 2;
        if (++obj->timer >= 10) {
            obj->state++;
        }
        break;
    }
}

/* Jump thunk to `obj_destroy` */
void thunk_obj_destroy(GameObject *obj)
{
    obj_destroy(obj);
}
