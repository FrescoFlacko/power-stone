/* @unit 0c028dec-0c029268 -extra=a=400 */
#define OWN_g_res_syukyaku
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"

extern void obj_part_set_model(ObjPart *part, void *res, char id);
typedef struct {
    int f0;
    int model; /* 0x04 */
    float x; /* 0x08 */
    float y; /* 0x0C */
    int time; /* 0x10 */
    float f14; /* 0x14 */
    int time2; /* 0x18 */
    float f1c; /* 0x1C */
    int time3; /* 0x20 */
    float sx, sy; /* 0x24 */
    char *text; /* 0x2C */
} DemoText;
extern int g_res_syukyaku;
extern int g_res_demo_comn;

void demo_tick_picture_fade(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->flags |= 0x400;
        o->tint.x = o->tint.y = o->tint.z = 1.0f;
        o->sub = 0;
        o->alpha = 0.0f;
    case 1:
        switch (o->sub) {
        case 0:
            o->count_c = 8;
            o->sub++;
        case 1:
            o->count_c--;
            if (!o->count_c)
                o->sub++;
            o->alpha = 1.0f - o->count_c / 8.0f;
            break;
        case 2:
            if (o->timer <= 8)
                o->sub++;
            break;
        case 3:
            o->alpha = o->timer / 8.0f;
            break;
        }
        break;
    }
    o->timer--;
    if (o->timer <= 0)
        obj_destroy(o);
}

void demo_init_text_object(DemoText *d, GameObject *o, float x)
{
    float rate;

    if (g_render_frame_skip_on)
        rate = 0.833333313f;
    else
        rate = 1.0f;
    o->active = 1;
    o->slot = 2;
    o->visible = 1;
    o->flags = 31;
    o->prio = 0;
    o->state = o->sub = o->step = 0;
    o->timer = (int)(d->time * rate);
    o->count_a = (int)(d->time2 * rate);
    o->count_b = (int)(d->time3 * rate);
    o->pos.x = x;
    o->pos.y = d->y;
    o->pos.z = 0.0f;
    o->rot.x = o->rot.y = o->rot.z = 0;
    o->scale.x = d->sx;
    o->scale.y = d->sy;
    o->scale.z = 1.0f;
}

void demo_spawn_text(DemoText *d)
{
    int len;
    char *text;
    int n;
    volatile int count;
    GameObject *o;
    ObjPart *part;
    int i;
    int c;
    float x;

    if (0U)
        o->active = 1;
    if (0U)
        o->prio = 0;
    if (0U)
        o->scale.x = 1.0f;
    if (0U)
        o->update = demo_tick_text_slide;
    count = 0;
    text = d->text;
    x = d->x;
    if (d->model > 0) {
        if (((char)g_game_work.region) != 0) {
            goto end;
        } else {
        }
        if ((o = obj_create(5, 1, 1, 0)) == 0)
            return;
        o->update = demo_tick_picture_shake;
        demo_init_text_object(d, o, x);
        o->pos.z = 8.0f;
        for (i = 0; i < o->nparts; i++) {
            part = o->part[i];
            part->active = 1;
            part->f01 = 0;
            part->flags = 0x100F;
            obj_part_set_model(part, &g_res_syukyaku, d->model);
            part->size = o->scale.x;
            if (part->size < 1.0f)
                part->size = 1.0f;
            if (part->size < o->scale.y)
                part->size = o->scale.y;
        }
    } else if (d->model < 0) {
        if (((char)g_game_work.region) != 0) {
            goto end;
        } else {
        }
        if ((o = obj_create(5, 1, 1, 0)) == 0)
            return;
        o->update = demo_tick_picture_fade;
        demo_init_text_object(d, o, x);
        for (i = 0; i < o->nparts; i++) {
            part = o->part[i];
            part->active = 1;
            part->f01 = 0;
            part->flags = 0x100F;
            obj_part_set_model(part, &g_res_syukyaku, -d->model);
            part->size = o->scale.x;
            if (part->size < 1.0f)
                part->size = 1.0f;
            if (part->size < o->scale.y)
                part->size = o->scale.y;
        }
    } else {
        if (!text)
            return;
        len = strlen(d->text);
        while (len) {
            if (len > 10) {
                n = 10;
                len -= 10;
            } else {
                n = len;
                len = 0;
            }
            if ((o = obj_create(5, 1, n, 0)) != 0) {
                *(int *)&o->update = (int)(void (*)(GameObject *)) & demo_tick_text_slide;
                demo_init_text_object(d, o, x);
                o->vel.x = d->y;
                o->vel.y = d->f14;
                o->vel.z = d->f1c;
                for (i = 0; i < o->nparts; count++, i++) {
                    part = o->part[i];
                    c = text[i];
                    if (c == ' ') {
                    blank:
                        part->active = 0;
                        goto cont;
                    }
                    if (c >= 'A' && c <= 'Z')
                        c -= 'A';
                    else if (c >= 'a' && c <= 'z')
                        c -= 'a' - 26;
                    else if (c >= '0' && c <= '9')
                        c += 52 - '0';
                    else {
                        if (c != '.')
                            goto blank;
                        c = 62;
                    }
                    part->active = 1;
                    part->f01 = 0;
                    part->flags = 0x100F;
                    part->size = o->scale.x;
                    if (part->size < 1.0f)
                        part->size = 1.0f;
                    if (part->size < o->scale.y)
                        part->size = o->scale.y;
                    obj_part_set_model(part, &g_res_demo_comn, c);
                    part->pos.x = i * 64;
                    part->pos.y = 0.0f;
                cont:;
                }
            } else {
            }
            text += n;
            x += n * 64 * d->sx;
        }
    end:;
    }
}

void demo_syukyaku_expire_tick(GameObject *o)
{
    o->timer--;
    if (o->timer <= 0)
        obj_destroy(o);
}
