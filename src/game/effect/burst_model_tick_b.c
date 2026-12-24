/* @unit 0c0434cc-0c043730 -extra=a=400 */
#include "game/game.h"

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
    signed char frame[8];
    signed char timer[8];
    float size;
} MultiWork;

extern void math_vec3_add(Vec3 *, Vec3 *, Vec3 *);
extern void obj_part_change_model(ObjPart *, void *, int);
extern void obj_destroy(GameObject *);
extern char g_res_kyoutsuu[];
extern GameState g_game_state;
extern const Vec3 k_burst_dust_colors_by_stage[8][6];
extern void (*const k_fx_tick_burst_slot_handlers[])(GameObject *);

/* Burst slot variant 2: smoke parts tinted for the stage */
void fx_tick_burst_stage_dust(GameObject *obj)
{
    MultiWork *work = &(*(MultiWork *)&obj->rec);
    int i;
    int active;
    PuffPart *puff;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->visible = 1;
        for (i = 0; i < obj->nparts; i++) {
            work->frame[i] = 1;
            work->timer[i] = 1;
            ((PuffPart **)obj->part)[i]->active = 1;
            ((PuffPart **)obj->part)[i]->color.a = 1.0f;
            *(Vec3 *)((char *)((PuffPart **)obj->part)[i] + 0x44) =
                k_burst_dust_colors_by_stage[g_game_state.stage][(*(signed char *)&obj->timer)];
        }
        break;
    case 1:
        active = 0;
        for (i = 0; i < obj->nparts; i++) {
            puff = ((PuffPart **)obj->part)[i];
            if (puff->active) {
                active++;
                math_vec3_add(&puff->vel, &puff->vel, &puff->acc);
                math_vec3_add(&puff->pos, &puff->pos, &puff->vel);
                if (--work->timer[i] == 0) {
                    work->timer[i] = 3;
                    obj_part_change_model((ObjPart *)puff, g_res_kyoutsuu, work->frame[i] + 33);
                    if (++work->frame[i] >= 16)
                        puff->active = 0;
                }
                if (work->frame[i] >= 8)
                    puff->color.a =
                        ((15.0f - (float)work->frame[i]) * 3.0f + (float)work->timer[i]) / 24.0f;
                puff->scale.x = puff->scale.y = puff->scale.z =
                    (work->size +
                     ((float)work->frame[i] * 3.0f - (float)work->timer[i] + 3.0f) / 48.0f) *
                    0.79999995f;
            }
        }
        if (!active)
            obj->state++;
        break;
    case 2:
        obj->state++;
    case 3:
        obj_destroy(obj);
        break;
    }
}

/* Runs the burst effect by its variant */
void fx_tick_burst_slot(void *effect)
{
    GameObject *obj = (GameObject *)effect;
    k_fx_tick_burst_slot_handlers[obj->kind](obj);
}
