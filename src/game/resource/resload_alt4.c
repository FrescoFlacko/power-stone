/* resource loader: file load/unpack, texture and model register/release, per-scene sets, per-player model load (0c05fc50-0c061094) */

/* named globals (symbols.txt) */
extern char g_res_capcom_logo[];
extern char g_res_capcom_model[];
extern char g_res_csel_open[];
typedef struct {
    char loaded;
    char pad_1;
    short count;
    int tex_base;
    int list;
    int data_base;
    int extra_a;
    int extra_b;
} draw_dst;
typedef struct {
    int list;
    short count;
    short pad_06;
    int extra_a;
    int extra_b;
    int data_base;
} model_src;
extern void res_load_file_unpack(int);
extern void res_textures_register(draw_dst *, char *);
extern void res_model_register(void *, char *);

void res_csel_open_load(void)
{
    model_src *src;
    draw_dst *dst;
    res_load_file_unpack(166);
    src = (model_src *)0x0c31fdfc;
    dst = (draw_dst *)g_res_csel_open;
    dst->list = src->list;
    dst->count = src->count;
    dst->data_base = src->data_base;
    dst->extra_a = src->extra_a;
    dst->extra_b = src->extra_b;
    dst->tex_base = 1300;
    res_textures_register(dst, (char *)0x0c14de6c);
}

void res_capcom_logo_load(void)
{
    model_src *src;
    draw_dst *dst;
    res_load_file_unpack(173);
    src = (model_src *)0x0c31fe88;
    dst = (draw_dst *)g_res_capcom_logo;
    dst->list = src->list;
    dst->count = src->count;
    dst->data_base = src->data_base;
    dst->extra_a = src->extra_a;
    dst->extra_b = src->extra_b;
    dst->tex_base = 1710;
    res_textures_register(dst, (char *)0x0c14dffc);
    res_load_file_unpack(154);
    res_model_register((void *)g_res_capcom_model, (char *)0x0c14e008);
}
