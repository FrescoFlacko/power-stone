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


/* Burst slot variant 1: one smoke flipbook part */
void fx_tick_burst_single_smoke(GameObject *obj)
{
    SingleWork *work = &(*(SingleWork *)&obj->rec);
    PuffPart *puff;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->visible = 1;
        ((PuffPart **)obj->part)[0]->active = 1;
        work->frame = 1;
        work->timer = 1;
    case 1:
        puff = ((PuffPart **)obj->part)[0];
        math_vec3_add(&puff->vel, &puff->vel, &puff->acc);
        math_vec3_add(&puff->pos, &puff->pos, &puff->vel);
        if (--work->timer == 0) {
            work->timer = 3;
            obj_part_change_model((ObjPart *)puff, g_res_kyoutsuu, work->frame + 33);
            if (++work->frame >= 16) {
                puff->active = 0;
            }
        }
        if (work->frame >= 8) {
            puff->color.a = ((15.0f - (float)work->frame) * 3.0f + (float)work->timer) / 24.0f;
        }
        puff->scale.x = puff->scale.y = puff->scale.z =
            (work->size + ((float)work->frame * 3.0f - (float)work->timer + 3.0f) / 48.0f) *
            0.79999995f;
        if (!puff->active) {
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
