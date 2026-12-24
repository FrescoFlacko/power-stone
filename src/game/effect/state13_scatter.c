/* @unit 0c04a4c4-0c04a8ec -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
typedef struct {
    signed char timer[8];
    signed char frame[8];
    signed char idx; /* 0x10 */
    signed char count;
    signed char done;
} Work;
extern char g_res_kyoutsuu[];
extern void *memset(void *, int, unsigned int);
extern float math_rand_float(void);
extern void obj_part_change_model(ObjPart *part, void *res, char id);
extern void fx_tick_state13_scatter(GameObject *o);

#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Spawns the stun effect above a fighter: one spinning model and seven hidden sprites. */
void fx_spawn_state13_scatter(signed char slot)
{
    GameObject *obj;
    signed char i;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 8, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = slot;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_SCENE;
        obj->update = fx_tick_state13_scatter;
        obj->attach_mtx = 0;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj_part_set_model(obj->part[7], g_res_kyoutsuu, 98);
        obj->part[7]->active = 1;
        obj->part[7]->flags = DRAW_POS | DRAW_ROT_Y;
        for (i = 0; i < 7; i++) {
            part = obj->part[i];
            part->active = 0;
            part->flags = DRAW_POS | DRAW_BILLBOARD;
        }
    }
}

/* Spins the model above joint 4 and pops up a sprite at a random spot around it every eighth
   frame, each playing four models. When the stun ends the model disappears and the last sprites
   finish. */
void fx_tick_state13_scatter(GameObject *obj)
{
    Work *work;
    ObjPart *part;
    int i;

    work = (Work *)((signed char *)&obj->rec);
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 8;
        memset(work, 0, 20);
    case 1:
        part = obj->part[7];
        thunk_math_mat_get_translate(&PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form][4],
                                     &part->pos);
        part->pos.y += 40.0f;
        part->rot.y = (unsigned short)(part->rot.y + 0xFC00);
        if (--obj->timer == 0) {
            obj->timer = 1;
            part = obj->part[work->idx];
            if (!part->active && !work->done) {
                obj->timer = 8;
                part->active = 1;
                work->frame[work->idx] = 0;
                work->timer[work->idx] = 4;
                obj_part_change_model(part, g_res_kyoutsuu, work->frame[work->idx] + 101);
                thunk_math_mat_get_translate(
                    &PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form][4], &part->pos);
                part->pos.x += (float)RAND(60) - 30.0f;
                part->pos.y += (float)RAND(40) + 30.0f;
                part->pos.z += (float)RAND(60) - 30.0f;
                work->idx = (work->idx + 1) % 6;
                work->count++;
            }
        }
        for (i = 0; i < 7; i++) {
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                work->frame[i]++;
                work->frame[i]++;
            }
            part = obj->part[i];
            if (part->active) {
                if (!--work->timer[i]) {
                    work->timer[i] = 4;
                    if (++work->frame[i] > 3) {
                        part->active = 0;
                        work->count--;
                    } else {
                        obj_part_change_model(part, g_res_kyoutsuu, work->frame[i] + 101);
                    }
                }
            }
        }
        if (PLAYER(obj->slot)->state_id != PL_STATE_STUN && !work->done) {
            work->done = 1;
            obj->part[7]->active = 0;
        }
        if (work->done && !work->count) {
            obj->state = 2;
        }
        break;
    case 2:
    case 3:
        obj_destroy(obj);
        break;
    }
}
