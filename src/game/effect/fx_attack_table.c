/* @unit 0c044408-0c04463c -macsave=1 -extra=a=400 */
#define OWN_obj_part_change_model
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern char g_res_kyoutsuu[];
extern void obj_part_change_model(ObjPart *part, void *res, char id);

/* Spawns fading copies of a fighter's body parts (white or purple) */
void fx_spawn_player_afterimage(signed char slot, signed char kind)
{
    signed char j, i;
    GameObject *obj;
    ObjPart *part;
    Joint *mats;
    signed char *row;

    for (j = 0; j < 2; j++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, k_afterimage_part_counts[j], 0)) != 0) {
            obj->active = 1;
            obj->slot = slot;
            obj->visible = 1;
            obj->kind = kind;
            switch (kind) {
            case 0:
                obj->flags = DRAW_TINT;
                obj->tint.x = obj->tint.z = obj->tint.y = obj->alpha = 1.0f;
                obj->timer = 12;
                break;
            default:
                obj->flags = DRAW_TINT | DRAW_ALPHA;
                obj->tint.x = 0.0f;
                obj->tint.z = 0.5f;
                obj->tint.y = 0.0f;
                obj->alpha = 0.98999995f;
                obj->timer = 30;
                break;
            }
            if (slot) {
                obj->prio = LIGHT_P2;
            } else {
                obj->prio = LIGHT_P1;
            }
            obj->update = fx_tick_player_afterimage;
            mats = PLAYER(slot)->body[PLAYER(slot)->power_form];
            for (i = 0; i < k_afterimage_part_counts[j]; i++) {
                part = obj->part[i];
                part->active = 1;
                part->flags = 0;
                obj_part_change_model(part, g_res_kyoutsuu, k_afterimage_model_bases[j] + i);
                part->timer = 0;
                part->mtx_ptr = 0;
                nl_matrix_copy(part->mtx, &mats[k_afterimage_part_ids[j][i]]);
            }
        }
    }
}

/* Fades a fighter afterimage and destroys it */
void fx_tick_player_afterimage(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
    case 1:
        switch (obj->kind) {
        case 0:
            obj->tint.x = obj->tint.y = obj->tint.z = obj->alpha = obj->timer / 12.0f;
            goto dec;
        }
        obj->alpha = obj->timer / 31.0f;
    dec:
        obj->timer--;
        if (!obj->timer) {
            obj->state++;
        }
        break;
    case 2:
    case 3:
        obj_destroy(obj);
        break;
    }
}
