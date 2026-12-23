/* @unit 0c043384-0c0434cc -extra=a=400 */

#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    float a;
    Vec3 rgb;
} Color4;

typedef struct {
    signed char active;
    char pad_01[3];
    Vec3 pos;
    char pad_10[12];
    Vec3 scale;
    Vec3 vel;
    Vec3 acc;
    Color4 color;
} PuffPart;

typedef struct {
    signed char frame;
    signed char timer;
    char pad_02[2];
    float size;
} SingleWork;


void fx_tick_burst_single_smoke(GameObject *p)
{
    SingleWork *s = &(*(SingleWork *)&p->rec);
    PuffPart *n;

    switch (p->state) {
    case 0:
        p->state++;
        p->visible = 1;
        ((PuffPart **)p->part)[0]->active = 1;
        s->frame = 1;
        s->timer = 1;
    case 1:
        n = ((PuffPart **)p->part)[0];
        math_vec3_add(&n->vel, &n->vel, &n->acc);
        math_vec3_add(&n->pos, &n->pos, &n->vel);
        if (--s->timer == 0) {
            s->timer = 3;
            obj_part_change_model((ObjPart *)n, g_res_kyoutsuu, s->frame + 33);
            if (++s->frame >= 16) {
                n->active = 0;
            }
        }
        if (s->frame >= 8) {
            n->color.a = ((15.0f - (float)s->frame) * 3.0f + (float)s->timer) / 24.0f;
        }
        n->scale.x = n->scale.y = n->scale.z =
            (s->size + ((float)s->frame * 3.0f - (float)s->timer + 3.0f) / 48.0f) * 0.79999995f;
        if (!n->active) {
            p->state++;
        }
        break;
    case 2:
        p->state++;
    case 3:
        obj_destroy(p);
        break;
    }
}
