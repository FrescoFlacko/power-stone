/* @unit 0c0b0600-0c0b0710 */
/* _modls */
#include "game/globals.h"
#include "game/protos.h"

struct R {
    char b[16];
};
extern void mdl_slot_set_model(void *, void *, int);
struct B {
    char p[28];
    float f1c;
    float f20;
};
void stage_gimmick_update_hazard_sprite(GameObject *p)
{
    struct B *b = (struct B *)p->part[0];
    mdl_slot_set_model((char *)b + 156, g_res_stage_b,
                 ((struct R *)g_gimmick_frame_tbl)[p->f30e].b[p->count_a % 16]);
    p->count_a += 1;
    switch (p->state) {
    case 0:
        p->timer += 1;
        if (p->timer % 10 == 0)
            obj_set_record(p, 55);
        if (p->timer == 5)
            snd_play_side_se(2, 31);
        if (p->timer >= 180) {
            p->state++;
            p->timer = 0;
            p->hit_on[0] = 1;
        }
        break;
    case 1: {
        float f;
        p->timer += 1;
        if (p->f30e == 2)
            f = 0.39999998f;
        else
            f = 0.19999999f;
        b->f1c -= f;
        b->f20 -= f;
        if (p->timer > 8)
            p->state++;
        break;
    }
    default:
        obj_destroy(p);
    }
}
