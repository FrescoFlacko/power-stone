/* @unit 0c04a294-0c04a4c4 -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"

typedef struct {
    char pad[0x2c0];
    float mat[16];
    char pad2[0xdc0 - 0x300];
} MatBlock;

typedef struct {
    char pad0[0x300];
    MatBlock blocks[4];
    char pad1[0x71ba - 0x300 - 4 * 0xdc0];
    signed char state_id;
    char pad2[0x71f1 - 0x71bb];
    signed char block_idx;
    char pad3[0x72d0 - 0x71f2];
} FighterView;

extern GameObject *obj_create(int, int, int, int);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void obj_part_change_model(ObjPart *, void *, int);
extern void obj_destroy(GameObject *);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern FighterView g_players[2];

void fx_tick_state13_ring(GameObject *o);

void fx_spawn_state13_ring(signed char player)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = player;
        o->flags = 0x21;
        o->prio = 1;
        o->update = fx_tick_state13_ring;
        o->attach_mtx = 0;
        o->rot.x = o->rot.y = o->rot.z = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        obj_part_set_model(o->part[0], g_res_kyoutsuu, 99);
        part = o->part[0];
        part->active = 1;
        part->flags = 0x411;
        part->color.a = 0.0f;
        part->scale.x = part->scale.y = part->scale.z = 3.0f;
        part->pos.z = 50.0f;
    }
}

void fx_tick_state13_ring(GameObject *o)
{
    thunk_math_mat_get_translate(
        (Joint *)g_players[o->slot].blocks[g_players[o->slot].block_idx].mat, &o->pos);
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 0;
        o->count_a = 120;
        o->count_b = 4;
        o->count_c = 0;
    case 1:
        if (--o->count_b == 0) {
            o->count_b = 4;
            o->count_c ^= 1;
            obj_part_change_model(o->part[0], g_res_kyoutsuu, (signed char)o->count_c + 99);
        }
        switch (o->sub) {
        case 0:
            if ((float)(++o->timer) >= 8.0f) {
                o->sub++;
            }
            o->part[0]->color.a = (float)o->timer / 8.0f;
            break;
        case 1:
            o->part[0]->color.a = 1.0f;
            if (g_players[o->slot].state_id != 13) {
                o->sub++;
                o->timer = 16;
            }
            break;
        case 2:
            if (--o->timer == 0) {
                o->state++;
            }
            o->part[0]->color.a = (float)o->timer / 16.0f;
            break;
        }
        break;
    case 2:
    case 3:
        obj_destroy(o);
        break;
    }
}
