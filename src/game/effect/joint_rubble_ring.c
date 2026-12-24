/* @unit 0c043bdc-0c044094 -macsave=1 -extra=a=400 */
#define OWN_g_cam_records
#define OWN_g_frame_counter
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
typedef struct {
    float step; /* 0x00 */
    signed char on; /* 0x04 */
    signed char wait; /* 0x05 */
    signed char frame; /* 0x06 */
    signed char time; /* 0x07 */
    signed char index; /* 0x08 */
    signed char hidden; /* 0x09 */
} Spark;
typedef struct {
    Vec3 v[2]; /* 0x00, 0x0C */
    char p18[0xB0 - 0x18];
} CamRec;
extern Fighter g_players[2];
typedef struct {
    CamRec rec[2];
} Cams;
extern Cams g_cam_records[];
extern int g_frame_counter;
extern int g_res_kyoutsuu;
extern void *memset(void *, int, unsigned int);
extern float math_rand_float(void);
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern void math_vec3_sub(Vec3 *out, Vec3 *a, Vec3 *b);
extern void math_vec3_normalize_fast(Vec3 *v);
extern void fx_spawn_dark_smoke_puff(int id, Vec3 *pos);
extern void obj_part_change_model(ObjPart *part, void *res, int id);
#define RND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
#define PLAYER(n) (&g_players[n])

void fx_tick_joint_rubble_ring(GameObject *o);

/* Spawns eight animated smoke sprites for a fighter, one per table joint, each with random size
   and timing. */
void fx_spawn_joint_rubble_ring(GameObject *source)
{
    GameObject *obj;
    ObjPart *part;
    Spark *spark;
    signed char i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 8, 0)) == 0)
        return;
    obj->active = 1;
    obj->visible = 1;
    obj->slot = source->slot;
    obj->flags = DRAW_POS_ROT;
    obj->prio = LIGHT_SCENE;
    obj->update = fx_tick_joint_rubble_ring;
    obj->pos = k_joint_rubble_ring_pos;
    obj->attach_mtx = 0;
    obj->rot = k_joint_rubble_ring_rot;
    obj->scale = k_joint_rubble_ring_scale;
    for (i = 0; i < 8; i++) {
        part = obj->part[i];
        spark = (Spark *)&part->rvel;
        memset(spark, 0, 12);
        obj_part_set_model(part, &g_res_kyoutsuu, spark->frame + 117);
        part->active = 1;
        part->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD;
        part->scale.x = part->scale.y = part->scale.z = (RND(10) + 1) / 10.0f + 1.0f;
        spark->step = part->scale.x / 8.0f;
        spark->on = 1;
        spark->wait = RND(3) + 1;
        spark->frame = RND(4);
        spark->time = RND(8) + 1;
    }
    obj->timer = 120;
    obj->count_a = 0;
    obj->count_b = 8;
    obj->count_c = 0;
    obj->owner = source;
}

/* Keeps each sprite on its joint, pulled 30 units towards the camera, and adds a dark smoke puff
   at the next joint every fourth frame. When the owner's status timer runs out, each sprite blinks
   out in four shrinking steps. */
void fx_tick_joint_rubble_ring(GameObject *obj)
{
    Fighter *fighter;
    ObjPart *part;
    Spark *spark;
    Vec3 dir;
    int i;

    if (((Fighter *)obj->owner)->status_effect != 64) {
        obj->state = 2;
    } else {
        for (i = 0; i < 8; i++) {
            thunk_math_mat_get_translate(
                &(fighter = PLAYER(obj->slot))->body[fighter->power_form][k_rubble_ring_parts[i]],
                &obj->part[i]->pos);
            math_vec3_sub(&dir, &obj->part[i]->pos, &g_cam_records[0].rec[1].v[1]);
            math_vec3_normalize_fast(&dir);
            dir.x *= 30.0f;
            dir.y *= 30.0f;
            dir.z *= 30.0f;
            math_vec3_sub(&obj->part[i]->pos, &obj->part[i]->pos, &dir);
        }
        if (!(g_frame_counter & 3)) {
            fx_spawn_dark_smoke_puff(obj->slot, &obj->part[obj->count_c]->pos);
            obj->count_c = (obj->count_c + 1) % 8;
        }
    }
    if (!((Fighter *)obj->owner)->status_timer) {
        if (!obj->count_a)
            obj->count_a = 1;
    }
    switch (obj->state) {
    case 0:
        for (i = 0; i < 8; i++) {
            part = obj->part[i];
            spark = (Spark *)&part->rvel;
            if (spark->on) {
                if (--spark->wait == 0) {
                    spark->wait = 2;
                    spark->frame = (spark->frame + 1) % 4;
                    obj_part_change_model(part, &g_res_kyoutsuu, spark->frame + 117);
                }
                if (obj->count_a) {
                    if (spark->hidden == 0) {
                        if (--spark->time == 0) {
                            spark->time = k_rubble_ring_blink_times[spark->index][0];
                            spark->hidden++;
                            part->active = 0;
                            part->scale.x -= spark->step;
                            part->scale.y -= spark->step;
                            part->scale.z -= spark->step;
                        }
                    } else {
                        if (--spark->time == 0) {
                            spark->time = k_rubble_ring_blink_times[spark->index][1];
                            spark->index++;
                            spark->hidden = 0;
                            part->active = 1;
                            if (spark->index >= 4.0f) {
                                spark->on = 0;
                                obj->count_b--;
                                part->active = 0;
                            }
                        }
                    }
                }
            }
        }
        if (obj->count_b == 0)
            obj->state++;
        break;
    case 1:
    case 2:
        obj->state++;
    case 3:
        obj_destroy(obj);
        break;
    }
}
