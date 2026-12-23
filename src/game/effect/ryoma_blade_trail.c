/* @unit 0c033cd0-0c0342a0 -macsave=1 -extra=a=400 */
#define OWN_g_players
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    Joint m[20];
} MatSet;
typedef struct {
    char p0[9];
    signed char f9;
    char p0a[0x10B - 0x0A];
    signed char f10b;
    char p10c[0x300 - 0x10C];
    MatSet mats[2]; /* 0x300 */
    char p1e80[0x3690 - 0x300 - 2 * 0xDC0];
    Joint m3690; /* 0x3690 */
    char p3740[0x71BA - 0x3690 - 0xB0];
    signed char f71ba;
    char p71bb[0x71F1 - 0x71BB];
    signed char f71f1;
    char p71f2[0x72D0 - 0x71F2];
} Player;
extern Player g_players[2];
#define RAND(n) ((unsigned int)(math_rand_float() * 255.0f) % (n))

void fx_tick_ryoma_blade_trail(GameObject *o)
{
    Vec3 w;
    Vec3 v;
    ObjPart *p;
    ObjPart **pp;
    int i, n;
    float s;
    int a;
    int b;

    a = ((Player *)((char *)g_players + (unsigned short)(o->slot * 0x72D0)))->f9;
    if (a == 0 || a == 2) {
        if (((Player *)((char *)g_players + (unsigned short)(o->slot * 0x72D0)))->f9 == 2) {
            goto ok;
        } else if ((b = ((Player *)((char *)g_players + (unsigned short)(o->slot * 0x72D0)))
                            ->f71ba) == 10 ||
                   b == 11 || b == 12 || b == 22 || b == 21) {
            goto ok;
        }
    }
    {
        o->visible = 0;
        obj_destroy(o);
        return;
    }
ok:
    switch (o->state) {
    case 0:
        o->state++;
        o->part[0]->rvel.x = 0x1555;
        o->part[0]->rvel.y = 0x71C;
        o->part[0]->rvel.z = 0x1C71;
        o->timer = 0;
    case 1:
        switch (o->sub) {
        case 0:
            o->sub++;
            o->visible = 0;
            o->scale.x = o->scale.y = o->scale.z = 0.0f;
            break;
        case 1:
            o->sub++;
            o->visible = 1;
            o->scale.x = o->scale.y = o->scale.z = 1.0f;
        case 2:
            thunk_math_mat_get_translate(
                (Joint *)&g_players[o->slot].mats[g_players[o->slot].f71f1], &o->pos);
            o->timer++;
            if (o->timer & 2)
                o->part[0]->scale.x -= 0.29999998f;
            else
                o->part[0]->scale.x += 0.29999998f;
            o->part[0]->scale.y = o->part[0]->scale.z = o->part[0]->scale.x;
            p = o->part[0];
            math_vec3i_add(&p->rot, &p->rot, &p->rvel);
            if (g_players[o->slot].f10b)
                o->count_a++;
            o->count_a--;
            if (o->count_a == 0)
                o->sub++;
            n = 9 - o->timer % 9;
            pp = &o->part[1];
            for (i = 9; i != 0; i--) {
                p = *pp++;
                if (--n < 1) {
                    n = 9;
                    p->active = 1;
                    p->rot.x = RAND(128) << 9;
                    p->rot.y = RAND(128) << 9;
                    p->rot.z = RAND(128) << 9;
                }
                p->scale.y = (float)n * 1.0f;
                p->scale.x = (float)n * 0.111111104f;
                p->scale.z = p->scale.x;
            }
            break;
        case 3:
            o->timer++;
            thunk_math_mat_get_translate(
                (Joint *)&g_players[o->slot].mats[g_players[o->slot].f71f1], &o->pos);
            v.x = v.y = 0.0f;
            v.z = 100.0f;
            nlSelectMatrixStack(1);
            nlLoadMatrix(&g_players[o->slot].m3690);
            nlCalcPoint(&v, &w);
            math_vec3_sub(&w, &w, &o->pos);
            s = (float)o->count_b / (float)o->count_c;
            o->part[0]->scale.y = o->part[0]->scale.z = o->part[0]->scale.x = s;
            s = 1.0f - s;
            math_vec3_mul_xyz(&w, s, s, s);
            math_vec3_add(&o->pos, &o->pos, &w);
            p = o->part[0];
            math_vec3i_add(&p->rot, &p->rot, &p->rvel);
            if (g_players[o->slot].f10b)
                o->count_b++;
            o->count_b--;
            if (o->count_b == 0) {
                o->sub++;
                o->count_b = 9;
            }
            n = 9 - o->timer % 9;
            pp = &o->part[1];
            for (i = 9; i != 0; i--) {
                p = *pp++;
                if (--n < 1) {
                    n = 9;
                    p->active = 1;
                    p->rot.x = RAND(128) << 9;
                    p->rot.y = RAND(128) << 9;
                    p->rot.z = RAND(128) << 9;
                }
                p->scale.y = (float)n * 1.0f;
                p->scale.x = (float)n * 0.111111104f;
                p->scale.z = p->scale.x;
            }
            break;
        case 4:
            v.x = v.y = 0.0f;
            v.z = 100.0f;
            nlSelectMatrixStack(1);
            nlLoadMatrix(&g_players[o->slot].m3690);
            nlCalcPoint(&v, &o->pos);
            pp = &o->part[1];
            for (i = 9; i != 0; i--) {
                p = *pp++;
                p->scale.y -= 1.0f;
                p->scale.x -= 0.111111104f;
                if (p->scale.y < 0.0f)
                    p->scale.y = 0.0f;
                if (p->scale.x < 0.0f)
                    p->scale.x = 0.0f;
                p->scale.z = p->scale.x;
            }
            o->count_b--;
            if (o->count_b == 0)
                o->state++;
            break;
        }
        break;
    case 2:
        obj_destroy(o);
        break;
    }
}
