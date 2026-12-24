/* @unit 0c03f434-0c03fab4 -macsave=1 -extra=a=400 */
#define OWN_g_res_kyoutsuu
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    char p0[0xDC0];
} Seg;
typedef struct {
    char p0[0x300];
    Seg seg[7]; /* 0x0300 */
    char p6340[0x71F3 - 0x6340];
    signed char active_form; /* 0x71F3 */
} Player;
extern char g_res_kyoutsuu[];
extern void math_mat_transform_point(Vec3 *, Joint *);
extern void obj_destroy(GameObject *o);
typedef struct {
    short a, b;
    unsigned short c;
} Entry;
extern ResModel g_spr_bank_player_fx[2];
extern Entry k_valgas_sp_defs[6];
extern void obj_part_change_model(ObjPart *part, void *res, char id);
extern float math_rand_float(void);
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Emits the next random part of this effect */
void fx_emit_part_valgas_sp(GameObject *obj)
{
    ObjPart *part;
    signed char index;
    int roll;

    if (--obj->count_a != 0)
        return;
    part = obj->part[obj->timer];
    if (part->active) {
        obj->count_a = 1;
        return;
    } else {
    }
    obj->count_a = obj->count_b;
    part->active = 1;
    index = 0;
    if (!RAND(4))
        index = 1;
    roll = RAND(16);
    if (k_valgas_sp_defs[obj->rot.x].c > roll)
        index += 2;
    obj_part_change_model(part, &g_spr_bank_player_fx[obj->slot], index + 34);
    part->flags = DRAW_POS_ROT_SCALE;
    if (index & 1) {
        part->flags |= DRAW_TINT;
        *(Vec3 *)&part->color.r = k_valgas_sp_burst_color[RAND(4)];
    }
    part->scale = k_valgas_sp_init_scale_one;
    part->rot.z = (int)((float)RAND(16) * 1474560.0f / 360.0f);
    obj->timer = (obj->timer + 1) % 9;
    part->rvel.x = index;
    part->vel.y = 0.0f;
    part->rvel.z = (RAND(4) + 1) * 182;
    if (RAND(2))
        part->rvel.z = -part->rvel.z;
}

/* Shrinks the parts of this effect and counts the live ones */
int fx_shrink_parts_valgas_sp(GameObject *obj)
{
    ObjPart *part;
    int i, alive;

    alive = 0;
    for (i = 0; i < 9; i++) {
        part = obj->part[i];
        if (part->active) {
            alive++;
            if (part->rvel.x & 1) {
                *(Vec3 *)&part->color.r = k_valgas_sp_burst_color[RAND(4)];
            }
            part->scale.x -= 0.099999994f;
            part->scale.y -= 0.099999994f;
            if (part->scale.y <= 0.0f)
                part->active = 0;
        }
    }
    return alive;
}

/* Runs Valgas's charge-up in front of his chest: sprites are pulled in at the pace of
   k_valgas_sp_defs while the core flickers in colour and swells step by step. Then everything
   shrinks away, and after eight frames a ring flashes outwards. */
void fx_tick_valgas_sp(GameObject *obj)
{
    ObjPart *part;
    Player *fighter = (Player *)obj->owner;

    obj->pos.x = 0.0f;
    obj->pos.y = 30.0f;
    obj->pos.z = 30.0f;
    math_mat_transform_point(&obj->pos, (Joint *)&fighter->seg[fighter->active_form]);
    switch (obj->state) {
    case 0:
        fx_emit_part_valgas_sp(obj);
        fx_shrink_parts_valgas_sp(obj);
        if (--obj->count_c == 0) {
            obj->rot.x++;
            if ((obj->count_c = k_valgas_sp_defs[obj->rot.x].a) == 0)
                obj->state++;
            else
                obj->count_b = k_valgas_sp_defs[obj->rot.x].b;
        }
        part = obj->part[9];
        *(Vec3 *)&part->color.r = k_valgas_sp_burst_color[RAND(4)];
        if (part->rvel.x == 0) {
            part->scale.x += 0.049999997f;
            if ((part->scale.y += 0.049999997f) >= part->vel.x) {
                part->scale.x = part->scale.y = part->vel.x;
                part->rvel.x ^= 1;
                part->vel.x -= 0.389999986f;
            }
        } else {
            part->scale.x -= 0.049999997f;
            if ((part->scale.y -= 0.049999997f) <= part->vel.x) {
                part->scale.x = part->scale.y = part->vel.x;
                part->rvel.x ^= 1;
                part->vel.x += 0.399999976f;
                if (part->vel.x >= 1.0f)
                    part->vel.x = 1.0f;
            }
        }
        break;
    case 1:
        part = obj->part[9];
        if (part->active) {
            *(Vec3 *)&part->color.r = k_valgas_sp_burst_color[RAND(4)];
            part->scale.x -= 0.099999994f;
            part->scale.y -= 0.099999994f;
            if (part->scale.y <= 0.0f) {
                part->scale.x = part->scale.y = 0.0f;
                part->active = 0;
            }
        }
        if (fx_shrink_parts_valgas_sp(obj) == 0 && part->active == 0) {
            obj->state++;
            obj->timer = 8;
        }
        break;
    case 2:
        if (--obj->timer == 0) {
            obj->state++;
            obj->timer = 0;
            part = obj->part[9];
            part->scale = k_valgas_sp_init_scale_zero;
            part->active = 1;
            part->flags = DRAW_POS | DRAW_SCALE | DRAW_TINT;
            *(Vec3 *)&part->color.r = k_valgas_sp_init_scale_one;
            obj_part_change_model(part, &g_res_kyoutsuu, obj->timer + 112);
            obj->timer = (obj->timer + 1) % 3;
        }
        break;
    case 3:
        part = obj->part[9];
        obj_part_change_model(part, &g_res_kyoutsuu, obj->timer * 2 + 112);
        obj->timer = (obj->timer + 1) % 3;
        part->scale.x += 0.099999994f;
        part->scale.y += 0.099999994f;
        part->color.r -= 0.099999994f;
        part->color.g -= 0.099999994f;
        part->color.b -= 0.099999994f;
        if (part->color.b <= 0.0f)
            obj->state++;
        break;
    case 4:
        obj_destroy(obj);
        break;
    }
}
