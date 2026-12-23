/* @unit 0c05d4e4-0c05d8c4 @fill 00 -extra=a=400 -macsave=1 */

#define OWN_game_should_end_effects
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char f0;
    Vec3 pos;
    int f10;
    char pad14[0x1c - 0x14];
    Vec3 scale;
    Vec3 vel;
} Node;

extern int game_should_end_effects(GameObject *o);


void item_chest_tick(GameObject *o)
{
    if (game_should_end_effects(o)) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        item_chest_appear(o);
        break;
    case 1:
        item_chest_wait_and_open(o);
        break;
    case 2:
        thunk_obj_destroy(o);
        return;
    }
    g_item_player_flags[o->f0d] = 1;
}

void item_chest_appear(GameObject *o)
{
    float scale = ((Node *)o->part[6])->scale.x;
    int i;

    scale += 0.049999997f;
    if (scale >= 1.0f) {
        scale = 1.0f;
        for (i = 0; i < 6; i++) {
            ((Node **)o->part)[i]->f0 = 1;
        }
        o->hit_on[1] = 0;
        ((Node **)o->part)[5]->f0 = 1;
        ((Node *)o->part[6])->f0 = 0;
        o->state++;
        o->sub = 0;
        o->count_a = 0;
    }
    ((Node *)o->part[6])->scale.x = scale;
    ((Node *)o->part[6])->scale.z = scale;
}

void item_chest_wait_and_open(GameObject *o)
{
    int i;

    switch (o->sub) {
    case 0:
        if (++o->count_a >= 300) {
            o->sub++;
            o->timer = 0;
            o->hit_on[1] = 1;
            o->hit_on[2] = 1;
            ((Node **)o->part)[5]->f0 = 0;
            return;
        }
        if (o->mode || obj_find_contact_player(o)) {
            o->sub++;
            o->timer = 0;
            o->hit_on[1] = 1;
            o->hit_on[2] = 1;
            ((Node **)o->part)[5]->f0 = 0;
            return;
        }
        return;
    case 1:
        if (o->timer % 4 == 0) {
            o->pos.x += 5.0f;
        } else if (o->timer % 4 == 2) {
            o->pos.x -= 5.0f;
        }
        if (++o->timer >= 6) {
            o->sub++;
            o->timer = 0;
            for (i = 2; i < 5; i++) {
                ((Node **)o->part)[i]->vel.x = math_rand_next() % 10 - 10;
                ((Node **)o->part)[i]->vel.y = math_rand_next() % 10 + 40;
                ((Node **)o->part)[i]->vel.z = -(float)(math_rand_next() % 20);
                math_vec3_normalize_fast(&((Node **)o->part)[i]->vel);
                ((Node **)o->part)[i]->vel.x *= 10.0f;
                ((Node **)o->part)[i]->vel.y *= 10.0f;
                ((Node **)o->part)[i]->vel.z *= 10.0f;
                continue;
            }
            snd_play_side_se(o->slot, 45);
        }
        break;
    case 2:
        ((Node **)o->part)[0]->f10 += 728;
        for (i = 2; i < 5; i++) {
            ((Node **)o->part)[i]->vel.y += -1.0f;
            ((Node **)o->part)[i]->pos.x += ((Node **)o->part)[i]->vel.x;
            ((Node **)o->part)[i]->pos.y += ((Node **)o->part)[i]->vel.y;
            ((Node **)o->part)[i]->pos.z += ((Node **)o->part)[i]->vel.z;
            if (((Node **)o->part)[i]->pos.y > -40.0f) {
                continue;
            } else {
                ((Node **)o->part)[i]->pos.y = -40.0f;
                ((Node **)o->part)[i]->vel.x = 0.0f;
                ((Node **)o->part)[i]->vel.y = 0.0f;
                ((Node **)o->part)[i]->vel.z = 0.0f;
            }
        }
        if (++o->timer >= 30) {
            o->sub++;
            o->timer = 0;
            item_spawn_weapon(o->f0d, o->item_kind);
        }
        break;
    default:
        o->visible = o->timer % 2;
        if (++o->timer >= 10) {
            o->state++;
        }
        break;
    }
}

void thunk_obj_destroy(GameObject *o)
{
    obj_destroy(o);
}
