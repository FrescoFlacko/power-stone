/* same module (helpers) (0c0dd880-0c0ddf30) */

int kmCreateTextureSurface(int, int, int, int);
int kmLoadTexture(int, int, int, int);
void nl_texture_surfaces_init(int, int);
struct at_0_int { int value; };
struct at_4_int { char pad[0x4]; int value; };
int nl_texture_surfaces_free_all(void);
int kmGetFreeTextureMem(int, int);
struct o0_short { short v; };
struct o2_short { char p[0x2]; short v; };
struct o4_int { char p[0x4]; int v; };
struct o8_int { char p[0x8]; int v; };
int nl_texture_surface_words(int);
struct o0_int { int v; };
int kmGarbageCollectTexture(void);

int nl_texture_slot_load_data(int a4, int a5);

int nl_texture_slot_load(int a4, int a5, int a6)
{
    register int t0;
    register int t1;

    t0 = *(int *)0xC7FC4F0;
    *(unsigned int *)0xC7FD488 = ((*(int *)0xC7FD488) + 0x1);
    t1 = kmCreateTextureSurface(((a5 * 0x3C) + t0), (*(short *)((a4 + 0x0))), (*(short *)((a4 + 0x2))), (*(int *)((a4 + 0x4))));
    *(unsigned int *)((((a5 * 0x3C) + t0) + 0x28)) = t1;
    t0 = 0x1;
    if (t1 == 0) {
        kmLoadTexture(((a5 * 0x3C) + (*(int *)0xC7FC4F0)), a6, 0x0, 0x0);
        t0 = 0x0;
    }
    return t0;
}

void nl_texture_tables_init(int base, int row_max, int col_max)
{
    int rows, cols, idx, word_idx;

    rows = row_max + 1;
    cols = col_max + 1;
    nl_texture_surfaces_init(base, rows);
    *(int *)0xC7F87C8 = base + rows * 60 + 8;
    *(int *)0xC7F87CC = *(int *)0xC7F87C8 + cols * 8;
    *(int *)0xC3468E4 = (cols + 31) / 32;
    *(int *)0xC3468E0 = cols - 1;
    for (idx = -1; idx < *(int *)0xC3468E0; idx++) {
        ((int *)*(int *)0xC7F87C8)[2 * idx] = 0;
        ((int *)*(int *)0xC7F87C8)[2 * idx + 1] = -1;
    }
    for (word_idx = 0; word_idx < *(int *)0xC3468E4; word_idx++)
        ((int *)*(int *)0xC7F87CC)[word_idx] = 0;
    *(int *)0xC7FD490 = 0;
}

int nl_texture_manager_reset(void)
{
    register int result;
    register int off;
    register int idx;
    register int tmp;

    nl_texture_surfaces_free_all();
    result = 0xC3468E0;
    if (((((struct at_0_int *)0xC3468E0)->value)) != 0) {
        off = 0xFFFFFFF8;
        idx = 0xFFFFFFFF;
        for (;;) {
            if ((int)idx >= (int)((((struct at_0_int *)0xC3468E0)->value))) {
                break;
            }
            idx = (idx + 0x1);
            *(unsigned int *)(((((((struct at_0_int *)0xC7F87C8)->value)) + off) + 0x0)) = 0x0;
            tmp = ((((struct at_0_int *)0xC7F87C8)->value));
            tmp = (tmp + off);
            off = (off + 0x8);
            *(unsigned int *)((tmp + 0x4)) = 0xFFFFFFFF;
        }
        off = 0xC3468E0;
        idx = 0x0;
        tmp = 0x0;
        for (;;) {
            if ((int)tmp >= (int)((((struct at_4_int *)0xC3468E0)->value))) {
                break;
            }
            off = ((((struct at_4_int *)0xC7F87C8)->value));
            tmp = (tmp + 0x1);
            *(unsigned int *)((idx + off)) = 0x0;
            idx = (idx + 0x4);
        }
        result = off;
    }
    return result;
}

void nl_texture_set_slot_base(int a4)
{
    *(unsigned int *)0xC7FD490 = a4;
}

int nl_texture_slot_load_data(int a4, int a5)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;
    register int t4;

    t0 = a4;
    if ((int)a4 >= 0) {
        t0 = (a4 + (*(int *)0xC7FD490));
    }
    t1 = *(int *)0xC7F87C8;
    t2 = 0x0;
    if ((*(int *)(((((t0 << 2) << 1) + t1) + 0x0))) != 0) {
        t3 = *(int *)(((((t0 << 2) << 1) + t1) + 0x4));
        t0 = *(int *)0xC7FC4F0;
        t1 = 0x0;
        if ((*(int *)((((t3 * 0x3C) + t0) + 0x28))) == 0) {
            t4 = kmLoadTexture(((t3 * 0x3C) + t0), a5, 0x0, 0x0);
            t0 = 0x1;
            if (t4 != 0) {
                t0 = 0x0;
            }
            t1 = t0;
        }
        t2 = t1;
    }
    return t2;
}

int nl_texture_slot_load_list_entry(int a4, int a5, int a6)
{
    return nl_texture_slot_load_data(a4, (*(int *)(((((a6 << 2) << 2) + a5) + 0x8))));
}

int nl_texture_free_memory_total(void)
{
    int stk[2];

    kmGetFreeTextureMem(((int)stk + 0), (((int)stk + 0) + 0x4));
    return (*(int *)(((int)stk + 0)));
}

int nl_texture_free_memory_max_block(void)
{
    int stk[2];

    kmGetFreeTextureMem((((int)stk + 0) + 0x4), ((int)stk + 0));
    return (*(int *)(((int)stk + 0)));
}

int nl_texture_slot_alloc(void)
{
    register int t0;
    register int t1;
    register int t2;
    register int t3;
    register int t8;
    int t9;
    register int t10;
    register int t12;

    t0 = 0x0;
    t1 = 0x0;
    t2 = 0x0;
    t3 = 0x0;
    for (;;) {
        if ((int)t1 >= (int)(*(int *)0xC3468E4)) {
            return 0xFFFFFFFF;
        }
        t8 = *(int *)((t2 + (*(int *)0xC7F87CC)));
        if (t8 != -1) {
            break;
        }
        t3 = (t3 + 0x4);
        t2 = (t2 + 0x4);
        t1 = (t1 + 0x1);
        t0 = (t0 + 0x20);
    }
    t9 = 0x1;
    t10 = 0x0;
    for (;;) {
        if ((t8 & t9) == 0) {
            break;
        }
        t9 = (t9 << 1);
        t10 = (t10 + 0x1);
    }
    t12 = *(int *)0xC7F87CC;
    *(unsigned int *)((t3 + t12)) = ((*(int *)((t3 + t12))) | t9);
    return (t0 + t10);
}

int nl_texture_slot_free(int a4, int a5)
{
    register int t2;

    if ((int)a4 >= 0) {
        t2 = *(int *)0xC7F87CC;
        *(unsigned int *)(((((int)a4 >> 5) << 2) + t2)) = ((*(int *)(((((int)a4 >> 5) << 2) + t2))) & (~((int)0x1 << (int)(0x1F & a4))));
    }
    return t2;
}

int nl_texture_surfaces_compact(void)
{
    register int t2;
    register int t3;
    register int t4;

    t4 = (((struct o0_int *)0xC7FC4F0)->v);
    t2 = (kmGarbageCollectTexture());
    t3 = 0x0;
    for (;;) {
        if ((int)t3 >= (int)((((struct o4_int *)0xC7FC4F0)->v))) {
            break;
        }
        if ((*(int *)((t4 + 0x28))) == 0) {
            t2 = (nl_texture_surface_words(t4));
        }
        t4 = (t4 + 0x3C);
        t3 = (t3 + 0x1);
    }
    return t2;
}

int nl_texture_size_code(int a4)
{

    register int R0;
    register int R1;
    register int R2;
    register int R3;
    register int R4;
    register int R7;
    register int R8;
    register int R12;
    register int R14;
    register int T_;
    R4 = a4;
    R0 = (R4);
    if ((R4 != 8)) goto L_C0DDC80;
    R4 = (0x0);
    L_C0DDD08:;
    return R4;
    L_C0DDC80:;
    if ((R0 != 16)) goto L_C0DDC90;
    R4 = (0x1);
    goto L_C0DDD08;
    L_C0DDC90:;
    R0 = (R4);
    if ((R4 != 32)) goto L_C0DDCA0;
    R4 = (0x2);
    goto L_C0DDD08;
    L_C0DDCA0:;
    if ((R0 != 64)) goto L_C0DDCD0;
    R4 = (0x3);
    goto L_C0DDD08;
    L_C0DDCD0:;
    if ((R4 != 0x80)) goto L_C0DDCE0;
    R4 = (0x4);
    goto L_C0DDD08;
    L_C0DDCE0:;
    if ((R4 != 0x100)) goto L_C0DDCF0;
    R4 = (0x5);
    goto L_C0DDD08;
    L_C0DDCF0:;
    if ((R4 != 0x200)) goto L_C0DDD00;
    R4 = (0x6);
    goto L_C0DDD08;
    L_C0DDD00:;
    if ((R4 != 0x400)) goto L_C0DDD08;
    R4 = (0x7);
    goto L_C0DDD08;
}

int nl_mesh_set_texture(int a4, int a5)
{
    register int t0;
    register int t2;

    t0 = *(int *)0xC7FC4F0;
    t2 = *(int *)((((a5 * 0x3C) + t0) + 0x34));
    *(unsigned int *)((a4 + 0x8)) = (((*(int *)((a4 + 0x8))) & 0xFFFFFFC0) | (*(int *)((((a5 * 0x3C) + t0) + 0x30))));
    *(unsigned int *)((a4 + 0xC)) = (0x0 | t2);
    return 0xC7FC4F0;
}

int nl_texture_create_default(void)
{
    kmCreateTextureSurface(0xC7F87D0, ((((struct o0_short *)0xC155588)->v)), ((((struct o2_short *)0xC155588)->v)), ((((struct o4_int *)0xC155588)->v)));
    kmLoadTexture(0xC7F87D0, ((((struct o8_int *)0xC155588)->v)), 0x0, 0x0);
    return nl_texture_surface_words(0xC7F87D0);
}

int nl_mesh_bind_default_texture(int a4)
{
    register int t2;
    register int t3;

    t2 = *(int *)((a4 + 0xC));
    t3 = (((struct o4_int *)0xC7F8800)->v);
    *(unsigned int *)((a4 + 0x8)) = (((*(int *)((a4 + 0x8))) & 0xFFFFFFC0) | ((((struct o0_int *)0xC7F8800)->v)));
    *(unsigned int *)((a4 + 0xC)) = ((t2 & 0xF8000000) | t3);
    return t3;
}
