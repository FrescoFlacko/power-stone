/* @unit 0c05fc50-0c061094 -macsave=1 -extra=a=400 */
/* game resource loader, raw/unpacked file loads, model/texture bank register+release, per-scene resource sets */
#include "game/game.h"

typedef struct {
    signed char loaded;
    char pad1;
    short bank;
    void *texlist;
    int pad8;
} ResModelView;
typedef struct {
    signed char loaded;
    char pad1;
    short count;
    int bank;
    void **models;
    void *texlist;
    int f10;
    int f14;
} ResTextures;
extern ResTextures g_spr_bank_player_fx[2];
typedef struct {
    int *offsets;
    int f4;
    int count;
    int tex_offset;
    int pad[2];
} EffectTable;
typedef struct {
    void **models;
    short count;
    short pad6;
    int f8;
    int fc;
    void *texlist;
} ResTable;
typedef struct {
    int *offsets[5];
    int pad14[8];
    int count;
    int pad38;
    int tex_offset;
    int pad40[2];
} PlModelTable;
typedef struct {
    int *models_a;
    int *models_b;
    int *models_c;
    int padc[3];
    int f18;
    int f1c;
    int count_b;
    int count_c;
    int tex_offset;
    int pad2c[2];
} StageTable;
typedef struct {
    int file;
    int table;
} ArtEntry;
typedef struct {
    char p0[27];
    signed char model;
    signed char art;
} MenuOptionWork;
extern Fighter g_players[2];
extern GameState g_game_state;
extern MenuOptionWork g_menu_option_work;
extern StagePos g_stage_obj_pos_tbl[];
extern unsigned char g_region_variant;
extern ResTextures g_res_pl_textures[2][5][2];
extern char g_pl_model_buf[2][2][0x4C000];
extern void *g_pl_model_ptrs[2][2][100];
extern PlModelTable k_pl_tex_entries[][2][2];
extern int k_pl_model_tex_banks[2][2];
extern int k_pl_model_group_counts[5];
extern int k_pl_model_data_files[][2];
extern int k_pl_model_files_region0[][2][2];
extern int k_pl_model_files_region1[][2][2];
extern int k_pl_model_files_region2[][2][2];
extern char *k_pl_model_group_names[2][2][5];
extern char g_stage_model_buf[2][0x4C000];
extern void *g_stage_model_ptrs[];
extern int k_stage_files[];
extern int k_stage_files_packed[];
extern int k_ending_files[];
extern ArtEntry k_art_model_entries[];
extern ArtEntry k_art_art_entries[];
extern ResTable k_res_tables[];
extern int res_load_pl_motion_data(char, char);
extern int hit_load_player_table(char, char);
extern ResTextures g_res_stage_a;
extern ResTextures g_res_stage_b;
extern ResTextures g_res_stage_c;
extern ResTextures g_res_item;
extern char g_res_font[];
extern char g_res_pstone_logo[];
extern ResTextures g_res_csel_open;
extern char g_res_csel_ksel[];
extern char g_res_csel_csel[];
extern char g_res_csel_ssel[];
extern char g_res_syukyaku[];
extern ResTextures g_res_demo_comn;
extern ResTextures g_res_ending;
extern ResTextures g_res_ending_b;
extern ResTextures g_res_omake;
extern ResTextures g_res_art_model;
extern ResTextures g_res_art_art;
extern ResTextures g_res_key_cfg;
extern char g_res_vms_check[];
extern char g_res_system_font[];
extern ResTextures g_res_capcom_logo;
extern char g_res_kyoutsuu[];
extern ResModel g_res_cockpit;
extern int g_res_eyecatch;
extern ResModelView g_res_test_tex;
extern int g_res_font_model;
extern char k_ending_mail_textures[];
extern int g_res_omake_model;
extern int g_res_option;
extern ResModelView g_res_capcom_model;
extern ResModelView k_res_view_2d_kyoutsuu;
extern ResTable k_res_table_kyoutsuu;
extern ResTable k_res_table_item;
extern ResTable k_res_table_font;
extern char k_txt_stage[];
extern char k_txt_set_a[];
extern char k_txt_set_brk[];
extern char k_txt_item[];
extern char k_txt_cockpit[];
extern char k_txt_eyecatch[];
extern char k_txt_test_tex[];
extern char k_txt_font[];
extern char k_txt_3d_font[];
extern char k_txt_pstone_logo[];
extern char k_txt_csel_open[];
extern char k_txt_csel_ksel[];
extern char k_txt_csel_csel[];
extern char k_txt_csel_ssel[];
extern char k_txt_syukyaku[];
extern char k_txt_demo_comn[];
extern char k_txt_ending[];
extern char k_txt_end_comn[];
extern char k_txt_locaend_tex[];
extern char k_txt_omake_model[];
extern char k_txt_omake[];
extern char k_txt_option[];
extern char k_txt_art_model[];
extern char k_txt_art_art_model[];
extern char k_txt_key_cfg[];
extern char k_txt_vms_check_model[];
extern char k_txt_system_font[];
extern char k_txt_capcom_3d[];
extern char k_txt_capcom_logo_a[];
extern char k_txt_kyoutsuu[];
extern char k_txt_2d_kyoutsuu[];
extern ResModelView g_res_cockpit_faces[11];
extern EffectTable k_pl_effect_tables[];
extern int k_pl_effect_tex_banks[];
extern int k_pl_effect_files_packed[];
extern int k_pl_effect_files[];
extern int k_cockpit_face_files[];
extern char k_txt_pl_effect[];
extern char k_txt_ckpt_face[];
extern void *g_pl_effect_ptrs[2][100];
extern char g_pl_effect_buf[2][0xC000];
extern void memcpy(void *, void *, int);
extern int sys_load_file(void *dst, int no);
extern int res_unpack_rle(unsigned short *, unsigned short *, int);
extern void cache_purge_lines(void *addr, int size);
extern void nl_texture_set_slot_base(int bank);
extern void nl_sprite_set_release(void *texlist, int mode);
extern void nl_sprite_set_register(void *texlist, int mode);
extern void nl_model_release_textures(void *model);
extern void nl_model_bind_textures(void *model, void *texlist);
int res_load_file_raw_d(int no);
int res_load_file_unpack(int no);
int res_model_release(ResModelView *res);
int res_textures_release(ResTextures *res);
int res_model_register(ResModelView *res, char *name);
int res_textures_register(ResTextures *res, char *name);

int res_load_file_raw(int no)
{
    (void)&no;
    return sys_load_file((void *)0x0cc00000, no);
}

int res_load_file_unpack(int no)
{
    int size;
    int words;
    size = sys_load_file((void *)0x0ca00000, no);
    words = res_unpack_rle((void *)0x0ca00000, (void *)0x0cc00000, size / 2) * 2;
    cache_purge_lines((void *)0x0cc00000, (words & ~31) + 32);
    return words;
}

int res_load_file_raw_b(int no)
{
    (void)&no;
    return sys_load_file((void *)0x0cc00000, no);
}

int res_load_file_raw_c(int no)
{
    (void)&no;
    return sys_load_file((void *)0x0cc00000, no);
}

int res_load_file_raw_d(int no)
{
    (void)&no;
    return sys_load_file((void *)0x0cc00000, no);
}

int res_model_release(ResModelView *res)
{
    if (res->loaded) {
        nl_texture_set_slot_base(res->bank);
        nl_sprite_set_release(res->texlist, 0);
        res->loaded = 0;
    }
    return 0;
}

int res_textures_release(ResTextures *res)
{
    int i;
    if (res->loaded) {
        nl_texture_set_slot_base(res->bank);
        for (i = 0; i < res->count; i++) {
            nl_model_release_textures(res->models[i]);
        }
        res->texlist = 0;
        res->loaded = 0;
    }
    return 0;
}

int res_model_register(ResModelView *res, char *name)
{
    if (!res->loaded) {
        nl_texture_set_slot_base(res->bank);
        nl_sprite_set_register(res->texlist, 0);
        res->loaded = 1;
    }
    return 0;
}

int res_textures_register(ResTextures *res, char *name)
{
    int i;
    if (!res->loaded) {
        nl_texture_set_slot_base(res->bank);
        for (i = 0; i < res->count; i++) {
            nl_model_bind_textures(res->models[i], res->texlist);
        }
        res->loaded = 1;
    }
    return 0;
}

void res_player_entry_release(int pl)
{
    res_textures_release(&g_spr_bank_player_fx[pl]);
}

void res_player_entries_release_all(void)
{
    int i;
    for (i = 0; i < 2; i++) {
        res_player_entry_release(i);
    }
}

int res_load_pl_effect(char pl, char no)
{
    int i;
    int size;
    int file;

    file = k_pl_effect_files[no];
    size = res_load_file_raw_d(file);
    memcpy(g_pl_effect_buf[pl], (void *)0x0cc00000, size);
    for (i = 0; i < k_pl_effect_tables[no].count; i++) {
        g_pl_effect_ptrs[pl][i] = g_pl_effect_buf[pl] + k_pl_effect_tables[no].offsets[i];
    }
    g_spr_bank_player_fx[pl].models = g_pl_effect_ptrs[pl];
    res_load_file_unpack(k_pl_effect_files_packed[no]);
    g_spr_bank_player_fx[pl].count = k_pl_effect_tables[no].count;
    g_spr_bank_player_fx[pl].texlist = g_pl_effect_buf[pl] + k_pl_effect_tables[no].tex_offset;
    g_spr_bank_player_fx[pl].bank = k_pl_effect_tex_banks[pl];
    return res_textures_register(&g_spr_bank_player_fx[pl], k_txt_pl_effect);
}

void res_cockpit_face_release(int no)
{
    res_model_release(&g_res_cockpit_faces[no]);
}

void res_cockpit_faces_release_all(void)
{
    int i;

    for (i = 0; i < 11; i++) {
        res_cockpit_face_release(i);
    }
}

int res_cockpit_face_load(char no)
{
    res_load_file_unpack(k_cockpit_face_files[no]);
    return res_model_register(&g_res_cockpit_faces[no], k_txt_ckpt_face);
}

void res_pl_textures_release(char pl)
{
    int i, j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            res_textures_release(&g_res_pl_textures[pl][j][i]);
        }
    }
}

void res_pl_textures_release_all(void)
{
    char i;

    for (i = 0; i < 2; i++) {
        res_pl_textures_release(i);
    }
}

void res_load_pl_models(char pl)
{
    int i, j, k, n;
    int size;
    int file;
    int chr;
    int *src;
    int col;

    chr = (g_players + pl)->chara;
    col = -(1 & g_players[pl].pad_no) + 1;
    for (i = 0; i < 2; i++) {
        size = res_load_file_raw_d(*(k_pl_model_data_files[chr] + i));
        memcpy(&g_pl_model_buf[pl][i][0], (void *)0x0cc00000, size);
        for (j = 0; j < 5; j++) {
            g_res_pl_textures[pl][j][i].texlist =
                k_pl_tex_entries[chr][col][i].tex_offset + g_pl_model_buf[pl][i];
            g_res_pl_textures[pl][j][i].bank = k_pl_model_tex_banks[pl][i];
            g_res_pl_textures[pl][j][i].count = k_pl_model_group_counts[j];
            g_res_pl_textures[pl][j][i].f10 = 0;
            g_res_pl_textures[pl][j][i].f14 = 0;
        }
        g_res_pl_textures[pl][1][i].count = k_pl_tex_entries[chr][col][i].count;
        for (j = n = 0; j < 5; j++) {
            g_res_pl_textures[pl][j][i].models = &g_pl_model_ptrs[pl][i][n];
            if (0U) {
                src++;
            }
            switch (j) {
            case 0:
                src = *k_pl_tex_entries[chr][col][i].offsets;
                break;
            case 1:
                src = *(k_pl_tex_entries[chr][col][i].offsets + 1);
                if (0U) {
                    size = 0;
                    g_game_state.stage = 0;
                    j++;
                }
                break;
            case 2:
                src = k_pl_tex_entries[chr][col][i].offsets[2];
                break;
            case 3:
                src = k_pl_tex_entries[chr][col][i].offsets[3];
                break;
            case 4:
                src = k_pl_tex_entries[chr][col][i].offsets[4];
            }
            for (k = 0; k < g_res_pl_textures[pl][j][i].count; k++) {
                g_pl_model_ptrs[pl][i][n] = src[k] + g_pl_model_buf[pl][i];
                n++;
            }
        }
        if (0U) {
            if (0U) {
                continue;
            }
            res_load_file_unpack(j);
        }
        if (g_region_variant == 0) {
            file = (&k_pl_model_files_region0[chr][col][0])[i];
        } else if (g_region_variant == 1) {
            file = *(&k_pl_model_files_region1[chr][col][0] + i);
        } else {
            file = *(&k_pl_model_files_region2[chr][col][0] + i);
        }
        res_load_file_unpack(file);
        for (j = 0; j < 5; j++) {
            res_textures_register(&g_res_pl_textures[pl][j][i], k_pl_model_group_names[pl][i][j]);
        }
    }
}

void res_player_release(char pl)
{
    res_pl_textures_release(pl);
    res_player_entry_release(pl);
}

void res_player_load(char pl)
{
    res_load_pl_models(pl);
    res_load_pl_effect(pl, g_players[pl].chara);
    res_load_pl_motion_data(pl, g_players[pl].chara);
    hit_load_player_table(pl, g_players[pl].chara);
}

void res_stage_release(void)
{
    res_textures_release(&g_res_stage_a);
    res_textures_release(&g_res_stage_b);
    res_textures_release(&g_res_stage_c);
}

void res_stage_load(char no)
{
    int i, j;
    int size;

    size = res_load_file_raw_d(k_stage_files[no]);
    memcpy(g_stage_model_buf[0], (void *)0x0cc00000, size);
    i = 0;
    g_res_stage_a.models = &g_stage_model_ptrs[i];
    for (j = 0; j < 10; j++) {
        g_stage_model_ptrs[i] = g_stage_model_buf[0] + ((StageTable *)g_stage_obj_pos_tbl)[no].models_a[j];
        i = i + 1;
    }
    g_res_stage_b.models = &g_stage_model_ptrs[i];
    for (j = 0; j < ((StageTable *)g_stage_obj_pos_tbl)[no].count_b; j++) {
        g_stage_model_ptrs[i] = g_stage_model_buf[0] + ((StageTable *)g_stage_obj_pos_tbl)[no].models_b[j];
        i = i + 1;
    }
    g_res_stage_c.models = &g_stage_model_ptrs[i];
    for (j = 0; j < ((StageTable *)g_stage_obj_pos_tbl)[no].count_c; j++) {
        g_stage_model_ptrs[i] = g_stage_model_buf[0] + ((StageTable *)g_stage_obj_pos_tbl)[no].models_c[j];
        i++;
    }
    res_load_file_unpack(k_stage_files_packed[no]);
    g_res_stage_a.count = 10;
    g_res_stage_b.count = ((StageTable *)g_stage_obj_pos_tbl)[no].count_b;
    g_res_stage_c.count = ((StageTable *)g_stage_obj_pos_tbl)[no].count_c;
    g_res_stage_a.texlist = g_stage_model_buf[0] + ((StageTable *)g_stage_obj_pos_tbl)[no].tex_offset;
    g_res_stage_b.texlist = g_res_stage_a.texlist;
    g_res_stage_c.texlist = g_res_stage_a.texlist;
    g_res_stage_a.bank = 100;
    g_res_stage_b.bank = 100;
    g_res_stage_c.bank = 100;
    g_res_stage_a.f10 = 0;
    g_res_stage_b.f10 = ((StageTable *)g_stage_obj_pos_tbl)[no].f18;
    g_res_stage_c.f10 = 0;
    g_res_stage_a.f14 = 0;
    g_res_stage_b.f14 = ((StageTable *)g_stage_obj_pos_tbl)[no].f1c;
    if (0U) {
        g_res_stage_a.count++;
    }
    g_res_stage_c.f14 = 0;
    if (0U) {
        g_res_stage_c.f14++;
    }
    res_textures_register(&g_res_stage_a, k_txt_stage);
    res_textures_register(&g_res_stage_b, k_txt_set_a);
    res_textures_register(&g_res_stage_c, k_txt_set_brk);
}

void res_item_release(void)
{
    res_textures_release(&g_res_item);
}

void res_item_load(void)
{
    res_load_file_unpack(152);
    g_res_item.models = k_res_table_item.models;
    g_res_item.count = k_res_table_item.count;
    g_res_item.texlist = k_res_table_item.texlist;
    g_res_item.bank = 1000;
    res_textures_register(&g_res_item, k_txt_item);
}

void res_cockpit_release(void)
{
    res_model_release((ResModelView *)&g_res_cockpit);
}

void res_cockpit_load(void)
{
    res_load_file_unpack(126);
    res_model_register((ResModelView *)&g_res_cockpit, k_txt_cockpit);
}

void res_eyecatch_release(void)
{
    res_model_release((ResModelView *)&g_res_eyecatch);
}

void res_eyecatch_load(void)
{
    res_load_file_unpack(127);
    res_model_register((ResModelView *)&g_res_eyecatch, k_txt_eyecatch);
}

void res_test_tex_release(void)
{
    res_model_release(&g_res_test_tex);
}

void res_test_tex_load(void)
{
    res_load_file_unpack(194);
    res_model_register(&g_res_test_tex, k_txt_test_tex);
}

void res_font_release(void)
{
    res_model_release((ResModelView *)&g_res_font_model);
    res_textures_release(&(*(ResTextures *)g_res_font));
}

void res_font_load(void)
{
    res_load_file_unpack(125);
    res_model_register((ResModelView *)&g_res_font_model, k_txt_font);
    res_load_file_unpack(150);
    (*(ResTextures *)g_res_font).models = k_res_table_font.models;
    (*(ResTextures *)g_res_font).count = k_res_table_font.count;
    (*(ResTextures *)g_res_font).texlist = k_res_table_font.texlist;
    (*(ResTextures *)g_res_font).bank = 50;
    res_textures_register(&(*(ResTextures *)g_res_font), k_txt_3d_font);
}

void res_pstone_logo_release(void)
{
    res_textures_release(&(*(ResTextures *)g_res_pstone_logo));
}

void res_pstone_logo_load(void)
{
    res_load_file_unpack(172);
    (*(ResTextures *)g_res_pstone_logo).models = k_res_tables[17].models;
    (*(ResTextures *)g_res_pstone_logo).count = k_res_tables[17].count;
    (*(ResTextures *)g_res_pstone_logo).texlist = k_res_tables[17].texlist;
    (*(ResTextures *)g_res_pstone_logo).f10 = k_res_tables[17].f8;
    (*(ResTextures *)g_res_pstone_logo).f14 = k_res_tables[17].fc;
    (*(ResTextures *)g_res_pstone_logo).bank = 1700;
    res_textures_register(&(*(ResTextures *)g_res_pstone_logo), k_txt_pstone_logo);
}

void res_csel_open_release(void)
{
    res_textures_release(&g_res_csel_open);
}

void res_csel_ksel_release(void)
{
    res_textures_release(&(*(ResTextures *)g_res_csel_ksel));
}

void res_csel_csel_release(void)
{
    res_textures_release(&(*(ResTextures *)g_res_csel_csel));
}

void res_csel_ssel_release(void)
{
    res_textures_release(&(*(ResTextures *)g_res_csel_ssel));
}

void res_csel_release_all(void)
{
    res_csel_open_release();
    res_csel_ksel_release();
    res_csel_csel_release();
    res_csel_ssel_release();
}

void res_csel_open_load(void)
{
    res_load_file_unpack(166);
    g_res_csel_open.models = k_res_tables[11].models;
    g_res_csel_open.count = k_res_tables[11].count;
    g_res_csel_open.texlist = k_res_tables[11].texlist;
    g_res_csel_open.f10 = k_res_tables[11].f8;
    g_res_csel_open.f14 = k_res_tables[11].fc;
    g_res_csel_open.bank = 1300;
    res_textures_register(&g_res_csel_open, k_txt_csel_open);
}

void res_csel_ksel_load(void)
{
    res_load_file_unpack(169);
    (*(ResTextures *)g_res_csel_ksel).models = k_res_tables[14].models;
    (*(ResTextures *)g_res_csel_ksel).count = k_res_tables[14].count;
    (*(ResTextures *)g_res_csel_ksel).texlist = k_res_tables[14].texlist;
    (*(ResTextures *)g_res_csel_ksel).f10 = k_res_tables[14].f8;
    (*(ResTextures *)g_res_csel_ksel).f14 = k_res_tables[14].fc;
    (*(ResTextures *)g_res_csel_ksel).bank = 1400;
    res_textures_register(&(*(ResTextures *)g_res_csel_ksel), k_txt_csel_ksel);
}

void res_csel_csel_load(void)
{
    res_load_file_unpack(167);
    (*(ResTextures *)g_res_csel_csel).models = k_res_tables[12].models;
    (*(ResTextures *)g_res_csel_csel).count = k_res_tables[12].count;
    (*(ResTextures *)g_res_csel_csel).texlist = k_res_tables[12].texlist;
    (*(ResTextures *)g_res_csel_csel).f10 = k_res_tables[12].f8;
    (*(ResTextures *)g_res_csel_csel).f14 = k_res_tables[12].fc;
    (*(ResTextures *)g_res_csel_csel).bank = 1500;
    res_textures_register(&(*(ResTextures *)g_res_csel_csel), k_txt_csel_csel);
}

void res_csel_ssel_load(void)
{
    res_load_file_unpack(168);
    (*(ResTextures *)g_res_csel_ssel).models = k_res_tables[13].models;
    (*(ResTextures *)g_res_csel_ssel).count = k_res_tables[13].count;
    (*(ResTextures *)g_res_csel_ssel).texlist = k_res_tables[13].texlist;
    (*(ResTextures *)g_res_csel_ssel).f10 = k_res_tables[13].f8;
    (*(ResTextures *)g_res_csel_ssel).f14 = k_res_tables[13].fc;
    (*(ResTextures *)g_res_csel_ssel).bank = 1600;
    res_textures_register(&(*(ResTextures *)g_res_csel_ssel), k_txt_csel_ssel);
}

void res_demo_comn_release(void)
{
    res_textures_release(&(*(ResTextures *)g_res_syukyaku));
    res_textures_release(&g_res_demo_comn);
}

void res_demo_comn_load(void)
{
    res_load_file_unpack(165);
    (*(ResTextures *)g_res_syukyaku).models = k_res_tables[10].models;
    (*(ResTextures *)g_res_syukyaku).count = k_res_tables[10].count;
    (*(ResTextures *)g_res_syukyaku).texlist = k_res_tables[10].texlist;
    (*(ResTextures *)g_res_syukyaku).f10 = k_res_tables[10].f8;
    (*(ResTextures *)g_res_syukyaku).f14 = k_res_tables[10].fc;
    (*(ResTextures *)g_res_syukyaku).bank = 1300;
    res_textures_register(&(*(ResTextures *)g_res_syukyaku), k_txt_syukyaku);
    res_load_file_unpack(171);
    g_res_demo_comn.models = k_res_tables[16].models;
    g_res_demo_comn.count = k_res_tables[16].count;
    g_res_demo_comn.texlist = k_res_tables[16].texlist;
    g_res_demo_comn.f10 = k_res_tables[16].f8;
    g_res_demo_comn.f14 = k_res_tables[16].fc;
    g_res_demo_comn.bank = 1100;
    res_textures_register(&g_res_demo_comn, k_txt_demo_comn);
}

void res_ending_release(void)
{
    res_textures_release(&g_res_ending);
    res_textures_release(&g_res_ending_b);
    res_model_release((ResModelView *)&k_ending_mail_textures);
}

void res_ending_load(void)
{
    if (g_game_state.ending != 10) {
        res_load_file_unpack(k_ending_files[g_game_state.ending]);
        g_res_ending.models = k_res_tables[g_game_state.ending].models;
        g_res_ending.count = k_res_tables[g_game_state.ending].count;
        g_res_ending.texlist = k_res_tables[g_game_state.ending].texlist;
        g_res_ending.f10 = k_res_tables[g_game_state.ending].f8;
        g_res_ending.f14 = k_res_tables[g_game_state.ending].fc;
        g_res_ending.bank = 1300;
        res_textures_register(&g_res_ending, k_txt_ending);
        res_load_file_unpack(170);
        g_res_ending_b.models = k_res_tables[15].models;
        g_res_ending_b.count = k_res_tables[15].count;
        g_res_ending_b.texlist = k_res_tables[15].texlist;
        g_res_ending_b.f10 = k_res_tables[15].f8;
        g_res_ending_b.f14 = k_res_tables[15].fc;
        g_res_ending_b.bank = 1200;
        res_textures_register(&g_res_ending_b, k_txt_end_comn);
    } else {
        res_load_file_unpack(195);
        res_model_register((ResModelView *)&k_ending_mail_textures, k_txt_locaend_tex);
    }
}

void res_omake_release(void)
{
    res_textures_release(&g_res_omake);
    res_model_release((ResModelView *)&g_res_omake_model);
}

void res_omake_load(void)
{
    res_load_file_unpack(174);
    g_res_omake.models = k_res_tables[19].models;
    g_res_omake.count = k_res_tables[19].count;
    g_res_omake.texlist = k_res_tables[19].texlist;
    g_res_omake.f10 = k_res_tables[19].f8;
    g_res_omake.f14 = k_res_tables[19].fc;
    g_res_omake.bank = 1400;
    res_textures_register(&g_res_omake, k_txt_omake_model);
    res_load_file_unpack(193);
    res_model_register((ResModelView *)&g_res_omake_model, k_txt_omake);
}

void res_option_release(void)
{
    res_model_release((ResModelView *)&g_res_option);
}

void res_option_load(void)
{
    res_load_file_unpack(192);
    res_model_register((ResModelView *)&g_res_option, k_txt_option);
}

void res_art_model_release(void)
{
    res_textures_release(&g_res_art_model);
}

void res_art_model_load(void)
{
    res_load_file_unpack(k_art_model_entries[g_menu_option_work.model].file);
    g_res_art_model.models = k_res_tables[k_art_model_entries[g_menu_option_work.model].table].models;
    g_res_art_model.count = k_res_tables[k_art_model_entries[g_menu_option_work.model].table].count;
    g_res_art_model.texlist = k_res_tables[k_art_model_entries[g_menu_option_work.model].table].texlist;
    g_res_art_model.f10 = k_res_tables[k_art_model_entries[g_menu_option_work.model].table].f8;
    g_res_art_model.f14 = k_res_tables[k_art_model_entries[g_menu_option_work.model].table].fc;
    g_res_art_model.bank = 1500;
    res_textures_register(&g_res_art_model, k_txt_art_model);
}

void res_art_art_release(void)
{
    res_textures_release(&g_res_art_art);
}

void res_art_art_load(void)
{
    res_load_file_unpack(k_art_art_entries[g_menu_option_work.art].file);
    g_res_art_art.models = k_res_tables[k_art_art_entries[g_menu_option_work.art].table].models;
    g_res_art_art.count = k_res_tables[k_art_art_entries[g_menu_option_work.art].table].count;
    g_res_art_art.texlist = k_res_tables[k_art_art_entries[g_menu_option_work.art].table].texlist;
    g_res_art_art.f10 = k_res_tables[k_art_art_entries[g_menu_option_work.art].table].f8;
    g_res_art_art.f14 = k_res_tables[k_art_art_entries[g_menu_option_work.art].table].fc;
    g_res_art_art.bank = 1400;
    res_textures_register(&g_res_art_art, k_txt_art_art_model);
}

void res_key_cfg_release(void)
{
    res_textures_release(&g_res_key_cfg);
}

void res_key_cfg_load(void)
{
    res_load_file_unpack(175);
    g_res_key_cfg.models = k_res_tables[20].models;
    g_res_key_cfg.count = k_res_tables[20].count;
    g_res_key_cfg.texlist = k_res_tables[20].texlist;
    g_res_key_cfg.f10 = k_res_tables[20].f8;
    g_res_key_cfg.f14 = k_res_tables[20].fc;
    g_res_key_cfg.bank = 1400;
    res_textures_register(&g_res_key_cfg, k_txt_key_cfg);
}

void res_vms_check_release(void)
{
    res_textures_release(&(*(ResTextures *)g_res_vms_check));
}

void res_vms_check_load(void)
{
    res_load_file_unpack(179);
    (*(ResTextures *)g_res_vms_check).models = k_res_tables[24].models;
    (*(ResTextures *)g_res_vms_check).count = k_res_tables[24].count;
    (*(ResTextures *)g_res_vms_check).texlist = k_res_tables[24].texlist;
    (*(ResTextures *)g_res_vms_check).f10 = k_res_tables[24].f8;
    (*(ResTextures *)g_res_vms_check).f14 = k_res_tables[24].fc;
    (*(ResTextures *)g_res_vms_check).bank = 1300;
    res_textures_register(&(*(ResTextures *)g_res_vms_check), k_txt_vms_check_model);
}

void res_system_font_release(void)
{
    res_textures_release(&(*(ResTextures *)g_res_system_font));
}

void res_system_font_load(void)
{
    res_load_file_unpack(180);
    (*(ResTextures *)g_res_system_font).models = k_res_tables[25].models;
    (*(ResTextures *)g_res_system_font).count = k_res_tables[25].count;
    (*(ResTextures *)g_res_system_font).texlist = k_res_tables[25].texlist;
    (*(ResTextures *)g_res_system_font).f10 = k_res_tables[25].f8;
    (*(ResTextures *)g_res_system_font).f14 = k_res_tables[25].fc;
    (*(ResTextures *)g_res_system_font).bank = 1800;
    res_textures_register(&(*(ResTextures *)g_res_system_font), k_txt_system_font);
}

void res_capcom_logo_release(void)
{
    res_textures_release(&g_res_capcom_logo);
    res_model_release(&g_res_capcom_model);
}

void res_capcom_logo_load(void)
{
    res_load_file_unpack(173);
    g_res_capcom_logo.models = k_res_tables[18].models;
    g_res_capcom_logo.count = k_res_tables[18].count;
    g_res_capcom_logo.texlist = k_res_tables[18].texlist;
    g_res_capcom_logo.f10 = k_res_tables[18].f8;
    g_res_capcom_logo.f14 = k_res_tables[18].fc;
    g_res_capcom_logo.bank = 1710;
    res_textures_register(&g_res_capcom_logo, k_txt_capcom_3d);
    res_load_file_unpack(154);
    res_model_register(&g_res_capcom_model, k_txt_capcom_logo_a);
}

void res_kyoutsuu_release(void)
{
    res_textures_release(&(*(ResTextures *)g_res_kyoutsuu));
    res_model_release(&k_res_view_2d_kyoutsuu);
}

void res_kyoutsuu_load(void)
{
    res_load_file_unpack(151);
    (*(ResTextures *)g_res_kyoutsuu).models = k_res_table_kyoutsuu.models;
    (*(ResTextures *)g_res_kyoutsuu).count = k_res_table_kyoutsuu.count;
    (*(ResTextures *)g_res_kyoutsuu).texlist = k_res_table_kyoutsuu.texlist;
    (*(ResTextures *)g_res_kyoutsuu).bank = 900;
    res_textures_register(&(*(ResTextures *)g_res_kyoutsuu), k_txt_kyoutsuu);
    res_load_file_unpack(153);
    res_model_register(&k_res_view_2d_kyoutsuu, k_txt_2d_kyoutsuu);
}

void res_switch_scene(int scene)
{
    switch (scene) {
    case 0:
        res_vms_check_release();
        res_eyecatch_release();
        res_ending_release();
        res_player_release(0);
        res_player_release(1);
        res_cockpit_faces_release_all();
        res_stage_release();
        res_csel_release_all();
        res_capcom_logo_release();
        res_pstone_logo_release();
        res_demo_comn_release();
        res_kyoutsuu_release();
        res_font_release();
        res_cockpit_release();
        res_item_release();
        res_system_font_release();
        res_art_art_release();
        res_art_model_release();
        res_omake_release();
        res_option_release();
        res_key_cfg_release();
        res_eyecatch_load();
        res_font_load();
        res_system_font_load();
        res_kyoutsuu_load();
        res_cockpit_load();
        res_item_load();
        break;
    case 1:
        res_eyecatch_release();
        res_ending_release();
        res_player_release(0);
        res_player_release(1);
        res_cockpit_faces_release_all();
        res_stage_release();
        res_csel_release_all();
        res_capcom_logo_release();
        res_demo_comn_release();
        res_pstone_logo_release();
        res_kyoutsuu_release();
        res_font_release();
        res_cockpit_release();
        res_item_release();
        res_system_font_release();
        res_art_model_release();
        res_art_art_release();
        res_omake_release();
        res_option_release();
        res_key_cfg_release();
        res_eyecatch_load();
        res_font_load();
        res_kyoutsuu_load();
        res_system_font_load();
        res_cockpit_load();
        res_item_load();
        res_test_tex_load();
        break;
    case 2:
        res_ending_release();
        res_csel_release_all();
        res_test_tex_release();
        res_player_release(0);
        res_player_release(1);
        res_cockpit_faces_release_all();
        res_stage_release();
        res_capcom_logo_release();
        res_art_model_release();
        res_art_art_release();
        res_demo_comn_release();
        res_omake_release();
        res_option_release();
        res_key_cfg_release();
        res_cockpit_release();
        res_item_release();
        res_pstone_logo_load();
        break;
    case 3:
        res_ending_release();
        res_capcom_logo_release();
        res_player_release(0);
        res_player_release(1);
        res_cockpit_faces_release_all();
        res_stage_release();
        res_csel_release_all();
        res_pstone_logo_release();
        res_cockpit_release();
        res_item_release();
        res_option_release();
        res_key_cfg_release();
        res_art_model_release();
        res_art_art_release();
        res_demo_comn_release();
        res_capcom_logo_load();
        break;
    case 4:
        res_capcom_logo_release();
        res_demo_comn_release();
        res_ending_release();
        res_csel_release_all();
        res_test_tex_release();
        res_player_release(0);
        res_player_release(1);
        res_cockpit_faces_release_all();
        res_stage_release();
        res_pstone_logo_release();
        res_cockpit_release();
        res_item_release();
        res_art_model_release();
        res_art_art_release();
        res_omake_release();
        res_option_release();
        res_key_cfg_release();
        res_csel_open_load();
        break;
    case 5:
        res_capcom_logo_release();
        res_demo_comn_release();
        res_ending_release();
        res_csel_release_all();
        res_test_tex_release();
        res_player_release(0);
        res_player_release(1);
        res_cockpit_faces_release_all();
        res_stage_release();
        res_pstone_logo_release();
        res_cockpit_release();
        res_item_release();
        res_art_model_release();
        res_art_art_release();
        res_omake_release();
        res_option_release();
        res_key_cfg_release();
        res_csel_ksel_load();
        res_csel_csel_load();
        res_csel_ssel_load();
        break;
    case 6:
        res_capcom_logo_release();
        res_demo_comn_release();
        res_ending_release();
        res_csel_release_all();
        res_test_tex_release();
        res_player_release(0);
        res_player_release(1);
        res_cockpit_faces_release_all();
        res_stage_release();
        res_pstone_logo_release();
        res_cockpit_release();
        res_item_release();
        res_art_model_release();
        res_art_art_release();
        res_omake_release();
        res_option_release();
        res_key_cfg_release();
        res_csel_ksel_load();
        res_csel_ssel_load();
        break;
    case 7:
        res_capcom_logo_release();
        res_demo_comn_release();
        res_ending_release();
        res_csel_release_all();
        res_cockpit_faces_release_all();
        res_test_tex_release();
        res_pstone_logo_release();
        res_cockpit_release();
        res_item_release();
        res_art_model_release();
        res_art_art_release();
        res_omake_release();
        res_option_release();
        res_key_cfg_release();
        res_stage_release();
        res_player_release(0);
        res_player_release(1);
        res_item_load();
        res_cockpit_load();
        res_player_load(0);
        res_player_load(1);
        res_cockpit_face_load(g_players[0].chara);
        res_cockpit_face_load(g_players[1].chara);
        res_stage_load(g_game_state.stage);
        break;
    case 8:
        res_player_entries_release_all();
        res_item_release();
        res_test_tex_release();
        break;
    case 9:
        res_ending_release();
        res_art_model_release();
        res_art_art_release();
        res_player_release(0);
        res_player_release(1);
        res_cockpit_faces_release_all();
        res_stage_release();
        res_cockpit_release();
        res_item_release();
        res_ending_load();
        break;
    case 10:
        res_player_release(0);
        res_player_release(1);
        res_cockpit_faces_release_all();
        res_stage_release();
        res_csel_release_all();
        res_capcom_logo_release();
        res_ending_release();
        res_test_tex_release();
        res_cockpit_release();
        res_item_release();
        res_art_model_release();
        res_art_art_release();
        res_omake_release();
        res_option_release();
        res_key_cfg_release();
        res_demo_comn_load();
        break;
    case 11:
        res_vms_check_release();
        res_vms_check_load();
        break;
    case 12:
        res_ending_release();
        res_csel_release_all();
        res_test_tex_release();
        res_player_release(0);
        res_player_release(1);
        res_cockpit_faces_release_all();
        res_stage_release();
        res_cockpit_release();
        res_item_release();
        res_demo_comn_release();
        res_pstone_logo_release();
        res_capcom_logo_release();
        res_key_cfg_release();
        res_omake_release();
        res_option_release();
        res_art_model_release();
        res_art_art_release();
        res_omake_load();
        break;
    case 13:
        res_option_release();
        res_key_cfg_release();
        res_option_load();
        res_key_cfg_load();
        break;
    case 14:
        res_ending_release();
        res_omake_release();
        res_art_model_release();
        res_art_art_release();
        res_art_model_load();
        break;
    case 15:
        res_art_art_release();
        res_art_art_load();
        break;
    }
}
