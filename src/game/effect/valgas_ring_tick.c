/* @unit 0c03f004-0c03f2c8 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3 pos; /* 0x04 */
    Rot3 rot; /* 0x10 */
    Vec3 scale; /* 0x1C */
    unsigned char f28[12]; /* 0x28 */
    Vec3 f34; /* 0x34 */
    float r, g, b, a; /* 0x40 */
    float mtx[16]; /* 0x50 */
    int f90; /* 0x90 */
    char p94[0x9C - 0x94];
    int f9c; /* 0x9C */
} ObjPartView;
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))

void fx_tick_valgas_impact_ring(GameObject *o)
{
    Fighter *q = (Fighter *)o->owner;
    ObjPartView *p;

    if (q->state_id != 11) {
        o->state = 1;
    }
    thunk_math_mat_get_translate(&PLAYER(o->slot)->body[PLAYER(o->slot)->power_form][1], &o->pos);
    o->pos.x += math_sin_angle16(q->rot.y) * k_valgas_ring_tick_pos[(signed char)o->count_a].z +
                math_cos_angle16(q->rot.y) * k_valgas_ring_tick_pos[(signed char)o->count_a].x;
    o->pos.z += math_cos_angle16(q->rot.y) * k_valgas_ring_tick_pos[(signed char)o->count_a].z -
                math_sin_angle16(q->rot.y) * k_valgas_ring_tick_pos[(signed char)o->count_a].x;
    o->pos.y += k_valgas_ring_tick_pos[(signed char)o->count_a].y;
    switch (o->state) {
    case 0:
        p = ((ObjPartView **)o->part)[0];
        if (o->sub <= 2 && ((Fighter *)o->owner)->count_a != 0) {
            o->sub = 3;
        }
        switch (o->sub) {
        case 0:
            if (--p->f28[0] > 0) {
                break;
            }
            o->sub++;
            p->active = 1;
            break;
        case 1:
            p->scale.y += k_valgas_ring_tick_scale_c[o->count_a];
            p->scale.z += k_valgas_ring_tick_scale_c[o->count_a];
            if ((p->scale.x += k_valgas_ring_tick_scale_c[o->count_a]) >= k_valgas_ring_tick_scale_a[o->count_a]) {
                o->sub++;
            }
            break;
        case 2:
            p->scale.y -= k_valgas_ring_tick_scale_c[o->count_a];
            p->scale.z -= k_valgas_ring_tick_scale_c[o->count_a];
            if ((p->scale.x -= k_valgas_ring_tick_scale_c[o->count_a]) <= k_valgas_ring_tick_scale_b[o->count_a]) {
                o->sub--;
            }
            break;
        case 3:
            p->scale.y -= k_valgas_ring_tick_scale_c[o->count_a];
            p->scale.z -= k_valgas_ring_tick_scale_c[o->count_a];
            if ((p->scale.x -= k_valgas_ring_tick_scale_c[o->count_a]) <= 0.0f) {
                o->state++;
                p->active = 0;
            }
            break;
        }
        break;
    case 1:
        obj_destroy(o);
        break;
    }
}
