/* @unit 0c0e3564-0c0e46c0 @bss 0c7fd040-0c7fd064 @fill 00 @shc 5.1r01 -macsave=1 -pic=1 -optimize=0 */

typedef struct {
    int f00;
    int f04;
    int f08;
    int f0c;
} TexDesc;

typedef struct {
    unsigned int refcnt;
    int slot_id;
} TexRef;

typedef struct {
    int f00[10];
    int f28;
    int f2c;
    int f30;
    int f34;
    int f38;
} TexSlot;

typedef struct {
    unsigned int pcw;
    unsigned int isp;
    unsigned int tsp;
    unsigned int tcw;
    unsigned int col;
    int has_alpha;
    float w;
    float h;
} SpriteRec;

typedef struct {
    short f00;
    short f02;
    int f04;
    int f08;
} PalSrc;

typedef struct {
    short bank;
    char f02;
    char f03;
    short refcnt;
    short pal_id;
} PalSlot;

typedef struct {
    int id;
    float x;
    float y;
    float z;
    float sx;
    float sy;
    float u0;
    float v0;
    float u1;
    float v1;
    int angle;
    float alpha;
    int mode;
    int flags;
} SpriteDraw;

typedef struct {
    float x;
    float y;
    float z;
} ColorScale;

extern int g_nl_texture_base_index;
extern unsigned int g_nl_material_pcw_bits;
extern unsigned int g_nl_material_tsp_bits;
extern TexRef *g_nl_texture_refs;
extern TexSlot *g_nl_texture_slots;
extern int g_nl_texture_load_enabled;
extern PalSrc *nl_material_palette_source;
extern short g_w624;
extern PalSlot *g_w638;
extern float g_6ac4;
extern float g_6ac8;
extern unsigned int g_nl_color_clamp_bits;
extern ColorScale nl_color_scale;
extern unsigned int *g_kamui_list_write_ptrs;

extern int nl_texture_slot_alloc(void);
extern int nl_texture_slot_load(TexDesc *, int, int);
extern void nl_texture_slot_finish(int);
extern int nl_palette_find_free_blocks(int, int);
extern void nl_palette_mark_blocks_used(int, int);
extern void nl_palette_store_entries(int, int, int);
extern void nl_mesh_set_texture(unsigned int *, int);
extern int kmFreeTexture(TexSlot *);
extern void nl_texture_slot_free(int);
extern void res_texture_slot_tick_release(int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);

typedef struct {
    float c[8];
} CornerTable;

extern const float k_nl_tex_sizes[8];
extern const CornerTable k_nl_sprite_corners;

static int s_err;
static short *s_id_map;
static int s_max_sprites;
static unsigned int *s_bitmap;
static SpriteRec *s_records;
static float s_inv[2];
static float s_scr[2];

void nl_set_virtual_screen(float w, float h);
void nl_sprite_record_build(SpriteRec *rec, int slot_id);
int nl_sprite_record_alloc(void);
void nl_sprite_record_free(int rec_idx);
void nl_sprite_rotate_corners(SpriteDraw *sp, float *out_x, float *out_y, float hw, float hh,
                              float sn, float cs);
unsigned int nl_sprite_pack_argb(float a, float r, float g, float b);

void nl_sprite_tables_init(void *buf, int max_sprites, int max_ids)
{
    int i;

    s_err = -1;
    if (max_sprites > max_ids) {
        s_err = 0;
        while (1) {
        }
    }
    nl_set_virtual_screen(640.0f, 480.0f);
    s_max_sprites = max_sprites;
    s_id_map = (short *)buf;
    buf = (void *)(((int)buf + max_ids * 2 + 3) & -4);
    s_bitmap = (unsigned int *)buf;
    buf = (void *)(((int)buf + ((max_sprites + 31) / 32) * 4 + 3) & -4);
    s_records = (SpriteRec *)buf;
    for (i = 0; i < max_ids; i++) {
        s_id_map[i] = -1;
    }
    for (i = 0; i < (s_max_sprites + 31) / 32; i++) {
        s_bitmap[i] = 0;
    }
}

void nl_sprite_texture_bind(TexDesc *list, int *pal_list, int index)
{
    int id;
    int rec_idx;
    int unused44;
    TexDesc *desc;
    TexSlot *slot;
    SpriteRec *rec;
    int fmt;
    int pal_id;
    int err;
    int orig_idx;

    orig_idx = index;
    id = index + g_nl_texture_base_index;
    desc = &list[orig_idx];
    index = id;
    if (g_nl_texture_refs[index].refcnt == 0) {
        g_nl_texture_refs[index].slot_id = nl_texture_slot_alloc();
    }
    g_nl_texture_refs[index].refcnt++;
    index = g_nl_texture_refs[index].slot_id;
    slot = &g_nl_texture_slots[index];
    if (s_id_map[id] == -1) {
        s_id_map[id] = nl_sprite_record_alloc();
    }
    rec_idx = s_id_map[id];
    if (slot->f2c == 0) {
        err = nl_texture_slot_load(desc, index, desc->f08);
        if (err != 0) {
            s_err = 1;
            while (1) {
            }
        }
        nl_texture_slot_finish(index);
        slot->f38 = index;
        nl_sprite_record_build(&s_records[rec_idx], index);
    } else {
    }
    slot->f2c++;
    if (pal_list != 0) {
        pal_id = pal_list[orig_idx];
        rec = &s_records[rec_idx];
        fmt = (rec->tcw >> 27) & 7;
        if (g_nl_texture_load_enabled == 0) {
            if (nl_material_palette_source != 0 && (fmt == 5 || fmt == 6) && pal_id < g_w624) {
                PalSlot *pslot = g_w638;
                PalSrc *psrc = &nl_material_palette_source[pal_id];
                int bank;
                pslot += pal_id;
                if (pslot->refcnt != 0) {
                    pslot->refcnt++;
                    bank = pslot->bank;
                } else {
                    int count;
                    pslot->f02 = (char)psrc->f02;
                    pslot->f03 = (char)((psrc->f08 + 15) >> 4);
                    pslot->refcnt = 1;
                    pslot->pal_id = (short)pal_id;
                    count = psrc->f08;
                    bank = nl_palette_find_free_blocks(psrc->f02, count);
                    if (bank >= 0) {
                        pslot->bank = (short)bank;
                        nl_palette_mark_blocks_used(bank, count);
                        nl_palette_store_entries(bank << 4, psrc->f04, count);
                    } else {
                        bank = 0;
                    }
                }
                rec->tcw = (rec->tcw & 0xf81fffff) | (bank << 21);
            }
        } else {
            if (fmt == 5 || fmt == 6) {
                int bank = pal_id;
                rec->tcw = (rec->tcw & 0xf81fffff) | (bank << 21);
            }
        }
    }
}

void nl_sprite_set_register(TexDesc *list, int *pal_list)
{
    TexDesc *p;
    int i;

    for (i = 0, p = list; p->f04 != -1; p++, i++) {
        nl_sprite_texture_bind(list, pal_list, i);
    }
}

int nl_sprite_rebind_textures(TexDesc *list)
{
    TexDesc *p;
    unsigned int pal_bits;
    int ret;
    int slot;
    int id;
    int rec_idx;

    ret = 0;
    for (p = list, id = g_nl_texture_base_index; p->f04 != -1; p++, id++) {
        slot = id;
        if (g_nl_texture_refs[slot].refcnt == 0) {
            ret = -1;
        } else {
            slot = g_nl_texture_refs[slot].slot_id;
            rec_idx = s_id_map[id];
            pal_bits = s_records[rec_idx].tcw & 0x07e00000;
            nl_mesh_set_texture(&s_records[rec_idx].pcw, slot);
            s_records[rec_idx].tcw |= pal_bits;
        }
    }
    return ret;
}

void nl_sprite_texture_release(TexDesc *list, int *pal_list, int index)
{
    int id;
    int slot_id;
    int rec_idx;
    int unused28;
    TexDesc *desc;
    int unused20;
    int err;
    SpriteRec *rec;
    int fmt;
    int pal_id;
    int orig_idx;

    orig_idx = index;
    id = index + g_nl_texture_base_index;
    desc = &list[orig_idx];
    index = id;
    if (g_nl_texture_refs[index].refcnt > 0) {
        g_nl_texture_refs[index].refcnt--;
        if (g_nl_texture_refs[index].refcnt == 0) {
            slot_id = g_nl_texture_refs[index].slot_id;
            if (g_nl_texture_slots[slot_id].f28 == 0) {
                err = kmFreeTexture(&g_nl_texture_slots[slot_id]);
                if (err != 0) {
                    s_err = 2;
                    while (1) {
                    }
                }
            }
            g_nl_texture_slots[slot_id].f2c = 0;
            g_nl_texture_slots[slot_id].f38 = -1;
            rec_idx = s_id_map[index];
            nl_texture_slot_free(slot_id);
            nl_sprite_record_free(rec_idx);
            g_nl_texture_refs[index].slot_id = -1;
            s_id_map[index] = -1;
            if (g_nl_texture_load_enabled == 0) {
                if (pal_list != 0) {
                    pal_id = pal_list[orig_idx];
                    rec = &s_records[rec_idx];
                    fmt = (rec->tcw >> 27) & 7;
                    if (nl_material_palette_source != 0 && (fmt == 5 || fmt == 6)) {
                        res_texture_slot_tick_release(pal_id);
                    }
                }
            }
        }
    }
}

void nl_sprite_set_release(TexDesc *list, int *pal_list)
{
    TexDesc *p;
    int i;

    for (i = 0, p = list; p->f04 != -1; p++, i++) {
        nl_sprite_texture_release(list, pal_list, i);
    }
}

void nl_set_virtual_screen(float w, float h)
{
    s_inv[0] = 1.0f / w;
    s_inv[1] = 1.0f / h;
    s_scr[0] = w;
    s_scr[1] = h;
}

void nl_get_virtual_screen(float *w, float *h)
{
    *w = s_scr[0];
    *h = s_scr[1];
}

void nl_sprite_draw(SpriteDraw *sp)
{
    float inv_z;
    float hw;
    float hh;
    SpriteRec *rec;
    float vx[4];
    float vy[4];
    float sn;
    float cs;
    int depth_mode;
    float u0;
    float u1;
    float v0;
    float v1;
    int is_trans;
    float alpha;
    int rec_idx;
    unsigned int u0_bits;
    unsigned int u1_bits;
    unsigned int v0_bits;
    unsigned int v1_bits;
    union {
        float f;
        unsigned int i;
    } tmp;

    if ((rec_idx = s_id_map[sp->id]) == -1) {
        return;
    }
    rec = &s_records[rec_idx];
    switch (sp->mode) {
    default:
        alpha = sp->alpha;
        is_trans = 0;
        if (alpha < 1.0f || rec->has_alpha != 0) {
            is_trans = 1;
        }
        break;
    case 0:
        is_trans = 0;
        break;
    case 2:
        alpha = sp->alpha;
        is_trans = 1;
        break;
    }
    hw = rec->w * sp->sx * 0.5f;
    hh = rec->h * sp->sy * 0.5f;
    inv_z = 1.0f / sp->z;
    sn = math_sin_angle16(sp->angle);
    cs = math_cos_angle16(sp->angle);
    nl_sprite_rotate_corners(sp, vx, vy, hw, hh, sn, cs);
    {
        float sx = s_inv[0] * g_6ac4;
        float sy = s_inv[1] * g_6ac8;
        int i;
        for (i = 0; i < 4; i++) {
            vx[i] *= sx;
            vy[i] *= sy;
        }
    }
    rec->pcw &= 0xf8fcffff;
    rec->isp &= 0x1fffffff;
    rec->tsp &= 0x03278fff;
    if (sp->flags & 0x800) {
    } else {
        rec->tsp |= 0x00800000;
    }
    if (sp->flags & 0x1000) {
        rec->tsp |= 0x2000;
    }
    if (sp->flags & 0x10000) {
        rec->tsp |= 0x1000;
    }
    depth_mode = (sp->flags >> 8) & 7;
    if (depth_mode == 0) {
        depth_mode = 4;
    }
    rec->isp |= depth_mode << 29;
    if (is_trans != 0) {
        rec->pcw |= 0x02000000;
        rec->tsp |= ((g_nl_color_clamp_bits ^ 0xfc) << 24) | 0x00100000;
    } else {
        rec->tsp |= 0x20080000;
        alpha = 1.0f;
    }
    if (sp->flags & 0x2000) {
        rec->col = nl_sprite_pack_argb(alpha, nl_color_scale.x, nl_color_scale.y, nl_color_scale.z);
    } else {
        rec->col = nl_sprite_pack_argb(alpha, 1.0f, 1.0f, 1.0f);
    }
    {
        int flip = sp->flags & 0x30;
        u0 = sp->u0;
        u1 = sp->u1;
        if (flip & 0x10) {
            u0 = 1.0f - u0;
            u1 = 1.0f - u1;
        }
        v0 = sp->v0;
        v1 = sp->v1;
        if (flip & 0x20) {
        } else {
            v0 = 1.0f - v0;
            v1 = 1.0f - v1;
        }
    }
    switch (sp->flags & 0xc000) {
    case 0x8000:
        rec->pcw |= 0x00020000;
        break;
    case 0xc000:
        rec->pcw |= 0x00030000;
        break;
    }
    tmp.f = u0;
    u0_bits = tmp.i & 0xffff0000;
    tmp.f = u1;
    u1_bits = tmp.i & 0xffff0000;
    tmp.f = v0;
    v0_bits = tmp.i >> 16;
    tmp.f = v1;
    v1_bits = tmp.i >> 16;
    {
        unsigned int *sq;
        int list_idx;
        unsigned int *qacr;

        list_idx = is_trans ? 2 : 0;
        sq = (unsigned int *)g_kamui_list_write_ptrs[list_idx];
        qacr = (unsigned int *)0xff000038;
        *(qacr + 1) = *qacr = (unsigned int)sq >> 24;
        sq = (unsigned int *)(((unsigned int)sq & 0x03ffffff) | 0xe0000000);
        sq[0] = rec->pcw | g_nl_material_pcw_bits;
        sq[1] = rec->isp;
        sq[2] = rec->tsp | g_nl_material_tsp_bits;
        sq[3] = rec->tcw;
        sq[4] = rec->col;
        _builtin_prefetch(sq);
        sq += 8;
        sq[0] = 0xffffffff;
        sq[1] = ((unsigned int *)vx)[0];
        sq[2] = ((unsigned int *)vy)[0];
        ((float *)sq)[3] = inv_z;
        sq[4] = ((unsigned int *)vx)[1];
        sq[5] = ((unsigned int *)vy)[1];
        ((float *)sq)[6] = inv_z;
        sq[7] = ((unsigned int *)vx)[2];
        sq[8] = ((unsigned int *)vy)[2];
        ((float *)sq)[9] = inv_z;
        sq[10] = ((unsigned int *)vx)[3];
        sq[11] = ((unsigned int *)vy)[3];
        sq[12] = 0x53500000 | rec_idx;
        sq[13] = u0_bits | v0_bits;
        sq[14] = u1_bits | v0_bits;
        sq[15] = u1_bits | v1_bits;
        _builtin_prefetch(sq);
        sq += 8;
        _builtin_prefetch(sq);
        sq += 8;
        g_kamui_list_write_ptrs[list_idx] =
            (g_kamui_list_write_ptrs[list_idx] & 0xfc000000) | ((unsigned int)sq & 0x03ffffff);
    }
}

int nl_material_set_palette(TexDesc *list, int *pal_list, int index, int new_pal)
{
    int orig_idx;
    int id;
    int rec_idx;
    int pal_id;
    int fmt;
    int old_pal;
    SpriteRec *rec;

    if (pal_list == 0) {
        return -1;
    }
    orig_idx = index;
    id = index + g_nl_texture_base_index;
    index = id;
    rec_idx = s_id_map[id];
    old_pal = pal_id = pal_list[orig_idx];
    rec = &s_records[rec_idx];
    fmt = (rec->tcw >> 27) & 7;
    if (nl_material_palette_source != 0 && (fmt == 5 || fmt == 6)) {
        res_texture_slot_tick_release(pal_id);
        pal_id = new_pal;
        if (pal_id < g_w624) {
            PalSlot *pslot = g_w638;
            PalSrc *psrc = &nl_material_palette_source[pal_id];
            int bank;
            pslot += pal_id;
            if (pslot->refcnt != 0) {
                pslot->refcnt++;
                bank = pslot->bank;
            } else {
                int count;
                pslot->f02 = (char)psrc->f02;
                pslot->f03 = (char)((psrc->f08 + 15) >> 4);
                pslot->refcnt = 1;
                pslot->pal_id = (short)pal_id;
                count = psrc->f08;
                bank = nl_palette_find_free_blocks(psrc->f02, count);
                if (bank >= 0) {
                    pslot->bank = (short)bank;
                    nl_palette_mark_blocks_used(bank, count);
                    nl_palette_store_entries(bank << 4, psrc->f04, count);
                } else {
                    bank = 0;
                }
            }
            rec->tcw = (rec->tcw & 0xf81fffff) | (bank << 21);
        }
    }
    return old_pal;
}

void nl_sprite_rotate_corners(SpriteDraw *sp, float *out_x, float *out_y, float hw, float hh,
                              float sn, float cs)
{
    register float hw_cs = hw * cs;
    register float hh_sn = hh * sn;
    register float hw_sn = hw * sn;
    register float hh_cs = hh * cs;
    CornerTable corners;
    register int i;
    register float *p;
    register float cx;
    register float cy;

    corners = k_nl_sprite_corners;
    p = (float *)&corners;

    if ((sp->flags & 15) == 0) {
        cx = 1.0f;
        cy = 1.0f;
    } else {
        cx = (float)(sp->flags & 3);
        cy = (float)((sp->flags >> 2) & 3);
    }
    for (i = 0; i < 4; i++) {
        register float dx = *p++;
        register float dy = *p++;
        register float x;
        register float y;
        dx -= cx;
        dy -= cy;
        x = sp->x;
        y = sp->y;
        if (dx != 0.0f) {
            x += dx * hw_cs;
            y += -(dx * hw_sn);
        }
        if (dy != 0.0f) {
            x += dy * hh_sn;
            y += dy * hh_cs;
        }
        *out_x++ = x;
        *out_y++ = y;
    }
}

unsigned int nl_sprite_pack_argb(float a, float r, float g, float b)
{
    register unsigned int ia;
    register unsigned int ir;
    register unsigned int ig;
    register unsigned int ib;

    a *= 255.0f;
    r *= 255.0f;
    g *= 255.0f;
    b *= 255.0f;
    ia = (unsigned int)a;
    ir = (unsigned int)r;
    ig = (unsigned int)g;
    ib = (unsigned int)b;
    if (ia < 0)
        ia = 0;
    if (ia > 255)
        ia = 255;
    if (ir < 0)
        ir = 0;
    if (ir > 255)
        ir = 255;
    if (ig < 0)
        ig = 0;
    if (ig > 255)
        ig = 255;
    if (ib < 0)
        ib = 0;
    if (ib > 255)
        ib = 255;
    ia <<= 8;
    ia |= ir;
    ia <<= 8;
    ia |= ig;
    ia <<= 8;
    ia |= ib;
    return ia;
}

void nl_sprite_record_build(SpriteRec *rec, int slot_id)
{
    int fmt;

    rec->pcw = 0xa0000009;
    rec->isp = 0;
    rec->tsp = 0x4c0;
    rec->tcw = 0;
    nl_mesh_set_texture(&rec->pcw, slot_id);
    fmt = (rec->tcw >> 27) & 7;
    rec->has_alpha = 0;
    switch (fmt) {
    case 0:
    case 2:
    case 5:
    case 6:
        rec->has_alpha = 1;
    }
    rec->w = k_nl_tex_sizes[(rec->tsp >> 3) & 7];
    rec->h = k_nl_tex_sizes[rec->tsp & 7];
}

int nl_sprite_record_alloc(void)
{
    int word;
    int bit;
    unsigned int val;
    unsigned int mask;

    for (word = 0; word < (s_max_sprites + 31) / 32; word++) {
        val = s_bitmap[word];
        if (val != 0xffffffff) {
            bit = 0;
            mask = 1;
            while (1) {
                if ((val & mask) == 0) {
                    s_bitmap[word] |= mask;
                    return (word << 5) + bit;
                }
                mask <<= 1;
                bit++;
            }
        }
    }
    return -1;
}

void nl_sprite_record_free(int rec_idx)
{
    int word;
    unsigned int mask;

    mask = 1 << (rec_idx & 31);
    word = rec_idx >> 5;
    s_bitmap[word] &= ~mask;
}
