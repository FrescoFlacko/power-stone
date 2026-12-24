/* @unit 0c028dec-0c029268 -extra=a=400 */
/* Attract demo: text objects and the fading pictures */
#define OWN_g_res_syukyaku
#define OWN_obj_part_set_model
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void obj_part_set_model(ObjPart *part, void *res, char id);
typedef struct {
    int f0;
    int model; /* 0x04 */
    float x; /* 0x08 */
    float y; /* 0x0C */
    int time; /* 0x10 */
    float y2; /* 0x14 */
    int time2; /* 0x18 */
    float y3; /* 0x1C */
    int time3; /* 0x20 */
    float sx, sy; /* 0x24 */
    char *text; /* 0x2C */
} DemoText;
extern int g_res_syukyaku;
extern int g_res_demo_comn;

/* Fades a demo picture in and out */
void demo_tick_picture_fade(GameObject *obj)
{
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->flags |= DRAW_ALPHA;
        obj->tint.x = obj->tint.y = obj->tint.z = 1.0f;
        obj->sub = 0;
        obj->alpha = 0.0f;
    case 1:
        switch (obj->sub) {
        case 0:
            obj->count_c = 8;
            obj->sub++;
        case 1:
            obj->count_c--;
            if (!obj->count_c)
                obj->sub++;
            obj->alpha = 1.0f - obj->count_c / 8.0f;
            break;
        case 2:
            if (obj->timer <= 8)
                obj->sub++;
            break;
        case 3:
            obj->alpha = obj->timer / 8.0f;
            break;
        }
        break;
    }
    obj->timer--;
    if (obj->timer <= 0)
        obj_destroy(obj);
}

/* Sets timing, position and scale of a demo text or picture object */
void demo_init_text_object(DemoText *text, GameObject *obj, float x)
{
    float rate;

    if (g_render_frame_skip_on)
        rate = 0.833333313f;
    else
        rate = 1.0f;
    obj->active = 1;
    obj->slot = 2;
    obj->visible = 1;
    obj->flags = DRAW_POS_ROT_SCALE;
    obj->prio = 0;
    obj->state = obj->sub = obj->step = 0;
    obj->timer = (int)(text->time * rate);
    obj->count_a = (int)(text->time2 * rate);
    obj->count_b = (int)(text->time3 * rate);
    obj->pos.x = x;
    obj->pos.y = text->y;
    obj->pos.z = 0.0f;
    obj->rot.x = obj->rot.y = obj->rot.z = 0;
    obj->scale.x = text->sx;
    obj->scale.y = text->sy;
    obj->scale.z = 1.0f;
}

/* Spawns a demo picture or a line of demo letters */
void demo_spawn_text(DemoText *line)
{
    int len;
    char *text;
    int nparts;
    volatile int count;
    GameObject *obj;
    ObjPart *part;
    int i;
    int letter;
    float x;

    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U)
        obj->active = 1;
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U)
        obj->prio = 0;
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U)
        obj->scale.x = 1.0f;
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U)
        obj->update = demo_tick_text_slide;
    count = 0;
    text = line->text;
    x = line->x;
    if (line->model > 0) {
        if (((char)g_game_work.region) != 0) {
            goto end;
        } else {
        }
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) == 0)
            return;
        obj->update = demo_tick_picture_shake;
        demo_init_text_object(line, obj, x);
        obj->pos.z = 8.0f;
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            part->active = 1;
            part->timer = 0;
            part->flags = DRAW_POS_ROT | DRAW_CULL_RADIUS;
            obj_part_set_model(part, &g_res_syukyaku, line->model);
            part->size = obj->scale.x;
            if (part->size < 1.0f)
                part->size = 1.0f;
            if (part->size < obj->scale.y)
                part->size = obj->scale.y;
        }
    } else if (line->model < 0) {
        if (((char)g_game_work.region) != 0) {
            goto end;
        } else {
        }
        if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) == 0)
            return;
        obj->update = demo_tick_picture_fade;
        demo_init_text_object(line, obj, x);
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            part->active = 1;
            part->timer = 0;
            part->flags = DRAW_POS_ROT | DRAW_CULL_RADIUS;
            obj_part_set_model(part, &g_res_syukyaku, -line->model);
            part->size = obj->scale.x;
            if (part->size < 1.0f)
                part->size = 1.0f;
            if (part->size < obj->scale.y)
                part->size = obj->scale.y;
        }
    } else {
        if (!text)
            return;
        len = strlen(line->text);
        while (len) {
            if (len > 10) {
                nparts = 10;
                len -= 10;
            } else {
                nparts = len;
                len = 0;
            }
            if ((obj = obj_create(OBJ_CLASS_FX, 1, nparts, 0)) != 0) {
                *(int *)&obj->update = (int)(void (*)(GameObject *)) & demo_tick_text_slide;
                demo_init_text_object(line, obj, x);
                obj->vel.x = line->y;
                obj->vel.y = line->y2;
                obj->vel.z = line->y3;
                for (i = 0; i < obj->nparts; count++, i++) {
                    part = obj->part[i];
                    letter = text[i];
                    if (letter == ' ') {
                    blank:
                        part->active = 0;
                        goto cont;
                    }
                    if (letter >= 'A' && letter <= 'Z')
                        letter -= 'A';
                    else if (letter >= 'a' && letter <= 'z')
                        letter -= 'a' - 26;
                    else if (letter >= '0' && letter <= '9')
                        letter += 52 - '0';
                    else {
                        if (letter != '.')
                            goto blank;
                        letter = 62;
                    }
                    part->active = 1;
                    part->timer = 0;
                    part->flags = DRAW_POS_ROT | DRAW_CULL_RADIUS;
                    part->size = obj->scale.x;
                    if (part->size < 1.0f)
                        part->size = 1.0f;
                    if (part->size < obj->scale.y)
                        part->size = obj->scale.y;
                    obj_part_set_model(part, &g_res_demo_comn, letter);
                    part->pos.x = i * 64;
                    part->pos.y = 0.0f;
                cont:;
                }
            } else {
            }
            text += nparts;
            x += nparts * 64 * line->sx;
        }
    end:;
    }
}

void demo_syukyaku_expire_tick(GameObject *obj)
{
    obj->timer--;
    if (obj->timer <= 0)
        obj_destroy(obj);
}
