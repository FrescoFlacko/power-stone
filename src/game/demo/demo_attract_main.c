/* @unit 0c02a1f4-0c02afc4 -extra=a=400 */
#define OWN_g_res_syukyaku
#include "game/globals.h"

typedef struct {
    unsigned char active; /* 0x00 */
    unsigned char f1;
    short flags; /* 0x02 */
    Vec3 pos; /* 0x04 */
    Rot3 rot; /* 0x10 */
    Vec3 scale; /* 0x1C */
    Vec3 f28; /* 0x28 */
    Rot3 f34; /* 0x34 */
    float a, r, g, b; /* 0x40 */
    float mtx[16]; /* 0x50 */
    int f90; /* 0x90 */
    char p94[4];
    float size;
    void *f9c; /* 0x9C */
} ObjPartView;

typedef struct {
    int f0; /* 0x00 */
    unsigned char st[8]; /* 0x04 */
    char p0c[2]; /* 0x0C */
    short w[6]; /* 0x0E */
    char p1a[0x28 - 0x1A];
    unsigned char region; /* 0x28 */
} GameWorkView;

typedef struct {
    int r, g, b;
} Rgb;

typedef struct {
    int time;
    int flag;
    int cmd;
    int a;
    int b;
    float c;
} DemoCue;

typedef struct {
    int time;
    char pad[44];
} DemoCue2;

extern GameObject *obj_create(int cls, int count, int kind, int arg);
extern void obj_destroy(GameObject *o);
extern void obj_part_set_model(ObjPart *, void *, int);
extern int g_res_syukyaku;
extern float math_rand_float(void);
extern float math_sin_angle16(int a);
extern void demo_tick_jitter_sparkle(GameObject *o);
extern Rgb g_screen_fade_rgb;
extern DemoCue k_demo_cues[120];
extern DemoCue2 g_demo_cam_cues[48];
extern void snd_play_attract_demo_se(char);
extern void bgm_play_open(void);
extern void bgm_play_demo_m(void);
extern void bgm_play_demo_w(void);
extern void bgm_play_demo_e(void);
extern void demo_spawn_text(DemoCue2 *p);
extern void demo_spawn_keyframe_mover(int a, int b, float c);
extern void fx_spawn_banner_char_name(int a);
extern void demo_spawn_effect_actors(int a, int b);
extern void demo_spawn_speed_lines(int a, int b);
extern void demo_spawn_falling_debris(void);
extern void ui_fade_start(int a, int b, int c, int d);

void demo_spawn_jitter_sparkle(int kind, int num)
{
    GameObject *o;
    ObjPartView *part;
    int i, j;
    int id;
    float rate;
    short time;

    if (g_render_frame_skip_on)
        rate = 0.833333313f;
    else
        rate = 1.0f;
    if (0U) {
        o->active = 1;
        o->count_a = 0;
        o->count_a = 0;
        o->count_a = 0;
        o->count_a = 0;
        o->count_a = 0;
        o->pos.x = 0.0f;
        o->pos.y = rate;
        obj_part_set_model((ObjPart *)part, &g_res_syukyaku, 0);
        o->flags = 15;
    }
    time = (int)(rate * 60.0f);
    switch (kind) {
    case 0:
        if ((o = obj_create(5, 1, 2, 0)) == 0)
            return;
        o->update = demo_tick_jitter_sparkle;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->kind = kind;
        o->timer = (int)(rate * 180.0f);
        o->count_a = 0;
        o->pos.x = o->pos.y = o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        for (i = 0; i < o->nparts; i++) {
            part = ((ObjPartView **)o->part)[i];
            part->active = 1;
            part->f1 = 0;
            part->flags = 15;
            obj_part_set_model((ObjPart *)part, &g_res_syukyaku, k_demo_sparkle_models[i]);
            part->pos.z = k_demo_spawn_jitter_sparkle_pos[i];
        }
        break;
    case 1:
        if ((o = obj_create(5, 1, 1, 0)) == 0)
            return;
        o->update = demo_tick_jitter_sparkle;
        o->active = 1;
        o->slot = 6;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->kind = kind;
        o->timer = time;
        o->count_a = 0;
        o->pos.x = o->pos.y = 0.0f;
        o->pos.z = 16.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        id = 83 - num;
        for (i = 0; i < o->nparts; i++) {
            part = ((ObjPartView **)o->part)[i];
            part->active = 1;
            part->f1 = 0;
            part->flags = 15;
            obj_part_set_model((ObjPart *)part, &g_res_syukyaku, id);
        }
        break;
    case 2:
        j = 0;
        for (; j < 24; j++) {
            if ((o = obj_create(5, 1, 1, 0)) != 0) {
                o->update = demo_tick_jitter_sparkle;
                o->active = 1;
                o->slot = 6;
                o->visible = 1;
                o->flags = 15;
                o->prio = 0;
                o->kind = kind;
                o->timer = time;
                o->count_a = (int)((short)(int)(j * 2.5f) * rate);
                o->pos.x = o->pos.y = 0.0f;
                o->pos.z = 4.0f;
                o->rot.x = o->rot.y = o->rot.z = 0;
                for (i = 0; i < o->nparts; i++) {
                    part = ((ObjPartView **)o->part)[i];
                    part->active = 1;
                    part->f1 = 0;
                    part->flags = 15;
                    obj_part_set_model((ObjPart *)part, &g_res_syukyaku, 79);
                    if (0U)
                        part->f90 = part->f90;
                    if (o->count_a) {
                        part->f34.z = (int)(-15.0f / o->count_a * j * 65536.0f / 360.0f);
                        part->f34.y = (int)(-(j * 983040.0f) / 360.0f);
                    } else {
                        part->f34.y = part->f34.z = 0;
                    }
                }
            }
        }
        break;
    }
}

void demo_tick_flash_lines(GameObject *o)
{
    ObjPartView *part;
    int i;

    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 2;
        for (i = 0; i < o->nparts; i++) {
            part = ((ObjPartView **)o->part)[i];
            part->pos.x = (unsigned int)(math_rand_float() * 255.0f) % 128 * 5.0f - 320.0f;
            part->pos.y = 0.0f;
            part->pos.z = 16.0f;
        }
    default:
        if (--o->timer <= 0)
            obj_destroy(o);
        break;
    }
}

void demo_spawn_flash_lines(void)
{
    GameObject *o;
    ObjPartView *part;
    int i;

    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->update = demo_tick_flash_lines;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = 0.0f;
        o->pos.z = 16.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        for (i = 0; i < o->nparts; i++) {
            part = ((ObjPartView **)o->part)[i];
            part->active = 1;
            part->f1 = 0;
            part->flags = 15;
            obj_part_set_model((ObjPart *)part, &g_res_syukyaku, 86);
        }
    }
}

void demo_tick_timed_sprite(GameObject *o)
{
    if (--o->timer <= 0) {
        obj_destroy(o);
    }
}

void demo_spawn_flash_sprite(void)
{
    GameObject *o;
    int i;

    if ((o = obj_create(5, 1, 1, 0))) {
        o->update = demo_tick_timed_sprite;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 15;
        o->prio = 0;
        o->pos.x = o->pos.y = 0.0f;
        o->pos.z = 4.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        for (i = 0; i < o->nparts; i++) {
            ObjPartView *p = ((ObjPartView **)o->part)[i];

            p->active = 1;
            p->f1 = 0;
            p->flags = 15;
            obj_part_set_model((ObjPart *)p, &g_res_syukyaku, 87);
        }
        o->timer = 2;
    }
}

void demo_tick_falling_petal(GameObject *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->acc.x = (unsigned int)(math_rand_float() * 255.0f) % 128 * 4.0f - 256.0f;
        o->acc.y = (unsigned int)(math_rand_float() * 255.0f) % 128 / 128.0f * 90.0f + 30.0f;
        o->acc.z = 0.0f;
        o->timer = ((unsigned int)(math_rand_float() * 255.0f) % 64) << 10;
        o->scale.x = (unsigned int)(math_rand_float() * 255.0f) % 64 / 64.0f + 0.75f;
        o->scale.y = (unsigned int)(math_rand_float() * 255.0f) % 64 / 64.0f + 0.75f;
        o->rot.z = ((unsigned int)(math_rand_float() * 255.0f) % 8) << 13;
    default:
        o->count_c++;
        if (o->count_c & 4) {
            o->scale.x += 0.04f;
            o->scale.y += 0.04f;
        } else {
            o->scale.x -= 0.04f;
            o->scale.y -= 0.04f;
        }
        o->timer += 910;
        o->pos.x = o->acc.x + math_sin_angle16(o->timer) * o->acc.y;
        o->acc.z -= 0.5f;
        o->pos.y += o->acc.z;
        if (o->pos.y < -300.0f) {
            obj_destroy(o);
        }
        break;
    }
}

void demo_spawn_falling_petal(float y)
{
    GameObject *o;
    int i;

    if (y >= 240.0f)
        return;
    if ((o = obj_create(5, 1, 1, 0)) != 0) {
        o->update = demo_tick_falling_petal;
        o->active = 1;
        o->slot = 2;
        o->visible = 1;
        o->flags = 31;
        o->prio = 0;
        o->pos.y = y;
        o->pos.z = 0.0f;
        o->rot.x = o->rot.y = o->rot.z = 0;
        for (i = 0; i < o->nparts; i++) {
            ObjPartView *p = ((ObjPartView **)o->part)[i];

            p->active = 1;
            p->f1 = 0;
            p->flags = 15;
            obj_part_set_model((ObjPart *)p, &g_res_syukyaku, 56);
        }
    }
}

void demo_set_background_grey(int idx)
{
    g_screen_fade_rgb.r = g_screen_fade_rgb.g = g_screen_fade_rgb.b = k_demo_debug_colors[idx & 7];
}

void demo_attract_main(void)
{
    float rate;
    int cue_time;
    int mode;
    int dummy;
    DemoCue(*cue)[120] = &k_demo_cues;
    GameWorkView *gw = (GameWorkView *)&g_game_work;
    unsigned char *st3;

    if (g_render_frame_skip_on) {
        (&g_render_frame_skip_on)[1] = 0;
        rate = 0.833333313f;
    } else {
        rate = 1.0f;
    }
    st3 = &gw->st[3];
    switch (*st3) {
    case 0:
        (*st3)++;
        gw->st[4] = gw->st[5] = gw->st[6] = 0;
        gw->w[2] = gw->w[3] = gw->w[4] = gw->w[5] = 0;
        demo_set_background_grey(0);
    case 1:
        if (!((unsigned int)(math_rand_float() * 255.0f) % 5)) {
            demo_spawn_flash_lines();
        }
        switch (gw->st[4]) {
        case 0:
            gw->w[2] = 1;
            gw->w[3] = 5;
            demo_spawn_jitter_sparkle(0, 0);
            gw->st[4]++;
            snd_play_attract_demo_se(4);
        case 1:
            gw->w[2]--;
            if (gw->w[2] == 3 && gw->w[3] == 1) {
                bgm_play_open();
            }
            if (gw->w[2] == 0) {
                gw->w[2] = (int)(rate * 60.0f);
                gw->w[3]--;
                if (gw->w[3] > 1) {
                    demo_spawn_jitter_sparkle(1, gw->w[3] - 1);
                    demo_spawn_jitter_sparkle(2, 0);
                    snd_play_attract_demo_se(6);
                } else if (gw->w[3] == 1) {
                    snd_play_attract_demo_se(5);
                    snd_play_attract_demo_se(7);
                } else if (gw->w[3] == 0) {
                    gw->st[3]++;
                    gw->st[4] = 0;
                    gw->w[2] = 0;
                    gw->w[3] = 0;
                    gw->w[4] = 0;
                    gw->w[5] = 0;
                    if (!gw->region) {
                        switch (g_demo_attract_step) {
                        case 0:
                            bgm_play_demo_m();
                            break;
                        case 1:
                            bgm_play_demo_w();
                            break;
                        case 2:
                            bgm_play_demo_e();
                            break;
                        }
                        if (0U) {
                            gw->w[0] = 0;
                            gw->w[1] = (int)cue;
                        }
                        g_demo_attract_step++;
                        g_demo_attract_step = g_demo_attract_step % 3;
                    } else {
                        bgm_play_demo_e();
                    }
                }
            }
            break;
        }
        break;
    case 2: {
        short *w4;
        demo_spawn_flash_lines();
        demo_spawn_flash_lines();
        demo_spawn_flash_lines();
        demo_spawn_flash_sprite();
        gw->w[2]--;
        if (0U) {
            g_demo_cam_cues[dummy].time = dummy;
            g_demo_cam_cues[gw->w[0]].time = dummy;
        }
        goto c2_test;
    c2_loop:
        w4 = &gw->w[4];
        if (*w4 == 1) {
            gw->st[3]++;
            gw->st[4] = 0;
            gw->w[2] = 0;
            gw->w[3] = 0;
            break;
        }
        if (g_demo_cam_cues[gw->w[3]].time == -1) {
            *w4 = 1;
            gw->w[2] = 0;
        } else {
            demo_spawn_text(&g_demo_cam_cues[gw->w[3]]);
            gw->w[2] = (int)((g_demo_cam_cues[gw->w[3]].time + gw->w[5]) * rate);
            gw->w[5] = (int)(g_demo_cam_cues[gw->w[3]].time - gw->w[2] / rate);
            gw->w[3]++;
        }
    c2_test:
        if (gw->w[2] <= 0)
            goto c2_loop;
        if (0U) {
            gw->w[1] = (int)cue;
        }
    } break;
    case 3:
        cue_time = (int)((*cue)[gw->w[3]].time * rate);
        {
            short t30 = rate * 30.0f;
            if (0U) {
                gw->w[2] = t30;
                gw->w[2] = t30;
                gw->w[2] = t30;
                gw->w[2] = t30;
                gw->w[2] = t30;
                gw->w[2] = t30;
                gw->w[0] = (int)cue;
                gw->w[1] = (int)cue;
                gw->w[2] = (int)cue;
                gw->w[3] = (int)cue;
                gw->w[4] = (int)cue;
                gw->w[5] = (int)cue;
            }
            goto c3_test;
        c3_loop:
            mode = gw->region;
            if ((*cue)[gw->w[3]].flag == 1 && mode) {
            } else {
                switch ((*cue)[gw->w[3]].cmd) {
                case -1:
                    gw->w[2] = t30;
                    gw->st[3]++;
                    gw->st[4] = 0;
                    return;
                case 0:
                    if ((*cue)[gw->w[3]].flag == 2) {
                        if (mode == 1) {
                            DemoCue *p = &(*cue)[gw->w[3]];
                            demo_spawn_keyframe_mover(p->a, p->b, p->c);
                        }
                    } else {
                        DemoCue *p = &(*cue)[gw->w[3]];
                        demo_spawn_keyframe_mover(p->a, p->b, p->c);
                    }
                    break;
                case 1:
                    demo_set_background_grey((*cue)[gw->w[3]].a);
                    break;
                case 2: {
                    signed char *tbl = k_demo_char_order;
                    void (*fn)(int) = fx_spawn_banner_char_name;
                    if (0U) {
                        fn(dummy);
                        fn(dummy);
                        fn(dummy);
                        fn(dummy);
                        fn(dummy);
                        tbl[0] = tbl[1] = tbl[2] = tbl[3] = dummy;
                    }
                    fn(tbl[(*cue)[gw->w[3]].a]);
                } break;
                case 3: {
                    DemoCue *p = &(*cue)[gw->w[3]];
                    demo_spawn_effect_actors(p->a, p->b);
                } break;
                case 4: {
                    DemoCue *p = &(*cue)[gw->w[3]];
                    demo_spawn_speed_lines(p->a, p->b);
                } break;
                case 5:
                    demo_spawn_falling_debris();
                    break;
                }
            }
            gw->w[3]++;
            cue_time = (int)((*cue)[gw->w[3]].time * rate);
        c3_test:
            if (cue_time <= gw->w[2])
                goto c3_loop;
        }
        gw->w[2]++;
        break;
    default:
        if (--gw->w[2] == 0) {
            gw->st[1]++;
            gw->st[2] = 0;
            gw->st[3] = 0;
            ui_fade_start(-1, 0, 0, 60);
        } else if (gw->w[2] == (int)(rate * 30.0f) - 1) {
            ui_fade_start(-1, 0, 1, (int)(rate * 30.0f) - 1);
        }
        break;
    }
}
