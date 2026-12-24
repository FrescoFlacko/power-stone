/* @unit 0c0485f8-0c0488b8 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
typedef struct {
    signed char frame_timer, frame, joint, loops;
} Anim;
extern float math_rand_float(void);
extern void obj_part_change_model(ObjPart *p, void *res, int id);
void fx_tick_joint_rand_flash(GameObject *o);

/* Spawns one electric-looking sprite with a random roll that will follow the owner's joint. */
void fx_spawn_joint_rand_flash(GameObject *owner)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        obj->flags = DRAW_POS | DRAW_BILLBOARD;
        obj->prio = LIGHT_SCENE;
        obj->update = fx_tick_joint_rand_flash;
        obj->attach_mtx = 0;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        obj->scale.x = obj->scale.y = obj->scale.z = 1.0f;
        obj->owner = owner;
        for (i = 0; i < 1; i++) {
            obj_part_set_model(obj->part[i], g_res_kyoutsuu, 66);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS | DRAW_ROT_Z | DRAW_SCALE;
            obj->part[i]->rot.z = ((unsigned int)(math_rand_float() * RAND_SPAN) % 16) << 12;
        }
    }
}

/* Follows the joint and plays the four-model animation eight times, changing the roll each time.
   It ends early when the owner's status effect ends. */
void fx_tick_joint_rand_flash(register GameObject *obj)
{
    Fighter *owner = (Fighter *)obj->owner;
    ObjPart *part;
    Anim *anim;
    int i;
    int alive;
    int old;

    if (owner->status_timer == 0 || owner->status_effect != 96) {
        obj->state = 2;
    }
    switch (obj->state) {
    case 0:
        obj->state++;
        for (i = 0; i < 1; i++) {
            part = obj->part[i];
            anim = (Anim *)&part->vel;
            part->pos.z = 50.0f;
            anim->frame = 0;
            anim->frame_timer = 2;
            anim->joint = k_joint_flash_parts[0];
            anim->loops = 8;
            part->scale.x = part->scale.y = part->scale.z = 2.0f;
        }
    case 1:
        alive = 0;
        for (i = 0; i < 1; i++) {
            if (obj->part[i]->active) {
                alive++;
                part = obj->part[i];
                anim = (Anim *)&part->vel;
                thunk_math_mat_get_translate(
                    &PLAYER(obj->slot)->body[PLAYER(obj->slot)->power_form][anim->joint],
                    &obj->pos);
                if (--anim->frame_timer == 0) {
                    anim->frame_timer = 2;
                    if (++anim->frame < 4) {
                        obj_part_change_model(part, g_res_kyoutsuu, anim->frame + 66);
                    } else if (--anim->loops != 0) {
                        anim->frame = 0;
                        obj_part_change_model(part, g_res_kyoutsuu, anim->frame + 66);
                        old = part->rot.z;
                        part->rot.z = ((unsigned int)(math_rand_float() * RAND_SPAN) % 16) << 12;
                        if (part->rot.z == old) {
                            part->rot.z = (part->rot.z + ANGLE_90) & 0xF000;
                        }
                    } else {
                        part->active = 0;
                    }
                }
            }
        }
        if (alive == 0) {
            obj->state++;
        }
        break;
    case 2:
        obj_destroy(obj);
        break;
    }
}
