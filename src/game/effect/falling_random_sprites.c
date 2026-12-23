/* @unit 0c043730-0c043bdc -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

#define RND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))
#define DEG(d) ((int)((float)(d)*65536.0f / 360.0f))


void fx_spawn_falling_random_sprites(Vec3 *pos, int yaw)
{
    GameObject *o;
    signed char i;

    if ((o = obj_create(5, 1, 3, 0)) != 0) {
        o->active = 1;
        o->visible = 1;
        o->flags = 0x20F;
        o->prio = 1;
        o->rot.x = o->rot.z = 0;
        o->update = fx_tick_falling_random_sprites;
        o->pos = *pos;
        o->rot.y = yaw;
        for (i = 0; i < 3; i++) {
            o->part[i]->active = 1;
            o->part[i]->flags = 63;
            obj_part_set_model(o->part[i], &(*(int *)g_res_kyoutsuu), k_falling_sprite_models[i]);
        }
    }
}

void fx_spawn_falling_random_sprites_count(Vec3 *pos, int yaw, short n)
{
    for (; n >= 0; n--)
        fx_spawn_falling_random_sprites(pos, yaw);
}

void fx_move_part_falling_random_sprites(GameObject *o, signed char i)
{
    o->part[i]->pos.x += o->part[i]->vel.x;
    o->part[i]->pos.y += o->part[i]->vel.y;
    o->part[i]->pos.z += o->part[i]->vel.z;
    o->part[i]->vel.x += o->acc.x;
    o->part[i]->vel.y += o->acc.y;
    o->part[i]->vel.z += o->acc.z;
}

void fx_tick_falling_random_sprites(register GameObject *o)
{
    signed char i;
    float speed;
    short ang;

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 30;
        if (g_game_work.f2f == 0) {
            o->tint.x = 0.75f;
            o->tint.y = 0.0f;
            o->tint.z = 0.0f;
        } else {
            o->tint.x = 1.0f;
            o->tint.y = 1.0f;
            o->tint.z = 1.0f;
        }
        for (i = 0; i < 3; i++) {
            o->part[i]->scale.x = o->part[i]->scale.y = o->part[i]->scale.z = 0.25f;
            ang = RND(21) - 11;
            o->part[i]->rot.y += DEG(ang);
            o->part[i]->rot.y &= 0xFFFF;
            speed = RND(8) * 2 + 2.0f;
            o->part[i]->vel.x = math_sin_angle16(o->part[i]->rot.y) * speed;
            o->part[i]->vel.z = math_cos_angle16(o->part[i]->rot.y) * speed;
            o->part[i]->vel.y = RND(4) * 2 + 4.0f;
        }
        o->acc.x = o->acc.z = 0.0f;
        o->acc.y = -0.75f;
    case 1:
        for (i = 0; i < 3; i++) {
            fx_move_part_falling_random_sprites(o, i);
            o->part[i]->scale.x += 0.0625f;
            o->part[i]->scale.y += 0.0625f;
            o->part[i]->scale.z += 0.0625f;
        }
        if (--o->timer == 25) {
            o->state++;
            o->flags |= 0x400;
            o->alpha = 1.0f;
        }
        break;
    case 2:
        for (i = 0; i < 3; i++) {
            fx_move_part_falling_random_sprites(o, i);
            o->part[i]->scale.x += 0.0625f;
            o->part[i]->scale.y += 0.0625f;
            o->part[i]->scale.z += 0.0625f;
        }
        o->alpha += -0.04f;
        if (--o->timer == 0) {
            o->state++;
            o->alpha = 0.0f;
        }
        break;
    default:
        obj_destroy(o);
        break;
    }
}
