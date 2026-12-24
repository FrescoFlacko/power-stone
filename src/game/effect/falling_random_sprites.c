/* @unit 0c043730-0c043bdc -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"
#include "../include/ps1_ui_constants.h"

#define RND(n) ((unsigned int)(math_rand_float() * RAND_SPAN) % (n))
#define DEG(d) ((int)((float)(d)*ANGLE_TURN / DEGREES_TURN))


void fx_spawn_falling_random_sprites(Vec3 *pos, int yaw)
{
    GameObject *obj;
    signed char i;

    if ((obj = obj_create(OBJ_CLASS_FX, 1, 3, 0)) != 0) {
        obj->active = 1;
        obj->visible = 1;
        obj->flags = DRAW_POS_ROT | DRAW_TINT;
        obj->prio = LIGHT_SCENE;
        obj->rot.x = obj->rot.z = 0;
        obj->update = fx_tick_falling_random_sprites;
        obj->pos = *pos;
        obj->rot.y = yaw;
        for (i = 0; i < 3; i++) {
            obj->part[i]->active = 1;
            obj->part[i]->flags = DRAW_POS_ROT_SCALE | DRAW_BILLBOARD;
            obj_part_set_model(obj->part[i], &(*(int *)g_res_kyoutsuu), k_falling_sprite_models[i]);
        }
    }
}

/* Spawns this effect a number of times */
void fx_spawn_falling_random_sprites_count(Vec3 *pos, int yaw, short count)
{
    for (; count >= 0; count--)
        fx_spawn_falling_random_sprites(pos, yaw);
}

/* Moves and accelerates one part of this effect */
void fx_move_part_falling_random_sprites(GameObject *obj, signed char i)
{
    obj->part[i]->pos.x += obj->part[i]->vel.x;
    obj->part[i]->pos.y += obj->part[i]->vel.y;
    obj->part[i]->pos.z += obj->part[i]->vel.z;
    obj->part[i]->vel.x += obj->acc.x;
    obj->part[i]->vel.y += obj->acc.y;
    obj->part[i]->vel.z += obj->acc.z;
}

/* Throws three sprites out in random directions with gravity while they grow. After five frames
   they start to fade, and they are gone after 30. They are red unless g_game_work.f2f is set. */
void fx_tick_falling_random_sprites(register GameObject *obj)
{
    signed char i;
    float speed;
    short ang;

    switch (obj->state) {
    case 0:
        obj->state++;
        obj->timer = 30;
        if (g_game_work.f2f == 0) {
            obj->tint.x = 0.75f;
            obj->tint.y = 0.0f;
            obj->tint.z = 0.0f;
        } else {
            obj->tint.x = 1.0f;
            obj->tint.y = 1.0f;
            obj->tint.z = 1.0f;
        }
        for (i = 0; i < 3; i++) {
            obj->part[i]->scale.x = obj->part[i]->scale.y = obj->part[i]->scale.z = 0.25f;
            ang = RND(21) - 11;
            obj->part[i]->rot.y += DEG(ang);
            obj->part[i]->rot.y &= ANGLE_MASK;
            speed = RND(8) * 2 + 2.0f;
            obj->part[i]->vel.x = math_sin_angle16(obj->part[i]->rot.y) * speed;
            obj->part[i]->vel.z = math_cos_angle16(obj->part[i]->rot.y) * speed;
            obj->part[i]->vel.y = RND(4) * 2 + 4.0f;
        }
        obj->acc.x = obj->acc.z = 0.0f;
        obj->acc.y = -0.75f;
    case 1:
        for (i = 0; i < 3; i++) {
            fx_move_part_falling_random_sprites(obj, i);
            obj->part[i]->scale.x += 0.0625f;
            obj->part[i]->scale.y += 0.0625f;
            obj->part[i]->scale.z += 0.0625f;
        }
        if (--obj->timer == 25) {
            obj->state++;
            obj->flags |= DRAW_ALPHA;
            obj->alpha = 1.0f;
        }
        break;
    case 2:
        for (i = 0; i < 3; i++) {
            fx_move_part_falling_random_sprites(obj, i);
            obj->part[i]->scale.x += 0.0625f;
            obj->part[i]->scale.y += 0.0625f;
            obj->part[i]->scale.z += 0.0625f;
        }
        obj->alpha += -0.04f;
        if (--obj->timer == 0) {
            obj->state++;
            obj->alpha = 0.0f;
        }
        break;
    default:
        obj_destroy(obj);
        break;
    }
}
