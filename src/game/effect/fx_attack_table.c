/* @unit 0c044408-0c04463c -macsave=1 -extra=a=400 */
#define OWN_obj_part_change_model
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern char g_res_kyoutsuu[];
extern void obj_part_change_model(ObjPart *part, void *res, char id);

void fx_spawn_player_afterimage(signed char id, signed char kind)
{
    signed char j, i;
    GameObject *o;
    ObjPart *part;
    Joint *mats;
    signed char *row;

    for (j = 0; j < 2; j++) {
        if ((o = obj_create(6, 1, k_afterimage_part_counts[j], 0)) != 0) {
            o->active = 1;
            o->slot = id;
            o->visible = 1;
            o->kind = kind;
            switch (kind) {
            case 0:
                o->flags = 0x200;
                o->tint.x = o->tint.z = o->tint.y = o->alpha = 1.0f;
                o->timer = 12;
                break;
            default:
                o->flags = 0x600;
                o->tint.x = 0.0f;
                o->tint.z = 0.5f;
                o->tint.y = 0.0f;
                o->alpha = 0.98999995f;
                o->timer = 30;
                break;
            }
            if (id) {
                o->prio = 4;
            } else {
                o->prio = 2;
            }
            o->update = fx_tick_player_afterimage;
            mats = PLAYER(id)->body[PLAYER(id)->power_form];
            for (i = 0; i < k_afterimage_part_counts[j]; i++) {
                part = o->part[i];
                part->active = 1;
                part->flags = 0;
                obj_part_change_model(part, g_res_kyoutsuu, k_afterimage_model_bases[j] + i);
                part->f01 = 0;
                part->mtx_ptr = 0;
                nl_matrix_copy(part->mtx, &mats[k_afterimage_part_ids[j][i]]);
            }
        }
    }
}

void fx_tick_player_afterimage(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
    case 1:
        switch (o->kind) {
        case 0:
            o->tint.x = o->tint.y = o->tint.z = o->alpha = o->timer / 12.0f;
            goto dec;
        }
        o->alpha = o->timer / 31.0f;
    dec:
        o->timer--;
        if (!o->timer) {
            o->state++;
        }
        break;
    case 2:
    case 3:
        obj_destroy(o);
        break;
    }
}
