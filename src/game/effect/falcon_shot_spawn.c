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

extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void obj_set_record_char(GameObject *o, int id);
extern ResModel g_spr_bank_player_fx[2];

void fx_spawn_falcon_shot(GameObject *s, char type)
{
    GameObject *o;
    int i;
    char *w;

    if ((o = obj_create(1, 1, 2, 0)) == 0) {
        return;
    }
    o->active = 1;
    o->slot = s->slot;
    o->visible = 1;
    o->flags = 15;
    o->prio = 25;
    o->update = fx_update_falcon_shot;
    o->pos = s->pos;
    o->rot = s->rot;
    o->scale.z = 1.0f;
    o->scale.y = 1.0f;
    o->scale.x = 1.0f;
    thunk_math_mat_get_translate(PLAYER(s->slot)->body[PLAYER(s->slot)->power_form] + 8, &o->pos);
    for (i = 0; i < 2; i++) {
        o->part[i]->active = 1;
        o->part[i]->flags = 31;
        obj_part_set_model(o->part[i], &g_spr_bank_player_fx[s->slot], i);
        o->part[i]->scale.x = o->part[i]->scale.y = o->part[i]->scale.z = 1.0f;
    }
    o->owner = s;
    o->timer = 180;
    w = (char *)o + 0x308;
    w[0] = 5;
    w[1] = 0;
    ((char *)o)[0x101] = 1;
    ((char *)o)[0x102] = 1;
    o->state = type;
    switch (type) {
    case 1:
        o->rot.x = (unsigned short)(o->rot.x + 0x2000);
    case 0:
        o->count_a = 1;
        o->count_b = 0;
        obj_set_record_char(o, 112);
        break;
    case 2:
        o->vel.x = math_cos_angle16(0x14000 - o->rot.y) * 30.0f;
        o->vel.y = 0.0f;
        o->vel.z = math_sin_angle16(0x14000 - o->rot.y) * 30.0f;
        obj_set_record_char(o, 115);
        break;
    case 3:
        o->rot.x = (unsigned short)(o->rot.x + 0x2000);
        o->vel.x = math_cos_angle16(0x14000 - o->rot.y) * 30.0f;
        o->vel.y = -(math_cos_angle16(0x14000 - o->rot.x) * 30.0f);
        o->vel.z = math_sin_angle16(0x14000 - o->rot.y) * 30.0f;
        obj_set_record_char(o, 115);
        break;
    }
}
