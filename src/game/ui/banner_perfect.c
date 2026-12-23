/* @unit 0c057850-0c057b3c -macsave=1 -extra=a=400 */
#include "game/globals.h"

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

void fx_tick_banner_perfect(GameObject *o)
{
    if (game_play_is_state_07() || game_is_win_pose_over()) {
        o->state = 2;
    }
    switch (o->state) {
    case 0:
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        obj_part_set_model(o->part[0], &g_res_font, k_banner_perfect_parts[o->kind].model);
        o->part[0]->active = 0;
        o->part[0]->pos = k_banner_perfect_parts[o->kind].pos;
        o->part[0]->scale = k_banner_perfect_parts[o->kind].scale;
        o->part[0]->flags = 0x31F;
        o->part[0]->color.r = 1.0f;
        o->part[0]->color.g = 0.0f;
        o->part[0]->color.b = 0.0f;
        obj_part_set_model(o->part[1], &g_res_font, k_banner_perfect_parts[o->kind].model2 + 1);
        o->part[1]->active = 0;
        o->part[1]->pos = k_banner_perfect_parts[o->kind].pos;
        o->part[1]->scale = k_banner_perfect_parts[o->kind].scale;
        o->part[1]->flags = 0x31F;
        o->part[1]->color.r = 1.0f;
        o->part[1]->color.g = 0.0f;
        o->part[1]->color.b = 0.0f;
        o->timer = 1;
        o->state++;
    case 1:
        switch (o->sub) {
        case 0:
            if (--o->timer == 0) {
                o->timer = 1;
                o->sub++;
            }
            break;
        case 1:
            if (--o->timer == 0) {
                o->part[0]->active = 1;
                o->part[1]->active = 1;
                o->part[0]->pos.z = 0.0f;
                o->part[1]->pos.z = 0.0f;
                o->part[1]->scale.z = 1.0f;
                o->sub++;
            }
            break;
        case 2:
            o->part[0]->pos.z -= 0.199999988f;
            o->part[1]->pos.z -= 0.199999988f;
            if (o->part[1]->pos.z <= -5.0f) {
                o->part[0]->active = 1;
                o->sub++;
            }
            break;
        case 3:
            o->part[1]->scale.z -= 0.04f;
            if (o->part[1]->scale.z < 0.0f) {
                o->timer = 60;
                o->sub++;
            }
            break;
        case 4:
            if (--o->timer == 0) {
                o->state++;
            }
            break;
        }
        return;
    }
    obj_destroy(o);
}

void fx_spawn_banner_perfect(void)
{
    Vec3 scale;
    GameObject *o;
    int i;

    scale = k_banner_perfect_scale;
    for (i = 0; i < 7; i++) {
        if ((o = obj_create(6, 1, 2, 0)) != 0) {
            o->active = 1;
            o->kind = i;
            o->update = fx_tick_banner_perfect;
            o->scale = scale;
        }
    }
}
