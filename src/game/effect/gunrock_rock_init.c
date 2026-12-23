/* @unit 0c0bd640-0c0bd930 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    char p[24];
} Res;
typedef struct {
    float x, z;
} Vec2View;
extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern Res g_spr_bank_player_fx[2];

void fx_spawn_gunrock_rock(Fighter *src, char arg)
{
    GameObject *o;
    Vec3 v;
    unsigned char n;

    if ((o = obj_create(1, 1, 1, 0)) != 0) {
        o->active = 1;
        o->slot = src->slot;
        o->visible = 1;
        o->flags = 31;
        o->prio = 25;
        o->update = fx_update_gunrock_rock;
        o->pos = src->pos;
        o->rot = src->rot;
        o->vel.x = o->vel.y = o->vel.z = 0.0f;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->hit_a = 1;
        o->hit_b = 1;
        obj_set_record_char(o, 116);
        o->hit_on[0] = o->hit_on[1] = o->hit_on[2] = 1;
        obj_part_set_model(o->part[0], &g_spr_bank_player_fx[src->slot], 0);
        o->part[0]->active = 1;
        o->part[0]->flags = 15;
        o->owner = (GameObject *)src;
        if (arg == 127) {
            if (g_fighter_distance <= 500.0f) {
                thunk_math_mat_get_translate(
                    PLAYER(1 - o->slot)->body[PLAYER(1 - o->slot)->power_form], &o->pos);
            } else {
                thunk_math_mat_get_translate(PLAYER(o->slot)->body[PLAYER(o->slot)->power_form],
                                             &o->pos);
            }
        } else {
            thunk_math_mat_get_translate(PLAYER(o->slot)->body[PLAYER(o->slot)->power_form],
                                         &o->pos);
            n = arg;
            n &= 3;
            o->pos.x += k_fx_spawn_gunrock_rock_pos[n * 2];
            o->pos.z += k_fx_spawn_gunrock_rock_pos[n * 2 + 1];
            o->pos.x = o->pos.x + (float)((unsigned int)(math_rand_float() * 255.0f) % 10) * 20.0f +
                       -100.0f;
            o->pos.z = o->pos.z + (float)((unsigned int)(math_rand_float() * 255.0f) % 10) * 20.0f +
                       -100.0f;
        }
        thunk_math_mat_get_translate(PLAYER(1 - o->slot)->body[PLAYER(1 - o->slot)->power_form],
                                     &v);
        o->pos.y = v.y += 800.0f;
        o->vel.y = 0.0f;
        o->acc.y = -1.0f;
        o->acc.x = o->acc.z = 0.0f;
        o->timer = 180;
        o->state = 0;
    }
}
