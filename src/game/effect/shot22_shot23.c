/* @unit 0c0c0e3c-0c0c10f0 -extra=a=400 */
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"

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

void fx_update_22(GameObject *o)
{
    int i;
    int angle;

    if (game_should_end_effects()) {
        obj_destroy(o);
        return;
    }
    switch (o->state) {
    case 0:
        switch (o->sub) {
        case 0:
            if (o->hit_count) {
                o->sub++;
                return;
            }
            if (hit_has_any_contact(o)) {
                o->sub++;
                return;
            }
            if (++o->timer >= 10)
                o->sub++;
            math_vec3_accumulate(&o->pos, &o->vel);
            o->part[0]->rot.x += 0x1555;
            break;
        default:
            angle = o->rot.y + 0x8000;
            for (i = 0; i < 7; i++) {
                angle += 0x2000;
                fx_spawn_23(o, angle, i % 2);
            }
            snd_play_char_voice((Fighter *)o->owner, 50);
            o->state++;
            break;
        }
        break;
    default:
        o->visible = o->timer % 2;
        if (++o->timer >= 20)
            obj_destroy(o);
        break;
    }
}

void fx_spawn_23(GameObject *src, int angle, char n)
{
    GameObject *o;
    ObjPart *part;

    if ((o = obj_create(1, 1, 1, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->visible = 1;
    o->slot = src->slot;
    o->flags = 7;
    o->prio = 25;
    o->state = 0;
    o->sub = 0;
    o->timer = 0;
    o->count_a = 0;
    o->update = fx_update_23;
    o->owner = src->owner;
    o->pos = src->pos;
    o->rot = k_fx_spawn_23_rot;
    o->rot.y = angle;
    o->scale = k_fx_spawn_22_scale;
    o->vel.x = math_cos_angle16(-o->rot.y + 0x14000) * 40.0f;
    o->vel.z = math_sin_angle16(-o->rot.y + 0x14000) * 40.0f;
    if (((Fighter *)src->owner)->ground_mode == 2)
        o->vel.y = -((n + 1) * 10.0f);
    else
        o->vel.y = n * 10.0f;
    o->hit_a = 3;
    o->hit_b = 1;
    o->hit_on[0] = 0;
    o->hit_on[1] = 1;
    o->hit_on[2] = 1;
    obj_set_record_char(o, 114);
    part = o->part[0];
    obj_part_set_model(part, g_spr_bank_player_fx + (signed char)(src->slot * 24), 3);
    part->active = 1;
    part->flags = 11;
    part->rot.z = 0x4000;
    fx_spawn_linked_effect(o->slot, (char *)o + 0x6C, o,
                           g_spr_bank_player_fx + (signed char)(src->slot * 24), 5, 180, 111,
                           (Vec3 *)k_shot23_link_left, (Vec3 *)k_shot23_link_right);
}
