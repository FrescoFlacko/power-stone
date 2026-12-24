/* @unit 0c0b7368-0c0b7590 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#define OWN_obj_part_set_model
#define OWN_obj_set_record_char
#define OWN_thunk_math_mat_get_translate
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void obj_set_record_char(GameObject *o, int id);
extern ResModel g_spr_bank_player_fx[2];

/* Fires Falcon's shot from joint 8. Types 0 and 1 home in on the opponent and use attack record
   112; types 2 and 3 fly straight at 30 units a frame and use record 115. Types 1 and 3 are tilted
   down by an eighth of a turn. */
void fx_spawn_falcon_shot(GameObject *owner, char type)
{
    GameObject *obj;
    int i;
    char *work;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 2, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->slot = owner->slot;
    obj->visible = 1;
    obj->flags = DRAW_POS_ROT;
    obj->prio = LIGHTS_DEFAULT;
    obj->update = fx_update_falcon_shot;
    obj->pos = owner->pos;
    obj->rot = owner->rot;
    obj->scale.z = 1.0f;
    obj->scale.y = 1.0f;
    obj->scale.x = 1.0f;
    thunk_math_mat_get_translate(PLAYER(owner->slot)->body[PLAYER(owner->slot)->power_form] + 8,
                                 &obj->pos);
    for (i = 0; i < 2; i++) {
        obj->part[i]->active = 1;
        obj->part[i]->flags = DRAW_POS_ROT_SCALE;
        obj_part_set_model(obj->part[i], &g_spr_bank_player_fx[owner->slot], i);
        obj->part[i]->scale.x = obj->part[i]->scale.y = obj->part[i]->scale.z = 1.0f;
    }
    obj->owner = owner;
    obj->timer = 180;
    work = (char *)obj + 0x308;
    work[0] = 5;
    work[1] = 0;
    ((char *)obj)[0x101] = 1;
    ((char *)obj)[0x102] = 1;
    obj->state = type;
    switch (type) {
    case 1:
        obj->rot.x = (unsigned short)(obj->rot.x + ANGLE_45);
    case 0:
        obj->count_a = 1;
        obj->count_b = 0;
        obj_set_record_char(obj, 112);
        break;
    case 2:
        obj->vel.x = math_cos_angle16(HEADING_BASE - obj->rot.y) * 30.0f;
        obj->vel.y = 0.0f;
        obj->vel.z = math_sin_angle16(HEADING_BASE - obj->rot.y) * 30.0f;
        obj_set_record_char(obj, 115);
        break;
    case 3:
        obj->rot.x = (unsigned short)(obj->rot.x + ANGLE_45);
        obj->vel.x = math_cos_angle16(HEADING_BASE - obj->rot.y) * 30.0f;
        obj->vel.y = -(math_cos_angle16(HEADING_BASE - obj->rot.x) * 30.0f);
        obj->vel.z = math_sin_angle16(HEADING_BASE - obj->rot.y) * 30.0f;
        obj_set_record_char(obj, 115);
        break;
    }
}
