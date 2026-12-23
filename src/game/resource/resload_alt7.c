/* resource loader: file load/unpack, texture and model register/release, per-scene sets, per-player model load (0c05fc50-0c061094) */

/* named globals (symbols.txt) */
extern char g_menu_option_work[];
extern char g_res_art_art[];
struct entry_rec {
    int seq_id;
    int row_index;
};
struct row_rec {
    int list;
    short count;
    short pad_6;
    int extra_a;
    int extra_b;
    int data_base;
};
struct out_rec {
    short loaded;
    short count;
    int tex_base;
    int list;
    int data_base;
    int extra_a;
    int extra_b;
};
extern void res_load_file_unpack(int seq_id);
extern void res_textures_register(struct out_rec *out, int q);

void res_art_art_load(void)
{
    struct entry_rec *entries = (struct entry_rec *)0xC14DF74;
    struct row_rec *rows = (struct row_rec *)0xC31FD20;
    struct out_rec *out = (struct out_rec *)g_res_art_art;
    signed char *sel = (signed char *)(((int)g_menu_option_work) + 28);
    res_load_file_unpack(entries[*sel].seq_id);
    out->list = rows[entries[*sel].row_index].list;
    out->count = rows[entries[*sel].row_index].count;
    out->data_base = rows[entries[*sel].row_index].data_base;
    out->extra_a = rows[entries[*sel].row_index].extra_a;
    out->extra_b = rows[entries[*sel].row_index].extra_b;
    out->tex_base = 1400;
    res_textures_register(out, 0xC14DFC4);
}
