/* @unit 0c0b0600-0c0b0710 */
/* Gimmick 12: a hazard sprite, animation. */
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
/* Animates the hazard sprite, renews its hit and shrinks it */
void stage_gimmick_update_hazard_sprite(GameObject *obj)
{
    struct B *part = (struct B *)obj->part[0];
    mdl_slot_set_model((char *)part + 156, g_res_stage_b,
                       ((struct R *)g_gimmick_frame_tbl)[obj->variant].b[obj->count_a % 16]);
    obj->count_a += 1;
    switch (obj->state) {
    case 0:
        obj->timer += 1;
        if (obj->timer % 10 == 0)
            obj_set_record(obj, 55);
        if (obj->timer == 5)
            snd_play_side_se(2, 31);
        if (obj->timer >= 180) {
            obj->state++;
            obj->timer = 0;
            obj->hit_on[0] = 1;
        }
        break;
    case 1: {
        float speed;
        obj->timer += 1;
        if (obj->variant == 2)
            speed = 0.39999998f;
        else
            speed = 0.19999999f;
        part->f1c -= speed;
        part->f20 -= speed;
        if (obj->timer > 8)
            obj->state++;
        break;
    }
    default:
        obj_destroy(obj);
    }
}
