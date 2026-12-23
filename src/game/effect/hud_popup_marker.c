/* @unit 0c048074-0c0485f8 -extra=a=400 */

#include "game/globals.h"

typedef struct {
    signed char idx;
    signed char count;
    signed char state;
    signed char pad3;
    signed char f4[8];
    signed char f0c[8];
} Anim;

typedef struct {
    int frame_base;
    Vec3 pos;
    float size;
    float spin;
    char p18[0x28 - 0x18];
    int rot_z;
    float alpha;
    int p30;
    int ten;
} SpriteRec;


extern GameObject *obj_create(int a, int b, int c, int d);
extern void obj_destroy(GameObject *o);
extern float math_rand_float(void);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);
extern void ui_sprite_queue_add(SpriteRec *s, ResModel *res, short a, int b, char c, char d);

void fx_tick_hud_popup_marker(register GameObject *o);
void fx_draw_sprites_hud_popup_marker(GameObject *o, Anim *a);
void fx_tick_popup_marker(GameObject *o, Anim *a);

void fx_spawn_hud_popup_marker(signed char id)
{
    GameObject *o;
    int i;

    if ((o = obj_create(6, 1, 9, 2)) != 0) {
        o->active = 1;
        o->slot = id;
        o->visible = 0;
        o->flags = 0x80;
        o->prio = 1;
        o->rot.x = o->rot.z = 0;
        o->update = fx_tick_hud_popup_marker;
        for (i = 0; i < 9; i++) {
            o->part[i]->active = 0;
            o->part[i]->flags = 0x80;
        }
    }
}

void fx_tick_hud_popup_marker(register GameObject *o)
{
    Anim *anim;
    ObjPart *p;
    int ang;
    float c, s;

    anim = &(*(Anim *)&o->rec);
    switch (o->state) {
    case 0:
        o->state++;
        o->pos.x = k_hud_popup_marker_pos[o->slot];
        o->pos.y = 440.0f;
        if (g_tv_mode != 0) {
            o->pos.y -= 16.0f;
            o->pos.x += (-(float)o->slot * 32.0f) + 16.0f;
        }
        o->pos.z = 7.0f;
        o->timer = 60;
        o->count_a = 2;
        anim->idx = 0;
        anim->count = 0;
        p = o->part[8];
        p->f01 = 50;
        p->active = 0;
        anim->state = 0;
        anim->count++;
        break;
    case 1:
        if (--o->count_a == 0) {
            o->count_a = 2;
            ang = (unsigned int)(math_rand_float() * 255.0f) % 32;
            p = o->part[anim->idx];
            if (((signed char)p->active) == 0) {
                p->active = 1;
                p->rot.z = ang * 2048;
                p->f01 = 12;
                c = math_cos_angle16(p->rot.z) * 160.0f;
                p->vel.x = -(c / (float)((signed char)p->f01));
                p->pos.x = o->pos.x + c;
                s = math_sin_angle16(p->rot.z) * 480.0f / 8.0f;
                p->vel.y = -(s / (float)((signed char)p->f01));
                p->pos.y = o->pos.y + s;
                p->pos.z = o->pos.z;
                anim->f4[anim->idx] = 0;
                anim->f0c[anim->idx] = 2;
                anim->count++;
                anim->idx = (anim->idx + 1) & 7;
            }
        }
        fx_draw_sprites_hud_popup_marker(o, anim);
        fx_tick_popup_marker(o, anim);
        if (--o->timer == 0) {
            o->state++;
        }
        break;
    case 2:
        fx_draw_sprites_hud_popup_marker(o, anim);
        fx_tick_popup_marker(o, anim);
        if (anim->count == 0) {
            obj_destroy(o);
        }
        break;
    }
}

void fx_draw_sprites_hud_popup_marker(register GameObject *o, Anim *anim)
{
    int i;
    SpriteRec sp;
    ObjPart *p;

    for (i = 0; i < 8; i++) {
        if (((signed char)o->part[i]->active)) {
            p = o->part[i];
            p->pos.x += p->vel.x;
            p->pos.y += p->vel.y;
            p->rot.z = p->rot.z + (1 - o->slot * 2) * 2048;
            if (--anim->f0c[i] == 0) {
                anim->f0c[i] = 2;
                anim->f4[i] ^= 1;
            }
            sp.frame_base = g_res_cockpit.count;
            sp.ten = 10;
            sp.pos.x = p->pos.x;
            sp.pos.y = p->pos.y;
            sp.pos.z = p->pos.z;
            sp.rot_z = p->rot.z;
            sp.alpha = (6.0f - (float)(((signed char)p->f01) / 2)) / 6.0f;
            sp.size = sp.spin = (float)((signed char)p->f01) / 12.0f;
            ui_sprite_queue_add(&sp, &g_res_cockpit, 4, anim->f4[i] + 2, o->slot, 0);
            if (--(*(signed char *)&p->f01) == 0) {
                p->active = 0;
                anim->count--;
            }
        }
    }
}

void fx_tick_popup_marker(GameObject *o, Anim *anim)
{
    ObjPart *marker;
    SpriteRec sprite;

    marker = o->part[8];
    switch (anim->state) {
    case 0:
        if (--(*(signed char *)&marker->f01) == 0) {
            anim->state++;
            marker->f01 = 10;
            marker->active = 1;
            marker->pos.x = o->pos.x;
            marker->pos.y = o->pos.y + 8.0f;
            marker->pos.z = 7.0999999f;
            marker->scale.x = 0.1666666567325592f;
            marker->vel.x = 1.0f;
            marker->rvel.x = 8;
            marker->scale.y = 0.5f;
        }
        break;
    case 1:
        if (--(*(signed char *)&marker->f01) == 0) {
            anim->state++;
        }
        break;
    case 2:
        marker->scale.y += 0.0833333283662796f;
        if ((marker->scale.x += 0.1666666567325592f) >= 1.0f) {
            marker->scale.x = 1.0f;
            marker->scale.y = 1.0f;
            anim->state++;
            marker->f01 = 10;
        }
        break;
    case 3:
        marker->vel.x = (float)((signed char)marker->f01) / 10.0f;
        if (--(*(signed char *)&marker->f01) == 0) {
            anim->count--;
            anim->state++;
            marker->active = 0;
        }
        break;
    case 4:
        break;
    }
    if (((signed char)marker->active)) {
        sprite.frame_base = g_res_cockpit.count + 1;
        sprite.rot_z = 0;
        sprite.ten = 10;
        sprite.size = marker->scale.x;
        sprite.spin = marker->scale.y;
        sprite.pos = marker->pos;
        sprite.alpha = marker->vel.x;
        ui_sprite_queue_add(&sprite, &g_res_cockpit, 4, 4, o->slot, 0);
    }
}
