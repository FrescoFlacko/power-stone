/* @unit 0c040cd0-0c041574 -macsave=1 -extra=a=400 */

#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    signed char a[4];
    signed char b[4];
    signed char c[2];
    signed char d[2];
} FxMeta;

extern GameObject *obj_create_beside(int, GameObject *, int, int, int);
extern void obj_part_set_model(ObjPart *, void *, char);
extern float math_rand_float(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void fx_tick_boss_blast(GameObject *);

extern ResModel g_spr_bank_player_fx[2];

/* Scatters six pillars around the parent blast at random angles, 100 to 170 units out. The first
   four are a model plus a tinted overlay (parts 0-7) and use one of three model pairs; the last
   two are single tinted parts (8 and 9). Each waits 4 to 11 frames before it rises. */
void fx_spawn_boss_blast_beside(GameObject *parent)
{
    GameObject *obj;
    ObjPart *part;
    ObjPart *outer_part;
    ObjPart **part_slot;
    const Vec2 *outer_vel;
    FxMeta *meta;
    int i, j;
    int ang;
    float radius;
    float z, angle_scale, full_turn;
    char kind;
    char model_off;

    if ((obj = obj_create_beside(OBJ_CLASS_FX, parent, 1, 10, 0)) != 0) {
        obj->active = 1;
        obj->slot = parent->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_boss_blast;
        obj->pos = parent->pos;
        obj->pos.y += 5.0f;
        obj->scale = k_boss_blast_tick_beside_scale;
        obj->rot = parent->rot;
        obj->attach_mtx = 0;
        obj->owner = parent;
        obj->timer = parent->timer;
        meta = &(*(FxMeta *)&obj->rec);
        z = 0.0f;
        angle_scale = 737280.0f;
        full_turn = 360.0f;

        i = 0;
        do {
            meta->a[i / 2] = 0;
            meta->b[i / 2] = (unsigned int)(math_rand_float() * RAND_SPAN) % 8 + 4;
            kind = (unsigned int)(math_rand_float() * RAND_SPAN) % 3;
            part = obj->part[i];
            part->active = 1;
            obj_part_set_model(part, &g_spr_bank_player_fx[obj->slot], (model_off = kind * 2) + 25);
            part->flags = DRAW_POS_ROT_SCALE;
            part->scale = k_boss_blast_tick_beside_scale;
            part->scale.y = z;
            ang = (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 32) * angle_scale /
                  full_turn;
            radius = (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 8) * 10.0f + 100.0f;
            part->pos.x = math_sin_angle16(ang) * radius;
            part->pos.z = math_cos_angle16(ang) * radius;
            part->pos.y = z;
            part->vel.y = k_boss_blast_tick_beside_vel[kind].x;
            part->vel.x = k_boss_blast_tick_beside_vel[kind].y;
            part->rot.y = (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 32) *
                          angle_scale / full_turn;

            outer_part = obj->part[i + 1];
            outer_part->active = 1;
            obj_part_set_model(outer_part, &g_spr_bank_player_fx[obj->slot], model_off + 26);
            outer_part->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
            outer_part->mtx_ptr = (void *)obj->part[i]->mtx;
            (*(Vec3 *)&outer_part->color.r) = k_boss_blast_tick_beside_scale;
            i += 2;
        } while (i < 8);

        i = 8;
        part_slot = &obj->part[8];
        outer_vel = &k_boss_blast_outer_vel;
        do {
            part = *part_slot++;
            j = i - 8;
            meta->c[j] = 0;
            meta->d[j] = (unsigned int)(math_rand_float() * RAND_SPAN) % 8 + 4;
            part->active = 1;
            obj_part_set_model(part, &g_spr_bank_player_fx[obj->slot], 33);
            part->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
            part->scale = k_boss_blast_tick_beside_scale;
            part->scale.y = z;
            (*(Vec3 *)&part->color.r) = k_boss_blast_tick_beside_scale;
            ang = (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 32) * angle_scale /
                  full_turn;
            radius = (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 8) * 10.0f + 100.0f;
            part->pos.x = math_sin_angle16(ang) * radius;
            part->pos.z = math_cos_angle16(ang) * radius;
            part->pos.y = z;
            part->vel.y = outer_vel->x;
            part->vel.x = outer_vel->y;
            part->rot.y = (float)((unsigned int)(math_rand_float() * RAND_SPAN) % 32) *
                          angle_scale / full_turn;
            i++;
        } while (i < 10);
    }
}

extern int game_should_end_effects(void);
extern void obj_destroy(GameObject *);
extern void obj_part_change_model(ObjPart *, void *, int);
/* Runs the six pillars on their own timers: wait, rise from the ground, stand until the blast's
   timer ends, darken the tinted part, wait again, then fly up under their own acceleration for 100
   frames. The object is destroyed when all six are finished. */
void fx_tick_boss_blast(GameObject *obj)
{
    ObjPart *part;
    ObjPart *outer_part;
    ObjPart **part_slot;
    FxMeta *meta;
    int i, j;
    int rem;

    if (game_should_end_effects()) {
        obj->state = 1;
    }
    meta = &(*(FxMeta *)&obj->rec);
    if (obj->timer != 0) {
        obj->timer--;
    }
    switch (obj->state) {
    case 0:
        rem = 6;
        for (i = 0; i < 8; i += 2) {
            j = i / 2;
            part = obj->part[i];
            outer_part = obj->part[i + 1];
            switch (meta->a[j]) {
            case 0:
                if (--meta->b[j] == 0) {
                    meta->a[j]++;
                }
                break;
            case 1:
                if ((part->scale.y += 0.125f) >= 1.0f) {
                    meta->a[j]++;
                }
                break;
            case 2:
                if (!obj->timer) {
                    meta->a[j]++;
                }
                break;
            case 3:
                outer_part->color.r -= 0.125f;
                outer_part->color.g -= 0.125f;
                outer_part->color.b -= 0.125f;
                if (outer_part->color.b <= 0.0f) {
                    outer_part->active = 0;
                    meta->a[j]++;
                    meta->b[j] = (unsigned int)(math_rand_float() * RAND_SPAN) % 8 + 1;
                }
                break;
            case 4:
                if (--meta->b[j] == 0) {
                    meta->a[j]++;
                    meta->b[j] = 100;
                }
                break;
            case 5:
                part->pos.y += part->vel.y;
                part->vel.y += part->vel.x;
                if (--meta->b[j] == 0) {
                    meta->a[j]++;
                    part->active = 0;
                }
                break;
            default:
                rem--;
                break;
            }
        }
        for (i = 8, part_slot = &obj->part[8]; i < 10; i++) {
            j = i - 8;
            part = *part_slot++;
            switch (meta->c[j]) {
            case 0:
                if (--meta->d[j] == 0) {
                    meta->c[j]++;
                }
                break;
            case 1:
                if ((part->scale.y += 0.125f) >= 1.0f) {
                    meta->c[j]++;
                }
                break;
            case 2:
                if (!obj->timer) {
                    meta->c[j]++;
                }
                break;
            case 3:
                part->color.r -= 0.125f;
                part->color.g -= 0.125f;
                part->color.b -= 0.125f;
                if (part->color.b <= 0.0f) {
                    obj_part_change_model(part,
                                          (char *)g_spr_bank_player_fx +
                                              (signed char)(obj->slot * SPR_BANK_SIZE),
                                          (unsigned int)(math_rand_float() * RAND_SPAN) % 2 + 31);
                    part->flags = DRAW_POS_ROT_SCALE;
                    meta->c[j]++;
                    meta->d[j] = (unsigned int)(math_rand_float() * RAND_SPAN) % 8 + 1;
                }
                break;
            case 4:
                if (--meta->d[j] == 0) {
                    meta->c[j]++;
                    meta->d[j] = 100;
                }
                break;
            case 5:
                part->pos.y += part->vel.y;
                part->vel.y += part->vel.x;
                if (--meta->d[j] == 0) {
                    meta->c[j]++;
                    part->active = 0;
                }
                break;
            default:
                rem--;
                break;
            }
        }
        if (rem == 0) {
            obj->state++;
        }
        break;
    case 1:
        obj_destroy(obj);
        break;
    }
}
