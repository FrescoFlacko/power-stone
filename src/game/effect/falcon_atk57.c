/* @unit 0c0318e0-0c03202c -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    Joint m[20];
} Form;

typedef struct {
    char d[0x14A0];
} Form2;

typedef struct Player Player;
struct Player {
    char p0[3];
    signed char id; /* 0x0003 */
    char p4[0x20 - 4];
    Vec3 pos; /* 0x0020 */
    Rot3 rot; /* 0x002C */
    char p38[0x300 - 0x38];
    Form forms[2]; /* 0x0300 */
    Form2 f1e80[4]; /* 0x1E80 */
    char p7100[0x71BA - 0x7100];
    signed char state_id; /* 0x71BA */
    char p71bb[0x71C8 - 0x71BB];
    Player *target; /* 0x71C8 */
    char p71cc[0x71F1 - 0x71CC];
    signed char form; /* 0x71F1 */
    char p71f2[0x72D0 - 0x71F2];
};


extern Player g_players[2];


void fx_spawn_falcon_atk57(Player *owner, signed char mode)
{
    GameObject *o;
    int i;

    switch (mode) {
    case 0:
    case 2:
        if ((o = obj_create(5, 1, 1, 0)) != 0) {
            o->active = 1;
            o->slot = owner->id;
            o->visible = 1;
            o->prio = 25;
            o->update = fx_tick_falcon_atk57;
            o->owner = (GameObject *)owner;
            o->state = mode;
            o->flags = 31;
            o->pos.x = o->pos.z = 0.0f;
            o->pos.y = -22.0f;
            o->rot = owner->rot;
            o->scale.x = o->scale.y = o->scale.z = 1.0f;
            o->part[0]->active = 1;
            o->part[0]->flags = 31;
            obj_part_set_model(o->part[0],
                               ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * 24), 3);
            o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 1.0f;
            o->attach_mtx = &g_players[o->slot].f1e80[g_players[o->slot].form];
            o->timer = 0;
            o->count_a = 40;
        }
        break;
    case 1:
        if ((o = obj_create(5, 1, 6, 0)) != 0) {
            o->active = 1;
            o->slot = owner->id;
            o->visible = 1;
            o->prio = 25;
            o->update = fx_tick_falcon_atk57;
            o->owner = (GameObject *)owner;
            o->state = mode;
            o->flags = 15;
            o->pos.x = o->pos.z = o->pos.y = 0.0f;
            o->rot = owner->rot;
            o->scale.x = o->scale.y = o->scale.z = 1.0f;
            for (i = 0; i < 6; i++) {
                o->part[i]->active = 1;
                o->part[i]->flags = 31;
                obj_part_set_model(
                    o->part[i], ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * 24), 2);
                o->part[i]->scale.x = 1.0f;
                o->part[i]->scale.y = 0.0f;
                o->part[i]->scale.z = 1.0f;
                o->part[i]->pos.x = k_falcon_atk57_pos[i].x;
                o->part[i]->pos.y = k_falcon_atk57_pos[i].y;
                o->part[i]->pos.z = k_falcon_atk57_pos[i].z;
                if (i < 3) {
                    o->part[i]->rot.z = 0x6000;
                    o->part[i]->rot.x = 0x2000;
                    o->part[i]->mtx_ptr = &g_players[o->slot].forms[g_players[o->slot].form].m[11];
                } else {
                    o->part[i]->rot.z = -0x6000;
                    o->part[i]->rot.x = 0x2000;
                    o->part[i]->mtx_ptr = &g_players[o->slot].forms[g_players[o->slot].form].m[7];
                }
            }
            o->timer = 0;
        }
        break;
    case 3:
        if ((o = obj_create(5, 1, 1, 0)) != 0) {
            o->active = 1;
            o->slot = owner->id;
            o->visible = 1;
            o->prio = 25;
            o->update = fx_tick_falcon_atk57;
            o->owner = (GameObject *)owner;
            o->state = mode;
            o->flags = 31;
            o->scale.x = o->scale.y = o->scale.z = 0.099999994f;
            o->attach_mtx = &((char *)g_players[o->slot].forms[g_players[o->slot].form].m[7].m)[0];
            o->part[0]->active = 1;
            o->part[0]->flags = 31;
            obj_part_set_model(o->part[0],
                               ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * 24), 5);
            o->part[0]->pos.x = o->part[0]->pos.z = 0.0f;
            o->part[0]->pos.y = -60.0f;
            o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 1.0f;
            o->part[0]->rot.x = 0x4000;
            o->timer = 10;
        }
        break;
    case 10:
        if ((o = obj_create(5, 1, 1, 0)) != 0) {
            o->active = 1;
            o->slot = owner->id;
            o->visible = 1;
            o->prio = 25;
            o->update = fx_tick_falcon_atk57;
            o->owner = (GameObject *)owner;
            o->state = mode;
            o->flags = 31;
            o->pos = owner->pos;
            o->rot = owner->rot;
            o->scale.x = o->scale.y = o->scale.z = 1.0f;
            o->part[0]->active = 1;
            o->part[0]->flags = 31;
            obj_part_set_model(o->part[0],
                               ((char *)g_spr_bank_player_fx) + (signed char)(owner->id * 24), 3);
            o->part[0]->scale.x = o->part[0]->scale.y = o->part[0]->scale.z = 3.0f;
            o->timer = 0;
            o->count_a = 40;
        }
        break;
    }
}

void fx_tick_falcon_atk57(GameObject *o)
{
    int i;
    float f;

    switch (o->state) {
    case 0:
        o->timer += 55;
        f = (math_sin_angle16((int)((float)o->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f;
        o->scale.x = o->scale.z = 0.79999995f + f * 0.199999988f;
        o->scale.y = 0.79999995f + f * 0.79999995f;
        o->rot.y = (o->rot.y + 0x4321) & 0xFFFF;
        if (((Player *)o->owner)->state_id != 11) {
            o->state = 5;
        }
        break;
    case 1:
        for (i = 0; i < 6; i++) {
            if (o->timer < 30) {
                o->part[i]->scale.y += 0.03333333134651184f;
            } else if (o->timer > 100) {
                o->part[i]->scale.y -= 0.049999997f;
            }
        }
        if (o->timer++ > 120 || ((Player *)o->owner)->state_id != 11) {
            o->state = 5;
        }
        break;
    case 2:
        o->timer += 55;
        f = (math_sin_angle16((int)((float)o->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f;
        if (o->count_a > 30) {
            o->scale.x = o->scale.z = f * 0.199999988f + 1.0f;
            o->scale.y = f * 0.79999995f + 1.0f;
        } else {
            o->scale.x = o->scale.z = f * 0.199999988f + 0.5f;
            o->scale.y = f * 0.79999995f + 0.79999995f;
        }
        o->rot.y = (o->rot.y + 0x4321) & 0xFFFF;
        if (--o->count_a == 0 || ((Player *)o->owner)->state_id != 5) {
            o->state = 5;
        }
        break;
    case 3:
        o->scale.x += 0.099999994f;
        o->scale.z += 0.099999994f;
        o->scale.y += 0.099999994f;
        if (--o->timer <= 0 || ((Player *)o->owner)->state_id != 11) {
            o->state = 5;
        }
        break;
    case 10:
        if (((Player *)o->owner)->target != 0) {
            o->pos = ((Player *)o->owner)->target->pos;
        } else {
            o->pos.x = o->pos.y = o->pos.z = 0.0f;
        }
        break;
    case 4:
    case 5:
        obj_destroy(o);
        break;
    }
}
