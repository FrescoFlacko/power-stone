/* @unit 0c028030-0c028524 -extra=a=400 */
/* Animated sprites, the sprite queue's drawing, and sprites placed at a projected world point */
#define OWN_g_game_work
#include "game/globals.h"
#include "../include/ps1_ui_constants.h"

/* How a sprite is placed: on the screen, or projected from the world */
#define SPRITE_SCREEN 0
#define SPRITE_WORLD 1
#define SPRITE_WORLD_Z01 2

typedef struct {
    float x, y, z, w;
} Vec4;
typedef struct {
    int kind;
    float x, y, z;
    float width, height;
    float u0, v0, u1, v1;
    int rot;
    float alpha;
    int space;
    int layer;
} Sprite;
typedef struct {
    short id;
    short p2;
    float scale_x, scale_y;
    float u0, v0, u1, v1;
} SpriteFrame;
typedef struct {
    signed char mode;
    signed char flip;
    short p2;
    SpriteFrame *frame;
    Sprite object;
} SpriteEntry;
typedef struct AnimFrame {
    short duration;
    short p2;
    int value;
    short p8;
    unsigned short flags;
    struct AnimFrame *loop;
} AnimFrame;
typedef struct {
    short timer;
    short p2;
    int p4[2];
    int value;
    AnimFrame *frame;
} SpriteAnim;
typedef struct {
    int kind;
    short rot;
    unsigned short layer;
    float u0, v0, u1, v1;
    float width, height;
    short dx, dy;
} CellDef;
typedef struct {
    int f0;
    Vec3 pos;
    char p10[0xB0 - 0x10];
    CellDef *cell;
    char pb4[4];
    signed char mode;
    char pb9[3];
    float alpha;
} CellPart;
typedef struct {
    char p0[0x50];
    float scale_x, scale_y;
    char p58[0x2DC - 0x58];
    signed char nparts;
    char p2dd[3];
    CellPart *part[10];
} CellObj;
typedef struct {
    char p0[299];
    signed char a;
    char p1[2];
    signed char b;
    char p2[100];
} GW;
extern GW g_game_work;
extern SpriteEntry g_ui_sprite_queue[];
extern void nlPushMatrix(int);
extern void nlSelectMatrixStack(int);
extern void nlPopMatrix(int);
extern void nlCalcPoint(Vec3 *, Vec3 *);
extern void nlCalcPoint44(Vec3 *, Vec4 *);
extern void nl_sprite_draw(UiSprite *);
#ifdef PS1_DC_PORT
extern int dc_port_wide; /* dc/port/dc_port.c */
extern float dc_port_unsqueeze_x(float x, int wide);
extern float dc_port_unsqueeze_width(float width, int wide);
extern void dc_port_sprite_draw(UiSprite *);
#define nl_sprite_draw dc_port_sprite_draw
#endif

void draw_project_point_sprite(Sprite *source)
{
    Sprite object;
    Vec3 point, transformed, next;
    Vec4 projected, adjacent;
    float extent;

    nlPushMatrix(0);
    object = *source;
    point = *(Vec3 *)&object.x;
    nlSelectMatrixStack(2);
    nlCalcPoint(&point, &transformed);
    next = transformed;
    next.x += 1.0f;
    nlSelectMatrixStack(3);
    nlCalcPoint44(&transformed, &projected);
    nlCalcPoint44(&next, &adjacent);
    nlSelectMatrixStack(1);
    nlPopMatrix(1);
    point.x = ((projected.x / projected.w + 1.0f) / 2.0f) * SCREEN_W;
    point.y = -((projected.y / projected.w + 1.0f) / 2.0f * SCREEN_H) + SCREEN_H;
    point.z = -(transformed.z * 1.0f);
    extent = ((adjacent.x / adjacent.w + 1.0f) / 2.0f) * 640.0f;
    extent -= point.x;
#ifdef PS1_DC_PORT
    point.x = dc_port_unsqueeze_x(
        point.x, dc_port_wide); /* projected already: dc_port_sprite_draw narrows it */
    extent = dc_port_unsqueeze_width(extent, dc_port_wide);
#endif
    *(Vec3 *)&object.x = point;
    object.width *= extent;
    object.height *= extent;
    object.space = 2;
    nl_sprite_draw((UiSprite *)&object);
}

void draw_project_point_sprite_z01(Sprite *source)
{
    Sprite object;
    Vec3 point, transformed, next;
    Vec4 projected, adjacent;
    float extent;

    nlPushMatrix(0);
    object = *source;
    point = *(Vec3 *)&object.x;
    nlSelectMatrixStack(2);
    nlCalcPoint(&point, &transformed);
    next = transformed;
    next.x += 1.0f;
    nlSelectMatrixStack(3);
    nlCalcPoint44(&transformed, &projected);
    nlCalcPoint44(&next, &adjacent);
    nlSelectMatrixStack(1);
    nlPopMatrix(1);
    point.x = ((projected.x / projected.w + 1.0f) / 2.0f) * SCREEN_W;
    point.y = -((projected.y / projected.w + 1.0f) / 2.0f * SCREEN_H) + SCREEN_H;
    point.z = -(transformed.z * 1.0f);
    extent = ((adjacent.x / adjacent.w + 1.0f) / 2.0f) * 640.0f;
    extent -= point.x;
#ifdef PS1_DC_PORT
    point.x = dc_port_unsqueeze_x(
        point.x, dc_port_wide); /* projected already: dc_port_sprite_draw narrows it */
    extent = dc_port_unsqueeze_width(extent, dc_port_wide);
#endif
    object.x = point.x;
    object.y = point.y;
    object.z = 0.099999994f;
    object.width *= extent;
    object.height *= extent;
    object.space = 2;
    nl_sprite_draw((UiSprite *)&object);
}

/* Empties the sprite queue without drawing it */
void ui_sprite_queue_clear_count(void)
{
    g_ui_sprite_queue_count = 0;
}

/* Draws every queued sprite */
void ui_sprite_queue_flush(void)
{
    Sprite object;
    SpriteFrame *frame;

    if (g_game_work.a || g_game_work.b || g_hud_draw_off)
        g_ui_sprite_queue_count = g_ui_sprite_queue_aux;
    g_ui_sprite_queue_aux = g_ui_sprite_queue_count;
    while (g_ui_sprite_queue_count) {
        g_ui_sprite_queue_count--;
        frame = g_ui_sprite_queue[g_ui_sprite_queue_count].frame;
        object = g_ui_sprite_queue[g_ui_sprite_queue_count].object;
        object.kind = frame->id;
        object.width *= frame->scale_x;
        object.height *= frame->scale_y;
        if (g_ui_sprite_queue[g_ui_sprite_queue_count].flip == 0) {
            object.u0 = frame->u0;
            object.u1 = frame->u1;
        } else {
            object.u0 = frame->u1;
            object.u1 = frame->u0;
        }
        object.v0 = frame->v0;
        object.v1 = frame->v1;
        switch (g_ui_sprite_queue[g_ui_sprite_queue_count].mode) {
        case SPRITE_SCREEN:
            object.space = 2;
            nl_sprite_draw((UiSprite *)&object);
            break;
        case SPRITE_WORLD:
            draw_project_point_sprite(&object);
            break;
        case SPRITE_WORLD_Z01:
            draw_project_point_sprite_z01(&object);
            break;
        }
    }
}

/* Loads one frame into a sprite animation */
void ui_sprite_anim_set_frame(SpriteAnim *anim, AnimFrame *frame)
{
    anim->timer = frame->duration;
    anim->value = frame->value;
    anim->frame = frame;
}

/* Advances a sprite animation and reports when it loops */
int ui_sprite_anim_tick(SpriteAnim *anim)
{
    AnimFrame *frame;
    int wrapped = 0;

    if (--anim->timer < 0) {
        frame = anim->frame;
        if ((frame->flags & 0xff00) == 0xff00) {
            frame = frame->loop;
            wrapped = 1;
        } else {
            frame++;
        }
        ui_sprite_anim_set_frame(anim, frame);
    }
    return wrapped;
}

/* Draws the sprite cells of every part of an object */
void ui_draw_cell_object(CellObj *obj)
{
    Sprite object;
    CellPart *part;
    CellDef *cell;
    int i;

    for (i = 0; i < obj->nparts; i++) {
        part = obj->part[i];
        cell = part->cell;
        object.kind = cell->kind;
        object.x = part->pos.x + cell->dx;
        object.y = part->pos.y + cell->dy;
        object.z = part->pos.z;
        object.rot = cell->rot;
        object.layer = cell->layer;
        object.u0 = cell->u0;
        object.v0 = cell->v0;
        object.u1 = cell->u1;
        object.v1 = cell->v1;
        object.width = obj->scale_x * cell->width;
        object.height = obj->scale_y * cell->height;
        object.alpha = part->alpha;
        switch (part->mode) {
        case SPRITE_SCREEN:
            object.space = 2;
            nl_sprite_draw((UiSprite *)&object);
            break;
        case SPRITE_WORLD:
            draw_project_point_sprite(&object);
            break;
        case SPRITE_WORLD_Z01:
            draw_project_point_sprite_z01(&object);
            break;
        }
    }
}
