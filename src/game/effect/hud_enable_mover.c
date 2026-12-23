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

void fx_tick_hud_enable_mover(GameObject *o)
{
    int i;
    int q;
    FxQuad *fq = &(*(FxQuad *)&o->rec);
    ObjPart **pp;
    signed char *mp;

    switch (o->state) {
    case 0:
        if (!game_is_battle_active()) {
            break;
        }
        o->visible = 1;
        o->state++;
        o->timer = 20;
        o->count_a = 0;
    case 1:
        o->rot.z = -g_cam_records[0].yaw[1] + 0x10000;
        if (--o->timer == 0) {
            o->timer = 20;
            o->count_a ^= 1;
        }
        fq->mask.all = 0;
        for (i = 0; i < 2; ++i) {
            Fighter *p = &g_players[i];
            q = 0;
            if (p->pos.x < 0.0f) {
                q = 2;
            }
            if (p->pos.z < 0.0f) {
                q += 1;
            }
            fq->quad[i] = q;
            fq->mask.b[q] |= (1 << i);
        }
        i = 0;
        pp = o->part;
        mp = fq->mask.b;
        do {
            if (*mp == 3) {
            }
            (*(Vec3 *)&(*pp)->color.r) = k_hud_mover_color;
            pp = pp + 1;
            mp = mp + 1;
            i++;
        } while (i < 4);
        if (!ui_hud_enabled()) {
            o->state++;
        }
        break;
    case 2:
        o->state++;
    case 3:
        obj_destroy(o);
        break;
    }
}
