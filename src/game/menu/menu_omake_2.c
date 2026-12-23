/* @unit 0c01d254-0c01d304 */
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
void ui_draw_object_sprite(GameObject *o)
{
    struct L l;
    struct H *hp;
    struct E *e;
    hp = (struct H *)((char *)o + 776);
    e = hp->ep;
    l.a = o->pos.x + e->s4;
    l.b = o->pos.y + e->s6;
    l.c = o->pos.z;
    l.d = o->scale.x;
    l.e = o->scale.y;
    l.p = o->rot.z;
    l.q = hp->h;
    l.r = e->s2;
    if ((unsigned short)o->rot.y < 16384)
        ui_sprite_queue_add(&l, (int)&g_res_omake_model, e->b0, e->b1, 0, 0);
    else
        ui_sprite_queue_add(&l, (int)&g_res_omake_model, e->b0, e->b1, 1, 0);
}
