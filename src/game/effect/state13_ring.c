/* @unit 0c04a294-0c04a4c4 -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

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

/* Spawns the ring that circles a stunned fighter, fully transparent at first. */
void fx_spawn_state13_ring(signed char player)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = player;
        obj->flags = DRAW_POS | DRAW_BILLBOARD;
        obj->prio = LIGHT_SCENE;
        obj->update = fx_tick_state13_ring;
        obj->attach_mtx = 0;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj_part_set_model(obj->part[0], g_res_kyoutsuu, 99);
        part = obj->part[0];
        part->active = 1;
        part->flags = DRAW_POS | DRAW_SCALE | DRAW_ALPHA;
        part->color.a = 0.0f;
        part->scale.x = part->scale.y = part->scale.z = 3.0f;
        part->pos.z = 50.0f;
    }
}

/* Keeps the ring on the fighter's root joint and swaps its two models every four frames. It fades
   in over eight frames, stays while the fighter is stunned and fades out over 16. */
void fx_tick_state13_ring(GameObject *obj)
{
    thunk_math_mat_get_translate(
        (Joint *)g_players[obj->slot].blocks[g_players[obj->slot].block_idx].mat, &obj->pos);
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 0;
        obj->count_a = 120;
        obj->count_b = 4;
        obj->count_c = 0;
    case 1:
        if (--obj->count_b == 0) {
            obj->count_b = 4;
            obj->count_c ^= 1;
            obj_part_change_model(obj->part[0], g_res_kyoutsuu, (signed char)obj->count_c + 99);
        }
        switch (obj->sub) {
        case 0:
            if ((float)(++obj->timer) >= 8.0f) {
                obj->sub++;
            }
            obj->part[0]->color.a = (float)obj->timer / 8.0f;
            break;
        case 1:
            obj->part[0]->color.a = 1.0f;
            if (g_players[obj->slot].state_id != PL_STATE_STUN) {
                obj->sub++;
                obj->timer = 16;
            }
            break;
        case 2:
            if (--obj->timer == 0) {
                obj->state++;
            }
            obj->part[0]->color.a = (float)obj->timer / 16.0f;
            break;
        }
        break;
    case 2:
    case 3:
        obj_destroy(obj);
        break;
    }
}
