/* @unit 0c049408-0c0496f0 -extra=a=400 */
#define OWN_g_res_kyoutsuu
#include "game/globals.h"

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

void fx_init_perturbed_rows(ObjPart *p)
{
    Row *row;
    float *out;
    float *t;
    float s;
    int i;

    p->active = 0;
    row = ROW(p);
    obj_part_change_model(p, &g_res_kyoutsuu, row->frame + 33);
    t = &k_perturbed_row_defs[row->kind * 6];
    out = &p->pos.x;
    for (i = 0; i < 3; i++) {
        *out = *t++;
        s = *t++;
        if (s) {
            s /= 5.0f;
            *out = *out + s * (float)(row->index % 5);
            *out += (float)((unsigned int)(math_rand_float() * 255.0f) % (int)s);
        }
        out++;
    }
    p->color.a = 1.0f;
    p->scale.x = p->scale.y = p->scale.z = 2.0f;
    p->rot.z = (unsigned int)(math_rand_float() * 255.0f) % 16U << 12;
    p->active = 1;
    row->wait = 0;
    row->timer = 3;
}

void fx_tick_perturbed_rows(register GameObject *o)
{
    ObjPart *p;
    Row *row;
    int i;
    ObjPart **pp;

    switch (o->state) {
    case 0:
        o->state++;
        for (i = 0; i < 10; i++) {
            p = o->part[i];
            row = ROW(p);
            row->kind = o->kind;
            row->index = i;
            row->frame = i / 5 * 8;
            fx_init_perturbed_rows(p);
        }
    case 1:
        pp = o->part;
        if (0U) {
        }
        for (i = 0; i < 10; i++) {
            p = *pp++;
            row = ROW(p);
            if (row->wait) {
                p->active = 0;
                if (--row->wait == 0) {
                    p->active = 1;
                }
            } else {
                p->scale.x += 0.00199999986f;
                p->scale.y += 0.00199999986f;
                p->scale.z += 0.00199999986f;
                p->pos.y += 0.399999976f;
                if (--row->timer == 0) {
                    row->timer = 3;
                    if (++row->frame >= 16) {
                        row->frame = 0;
                        fx_init_perturbed_rows(p);
                    } else {
                        obj_part_change_model(p, &g_res_kyoutsuu, row->frame + 33);
                    }
                }
                if (p->active && row->frame >= 12) {
                    p->color.a = ((float)row->timer + (15.0f - (float)row->frame) * 3.0f) / 12.0f;
                }
            }
        }
        break;
    case 2:
        obj_destroy(o);
        break;
    }
}
