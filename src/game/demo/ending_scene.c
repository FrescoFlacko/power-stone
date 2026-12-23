/* @unit 0c0158d8-0c01628c -macsave=1 -extra=a=400 */
#include "game/game.h"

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
    signed char f0c; /* 0x0C */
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

void eyecatch_finish(void)
{
    g_ending_scene_work.state = 2;
    g_ending_scene_work.phase = 0;
}

void eyecatch_reset(void)
{
    g_ending_scene_work.state = g_ending_scene_work.phase = 0;
}

int eyecatch_update(void)
{
    EndingWork *w = &g_ending_scene_work;
    int ret = 0;
    signed char prev = -1;
    signed char k;
    signed char n;
    signed char *row;
    unsigned char *p;
    SpriteDef **src, **dst, **tab;
    int i, j;

    switch (w->state) {
    case 0:
        w->state++;
        g_eyecatch_hold_timer = 300;
        g_eyecatch_depth_count = 99;
        eyecatch_init_tiles();
        if (0U) {
            prev++;
        }
        src = k_eyecatch_tile_sprites;
        tab = g_eyecatch_tile_table;
        for (dst = tab, i = 20; i != 0; i--)
            *dst++ = *src++;
        n = k_eyecatch_special_tile_counts[(unsigned int)(math_rand_float() * 255.0f) % 8];
        j = (unsigned int)(math_rand_float() * 255.0f) % 4;
        i = 0;
        row = k_eyecatch_tile_orders[j];
        for (; i < n; i++) {
            k = (unsigned int)(math_rand_float() * 255.0f) % 7;
            if (0U)
                i++;
            if (k == prev)
                k = (k + 1) & 7;
            tab[row[(unsigned int)(math_rand_float() * 255.0f) % 20]] = k_eyecatch_special_tile_sprites[k];
            prev = k;
        }
        /* fall through */
    case 1:
        eyecatch_update_tiles();
        if (g_game_paused == 0) {
            p = &w->phase;
            switch (*p) {
            case 0:
                (*p)++;
                g_eyecatch_step_timer = 26;
                /* fall through */
            case 1:
                if (--g_eyecatch_step_timer < 0)
                    w->phase++;
                break;
            case 2:
                if (g_eyecatch_hold == 0)
                    w->phase++;
                break;
            case 3:
                if (0U) {
                    prev++;
                }
                break;
            }
            if (--g_eyecatch_hold_timer == 0) {
                ret = 1;
                w->state++;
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

void eyecatch_draw_tile(EndObj *o)
{
    UiSprite s;
    SpriteDef *d = o->spr;

    s.x = o->x + d->x;
    s.y = o->y + d->y;
    s.z = o->z;
    s.scale_x = o->sx;
    s.scale_y = o->sy;
    s.rot = o->rot;
    s.alpha = o->alpha;
    s.layer = (unsigned short)d->extra;
    ui_sprite_queue_add(&s, &g_res_eyecatch, o->kind, d->frame, o->f0c, 0);
}

void obj_step_pos_vel_acc(EndObj *o)
{
    o->x += o->vx;
    o->vx += o->ax;
    o->y += o->vy;
    o->vy += o->ay;
    o->z += o->vz;
    o->vz += o->az;
}

void eyecatch_tick_flying_tile(EndObj *o)
{
    float tx, ty, r;
    int ang, d;
    Vec2 *v;
    SpriteDef **q;

    if (!g_game_paused) {
        switch (o->st[0]) {
        default:
            break;
        case 0:
            o->st[0]++;
            o->visible = 0;
            o->f0c = 0;
            v = &k_eyecatch_tile_pos[o->idx];
            o->x = v->x;
            o->y = v->y;
            o->sx = o->sy = 2.5f;
            o->vz = 0.0f;
            o->az = 0.0f;
            q = &g_eyecatch_tile_table[o->idx];
            o->spr = *q;
            o->alpha = 1.0f;
            /* fall through */
        case 1:
            switch (o->st[1]) {
            case 0:
                switch (o->st[2]) {
                case 0:
                    o->st[2]++;
                    d = (unsigned int)(math_rand_float() * 255.0f) % 4 + 1;
                    o->timer = d * d;
                    /* fall through */
                case 1:
                    if (--o->timer == 0) {
                        o->st[2]++;
                        o->st[3] = 0;
                        o->timer = (unsigned int)(math_rand_float() * 255.0f) % 6 + 5;
                        o->visible = 1;
                        o->z = 6.0f + g_eyecatch_depth_count-- * 0.01f;
                        o->rot =
                            ((int)((unsigned int)(math_rand_float() * 255.0f) % 21) - 10) * 182;
                        ang = math_atan2_angle16(240.0f - o->y, 320.0f - o->x);
                        ang += 0x7FFF;
                        ang += ((int)((unsigned int)(math_rand_float() * 255.0f) % 61) - 30) * 182;
                        tx = o->x;
                        ty = o->y;
                        d = (unsigned int)(math_rand_float() * 255.0f) % 8;
                        o->x += math_cos_angle16(ang) * (r = d * d + 320.0f);
                        o->y += math_sin_angle16(ang) * r;
                        o->vx = (tx - o->x) / o->timer;
                        o->vy = (ty - o->y) / o->timer;
                        o->ax = 0.0f;
                        o->ay = 0.0f;
                    }
                    break;
                case 2:
                    obj_step_pos_vel_acc(o);
                    if (--o->timer == 0) {
                        o->st[1]++;
                        o->st[2] = o->st[3] = 0;
                    }
                    break;
                }
                if (g_eyecatch_phase[0] == 2) {
                    o->st[1] = 1;
                    o->st[2] = o->st[3] = 0;
                    v = &k_eyecatch_tile_pos[o->idx];
                    o->x = v->x;
                    o->y = v->y;
                }
                break;
            case 1:
                switch (o->st[2]) {
                case 0:
                    if (g_eyecatch_phase[0] == 3) {
                        o->st[2]++;
                        o->timer = (unsigned int)(math_rand_float() * 255.0f) % 30 + 1;
                    }
                    break;
                case 1:
                    if (--o->timer == 0) {
                        o->st[1]++;
                        o->st[2] = o->st[3] = 0;
                    }
                    break;
                }
                break;
            case 2:
                switch (o->st[2]) {
                case 0:
                    o->st[2]++;
                    o->vx = 0.0f;
                    o->ax = 0.0f;
                    o->vy = 0.0f;
                    o->ay = 0.75f;
                    o->vz = 0.0f;
                    o->az = 0.0f;
                    /* fall through */
                case 1:
                    obj_step_pos_vel_acc(o);
                    if (o->y > 690.0f) {
                        o->st[1]++;
                        o->st[2] = o->st[3] = 0;
                    }
                    break;
                }
                break;
            case 3:
                o->st[0]++;
                o->st[1] = o->st[2] = o->st[3] = 0;
                o->visible = 0;
                break;
            }
            break;
        }
    }
    if (o->visible)
        eyecatch_draw_tile(o);
}

void eyecatch_tick_title_tile(EndObj *o)
{
    Vec2 *v;
    SpriteDef **q;

    if (!g_game_paused) {
        switch (o->st[0]) {
        default:
            break;
        case 0:
            o->st[0]++;
            o->visible = 1;
            o->f0c = 0;
            v = &k_eyecatch_title_pos[o->idx];
            o->x = v->x;
            o->y = v->y;
            o->sx = o->sy = 1.5f;
            o->z = 6.001f;
            q = &k_eyecatch_title_sprites[o->idx];
            o->spr = *q;
            o->alpha = 0.0f;
            /* fall through */
        case 1:
            switch (o->st[1]) {
            case 0:
                o->alpha += 0.038461536f;
                if (g_ending_scene_work.phase == 2) {
                    o->st[1]++;
                    o->st[2] = o->st[3] = 0;
                    o->alpha = 1.0f;
                }
                break;
            case 1:
                switch (o->st[2]) {
                case 0:
                    if (g_ending_scene_work.phase == 3) {
                        o->st[2]++;
                        o->timer = (unsigned int)(math_rand_float() * 255.0f) % 30 + 1;
                    }
                    break;
                case 1:
                    if (--o->timer == 0) {
                        o->st[1]++;
                        o->st[2] = o->st[3] = 0;
                    }
                    break;
                }
                break;
            case 2:
                switch (o->st[2]) {
                case 0:
                    o->st[2]++;
                    o->vx = 0.0f;
                    o->ax = 0.0f;
                    o->vy = 0.0f;
                    o->ay = 0.75f;
                    o->vz = 0.0f;
                    o->az = 0.0f;
                    /* fall through */
                case 1:
                    obj_step_pos_vel_acc(o);
                    if (o->y > 586.0f) {
                        o->st[1]++;
                        o->st[2] = o->st[3] = 0;
                    }
                    break;
                }
                break;
            case 3:
                o->st[0]++;
                o->st[1] = o->st[2] = o->st[3] = 0;
                o->visible = 0;
                break;
            }
            break;
        }
    }
    if (o->visible)
        eyecatch_draw_tile(o);
}

void eyecatch_init_tiles(void)
{
    int i;
    EndObj *o;

    for (i = 0; i < 21; i++) {
        o = &g_eyecatch_tiles[i];
        o->st[0] = o->st[1] = o->st[2] = o->st[3] = 0;
        o->visible = 0;
        if (i < 20) {
            o->kind = 0;
            o->idx = i;
        } else {
            o->kind = 1;
            o->idx = i - 20;
        }
    }
}

void eyecatch_update_tiles(void)
{
    int i;
    EndObj *o;

    for (i = 0; i < 21; i++) {
        o = &g_eyecatch_tiles[i];
        switch (o->kind) {
        case 0:
            eyecatch_tick_flying_tile(o);
            break;
        case 1:
            eyecatch_tick_title_tile(o);
            break;
        }
    }
}
