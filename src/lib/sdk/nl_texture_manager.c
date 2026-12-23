/* @unit 0c0dd880-0c0ddf30 @fill 00 @shc 5.1r01 -align16 -macsave=1 */
/* NAOMI nl texture slot manager: surface table, slot bitmap and TSP/TCW words. */
typedef struct {
    unsigned int size;
    unsigned int category;
    unsigned int type;
    unsigned int width;
    unsigned int height;
    unsigned int texture_size;
    unsigned int flags;
    unsigned int addr;
    unsigned int pad20[2];
    int bound;
    int loaded;
    unsigned int tsp;
    unsigned int tcw;
    int link;
} TexSurface;

typedef struct {
    int used;
    int surface;
} TexSlot;

typedef struct {
    unsigned int head[2];
    unsigned int tsp;
    unsigned int tcw;
} TexContext;

typedef struct {
    short width;
    short height;
    int type;
    void *data;
} TexDesc;

typedef struct {
    unsigned int pad[2];
    void *data;
    unsigned int pad2;
} TexRef;

extern int g_nl_texture_base_index;
extern TexSlot *g_nl_texture_refs;
extern unsigned int *g_nl_texture_slot_mask;
extern TexSurface *g_nl_texture_slots;
extern int g_nl_texture_surface_count;
extern int g_nl_texture_load_count;
extern int g_nl_texture_slot_mask_words;
extern int g_nl_texture_slot_count;
extern TexSurface g_nl_default_texture_surface;
extern TexDesc k_nl_default_texture_desc;

extern int kmCreateTextureSurface(TexSurface *, int, int, int);
extern int kmLoadTexture(TexSurface *, void *, int, int);
extern int kmFreeTexture(TexSurface *);
extern int kmGetFreeTextureMem(int *, int *);
extern void kmGarbageCollectTexture(void);

int nl_texture_size_code(int n);
void nl_texture_surfaces_init(TexSurface *s, int count);
void nl_texture_surfaces_free_all(void);
void nl_texture_surface_words(TexSurface *s);

int nl_texture_slot_load(TexDesc *desc, int index, void *data)
{
    TexSurface *s;
    int r;
    TexSurface *q;
    void *t;

    s = &g_nl_texture_slots[index];
    g_nl_texture_load_count++;
    r = kmCreateTextureSurface(s, desc->width, desc->height, desc->type);
    s->bound = r;
    if (!r) {
        t = data;
        q = &g_nl_texture_slots[index];
        /* compiles to nothing; ends the block so SHC picks r3 for the call address */
        if (0U) {
            q = 0;
        }
        kmLoadTexture(q, t, 0, 0);
        return 0;
    }
    return 1;
}

void nl_texture_tables_init(TexSurface *buf, int count, int nslots)
{
    int i;
    TexSlot *slots;

    count++;
    nslots++;
    nl_texture_surfaces_init(buf, count);
    slots = (TexSlot *)&buf[count] + 1;
    g_nl_texture_refs = slots;
    g_nl_texture_slot_mask = (unsigned int *)(slots + nslots);
    g_nl_texture_slot_mask_words = (nslots + 31) / 32;
    g_nl_texture_slot_count = --nslots;
    for (i = -1; i < g_nl_texture_slot_count; i++) {
        g_nl_texture_refs[i].used = 0;
        g_nl_texture_refs[i].surface = -1;
    }
    for (i = 0; i < g_nl_texture_slot_mask_words; i++)
        g_nl_texture_slot_mask[i] = 0;
    g_nl_texture_base_index = 0;
}

void nl_texture_manager_reset(void)
{
    int i;

    nl_texture_surfaces_free_all();
    if (g_nl_texture_slot_count) {
        for (i = -1; i < g_nl_texture_slot_count; i++) {
            g_nl_texture_refs[i].used = 0;
            g_nl_texture_refs[i].surface = -1;
        }
        for (i = 0; i < g_nl_texture_slot_mask_words; i++)
            g_nl_texture_slot_mask[i] = 0;
    }
}

void nl_texture_set_slot_base(int base)
{
    g_nl_texture_base_index = base;
}

int nl_texture_slot_load_data(int slot, void *data)
{
    TexSurface *s;

    if (slot >= 0)
        slot += g_nl_texture_base_index;
    if (!g_nl_texture_refs[slot].used)
        return 0;
    slot = g_nl_texture_refs[slot].surface;
    s = &g_nl_texture_slots[slot];
    if (s->bound)
        return 0;
    slot = kmLoadTexture(s, data, 0, 0);
    if (slot)
        return 0;
    return 1;
}

void nl_texture_slot_load_list_entry(int slot, TexRef *list, int index)
{
    nl_texture_slot_load_data(slot, list[index].data);
}

int nl_texture_slot_read_back(int slot, unsigned int *dst)
{
    TexSurface *s;
    unsigned int *src;
    int n, i;

    if (slot >= 0)
        slot += g_nl_texture_base_index;
    if (!g_nl_texture_refs[slot].used)
        return 0;
    slot = g_nl_texture_refs[slot].surface;
    if (g_nl_texture_slots[slot].bound)
        return 0;
    s = &g_nl_texture_slots[slot];
    {
        unsigned int *d = dst;
        src = (unsigned int *)(s->addr + 0xa4000000);
        n = s->height * s->width;
        for (i = 0; i < n; i += 2)
            *d++ = *src++;
    }
    return 1;
}

int nl_texture_free_memory_total(void)
{
    int size, block;

    kmGetFreeTextureMem(&size, &block);
    return size;
}

int nl_texture_free_memory_max_block(void)
{
    int size, block;

    kmGetFreeTextureMem(&block, &size);
    return size;
}

int nl_texture_slot_alloc(void)
{
    int i, j;
    unsigned int bit;
    int word;

    for (i = 0; i < g_nl_texture_slot_mask_words; i++) {
        word = g_nl_texture_slot_mask[i];
        if (word != 0xffffffff) {
            for (j = 0, bit = 1;; bit <<= 1, j++) {
                if (!(word & bit)) {
                    g_nl_texture_slot_mask[i] |= bit;
                    return i * 32 + j;
                    break;
                }
            }
        }
    }
    return -1;
}

void nl_texture_slot_free(int n)
{
    unsigned int bit;

    if (n >= 0) {
        bit = 1 << (n & 31);
        n >>= 5;
        g_nl_texture_slot_mask[n] &= ~bit;
    }
}

void nl_texture_slot_apply_params(TexContext *c, int slot)
{
    TexSurface *s;
    int index;
    unsigned int tsp, tcw;

    index = g_nl_texture_refs[slot].surface;
    tsp = c->tsp;
    tsp &= ~63;
    tcw = 0;
    s = &g_nl_texture_slots[index];
    tsp |= s->tsp;
    tcw |= s->tcw;
    c->tsp = tsp;
    c->tcw = tcw;
}

void nl_texture_surfaces_compact(void)
{
    TexSurface *s;
    int i;

    kmGarbageCollectTexture();
    s = g_nl_texture_slots;
    for (i = 0; i < g_nl_texture_surface_count; i++, s++) {
        if (!s->bound)
            nl_texture_surface_words(s);
    }
}

int nl_texture_size_code(int n)
{
    if (n == 8)
        n = 0;
    else if (n == 16)
        n = 1;
    else if (n == 32)
        n = 2;
    else if (n == 64)
        n = 3;
    else if (n == 128)
        n = 4;
    else if (n == 256)
        n = 5;
    else if (n == 512)
        n = 6;
    else if (n == 1024)
        n = 7;
    return n;
}

void nl_mesh_set_texture(TexContext *c, int index)
{
    TexSurface *s;
    unsigned int tsp, tcw;

    tsp = c->tsp;
    tsp &= ~63;
    tcw = 0;
    s = &g_nl_texture_slots[index];
    tsp |= s->tsp;
    tcw |= s->tcw;
    c->tsp = tsp;
    c->tcw = tcw;
}

void nl_texture_surfaces_init(TexSurface *s, int count)
{
    int i;

    g_nl_texture_slots = s;
    g_nl_texture_surface_count = count;
    g_nl_texture_load_count = 0;
    g_nl_texture_base_index = 0;
    for (i = 0; i < count; i++, s++) {
        s->bound = -1;
        s->loaded = 0;
        s->link = -1;
    }
}

void nl_texture_surface_words(TexSurface *s)
{
    TexSurface *d = s;
    unsigned int uv;

    uv = nl_texture_size_code(d->width) << 3;
    uv = (uv & ~7) | nl_texture_size_code(d->height);
    s->tsp = uv;
    uv = ((d->flags & 1) << 31) | ((d->flags & 8) << 27) |
         (d->type & 0x38000000) | ((~d->flags & 4) << 24) |
         ((d->flags & 16) << 21) | (d->addr >> 3);
    s->tcw = uv;
}

void nl_texture_slot_finish(int index)
{
    TexSurface *s = &g_nl_texture_slots[index];

    if (!s->bound) {
        nl_texture_surface_words(s);
    } else {
        s->tsp = g_nl_default_texture_surface.tsp;
        s->tcw = g_nl_default_texture_surface.tcw;
    }
}

void nl_texture_surfaces_free_all(void)
{
    TexSurface *s;
    int i;

    s = g_nl_texture_slots;
    for (i = 0; i < g_nl_texture_surface_count; s++, i++) {
        if (s->loaded && !s->bound)
            kmFreeTexture(s);
    }
    s = g_nl_texture_slots;
    for (i = 0; i < g_nl_texture_surface_count; i++, s++) {
        s->bound = -1;
        s->loaded = 0;
        s->link = -1;
    }
    g_nl_texture_base_index = 0;
    g_nl_texture_load_count = 0;
}

void nl_texture_create_default(void)
{
    kmCreateTextureSurface(&g_nl_default_texture_surface, k_nl_default_texture_desc.width,
                           k_nl_default_texture_desc.height, k_nl_default_texture_desc.type);
    kmLoadTexture(&g_nl_default_texture_surface, k_nl_default_texture_desc.data, 0, 0);
    nl_texture_surface_words(&g_nl_default_texture_surface);
}

void nl_mesh_bind_default_texture(TexContext *c)
{
    unsigned int tsp, tcw;

    tsp = c->tsp;
    tsp &= ~63;
    tcw = c->tcw;
    tcw &= 0xf8000000;
    tsp |= g_nl_default_texture_surface.tsp;
    tcw |= g_nl_default_texture_surface.tcw;
    c->tsp = tsp;
    c->tcw = tcw;
}
