/* @unit 0c01d254-0c01d304 */
/* Draws the sprite of one omake object */
#include "game/globals.h"
#include "game/protos.h"

struct H {
    float h;
    struct E *ep;
};
struct E {
    unsigned char b0, b1;
    unsigned short s2;
    short s4;
    short s6;
};
struct L {
    int z;
    float a, b, c, d, e;
    int pad[4];
    int p;
    float q;
    int pp;
    int r;
};
void ui_sprite_queue_add(void *, int, int, int, int, int);
void ui_draw_object_sprite(GameObject *obj)
{
    struct L sprite;
    struct H *owner_ref;
    struct E *elem;
    owner_ref = (struct H *)((char *)obj + 776);
    elem = owner_ref->ep;
    sprite.a = obj->pos.x + elem->s4;
    sprite.b = obj->pos.y + elem->s6;
    sprite.c = obj->pos.z;
    sprite.d = obj->scale.x;
    sprite.e = obj->scale.y;
    sprite.p = obj->rot.z;
    sprite.q = owner_ref->h;
    sprite.r = elem->s2;
    if ((unsigned short)obj->rot.y < 16384)
        ui_sprite_queue_add(&sprite, (int)&g_res_omake_model, elem->b0, elem->b1, 0, 0);
    else
        ui_sprite_queue_add(&sprite, (int)&g_res_omake_model, elem->b0, elem->b1, 1, 0);
}
