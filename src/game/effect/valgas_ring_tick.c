/* @unit 0c03f004-0c03f2c8 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_constants.h"

typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3 pos; /* 0x04 */
    Rot3 rot; /* 0x10 */
    Vec3 scale; /* 0x1C */
    unsigned char vel[12]; /* 0x28 */
    Vec3 f34; /* 0x34 */
    float r, g, b, a; /* 0x40 */
    float mtx[16]; /* 0x50 */
    int f90; /* 0x90 */
    char p94[0x9C - 0x94];
    int f9c; /* 0x9C */
} ObjPartView;
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

/* Keeps the ring at a table offset from Valgas's joint 1 and pulses it between two table sizes
   once its delay is over. When the owner's count_a is set it shrinks away, and it ends with the
   special move. */
void fx_tick_valgas_impact_ring(GameObject *obj)
{
    Fighter *owner = (Fighter *)obj->owner;
    ObjPartView *part;

    if (owner->state_id != PL_STATE_SPECIAL) {
        obj->state = 1;
    }
    thunk_math_mat_get_translate(&PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form][1],
                                 &obj->pos);
    obj->pos.x +=
        math_sin_angle16(owner->rot.y) * k_valgas_ring_tick_pos[(signed char)obj->count_a].z +
        math_cos_angle16(owner->rot.y) * k_valgas_ring_tick_pos[(signed char)obj->count_a].x;
    obj->pos.z +=
        math_cos_angle16(owner->rot.y) * k_valgas_ring_tick_pos[(signed char)obj->count_a].z -
        math_sin_angle16(owner->rot.y) * k_valgas_ring_tick_pos[(signed char)obj->count_a].x;
    obj->pos.y += k_valgas_ring_tick_pos[(signed char)obj->count_a].y;
    switch (obj->state) {
    case 0:
        part = ((ObjPartView **)obj->part)[0];
        if (obj->sub <= 2 && ((Fighter *)obj->owner)->count_a != 0) {
            obj->sub = 3;
        }
        switch (obj->sub) {
        case 0:
            if (--part->vel[0] > 0) {
                break;
            }
            obj->sub++;
            part->active = 1;
            break;
        case 1:
            part->scale.y += k_valgas_ring_tick_scale_c[obj->count_a];
            part->scale.z += k_valgas_ring_tick_scale_c[obj->count_a];
            if ((part->scale.x += k_valgas_ring_tick_scale_c[obj->count_a]) >=
                k_valgas_ring_tick_scale_a[obj->count_a]) {
                obj->sub++;
            }
            break;
        case 2:
            part->scale.y -= k_valgas_ring_tick_scale_c[obj->count_a];
            part->scale.z -= k_valgas_ring_tick_scale_c[obj->count_a];
            if ((part->scale.x -= k_valgas_ring_tick_scale_c[obj->count_a]) <=
                k_valgas_ring_tick_scale_b[obj->count_a]) {
                obj->sub--;
            }
            break;
        case 3:
            part->scale.y -= k_valgas_ring_tick_scale_c[obj->count_a];
            part->scale.z -= k_valgas_ring_tick_scale_c[obj->count_a];
            if ((part->scale.x -= k_valgas_ring_tick_scale_c[obj->count_a]) <= 0.0f) {
                obj->state++;
                part->active = 0;
            }
            break;
        }
        break;
    case 1:
        obj_destroy(obj);
        break;
    }
}
