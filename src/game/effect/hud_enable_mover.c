/* @unit 0c049d14-0c049e68 -macsave=1 -extra=a=400 */

#define OWN_g_cam_records
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    union {
        int all;
        signed char b[4];
    } mask;
    signed char quad[2];
} FxQuad;

extern CamRecord g_cam_records[1];
extern Fighter g_players[2];

/* Drives the four-quadrant position marker. It turns with the camera, works out which quarter of
   the arena each player stands in and resets the four tints, until the HUD is switched off. */
void fx_tick_hud_enable_mover(GameObject *obj)
{
    int i;
    int quad;
    FxQuad *work = &(*(FxQuad *)&obj->rec);
    ObjPart **part_slot;
    signed char *side_mask;

    switch (obj->state) {
    case 0:
        if (!game_is_battle_active()) {
            break;
        }
        obj->visible = 1;
        obj->state++;
        obj->timer = 20;
        obj->count_a = 0;
    case 1:
        obj->rot.z = -g_cam_records[0].yaw[1] + 0x10000;
        if (--obj->timer == 0) {
            obj->timer = 20;
            obj->count_a ^= 1;
        }
        work->mask.all = 0;
        for (i = 0; i < 2; ++i) {
            Fighter *fighter = &g_players[i];
            quad = 0;
            if (fighter->pos.x < 0.0f) {
                quad = 2;
            }
            if (fighter->pos.z < 0.0f) {
                quad += 1;
            }
            work->quad[i] = quad;
            work->mask.b[quad] |= (1 << i);
        }
        i = 0;
        part_slot = obj->part;
        side_mask = work->mask.b;
        do {
            if (*side_mask == 3) {
            }
            (*(Vec3 *)&(*part_slot)->color.r) = k_hud_mover_color;
            part_slot = part_slot + 1;
            side_mask = side_mask + 1;
            i++;
        } while (i < 4);
        if (!ui_hud_enabled()) {
            obj->state++;
        }
        break;
    case 2:
        obj->state++;
    case 3:
        obj_destroy(obj);
        break;
    }
}
