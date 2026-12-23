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

void fx_tick_burst_stage_dust(GameObject *p)
{
    MultiWork *s = &(*(MultiWork *)&p->rec);
    int i;
    int active;
    PuffPart *n;

    switch (p->state) {
    case 0:
        p->state++;
        p->visible = 1;
        for (i = 0; i < p->nparts; i++) {
            s->frame[i] = 1;
            s->timer[i] = 1;
            ((PuffPart **)p->part)[i]->active = 1;
            ((PuffPart **)p->part)[i]->color.a = 1.0f;
            *(Vec3 *)((char *)((PuffPart **)p->part)[i] + 0x44) =
                k_burst_dust_colors_by_stage[g_game_state.stage][(*(signed char *)&p->timer)];
        }
        break;
    case 1:
        active = 0;
        for (i = 0; i < p->nparts; i++) {
            n = ((PuffPart **)p->part)[i];
            if (n->active) {
                active++;
                math_vec3_add(&n->vel, &n->vel, &n->acc);
                math_vec3_add(&n->pos, &n->pos, &n->vel);
                if (--s->timer[i] == 0) {
                    s->timer[i] = 3;
                    obj_part_change_model((ObjPart *)n, g_res_kyoutsuu, s->frame[i] + 33);
                    if (++s->frame[i] >= 16)
                        n->active = 0;
                }
                if (s->frame[i] >= 8)
                    n->color.a = ((15.0f - (float)s->frame[i]) * 3.0f + (float)s->timer[i]) / 24.0f;
                n->scale.x = n->scale.y = n->scale.z =
                    (s->size + ((float)s->frame[i] * 3.0f - (float)s->timer[i] + 3.0f) / 48.0f) *
                    0.79999995f;
            }
        }
        if (!active)
            p->state++;
        break;
    case 2:
        p->state++;
    case 3:
        obj_destroy(p);
        break;
    }
}

void fx_tick_burst_slot(void *effect)
{
    GameObject *p = (GameObject *)effect;
    k_fx_tick_burst_slot_handlers[p->kind](p);
}
