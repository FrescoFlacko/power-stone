/* @unit 0c035c84-0c036180 -extra=a=400 -macsave=1 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern float math_rand_float(void);
extern float math_sin_angle16(int a);
extern float math_cos_angle16(int a);
extern void math_vec3_add(Vec3 *out, Vec3 *a, Vec3 *b);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
void fx_tick_ryoma_st11_sparks(GameObject *o);
#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Spawns four small pieces on Ryoma for his victory pose; the tick function attaches them to his
   joint 12. */
void fx_spawn_ryoma_st11_sparks(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 4, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->owner = owner;
        obj->flags = DRAW_POS_ROT;
        obj->prio = owner->slot != 0 ? 4 : 2;
        obj->update = fx_tick_ryoma_st11_sparks;
        obj->pos = k_ryoma_st11_sparks_pos;
        obj->rot = k_ryoma_st11_sparks_rot;
        obj->timer = 80;
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            part->active = 1;
            part->flags = DRAW_POS_ROT;
            obj_part_set_model(part, SPR(owner->slot), k_ryoma_spark_models[i]);
        }
    }
}

/* Holds the pieces on the joint for 80 frames, then lets them fall one after another, eight frames
   apart, tumbling and drifting in the direction he faces. The drift changes every few frames. It
   ends when the pose does. */
void fx_tick_ryoma_st11_sparks(GameObject *obj)
{
    ObjPart *part;
    int i;
    int ang;

    if (((Fighter *)obj->owner)->state_id != PL_STATE_RESULT_POSE) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        for (i = 0; i < obj->nparts; i++) {
            part = obj->part[i];
            if (PLAYER(obj->slot)->power_form == 0) {
                part->mtx_ptr = &PLAYER(obj->slot)->body[0][12];
            } else {
                part->mtx_ptr = &PLAYER(obj->slot)->body[1][12];
            }
        }
    case 1:
        switch (obj->sub) {
        case 0:
            obj->timer--;
            if (obj->timer == 0) {
                obj->sub++;
                for (i = 0; i < obj->nparts; i++) {
                    part = obj->part[i];
                    thunk_math_mat_get_translate(
                        &PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form][12], &part->pos);
                    part->mtx_ptr = 0;
                    ang = PLAYER(obj->slot)->rot.y + RAND(16) * 1024;
                    part->vel.x = math_sin_angle16(ang) * 2.0f;
                    part->vel.z = math_cos_angle16(ang) * 2.0f;
                    part->vel.y = -1.0f;
                    part->rvel.x = (int)((float)(RAND(16) - 8) * ANGLE_TURN / DEGREES_TURN);
                    part->rvel.y = (int)((float)(RAND(16) - 8) * ANGLE_TURN / DEGREES_TURN);
                    part->rvel.z = (int)((float)(RAND(16) - 8) * ANGLE_TURN / DEGREES_TURN);
                }
                obj->timer = 30;
                obj->count_a = 0;
                obj->count_b = 1;
            }
            break;
        case 1:
            obj->count_a++;
            if (obj->count_a % 8 == 0) {
                obj->count_b++;
                if (obj->count_b > obj->nparts) {
                    obj->count_b = obj->nparts;
                }
            }
            for (i = 0; i < obj->count_b; i++) {
                part = obj->part[i];
                math_vec3_add(&part->pos, &part->pos, &part->vel);
                part->rot.x += part->rvel.x;
                part->rot.y += part->rvel.y;
                part->rot.z += part->rvel.z;
            }
            obj->timer--;
            if (obj->timer == 0) {
                for (i = 0; i < obj->nparts; i++) {
                    part = obj->part[i];
                    ang = PLAYER(obj->slot)->rot.y + RAND(16) * 1024;
                    part->vel.x = math_sin_angle16(ang) * 2.0f;
                    part->vel.z = math_cos_angle16(ang) * 2.0f;
                }
                obj->timer = 10;
            }
            break;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
