/* @unit 0c0bbaf8-0c0bc1ec -macsave=1 -extra=a=400 */
#define OWN_g_players
#define OWN_g_spr_bank_player_fx
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

extern char g_players[];
#define PLAYER(n) ((Fighter *)(g_players + (unsigned short)((n)*0x72D0)))
extern ResModel g_spr_bank_player_fx[2];
extern GameObject *obj_create(int, int, int, int);
extern void obj_destroy(GameObject *);
extern void obj_part_set_model(ObjPart *, void *, int);
extern void thunk_math_mat_get_translate(Joint *, Vec3 *);
extern void obj_set_record_char(GameObject *, int);
extern int game_should_end_effects(void);
extern float math_signed_sqrt(float);
extern int math_atan_angle16(float);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern float math_rand_float(void);

#define RAND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))

void fx_update_jack_projectile_alt(GameObject *o);

/* Spawns the second version of Jack's thrown blade. It is set up like fx_spawn_jack_projectile but
   uses its own position tables. */
void fx_spawn_jack_projectile_alt(Fighter *fighter, unsigned char index)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_FIGHTER_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->slot = fighter->slot;
        obj->update = fx_update_jack_projectile_alt;
        obj->owner = (GameObject *)fighter;
        obj->flags = DRAW_POS_ROT_SCALE;
        obj->prio = LIGHTS_DEFAULT;
        obj->rot.x = fighter->rot.x;
        obj->rot.y = fighter->rot.y;
        obj->rot.z = fighter->rot.z;
        obj->scale.x = 1.0f;
        obj->scale.y = 1.0f;
        obj->scale.z = 1.0f;
        thunk_math_mat_get_translate(
            &PLAYER(fighter->slot)->body[PLAYER(fighter->slot)->power_form][0], &obj->pos);
        obj->pos.x += k_fx_spawn_jack_projectile_alt_pos_a[index] *
                      math_cos_angle16((int)(k_fx_spawn_jack_projectile_alt_pos_b[index] *
                                             ANGLE_TURN / DEGREES_TURN) +
                                       ANGLE_90);
        obj->pos.z += k_fx_spawn_jack_projectile_alt_pos_a[index] *
                      math_sin_angle16((int)(k_fx_spawn_jack_projectile_alt_pos_b[index] *
                                             ANGLE_TURN / DEGREES_TURN) +
                                       ANGLE_90);
        obj->count_c = index;
        obj->hit_a = 1;
        obj->hit_b = 1;
        obj_set_record_char(obj, 120);
        for (i = 0;;) {
            obj_part_set_model(obj->part[i], &g_spr_bank_player_fx[fighter->slot], i + 2);
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE;
            obj->part[i]->scale.x = 1.0f;
            obj->part[i]->scale.y = 1.0f;
            obj->part[i]->scale.z = 2.0f;
            i++;
            if (i >= 3)
                break;
        }
        obj->part[1]->active = 0;
    }
}

/* Runs the second version of the blade, which skips the climb: it changes model, aims at the
   opponent with random spread, waits 20 frames in place and then flies. When it touches a wall it
   stops hitting, stays there for 60 frames and fades out. */
void fx_update_jack_projectile_alt(GameObject *obj)
{
    float dx, dy, dz, speed;
    int angle;
    unsigned short pitch;
    Vec3 target;

    if (game_should_end_effects())
        obj->state = 7;
    switch (obj->state) {
    case 0:
        obj->special_flag = 2;
        obj->timer = 1;
        obj->state++;
    case 1:
        if (--obj->timer == 0) {
            obj->part[1]->active = 1;
            obj->part[2]->active = 0;
            obj->timer = 1;
            obj->state++;
        }
    case 2:
        if (--obj->timer == 0) {
            thunk_math_mat_get_translate(
                &PLAYER(obj->owner->owner->slot)
                     ->body[PLAYER(obj->owner->owner->slot)->power_form][0],
                &target);
            dx = target.x - obj->pos.x;
            dy = target.y - obj->pos.y;
            dz = target.z - obj->pos.z;
            if (dx == 0.0f)
                dx = 0.000001f;
            if (dy == 0.0f)
                dy = 0.000001f;
            if (dz == 0.0f)
                dz = 0.000001f;
            angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
            if (dy < 0.0f)
                angle += ANGLE_180;
            angle +=
                (int)((float)(RAND(10) + RAND(10) + RAND(10) + 75) * ANGLE_TURN / DEGREES_TURN);
            pitch = angle;
            obj->rot.x = -pitch;
            angle = math_atan_angle16(-dz / dx);
            if (dx < 0.0f)
                angle += ANGLE_180;
            angle +=
                (int)((float)(RAND(10) + RAND(10) + RAND(10) + 75) * ANGLE_TURN / DEGREES_TURN);
            pitch = angle;
            obj->rot.y = pitch;
            obj->rot.z = (float)RAND(360);
            speed = (float)(RAND(20) + 50);
            obj->vel.x = speed * math_sin_angle16(HEADING_BASE - obj->rot.x) *
                         math_cos_angle16(HEADING_BASE - obj->rot.y);
            obj->vel.y = speed * math_cos_angle16(HEADING_BASE - obj->rot.x);
            obj->vel.z = speed * math_sin_angle16(HEADING_BASE - obj->rot.x) *
                         math_sin_angle16(HEADING_BASE - obj->rot.y);
            obj->timer = 20;
            obj->state++;
        }
        break;
    case 3:
        if (--obj->timer == 0) {
            obj->timer = 60;
            obj->state = 4;
        }
        break;
    case 4:
        if (--obj->timer == 0)
            obj->state = 7;
        if (obj->nwalls) {
            obj->hit_a = 0;
            obj->hit_b = 0;
            obj->timer = 60;
            obj->state = 5;
        }
        obj->pos.x += obj->vel.x;
        obj->pos.y -= obj->vel.y;
        obj->pos.z += obj->vel.z;
        break;
    case 5:
        if (--obj->timer == 0) {
            obj->part[0]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[1]->flags = DRAW_POS_ROT_SCALE | DRAW_ALPHA;
            obj->part[0]->color.a = 1.0f;
            obj->part[1]->color.a = 1.0f;
            obj->timer = 20;
            obj->state = 6;
        }
        break;
    case 6:
        obj->part[0]->color.a -= 0.049999997f;
        obj->part[1]->color.a -= 0.049999997f;
        if (--obj->timer == 0)
            obj->state = 7;
        break;
    case 7:
        obj_destroy(obj);
        break;
    }
}
