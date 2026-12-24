/* @unit 0c0c0e3c-0c0c10f0 -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern int game_should_end_effects(void);
extern signed char hit_has_any_contact(GameObject *o);
extern void math_vec3_accumulate(Vec3 *a, Vec3 *b);
extern void snd_play_char_voice(Fighter *, int);
extern void obj_set_record_char(GameObject *o, int c);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void fx_spawn_linked_effect(char, void *, GameObject *, void *, int, int, int, Vec3 *,
                                   Vec3 *);
extern char g_spr_bank_player_fx[];
extern void fx_update_23(GameObject *o);
void fx_spawn_23(GameObject *src, int angle, char n);

/* Flies the blade for ten frames or until it hits something, then splits it into seven smaller
   blades (shot 23) spread around it, plays a voice clip and blinks out over 20 frames. */
void fx_update_22(GameObject *obj)
{
    int i;
    int angle;

    if (game_should_end_effects()) {
        obj_destroy(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        switch (obj->sub) {
        case 0:
            if (obj->hit_count) {
                obj->sub++;
                return;
            }
            if (hit_has_any_contact(obj)) {
                obj->sub++;
                return;
            }
            if (++obj->timer >= 10)
                obj->sub++;
            math_vec3_accumulate(&obj->pos, &obj->vel);
            obj->part[0]->rot.x += 0x1555;
            break;
        default:
            angle = obj->rot.y + ANGLE_180;
            for (i = 0; i < 7; i++) {
                angle += ANGLE_45;
                fx_spawn_23(obj, angle, i % 2);
            }
            snd_play_char_voice((Fighter *)obj->owner, 50);
            obj->state++;
            break;
        }
        break;
    default:
        obj->visible = obj->timer % 2;
        if (++obj->timer >= 20)
            obj_destroy(obj);
        break;
    }
}

/* Throws one small blade (shot 23) from the large one at the given angle with attack record 114
   and a trail. It falls when the owner's ground_mode is 2 and otherwise flies level or rises,
   depending on rise. */
void fx_spawn_23(GameObject *source, int angle, char rise)
{
    GameObject *obj;
    ObjPart *part;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 1, 0)) == 0) {
        return;
    }
    obj->active = 1;
    obj->visible = 1;
    obj->slot = source->slot;
    obj->flags = DRAW_POS | DRAW_ROT_X | DRAW_ROT_Y;
    obj->prio = LIGHTS_DEFAULT;
    obj->state = 0;
    obj->sub = 0;
    obj->timer = 0;
    obj->count_a = 0;
    obj->update = fx_update_23;
    obj->owner = source->owner;
    obj->pos = source->pos;
    obj->rot = k_fx_spawn_23_rot;
    obj->rot.y = angle;
    obj->scale = k_fx_spawn_22_scale;
    obj->vel.x = math_cos_angle16(-obj->rot.y + HEADING_BASE) * 40.0f;
    obj->vel.z = math_sin_angle16(-obj->rot.y + HEADING_BASE) * 40.0f;
    if (((Fighter *)source->owner)->ground_mode == 2)
        obj->vel.y = -((rise + 1) * 10.0f);
    else
        obj->vel.y = rise * 10.0f;
    obj->hit_a = 3;
    obj->hit_b = 1;
    obj->hit_on[0] = 0;
    obj->hit_on[1] = 1;
    obj->hit_on[2] = 1;
    obj_set_record_char(obj, 114);
    part = obj->part[0];
    obj_part_set_model(part, g_spr_bank_player_fx + (signed char)(source->slot * SPR_BANK_SIZE), 3);
    part->active = 1;
    part->flags = DRAW_POS | DRAW_ROT_X | DRAW_ROT_Z;
    part->rot.z = ANGLE_90;
    fx_spawn_linked_effect(obj->slot, (char *)obj + 0x6C, obj,
                           g_spr_bank_player_fx + (signed char)(source->slot * SPR_BANK_SIZE), 5,
                           180, 111, (Vec3 *)k_shot23_link_left, (Vec3 *)k_shot23_link_right);
}
