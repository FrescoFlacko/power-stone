/* @unit 0c0c0c70-0c0c0e3c -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#define OWN_math_cos_angle16
#define OWN_math_sin_angle16
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

extern char g_spr_bank_player_fx[];
#define SPR(n) (g_spr_bank_player_fx + (signed char)((n)*SPR_BANK_SIZE))
extern float math_cos_angle16();
extern float math_sin_angle16();
extern void fx_spawn_linked_effect(char id, void *a, GameObject *o, void *res, int n, int m, int k,
                                   Vec3 *u, Vec3 *v);

/* Throws Ayame's large blade (shot 22) forwards at 40 units a frame with attack record 125, and
   links a weapon trail to it. */
void fx_spawn_22(GameObject *owner)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = owner->slot;
        obj->flags = DRAW_POS | DRAW_ROT_Y;
        obj->prio = LIGHTS_DEFAULT;
        obj->state = 0;
        obj->sub = 0;
        obj->timer = 0;
        obj->count_a = 0;
        obj->update = fx_update_22;
        obj->owner = owner;
        obj->pos = owner->pos;
        obj->pos.x += math_cos_angle16(HEADING_BASE - owner->rot.y) * k_fx_spawn_22_pos.x;
        obj->pos.y += k_fx_spawn_22_pos.y;
        obj->pos.z += math_sin_angle16(HEADING_BASE - owner->rot.y) * k_fx_spawn_22_pos.z;
        obj->rot = owner->rot;
        obj->scale = k_fx_spawn_22_scale;
        obj->vel.x = math_cos_angle16(HEADING_BASE - obj->rot.y) * 40.0f;
        obj->vel.y = 0.0f;
        obj->vel.z = math_sin_angle16(HEADING_BASE - obj->rot.y) * 40.0f;
        obj->hit_a = 3;
        obj->hit_b = 1;
        obj->hit_on[1] = 1;
        obj_set_record_char(obj, 125);
        obj_part_set_model(obj->part[0], SPR(owner->slot), 3);
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS | DRAW_ROT_X | DRAW_ROT_Z;
        obj->part[0]->rot.z = ANGLE_90;
        fx_spawn_linked_effect(owner->slot, ((char *)obj->mtx), obj, SPR(owner->slot), 5, 120, 111,
                               &k_ayame_shot22_link_left, &k_ayame_shot22_link_right);
    }
}
