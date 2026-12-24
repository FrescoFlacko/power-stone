/* @unit 0c0ead00-0c0eafe0 @fill 00 -align16 */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct RenderPaletteRecord {
    short id;
    char tag;
    unsigned char blocks;
    short refs;
    short next;
} RenderPaletteRecord;
typedef struct RenderViewState {
    signed char palette_dirty;
    char pad01[3];
    short palette_count;
    char pad06[0x18 - 0x06];
    RenderPaletteRecord *palettes;
} RenderViewState;
extern RenderViewState g_w620;
extern short g_w624;
extern RenderPaletteRecord *g_w638;
extern short g_w480[4];
extern void nl_palette_store_entries(int start, const void *data, int count);

void nl_palette_allocator_init(RenderPaletteRecord *records, int count)
{
    short *p;
    int i;

    g_w620.palettes = records;
    g_w620.palette_count = count;
    for (i = count; i-- != 0; records++) {
        records->next = -1;
        records->id = -1;
        records->tag = -1;
        records->refs = 0;
        records->blocks = 0;
    }
    for (i = 0; i < 4; i++) {
        g_w480[i] = 0;
    }
}

void render_palette_allocator_reset(void)
{
    nl_palette_allocator_init(g_w638, g_w624);
}

void res_texture_slot_tick_release(int index)
{
    RenderPaletteRecord *rec;
    int n;
    int word;
    int mask;
    short *w;

    rec = g_w638;
    rec += index;
    if (rec->refs > 1) {
        rec->refs = rec->refs - 1;
    } else {
        n = rec->blocks;
        index = rec->id;
        rec->next = -1;
        rec->id = -1;
        rec->tag = -1;
        rec->refs = 0;
        mask = 1 << (index & 15);
        word = index >> 4;
        for (w = &g_w480[word]; n-- > 0;) {
            *w &= ~mask;
            mask += mask;
            if (mask == 0x10000) {
                mask = 1;
                w++;
            }
        }
    }
}

int render_palette_start_get(int index)
{
    return g_w638[index].id;
}

void nl_palette_upload(int index, const void *data)
{
    RenderPaletteRecord *rec;
    int id;
    int blocks;

    rec = g_w638;
    rec += index;
    if (rec->refs) {
        id = rec->id;
        blocks = rec->blocks;
        nl_palette_store_entries(id << 4, data, blocks << 4);
    }
}

void render_palette_upload_entry(int index, const void *data)
{
    nl_palette_upload(index, data);
}

int nl_palette_find_free_blocks(int bits, int size)
{
    int run;
    int found;
    int i;
    int j;
    int pos;
    int mask;

    size = (size + 15) >> 4;
    if (bits == 16) {
        run = 0;
        found = -1;
        for (i = 0; i < 4; i++) {
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                mask = g_w480[i];
            }
            mask = 1;
            j = 0;
            pos = i << 4;
            for (; j < 16; j++) {
                if ((g_w480[i] & mask) == 0) {
                    if (run == 0) {
                        found = pos;
                    }
                    run++;
                    if (run >= size) {
                        break;
                    }
                } else {
                    run = 0;
                }
                mask += mask;
                pos = pos + 1;
            }
        }
    } else {
        run = 0;
        found = -1;
        mask = (1 << size) - 1;
        for (i = 0; i < 4; i++) {
            if ((g_w480[i] & mask) == 0) {
                found = i << 4;
                run = size;
                break;
            }
        }
    }
    if (run < size) {
        found = -1;
    }
    return found;
}

void nl_palette_mark_blocks_used(int start, int size)
{
    int word;
    int mask;
    short *w;

    word = start >> 4;
    mask = 1 << (start & 15);
    size = (size + 15) >> 4;
    for (w = &g_w480[word]; size-- > 0;) {
        *w |= mask;
        mask += mask;
        if (mask >= 0x10000) {
            w = w + 1;
            mask = 1;
        }
    }
}

extern int kmSetPaletteData(const void *);
extern int kmSetPaletteMode(int);
extern const int k_render_palette_modes[];
extern int g_nl_texture_load_enabled;
extern u8 g_render_palette_mode;
extern const u32 g_render_palette_data[];

void render_upload_pending_palette(void)
{
    if (g_w620.palette_dirty != 0) {
        g_w620.palette_dirty = 0;
        kmSetPaletteData(g_render_palette_data);
        return;
    }
}

void render_set_palette_mode(int mode)
{
    g_render_palette_mode = mode;
    kmSetPaletteMode(k_render_palette_modes[mode]);
}

void nl_palette_set_release_disabled(unsigned int disabled)
{
    g_nl_texture_load_enabled = disabled;
}
