/* @unit 0c048074-0c0485f8 -extra=a=400 */

#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    signed char idx;
    signed char count;
    signed char state;
    signed char pad3;
    signed char frame[8];
    signed char frame_timer[8];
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

void fx_spawn_hud_popup_marker(signed char slot)
{
    GameObject *obj;
    int i;

    if ((obj = obj_create(OBJ_CLASS_DELAYED, 1, 9, 2)) != 0) {
        obj->active = 1;
        obj->slot = slot;
        obj->visible = 0;
        obj->flags = DRAW_HIDDEN;
        obj->prio = LIGHT_SCENE;
        obj->rot.x = obj->rot.z = 0;
        obj->update = fx_tick_hud_popup_marker;
        for (i = 0; i < 9; i++) {
            obj->part[i]->active = 0;
            obj->part[i]->flags = DRAW_HIDDEN;
        }
    }
}

/* Runs the sparkle marker at the bottom of the HUD for 60 frames. Every second frame one of eight
   sprites starts on an ellipse around the marker and flies to its middle. It ends when the last
   sprite has arrived. */
void fx_tick_hud_popup_marker(register GameObject *obj)
{
    Anim *anim;
    ObjPart *part;
    int ang;
    float ofs_x, ofs_y;

    anim = &(*(Anim *)&obj->rec);
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->pos.x = k_hud_popup_marker_pos[obj->slot];
        obj->pos.y = 440.0f;
        if (g_tv_mode != 0) {
            obj->pos.y -= 16.0f;
            obj->pos.x += (-(float)obj->slot * 32.0f) + 16.0f;
        }
        obj->pos.z = 7.0f;
        obj->timer = 60;
        obj->count_a = 2;
        anim->idx = 0;
        anim->count = 0;
        part = obj->part[8];
        part->timer = 50;
        part->active = 0;
        anim->state = 0;
        anim->count++;
        break;
    case 1:
        if (--obj->count_a == 0) {
            obj->count_a = 2;
            ang = (unsigned int)(math_rand_float() * RAND_SPAN) % 32;
            part = obj->part[anim->idx];
            if (((signed char)part->active) == 0) {
                part->active = 1;
                part->rot.z = ang * 2048;
                part->timer = 12;
                ofs_x = math_cos_angle16(part->rot.z) * 160.0f;
                part->vel.x = -(ofs_x / (float)((signed char)part->timer));
                part->pos.x = obj->pos.x + ofs_x;
                ofs_y = math_sin_angle16(part->rot.z) * 480.0f / 8.0f;
                part->vel.y = -(ofs_y / (float)((signed char)part->timer));
                part->pos.y = obj->pos.y + ofs_y;
                part->pos.z = obj->pos.z;
                anim->frame[anim->idx] = 0;
                anim->frame_timer[anim->idx] = 2;
                anim->count++;
                anim->idx = (anim->idx + 1) & 7;
            }
        }
        fx_draw_sprites_hud_popup_marker(obj, anim);
        fx_tick_popup_marker(obj, anim);
        if (--obj->timer == 0) {
            obj->state++;
        }
        break;
    case 2:
        fx_draw_sprites_hud_popup_marker(obj, anim);
        fx_tick_popup_marker(obj, anim);
        if (anim->count == 0) {
            obj_destroy(obj);
        }
        break;
    }
}

/* Moves and draws the eight sprites of this effect */
void fx_draw_sprites_hud_popup_marker(register GameObject *obj, Anim *anim)
{
    int i;
    SpriteRec sprite;
    ObjPart *part;

    for (i = 0; i < 8; i++) {
        if (((signed char)obj->part[i]->active)) {
            part = obj->part[i];
            part->pos.x += part->vel.x;
            part->pos.y += part->vel.y;
            part->rot.z = part->rot.z + (1 - obj->slot * 2) * 2048;
            if (--anim->frame_timer[i] == 0) {
                anim->frame_timer[i] = 2;
                anim->frame[i] ^= 1;
            }
            sprite.frame_base = g_res_cockpit.count;
            sprite.ten = 10;
            sprite.pos.x = part->pos.x;
            sprite.pos.y = part->pos.y;
            sprite.pos.z = part->pos.z;
            sprite.rot_z = part->rot.z;
            sprite.alpha = (6.0f - (float)(((signed char)part->timer) / 2)) / 6.0f;
            sprite.size = sprite.spin = (float)((signed char)part->timer) / 12.0f;
            ui_sprite_queue_add(&sprite, &g_res_cockpit, 4, anim->frame[i] + 2, obj->slot, 0);
            if (--(*(signed char *)&part->timer) == 0) {
                part->active = 0;
                anim->count--;
            }
        }
    }
}

void fx_tick_popup_marker(GameObject *obj, Anim *anim)
{
    ObjPart *marker;
    SpriteRec sprite;

    marker = obj->part[8];
    switch (anim->state) {
    case 0:
        if (--(*(signed char *)&marker->timer) == 0) {
            anim->state++;
            marker->timer = 10;
            marker->active = 1;
            marker->pos.x = obj->pos.x;
            marker->pos.y = obj->pos.y + 8.0f;
            marker->pos.z = 7.0999999f;
            marker->scale.x = 0.1666666567325592f;
            marker->vel.x = 1.0f;
            marker->rvel.x = 8;
            marker->scale.y = 0.5f;
        }
        break;
    case 1:
        if (--(*(signed char *)&marker->timer) == 0) {
            anim->state++;
        }
        break;
    case 2:
        marker->scale.y += 0.0833333283662796f;
        if ((marker->scale.x += 0.1666666567325592f) >= 1.0f) {
            marker->scale.x = 1.0f;
            marker->scale.y = 1.0f;
            anim->state++;
            marker->timer = 10;
        }
        break;
    case 3:
        marker->vel.x = (float)((signed char)marker->timer) / 10.0f;
        if (--(*(signed char *)&marker->timer) == 0) {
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
        ui_sprite_queue_add(&sprite, &g_res_cockpit, 4, 4, obj->slot, 0);
    }
}
