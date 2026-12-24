/* @unit 0c0158d8-0c01628c -macsave=1 -extra=a=400 */
/* The eyecatch between stages (tiles fly in, wait, fall out) and helpers for the ending
 * objects */
#include "game/game.h"
#include "../include/ps1_ui_constants.h"

typedef struct {
    short frame, extra, x, y;
} SpriteDef;

typedef struct {
    unsigned char state;
    unsigned char phase;
} EndingWork;

typedef struct {
    unsigned char st[4]; /* 0x00: state, sub-state, step, step flag */
    unsigned char kind; /* 0x04 */
    unsigned char idx; /* 0x05 */
    unsigned char f6; /* 0x06 */
    unsigned char visible; /* 0x07 */
    int timer; /* 0x08 */
    signed char flip; /* 0x0C: mirrored left to right */
    char p0d[3];
    float alpha; /* 0x10 */
    float sx; /* 0x14 */
    float sy; /* 0x18 */
    float x; /* 0x1C */
    float y; /* 0x20 */
    float z; /* 0x24 */
    float vx; /* 0x28 */
    float vy; /* 0x2C */
    float vz; /* 0x30 */
    float ax; /* 0x34 */
    float ay; /* 0x38 */
    float az; /* 0x3C */
    int rot; /* 0x40 */
    SpriteDef *spr; /* 0x44 */
} EndObj;

extern int g_game_paused;
extern EndingWork g_ending_scene_work;
extern unsigned char g_eyecatch_phase[]; /* g_ending_scene_work.phase */
extern short g_eyecatch_hold_timer;
extern short g_eyecatch_step_timer;
extern short g_eyecatch_depth_count;
extern SpriteDef *g_eyecatch_tile_table[20];
extern EndObj g_eyecatch_tiles[21];
extern Vec2 k_eyecatch_tile_pos[];
extern Vec2 k_eyecatch_title_pos[];
extern SpriteDef *k_eyecatch_title_sprites[];
extern SpriteDef *k_eyecatch_tile_sprites[20];
extern SpriteDef *k_eyecatch_special_tile_sprites[8];
extern signed char k_eyecatch_tile_orders[4][20];
extern signed char k_eyecatch_special_tile_counts[8];
extern signed char g_eyecatch_hold;
extern int g_res_eyecatch;

extern void ui_sprite_queue_add(UiSprite *, void *, int, int, char, char);
extern float math_rand_float(void);
extern int math_atan2_angle16(float dy, float dx);
extern float math_cos_angle16(int ang);
extern float math_sin_angle16(int ang);

void eyecatch_init_tiles(void);
void eyecatch_update_tiles(void);

/* Sets the eyecatch screen to its finished state */
void eyecatch_finish(void)
{
    g_ending_scene_work.state = 2;
    g_ending_scene_work.phase = 0;
}

/* Resets the eyecatch screen state */
void eyecatch_reset(void)
{
    g_ending_scene_work.state = g_ending_scene_work.phase = 0;
}

/* Runs the between-stages eyecatch: random sprite tiles fly in for 300 frames */
int eyecatch_update(void)
{
    EndingWork *work = &g_ending_scene_work;
    int ret = 0;
    signed char prev = -1;
    signed char k;
    signed char count;
    signed char *row;
    unsigned char *phase;
    SpriteDef **source, **dest, **tab;
    int i, j;

    switch (work->state) {
    case 0:
        work->state++;
        g_eyecatch_hold_timer = 300;
        g_eyecatch_depth_count = 99;
        eyecatch_init_tiles();
        /* never runs: steers SHC's register and scheduling choices (README.md) */
        if (0U) {
            prev++;
        }
        source = k_eyecatch_tile_sprites;
        tab = g_eyecatch_tile_table;
        for (dest = tab, i = 20; i != 0; i--)
            *dest++ = *source++;
        count = k_eyecatch_special_tile_counts[(unsigned int)(math_rand_float() * RAND_SPAN) % 8];
        j = (unsigned int)(math_rand_float() * RAND_SPAN) % 4;
        i = 0;
        row = k_eyecatch_tile_orders[j];
        for (; i < count; i++) {
            k = (unsigned int)(math_rand_float() * RAND_SPAN) % 7;
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U)
                i++;
            if (k == prev)
                k = (k + 1) & 7;
            tab[row[(unsigned int)(math_rand_float() * RAND_SPAN) % 20]] =
                k_eyecatch_special_tile_sprites[k];
            prev = k;
        }
        /* fall through */
    case 1:
        eyecatch_update_tiles();
        if (g_game_paused == 0) {
            phase = &work->phase;
            switch (*phase) {
            case 0:
                (*phase)++;
                g_eyecatch_step_timer = 26;
                /* fall through */
            case 1:
                if (--g_eyecatch_step_timer < 0)
                    work->phase++;
                break;
            case 2:
                if (g_eyecatch_hold == 0)
                    work->phase++;
                break;
            case 3:
                /* never runs: steers SHC's register and scheduling choices (README.md) */
                if (0U) {
                    prev++;
                }
                break;
            }
            if (--g_eyecatch_hold_timer == 0) {
                ret = 1;
                work->state++;
            }
        }
        break;
    case 2:
    default:
        ret = 1;
        break;
    }
    return ret;
}

/* Queues the sprite of one eyecatch object */
void eyecatch_draw_tile(EndObj *obj)
{
    UiSprite sprite;
    SpriteDef *def = obj->spr;

    sprite.x = obj->x + def->x;
    sprite.y = obj->y + def->y;
    sprite.z = obj->z;
    sprite.scale_x = obj->sx;
    sprite.scale_y = obj->sy;
    sprite.rot = obj->rot;
    sprite.alpha = obj->alpha;
    sprite.layer = (unsigned short)def->extra;
    ui_sprite_queue_add(&sprite, &g_res_eyecatch, obj->kind, def->frame, obj->flip, 0);
}

void obj_step_pos_vel_acc(EndObj *obj)
{
    obj->x += obj->vx;
    obj->vx += obj->ax;
    obj->y += obj->vy;
    obj->vy += obj->ay;
    obj->z += obj->vz;
    obj->vz += obj->az;
}

/* Moves one eyecatch tile: random fly-in, wait, then fall out of the screen */
void eyecatch_tick_flying_tile(EndObj *obj)
{
    float target_x, target_y, radius;
    int ang, step;
    Vec2 *tile_pos;
    SpriteDef **tile_sprite;

    if (!g_game_paused) {
        switch (obj->st[0]) {
        default:
            break;
        case 0:
            obj->st[0]++;
            obj->visible = 0;
            obj->flip = 0;
            tile_pos = &k_eyecatch_tile_pos[obj->idx];
            obj->x = tile_pos->x;
            obj->y = tile_pos->y;
            obj->sx = obj->sy = 2.5f;
            obj->vz = 0.0f;
            obj->az = 0.0f;
            tile_sprite = &g_eyecatch_tile_table[obj->idx];
            obj->spr = *tile_sprite;
            obj->alpha = 1.0f;
            /* fall through */
        case 1:
            switch (obj->st[1]) {
            case 0:
                switch (obj->st[2]) {
                case 0:
                    obj->st[2]++;
                    step = (unsigned int)(math_rand_float() * RAND_SPAN) % 4 + 1;
                    obj->timer = step * step;
                    /* fall through */
                case 1:
                    if (--obj->timer == 0) {
                        obj->st[2]++;
                        obj->st[3] = 0;
                        obj->timer = (unsigned int)(math_rand_float() * RAND_SPAN) % 6 + 5;
                        obj->visible = 1;
                        obj->z = 6.0f + g_eyecatch_depth_count-- * 0.01f;
                        obj->rot =
                            ((int)((unsigned int)(math_rand_float() * RAND_SPAN) % 21) - 10) * 182;
                        ang = math_atan2_angle16(240.0f - obj->y, 320.0f - obj->x);
                        ang += 0x7FFF;
                        ang +=
                            ((int)((unsigned int)(math_rand_float() * RAND_SPAN) % 61) - 30) * 182;
                        target_x = obj->x;
                        target_y = obj->y;
                        step = (unsigned int)(math_rand_float() * RAND_SPAN) % 8;
                        obj->x += math_cos_angle16(ang) * (radius = step * step + 320.0f);
                        obj->y += math_sin_angle16(ang) * radius;
                        obj->vx = (target_x - obj->x) / obj->timer;
                        obj->vy = (target_y - obj->y) / obj->timer;
                        obj->ax = 0.0f;
                        obj->ay = 0.0f;
                    }
                    break;
                case 2:
                    obj_step_pos_vel_acc(obj);
                    if (--obj->timer == 0) {
                        obj->st[1]++;
                        obj->st[2] = obj->st[3] = 0;
                    }
                    break;
                }
                if (g_eyecatch_phase[0] == 2) {
                    obj->st[1] = 1;
                    obj->st[2] = obj->st[3] = 0;
                    tile_pos = &k_eyecatch_tile_pos[obj->idx];
                    obj->x = tile_pos->x;
                    obj->y = tile_pos->y;
                }
                break;
            case 1:
                switch (obj->st[2]) {
                case 0:
                    if (g_eyecatch_phase[0] == 3) {
                        obj->st[2]++;
                        obj->timer = (unsigned int)(math_rand_float() * RAND_SPAN) % 30 + 1;
                    }
                    break;
                case 1:
                    if (--obj->timer == 0) {
                        obj->st[1]++;
                        obj->st[2] = obj->st[3] = 0;
                    }
                    break;
                }
                break;
            case 2:
                switch (obj->st[2]) {
                case 0:
                    obj->st[2]++;
                    obj->vx = 0.0f;
                    obj->ax = 0.0f;
                    obj->vy = 0.0f;
                    obj->ay = 0.75f;
                    obj->vz = 0.0f;
                    obj->az = 0.0f;
                    /* fall through */
                case 1:
                    obj_step_pos_vel_acc(obj);
                    if (obj->y > 690.0f) {
                        obj->st[1]++;
                        obj->st[2] = obj->st[3] = 0;
                    }
                    break;
                }
                break;
            case 3:
                obj->st[0]++;
                obj->st[1] = obj->st[2] = obj->st[3] = 0;
                obj->visible = 0;
                break;
            }
            break;
        }
    }
    if (obj->visible)
        eyecatch_draw_tile(obj);
}

/* Fades the eyecatch title sprite in, then drops it out of the screen */
void eyecatch_tick_title_tile(EndObj *obj)
{
    Vec2 *tile_pos;
    SpriteDef **tile_sprite;

    if (!g_game_paused) {
        switch (obj->st[0]) {
        default:
            break;
        case 0:
            obj->st[0]++;
            obj->visible = 1;
            obj->flip = 0;
            tile_pos = &k_eyecatch_title_pos[obj->idx];
            obj->x = tile_pos->x;
            obj->y = tile_pos->y;
            obj->sx = obj->sy = 1.5f;
            obj->z = 6.001f;
            tile_sprite = &k_eyecatch_title_sprites[obj->idx];
            obj->spr = *tile_sprite;
            obj->alpha = 0.0f;
            /* fall through */
        case 1:
            switch (obj->st[1]) {
            case 0:
                obj->alpha += 0.038461536f;
                if (g_ending_scene_work.phase == 2) {
                    obj->st[1]++;
                    obj->st[2] = obj->st[3] = 0;
                    obj->alpha = 1.0f;
                }
                break;
            case 1:
                switch (obj->st[2]) {
                case 0:
                    if (g_ending_scene_work.phase == 3) {
                        obj->st[2]++;
                        obj->timer = (unsigned int)(math_rand_float() * RAND_SPAN) % 30 + 1;
                    }
                    break;
                case 1:
                    if (--obj->timer == 0) {
                        obj->st[1]++;
                        obj->st[2] = obj->st[3] = 0;
                    }
                    break;
                }
                break;
            case 2:
                switch (obj->st[2]) {
                case 0:
                    obj->st[2]++;
                    obj->vx = 0.0f;
                    obj->ax = 0.0f;
                    obj->vy = 0.0f;
                    obj->ay = 0.75f;
                    obj->vz = 0.0f;
                    obj->az = 0.0f;
                    /* fall through */
                case 1:
                    obj_step_pos_vel_acc(obj);
                    if (obj->y > 586.0f) {
                        obj->st[1]++;
                        obj->st[2] = obj->st[3] = 0;
                    }
                    break;
                }
                break;
            case 3:
                obj->st[0]++;
                obj->st[1] = obj->st[2] = obj->st[3] = 0;
                obj->visible = 0;
                break;
            }
            break;
        }
    }
    if (obj->visible)
        eyecatch_draw_tile(obj);
}

/* Resets the 21 eyecatch objects (20 tiles and one title) */
void eyecatch_init_tiles(void)
{
    int i;
    EndObj *obj;

    for (i = 0; i < 21; i++) {
        obj = &g_eyecatch_tiles[i];
        obj->st[0] = obj->st[1] = obj->st[2] = obj->st[3] = 0;
        obj->visible = 0;
        if (i < 20) {
            obj->kind = 0;
            obj->idx = i;
        } else {
            obj->kind = 1;
            obj->idx = i - 20;
        }
    }
}

/* Runs the tick of the 21 eyecatch objects */
void eyecatch_update_tiles(void)
{
    int i;
    EndObj *obj;

    for (i = 0; i < 21; i++) {
        obj = &g_eyecatch_tiles[i];
        switch (obj->kind) {
        case 0:
            eyecatch_tick_flying_tile(obj);
            break;
        case 1:
            eyecatch_tick_title_tile(obj);
            break;
        }
    }
}
