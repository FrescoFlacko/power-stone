/* @unit 0c046360-0c046798 -macsave=1 -extra=a=400 */
#define OWN_g_cam_records
#define OWN_g_frame_counter
#define OWN_g_players
#define OWN_g_res_kyoutsuu
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
typedef struct {
    float shrink;
    signed char alive;
    signed char frame_timer;
    signed char frame;
    signed char blink_timer;
    signed char blink;
    signed char hidden;
} Work;
extern CamRecord g_cam_records[];
extern char g_res_kyoutsuu[];
extern int g_frame_counter;
extern void *memset(void *, int, unsigned int);
extern float math_rand_float(void);
extern void math_vec3_sub(Vec3 *, Vec3 *, Vec3 *);
extern void math_vec3_normalize_fast(Vec3 *);
extern void obj_part_change_model(ObjPart *, void *, int);
extern void fx_spawn_dark_smoke_puff(int id, Vec3 *pos);
extern void fx_tick_hitreact_rubble(GameObject *o);

#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

/* Spawns the animated smoke sprite that stays on a fighter during hit reaction 21. Its size, first
   frame and timing are random. */
void fx_spawn_hitreact_rubble(GameObject *owner)
{
    GameObject *obj;
    ObjPart *part;
    Work *work;
    ObjPart **parts;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->flags = DRAW_POS_ROT;
        obj->prio = LIGHT_SCENE;
        obj->update = fx_tick_hitreact_rubble;
        obj->pos = k_hitreact_rubble_pos;
        obj->attach_mtx = 0;
        obj->rot = k_hitreact_rubble_rot;
        obj->scale = k_hitreact_rubble_scale;
        parts = obj->part;
        part = parts[0];
        work = (Work *)&part->rvel.x;
        memset(work, 0, 12);
        obj_part_set_model(part, g_res_kyoutsuu, work->frame + 117);
        part->active = 1;
        part->flags = DRAW_POS | DRAW_SCALE | DRAW_BILLBOARD;
        part->scale.x = part->scale.y = part->scale.z = (float)(RAND(10) + 1) / 10.0f + 1.0f;
        work->shrink = part->scale.x / 8.0f;
        work->alive = 1;
        work->frame_timer = RAND(3) + 1;
        work->frame = RAND(4);
        work->blink_timer = RAND(8) + 1;
        obj->timer = 120;
        obj->count_a = 0;
        obj->count_b = 1;
        obj->count_c = 0;
        obj->owner = owner;
    }
}

/* Keeps the sprite at joint 2, pulled 30 units towards the camera, and adds a dark smoke puff
   every eighth frame. After 120 frames it blinks out in four shrinking steps. It ends at once when
   the hit reaction does. */
void fx_tick_hitreact_rubble(GameObject *obj)
{
    Fighter *fighter;
    ObjPart *part;
    Work *work;
    Vec3 from_eye;
    ObjPart **parts;

    fighter = (Fighter *)obj->owner;
    if (fighter->hit_reaction_id != 21 || fighter->ctrl != PL_CTRL_HIT) {
        obj->state = 2;
    } else {
        thunk_math_mat_get_translate(&PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form][2],
                                     &obj->part[0]->pos);
        math_vec3_sub(&from_eye, &obj->part[0]->pos, &g_cam_records->eye[1]);
        math_vec3_normalize_fast(&from_eye);
        from_eye.x *= 30.0f;
        from_eye.y *= 30.0f;
        from_eye.z *= 30.0f;
        math_vec3_sub(&obj->part[0]->pos, &obj->part[0]->pos, &from_eye);
        if (!(g_frame_counter & 7)) {
            fx_spawn_dark_smoke_puff(obj->slot, &obj->part[obj->count_c]->pos);
            obj->count_c = 0;
        }
    }
    if (--obj->timer == 0 && obj->count_a == 0) {
        obj->count_a = 1;
    }
    switch (obj->state) {
    case 0:
        parts = obj->part;
        part = parts[0];
        work = (Work *)&part->rvel.x;
        if (work->alive) {
            if (--work->frame_timer == 0) {
                work->frame_timer = 2;
                work->frame = (work->frame + 1) % 4;
                obj_part_change_model(part, g_res_kyoutsuu, work->frame + 117);
            }
            if (obj->count_a) {
                if (work->hidden == 0) {
                    if (--work->blink_timer == 0) {
                        work->blink_timer = k_rubble_blink_times[work->blink][0];
                        work->hidden++;
                        part->active = 0;
                        part->scale.x -= work->shrink;
                        part->scale.y -= work->shrink;
                        part->scale.z -= work->shrink;
                    }
                } else {
                    if (--work->blink_timer == 0) {
                        work->blink_timer = k_rubble_blink_times[work->blink][1];
                        work->blink++;
                        work->hidden = 0;
                        part->active = 1;
                        if (work->blink >= 4.0f) {
                            work->alive = 0;
                            obj->count_b--;
                            part->active = 0;
                        }
                    }
                }
            }
        }
        if (obj->count_b == 0) {
            obj->state++;
        }
        break;
    case 1:
    case 2:
        obj->state++;
    case 3:
        obj_destroy(obj);
        break;
    }
}
