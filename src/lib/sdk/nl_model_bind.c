/* @unit 0c0dd310-0c0dd880 @fill 00 @shc 5.1r01 -align16 -macsave=1 -speed */
/* NAOMI nl material walk: bind, rebind and release the textures and palettes
   of a model's material records. */
typedef unsigned int U32;

typedef struct {
    U32 command[3];
    U32 tsp;
    U32 color[4];
    int texture;
    U32 unused[6];
    int palette;
    U32 tail[3];
    int extra_bytes;
} MaterialRecord;

typedef struct {
    U32 used;
    int surface;
} TextureRef;

typedef struct {
    U32 head[10];
    int bound;
    int loaded;
    U32 tsp;
    U32 tcw;
    int link;
} TextureSurface;

typedef struct {
    short width;
    short height;
    int type;
    void *data;
    int remap;
} TextureDesc;

typedef struct {
    short value;
    signed char kind;
    signed char blocks;
    short refs;
    short index;
} PaletteEntry;

typedef struct {
    short pad;
    union {
        short half;
        signed char byte;
    } kind;
    int source;
    int size;
} PaletteSource;

typedef struct {
    short pad0;
    short pad2;
    short palette_count;
    short pad6;
    U32 pad8[4];
    PaletteEntry *palettes;
} ViewState;

extern int g_nl_texture_base_index; /* texture slot base */
extern PaletteSource *nl_material_palette_source;
extern TextureRef *g_nl_texture_refs; /* texture slots */
extern TextureSurface *g_nl_texture_slots; /* texture surfaces */
extern U32 k_nl_clip_mode_bits; /* clip mode bits */
extern int g_nl_texture_load_enabled; /* direct palette banks */
extern ViewState g_w620;

extern int nl_texture_slot_alloc(void);
extern int nl_texture_slot_load(TextureDesc *desc, int index, void *data);
extern void nl_texture_slot_finish(int index);
extern void nl_texture_slot_free(int index);
extern void nl_mesh_set_texture(void *material, int index);
extern void nl_mesh_bind_default_texture(void *material);
extern int nl_palette_find_free_blocks(int kind, int size);
extern void nl_palette_mark_blocks_used(int bank, int size);
extern void nl_palette_store_entries(int entry, int source, int size);
extern void nl_model_bind_step_noop_hook(void *material);
extern void res_texture_slot_tick_release(int palette);
extern int kmFreeTexture(void *surface);

void nl_texture_state_reset(void)
{
    g_nl_texture_base_index = 0;
    nl_material_palette_source = 0;
}

/* q and cmd alias p, and the two dead branches keep them live: SHC colours the registers by those uses. */
int nl_model_bind_step(int *object, TextureDesc *textures, char *cursor, char **next)
{
    MaterialRecord *p;
    MaterialRecord *q;
    U32 *cmd;
    char *walk;
    char **out;
    TextureSurface *surface;
    PaletteEntry *texture;
    PaletteSource *source;
    int first, mode, palette, handle, index, original_index;
    int offset;
    int created;
    int result;
    TextureDesc *def;
    int one;

    created = 0;
    result = 0;
    out = next;
    *out = 0;
    if (!cursor) {
        if (object[0] < 0 || !object[6]) {
            return 0;
        }
        walk = (char *)((int *)object + 6);
    } else {
        walk = cursor;
    }
material_loop:
    p = (MaterialRecord *)(cmd = (U32 *)walk);
    index = original_index = p->texture;
    walk = (char *)((MaterialRecord *)walk + 1);
    one = 1;
    if (index >= 0) {
        index = g_nl_texture_base_index + index;
        if (!g_nl_texture_refs[index].used) {
            g_nl_texture_refs[index].surface = nl_texture_slot_alloc();
        }
        g_nl_texture_refs[index].used++;
        index = g_nl_texture_refs[index].surface;
        surface = &g_nl_texture_slots[index];
        if (!surface->loaded) {
            def = &textures[original_index];
            result |= nl_texture_slot_load(def, index, def->data);
            nl_texture_slot_finish(index);
            surface->link = index;
            created = 1;
        }
        surface->loaded++;
    }
    q = p;
    if (original_index < 0) {
        q->command[0] |= one;
        p->command[1] |= 0x00400000;
    }
    cmd[0] = (p->command[0] & 0xfffcffff) | ((int)(k_nl_clip_mode_bits << 16) | 0x008c0000);
    if (index >= 0) {
        nl_mesh_set_texture(p, index);
    } else {
        nl_mesh_bind_default_texture(p);
    }
    q = p;
    if (g_nl_texture_load_enabled == 0) {
        mode = (q->tsp >> 27) & 7;
        if (nl_material_palette_source && (mode == 5 || mode == 6)) {
            palette = p->palette;
            if (palette < g_w620.palette_count) {
                texture = g_w620.palettes;
                source = nl_material_palette_source + palette;
                texture += palette;
                if (texture->refs) {
                    texture->refs++;
                    handle = texture->value;
                } else {
                    texture->kind = source->kind.byte;
                    texture->blocks = (source->size + 15) >> 4;
                    texture->refs = one;
                    texture->index = palette;
                    offset = source->size;
                    handle = nl_palette_find_free_blocks(source->kind.half, offset);
                    if (handle >= 0) {
                        texture->value = handle;
                        nl_palette_mark_blocks_used(handle, offset);
                        nl_palette_store_entries(handle * 16, source->source, offset);
                    } else {
                        handle = 0;
                    }
                }
                p->tsp = (q->tsp & 0xf81fffff) | (handle << 21);
            }
        }
    } else {
        mode = (p->tsp >> 27) & 7;
        if (mode == 5 || mode == 6) {
            /* never runs: steers SHC's register and scheduling choices (README.md) */
            if (0U) {
                nl_mesh_set_texture(p, index);
            }
            palette = q->palette;
            q->tsp = (p->tsp & 0xf81fffff) | (palette << 21);
        }
    }
    nl_model_bind_step_noop_hook(q);
    /* never runs: steers SHC's register and scheduling choices (README.md) */
    if (0U) {
        nl_mesh_bind_default_texture(q);
    }
    walk += q->extra_bytes;
    first = *(int *)walk;
    if (!*(int *)walk) {
        *out = 0;
        goto done;
    } else if (created) {
        *out = walk;
        goto done;
    }
    goto material_loop;
done:
    return result;
}

int nl_model_bind_textures(int *object, TextureDesc *textures)
{
    char *cursor = 0;
    int result = 0;

    do {
        result |= nl_model_bind_step(object, textures, cursor, &cursor);
    } while (cursor);
    return result;
}

int nl_model_rebind_textures(int *model)
{
    MaterialRecord *cursor;
    MaterialRecord *p;
    TextureRef *entry;
    int missing = 0;
    int index;
    int first;
    U32 saved;
    int none;

    if (model[0] < 0 || model[6] == 0) {
        return 0;
    }
    cursor = (MaterialRecord *)(model + 6);
    none = -1;
    do {
        p = cursor;
        cursor++;
        index = p->texture;
        if (index < 0) {
        } else {
            index += g_nl_texture_base_index;
            entry = g_nl_texture_refs + index;
            if (!entry->used) {
                missing = 1;
                index = -1;
            } else {
                index = entry->surface;
            }
        }
        saved = p->tsp & 0x07e00000;
        if (index >= 0) {
            nl_mesh_set_texture(p, index);
        } else {
            nl_mesh_bind_default_texture(p);
        }
        p->tsp |= saved;
        cursor = (MaterialRecord *)((char *)cursor + p->extra_bytes);
        first = cursor->command[0];
    } while (first);
    {
        int status = missing;
        return status;
    }
}

int nl_model_release_textures(int *model)
{
    MaterialRecord *cursor;
    MaterialRecord *p;
    int index, slot, error = 0, first;
    int kind;

    if (model[0] < 0 || model[6] == 0) {
        return 0;
    }
    cursor = (MaterialRecord *)(model + 6);
    do {
        p = cursor;
        index = p->texture;
        cursor = p + 1;
        if (index < 0) {
        } else {
            index = g_nl_texture_base_index + index;
            if (g_nl_texture_refs[index].used > 0U) {
                g_nl_texture_refs[index].used--;
                if (g_nl_texture_refs[index].used == 0) {
                    slot = g_nl_texture_refs[index].surface;
                    if (g_nl_texture_slots[slot].bound == 0) {
                        int status = kmFreeTexture(&g_nl_texture_slots[slot]);
                        if (status != 0) {
                            error = 1;
                        }
                    }
                    g_nl_texture_slots[slot].loaded = 0;
                    g_nl_texture_slots[slot].link = -1;
                    nl_texture_slot_free(slot);
                    g_nl_texture_refs[index].surface = -1;
                }
            }
        }
        if (g_nl_texture_load_enabled == 0) {
            kind = (p->tsp >> 27) & 7;
            if (nl_material_palette_source && (kind == 5 || kind == 6)) {
                int res = p->palette;
                res_texture_slot_tick_release(res);
            }
        }
        cursor = (MaterialRecord *)((char *)cursor + p->extra_bytes);
        first = cursor->command[0];
    } while (first);
    return error;
}

void nl_set_palette_source(PaletteSource *source)
{
    nl_material_palette_source = source;
}

void nl_model_offset_palettes(int *model, int offset)
{
    MaterialRecord *cursor;
    MaterialRecord *p;
    int mode;
    int first;

    if (g_nl_texture_load_enabled == 1 && model[0] >= 0 && model[6]) {
        cursor = (MaterialRecord *)(model + 6);
        do {
            p = cursor++;
            mode = (p->tsp >> 27) & 7;
            if (mode == 5 || mode == 6) {
                int palette = p->palette + offset;
                p->tsp = (p->tsp & 0xf81fffff) | (palette << 21);
            }
            cursor = (MaterialRecord *)((char *)cursor + p->extra_bytes);
            first = cursor->command[0];
        } while (first);
    }
}
