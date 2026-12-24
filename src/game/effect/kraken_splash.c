/* @unit 0c03d8b0-0c03dca8 -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern Fighter g_players[2];
#define PLAYER(n) (&g_players[n])
extern void thunk_math_mat_get_translate(Joint *m, Vec3 *out);
extern ResModel g_spr_bank_player_fx[];
#define SPR(n) (((char *)g_spr_bank_player_fx) + (signed char)((n)*SPR_BANK_SIZE))
extern float math_rand_float(void);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void fx_tick_kraken_splash(GameObject *o);

#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
#define DEG(x) ((int)((float)(x)*ANGLE_TURN / DEGREES_TURN))

/* Spawns one water splash model for Kraken; kinds below 3 face the camera. fx_tick_kraken_splash
   places it. */
void fx_spawn_kraken_splash(GameObject *owner, signed char kind)
{
    GameObject *obj;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 1, 0)) != 0) {
        obj->active = 1;
        obj->slot = owner->slot;
        obj->visible = 1;
        if (kind < 3) {
            obj->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD | DRAW_TINT;
        } else {
            obj->flags = DRAW_POS_ROT_SCALE | DRAW_TINT;
        }
        obj->prio = LIGHTS_DEFAULT;
        obj->update = fx_tick_kraken_splash;
        obj->owner = owner;
        obj->kind = kind;
        obj->part[0]->active = 1;
        obj->part[0]->flags = DRAW_POS_ROT;
        obj_part_set_model(obj->part[0], SPR(owner->slot), obj->kind + 8);
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
        }
    }
}

/* Places the drop at a random point 400 units in front of Kraken, then draws it back to the start
   point over 40 frames while it brightens and shrinks. It ends early if Kraken changes motion. */
void fx_tick_kraken_splash(GameObject *obj)
{
    Fighter *fighter;
    Vec3 start;
    int pitch, spread, heading;
    float radius;

    fighter = (Fighter *)obj->owner;
    switch (obj->state) {
    case 0:
        obj->state++;
        if (obj->kind >= 3) {
            obj->rot.y = RAND(15) * 0x1000;
        }
        thunk_math_mat_get_translate(
            &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][4], &obj->pos);
        obj->pos.y += -15.0f;
        obj->pos.x += 30.0f * math_sin_angle16(fighter->rot.y);
        obj->pos.z += 30.0f * math_cos_angle16(fighter->rot.y);
        pitch = DEG(RAND(61)) + 0x2AAB;
        spread = -ANGLE_45 + DEG(RAND(91));
        if (spread & ANGLE_SIGN) {
            spread |= ANGLE_SIGN_EXT;
        }
        spread += fighter->rot.y;
        heading = (unsigned short)spread;
        radius = math_sin_angle16(pitch) * 400.0f;
        start.x = math_sin_angle16(heading) * radius;
        start.y = math_cos_angle16(pitch) * 400.0f;
        start.z = math_cos_angle16(heading) * radius;
        obj->pos.x += start.x;
        obj->pos.y += start.y;
        obj->pos.z += start.z;
        obj->vel.x = -(start.x / 40.0f);
        obj->vel.y = -(start.y / 40.0f);
        obj->vel.z = -(start.z / 40.0f);
        obj->timer = 40;
        obj->count_a = 0;
        obj->scale.x = 1.0f;
        obj->scale.y = 1.0f;
        obj->scale.z = 1.0f;
        obj->tint.x = 0.0f;
        obj->tint.y = 0.0f;
        obj->tint.z = 0.0f;
    case 1:
        obj->pos.x += obj->vel.x;
        obj->pos.y += obj->vel.y;
        obj->pos.z += obj->vel.z;
        obj->scale.x += -0.0249999985f;
        obj->scale.y += -0.0249999985f;
        obj->scale.z += -0.0249999985f;
        if (obj->count_a == 0) {
            obj->tint.x += 0.049999997f;
            obj->tint.y += 0.049999997f;
            obj->tint.z += 0.049999997f;
            if (obj->tint.x >= 1.0f) {
                obj->count_a++;
                obj->tint.x = 1.0f;
                obj->tint.y = 1.0f;
                obj->tint.z = 1.0f;
            }
        }
        if (--obj->timer == 0 || fighter->motion_bank != 1 || fighter->motion_id != 108) {
            obj->state++;
        }
        break;
    case 2:
        obj->state++;
    default:
        obj_destroy(obj);
        break;
    }
}
