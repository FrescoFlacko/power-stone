/* @unit 0c049408-0c0496f0 -extra=a=400 */
#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
typedef struct {
    signed char timer; /* 0x00 */
    signed char frame; /* 0x01 */
    signed char wait; /* 0x02 */
    signed char index; /* 0x03 */
    signed char kind; /* 0x04 */
} Row;
extern int g_res_kyoutsuu;
extern float math_rand_float(void);
extern void obj_part_change_model(ObjPart *, void *, int);
#define ROW(p) ((Row *)&(p)->rot)

/* Restarts one particle: picks its position from the row's table with a random offset, gives it a
   random roll and resets its size, alpha and animation timer. */
void fx_init_perturbed_rows(ObjPart *part)
{
    Row *row;
    float *out;
    float *param;
    float spread;
    int i;

    part->active = 0;
    row = ROW(part);
    obj_part_change_model(part, &g_res_kyoutsuu, row->frame + 33);
    param = &k_perturbed_row_defs[row->kind * 6];
    out = &part->pos.x;
    for (i = 0; i < 3; i++) {
        *out = *param++;
        spread = *param++;
        if (spread) {
            spread /= 5.0f;
            *out = *out + spread * (float)(row->index % 5);
            *out += (float)((unsigned int)(math_rand_float() * RAND_SPAN) % (int)spread);
        }
        out++;
    }
    part->color.a = 1.0f;
    part->scale.x = part->scale.y = part->scale.z = 2.0f;
    part->rot.z = (unsigned int)(math_rand_float() * RAND_SPAN) % 16U << 12;
    part->active = 1;
    row->wait = 0;
    row->timer = 3;
}

/* Runs ten rising particles in two groups of five. Each plays 16 models at three frames each,
   grows slightly, fades over the last four models and then restarts, so the effect runs until
   something else stops it. */
void fx_tick_perturbed_rows(register GameObject *obj)
{
    ObjPart *part;
    Row *row;
    int i;
    ObjPart **part_slot;

    switch (obj->state) {
    case 0:
        obj->state++;
        for (i = 0; i < 10; i++) {
            part = obj->part[i];
            row = ROW(part);
            row->kind = obj->kind;
            row->index = i;
            row->frame = i / 5 * 8;
            fx_init_perturbed_rows(part);
        }
    case 1:
        part_slot = obj->part;
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
        }
        for (i = 0; i < 10; i++) {
            part = *part_slot++;
            row = ROW(part);
            if (row->wait) {
                part->active = 0;
                if (--row->wait == 0) {
                    part->active = 1;
                }
            } else {
                part->scale.x += 0.00199999986f;
                part->scale.y += 0.00199999986f;
                part->scale.z += 0.00199999986f;
                part->pos.y += 0.399999976f;
                if (--row->timer == 0) {
                    row->timer = 3;
                    if (++row->frame >= 16) {
                        row->frame = 0;
                        fx_init_perturbed_rows(part);
                    } else {
                        obj_part_change_model(part, &g_res_kyoutsuu, row->frame + 33);
                    }
                }
                if (part->active && row->frame >= 12) {
                    part->color.a =
                        ((float)row->timer + (15.0f - (float)row->frame) * 3.0f) / 12.0f;
                }
            }
        }
        break;
    case 2:
        obj_destroy(obj);
        break;
    }
}
