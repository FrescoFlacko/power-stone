/* @unit 0c057850-0c057b3c -macsave=1 -extra=a=400 */
/* The PERFECT banner */
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
typedef struct {
    Vec3 pos; /* 0x00 */
    Vec3 scale; /* 0x0C */
    signed char model; /* 0x18 */
    signed char model2; /* 0x19 */
    char p1a[2];
} FontPart;
extern FontPart k_banner_perfect_parts[7];
extern int game_play_is_state_07(void);
extern int game_is_win_pose_over(void);
extern void obj_part_set_model(ObjPart *p, void *res, int id);

/* Runs the PERFECT banner: the text and its copy fly in, the copy flattens away and the text stays
   for 60 frames. It ends early when the win pose is over. */
void fx_tick_banner_perfect(GameObject *obj)
{
    if (game_play_is_state_07() || game_is_win_pose_over()) {
        obj->state = 2;
    }
    switch (obj->state) {
    case 0:
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj_part_set_model(obj->part[0], &g_res_font, k_banner_perfect_parts[obj->kind].model);
        obj->part[0]->active = 0;
        obj->part[0]->pos = k_banner_perfect_parts[obj->kind].pos;
        obj->part[0]->scale = k_banner_perfect_parts[obj->kind].scale;
        obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[0]->color.r = 1.0f;
        obj->part[0]->color.g = 0.0f;
        obj->part[0]->color.b = 0.0f;
        obj_part_set_model(obj->part[1], &g_res_font, k_banner_perfect_parts[obj->kind].model2 + 1);
        obj->part[1]->active = 0;
        obj->part[1]->pos = k_banner_perfect_parts[obj->kind].pos;
        obj->part[1]->scale = k_banner_perfect_parts[obj->kind].scale;
        obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_IN_VIEW | DRAW_TINT;
        obj->part[1]->color.r = 1.0f;
        obj->part[1]->color.g = 0.0f;
        obj->part[1]->color.b = 0.0f;
        obj->timer = 1;
        obj->state++;
    case 1:
        switch (obj->sub) {
        case 0:
            if (--obj->timer == 0) {
                obj->timer = 1;
                obj->sub++;
            }
            break;
        case 1:
            if (--obj->timer == 0) {
                obj->part[0]->active = 1;
                obj->part[1]->active = 1;
                obj->part[0]->pos.z = 0.0f;
                obj->part[1]->pos.z = 0.0f;
                obj->part[1]->scale.z = 1.0f;
                obj->sub++;
            }
            break;
        case 2:
            obj->part[0]->pos.z -= 0.199999988f;
            obj->part[1]->pos.z -= 0.199999988f;
            if (obj->part[1]->pos.z <= -5.0f) {
                obj->part[0]->active = 1;
                obj->sub++;
            }
            break;
        case 3:
            obj->part[1]->scale.z -= 0.04f;
            if (obj->part[1]->scale.z < 0.0f) {
                obj->timer = 60;
                obj->sub++;
            }
            break;
        case 4:
            if (--obj->timer == 0) {
                obj->state++;
            }
            break;
        }
        return;
    }
    obj_destroy(obj);
}

void fx_spawn_banner_perfect(void)
{
    Vec3 scale;
    GameObject *obj;
    int i;

    scale = k_banner_perfect_scale;
    for (i = 0; i < 7; i++) {
        if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 2, 0)) != 0) {
            obj->active = 1;
            obj->kind = i;
            obj->update = fx_tick_banner_perfect;
            obj->scale = scale;
        }
    }
}
