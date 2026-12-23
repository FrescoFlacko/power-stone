/* @unit 0c0af9f0-0c0b0150 -macsave=1 -extra=a=400 */

#include "game/game.h"

extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_part_set_model(ObjPart *p, char *res, char id);
extern void obj_part_change_model(ObjPart *, void *, int);
extern void obj_set_record(GameObject *o, int id);
extern int game_should_end_effects(void);
extern void snd_play_stage_obj_se(int stage, int a, int b);
extern float math_rand_float(void);
extern float math_sin_angle16(int ang);
extern GameState g_game_state;
extern StagePos g_stage_obj_pos_tbl[12];
extern Vec3 k_gimmick_10_spawn_flaps_scale;
extern GameObject *obj_create_beside(int a, GameObject *b, int c, int d, int e);
void stage_gimmick_10_spawn_flaps(GameObject *owner);
void stage_gimmick_10_update_flaps(GameObject *o);

extern char g_res_stage_b;
extern signed char g_stage_id;
extern Rot3 k_gimmick_10_rot;
extern Vec3 k_gimmick_10_scale;

void stage_gimmick_10_update(GameObject *o);

void stage_gimmick_10_spawn(void)
{
    GameObject *o;

    if ((o = obj_create(2, 1, 2, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 1055;
        o->prio = 25;
        o->state = 0;
        o->timer = 0;
        o->count_a = 0;
        o->update = stage_gimmick_10_update;
        o->kind = 13;
        o->sub = 0;
        o->rot = k_gimmick_10_rot;
        o->scale = k_gimmick_10_scale;
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        obj_part_set_model(o->part[0], &g_res_stage_b, 47);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        obj_part_set_model(o->part[1], &g_res_stage_b, 39);
        o->part[1]->active = 0;
        o->part[1]->flags = 529;
        o->part[1]->color.r = 1.0f;
        o->part[1]->color.g = 1.0f;
        o->part[1]->color.b = 1.0f;
        stage_gimmick_10_spawn_flaps(o);
    }
}

void stage_gimmick_10_step_sprite(GameObject *o)
{
    ObjPart *p = o->part[1];

    if (!--*(int *)&p->vel.y) {
        *(int *)&p->vel.y = 2;
        *(int *)&p->vel.x = (*(int *)&p->vel.x + 1) % 3;
        obj_part_change_model(p, &g_res_stage_b, *(int *)&p->vel.x + 39);
    }
}

void stage_gimmick_10_rearm_hit(GameObject *o)
{
    if (--o->count_c == 0) {
        o->count_c = 60;
        o->hit_a = 26;
        o->hit_b = 0;
        obj_set_record(o, 42);
    }
}

void stage_gimmick_10_update(GameObject *o)
{
    int m;

    if (o->sub)
        return;
    if (game_should_end_effects()) {
        o->visible = 0;
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        o->sub = 1;
        return;
    }
    o->visible = 1;
    m = o->timer % 8 + 47;
    switch (o->state) {
    case 0:
        o->timer++;
        o->state++;
        o->alpha = 1.0f;
        o->scale.y = 0.0f;
        o->scale.z = 1.0f;
        o->scale.x = 1.0f;
        o->part[0]->active = 1;
        snd_play_stage_obj_se(g_stage_id, 2, 2);
        return;
    case 1:
        o->timer++;
        obj_part_set_model(o->part[0], &g_res_stage_b, m);
        o->scale.y += 0.19999999f;
        if (o->scale.y >= 1.0f)
            o->state++;
        break;
    case 2:
        o->timer++;
        obj_part_set_model(o->part[0], &g_res_stage_b, m);
        if (o->timer > 60)
            o->state++;
        break;
    case 3:
        o->timer++;
        obj_part_set_model(o->part[0], &g_res_stage_b, m);
        o->alpha -= 0.099999994f;
        if (o->timer > 70) {
            o->state++;
            o->part[0]->active = 0;
            o->count_a = (unsigned int)(math_rand_float() * 255.0f) % 2 * 60 + 480;
            o->scale = k_gimmick_10_scale;
            o->alpha = 1.0f;
            o->part[1]->active = 1;
            *(int *)&o->part[1]->vel.x = 2;
            *(int *)&o->part[1]->vel.y = 1;
            o->part[1]->color.r = 1.0f;
            o->part[1]->color.g = 1.0f;
            o->part[1]->color.b = 1.0f;
            stage_gimmick_10_step_sprite(o);
            o->count_b = 60;
            o->count_c = 0;
        }
        break;
    case 4:
        stage_gimmick_10_step_sprite(o);
        o->scale.y = 0.19999999f + math_sin_angle16(o->count_c) * 0.099999994f;
        o->count_c = (o->count_c + 0x2000) & 0x7fff;
        if (o->count_b != 0)
            o->count_b--;
        if (!o->count_b && !o->count_c) {
            o->state++;
            o->count_c = 8;
            o->part[1]->active = 0;
        }
        break;
    case 5:
        if (--o->count_c == 0) {
            o->state++;
            o->part[1]->active = 1;
            o->hit_on[0] = 0;
            o->count_c = 1;
            stage_gimmick_10_rearm_hit(o);
            snd_play_stage_obj_se(g_stage_id, 2, 3);
            return;
        }
        break;
    case 6:
        stage_gimmick_10_step_sprite(o);
        stage_gimmick_10_rearm_hit(o);
        if ((o->scale.y += 0.125f) >= 1.0f) {
            o->scale.y = 1.0f;
            o->state++;
            o->count_b = 120;
        }
        break;
    case 7:
        stage_gimmick_10_step_sprite(o);
        stage_gimmick_10_rearm_hit(o);
        if (--o->count_b == 0) {
            o->state++;
            o->hit_on[0] = 1;
        }
        break;
    case 8:
        stage_gimmick_10_step_sprite(o);
        o->part[1]->color.r -= 0.125f;
        o->part[1]->color.g -= 0.125f;
        o->part[1]->color.b -= 0.125f;
        if (o->part[1]->color.r <= 0.0f) {
            o->state++;
            o->part[1]->active = 0;
        }
        return;
    case 9:
        if (1U) {
        } else {
            return;
        }
        o->timer++;
        if (o->timer > o->count_a) {
            o->state = 0;
            o->timer = 0;
        }
        break;
    }
}

void stage_gimmick_10_spawn_flaps(GameObject *owner)
{
    GameObject *o;
    ObjPart *part;
    int i;

    if ((o = obj_create_beside(2, owner, 1, 2, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->slot = 2;
        o->flags = 15;
        o->prio = 25;
        o->state = 0;
        o->update = stage_gimmick_10_update_flaps;
        o->kind = 13;
        o->attach_mtx = 0;
        o->owner = owner;
        o->rot = k_gimmick_10_rot;
        o->scale = k_gimmick_10_spawn_flaps_scale;
        o->hit_on[0] = 1;
        o->hit_on[1] = 1;
        o->hit_on[2] = 1;
        for (i = 0;;) {
            part = o->part[i];
            obj_part_set_model(part, &g_res_stage_b, i + 4);
            part->active = 1;
            part->flags = 15;
            part->pos = g_stage_obj_pos_tbl[g_game_state.stage].pos[i + 4];
            o->rot = g_stage_obj_pos_tbl[g_game_state.stage].rot[i + 4];
            i++;
            if (i >= 2) {
                break;
            }
        }
    }
}

void stage_gimmick_10_update_flaps(GameObject *o)
{
    GameObject *owner = o->owner;
    int a;

    switch (o->state) {
    case 0:
        if (game_should_end_effects()) {
            o->part[0]->rot.x = 0;
            o->part[1]->rot.x = 0;
            o->state = 1;
            break;
        }
        switch (o->sub) {
        case 0:
            if (owner->state >= 5 && owner->state < 9) {
                o->sub++;
                o->part[0]->rot.x = 0;
                o->part[1]->rot.x = 0;
            }
            break;
        case 1:
            a = (unsigned short)(o->part[0]->rot.x + 1820);
            if (a >= 11832) {
                o->sub++;
                a = 11832;
            }
            o->part[0]->rot.x = a;
            o->part[1]->rot.x = (unsigned short)-a;
            break;
        case 2:
            if (owner->state < 5 || owner->state >= 9) {
                o->sub++;
            }
            break;
        case 3:
            a = (unsigned short)(o->part[0]->rot.x + 0xFC72);
            if ((short)a <= 0) {
                o->sub = 0;
                a = 0;
            }
            o->part[0]->rot.x = a;
            o->part[1]->rot.x = (unsigned short)-a;
            break;
        }
        break;
    }
}
