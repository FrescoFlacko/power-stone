/* @unit 0c0e46c0-0c0e4af0 @fill 00 -align16 -extra=a=400 */
typedef void *IntHandler;
typedef int (*IntSetter)(int, void *);
typedef int (*IntGetter)(int, void **);

typedef struct {
    short source;
    short level;
} IntPriority;

typedef struct {
    char offset;
    char shift;
    short mask;
} IprField;

extern IntHandler g_sys_int_handlers[12];
extern IntHandler g_sys_int_vblank_handler[];
extern IntHandler g_sys_int_hblank_handler[];
extern IntHandler g_sys_int_error_handler[];
extern IntHandler g_sys_int_tex_overflow_handler[];
extern int g_sys_int_chain_ids[12];
extern int g_sys_int_vblank_chain[];
extern int g_sys_int_hblank_chain[];
extern int g_sys_int_error_chain[];
extern short k_sys_int_vbr_events[];
extern IntPriority k_sys_int_default_priorities[12];
extern IntSetter k_sys_int_setters[12];
extern IntGetter k_sys_int_getters[12];
extern IprField k_sys_int_priority_fields[13];
extern unsigned long g_sy_hw_vbr_base;
extern void *sygIntStack;

int kmSetEORCallback(IntHandler, int);
int kmSetTexOverflowCallback(IntHandler, int);
int kmSetWaitVsyncCallback(int, int);
int syChainAddHandler(int, IntHandler, int, void *);
void syChainDeleteHandler(int);
void kmSetHSyncLine(int);
int sys_set_interrupt_handler(int, void *);
int sys_set_interrupt_priority(int, int);
int sys_set_wait_vsync_callback_locked(int);
int sys_int_set_handler_invalid();
int sys_int_get_handler_invalid(int, void **);
extern int _builtin_get_cr(void);
extern void _builtin_set_cr(int);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);

void sys_reset_interrupt_handlers(void)
{
    int sr;
    int i;
    IntPriority *p;

    _builtin_set_cr((sr = _builtin_get_cr()) | 0x10000000);
    for (i = 0; i < 12; i++) {
        g_sys_int_handlers[i] = 0;
        g_sys_int_chain_ids[i] = -1;
    }
    for (i = 0, p = k_sys_int_default_priorities; i < 12; i++, p++) {
        sys_set_interrupt_priority(p->source, p->level);
    }
    for (i = 0; i < 12; i++) {
        sys_set_interrupt_handler(i, 0);
    }
    sys_set_wait_vsync_callback_locked(0);
    _builtin_set_cr(sr);
}

int sys_int_set_eor_handler(int source, void *handler)
{
    kmSetEORCallback(handler, 0);
    g_sys_int_handlers[0] = handler;
    return 1;
}

int sys_int_set_vblank_handler(int source, void *handler)
{
    if (g_sys_int_vblank_handler[0] != 0) {
        g_sys_int_vblank_handler[0] = 0;
        syChainDeleteHandler(g_sys_int_vblank_chain[0]);
        g_sys_int_vblank_chain[0] = -1;
    }
    if (handler != 0) {
        g_sys_int_vblank_handler[0] = handler;
        g_sys_int_vblank_chain[0] = syChainAddHandler(0x900, handler, 88, 0);
    }
    return 1;
}

int sys_int_set_hblank_handler(int source, void *handler)
{
    if (g_sys_int_hblank_handler[0] != 0) {
        g_sys_int_hblank_handler[0] = 0;
        syChainDeleteHandler(g_sys_int_hblank_chain[0]);
        g_sys_int_hblank_chain[0] = -1;
    }
    if (handler != 0) {
        g_sys_int_hblank_handler[0] = handler;
        g_sys_int_hblank_chain[0] = syChainAddHandler(0x920, handler, 0, 0);
    }
    return 1;
}

int sys_int_set_error_handler(int source, void *handler)
{
    if (g_sys_int_error_handler[0] != 0) {
        g_sys_int_error_handler[0] = 0;
        syChainDeleteHandler(g_sys_int_error_chain[0]);
        g_sys_int_error_chain[0] = -1;
    }
    if (handler != 0) {
        g_sys_int_error_handler[0] = handler;
        g_sys_int_error_chain[0] = syChainAddHandler(0xb00, handler, 0, 0);
    }
    return 1;
}

typedef struct {
    char pad[0x1c0];
    char base[1];
} VbrTable;

int sys_int_set_vbr_handler(int source, void *handler)
{
    int evt = k_sys_int_vbr_events[source - 4];
    *(IntHandler *)&((VbrTable *)_builtin_get_vbr())->base[(unsigned long)evt >> 3] = handler;
    return 1;
}

int sys_int_set_tex_overflow_handler(int source, void *handler)
{
    kmSetTexOverflowCallback(handler, 0);
    g_sys_int_tex_overflow_handler[0] = handler;
    return 1;
}

int sys_int_set_handler_invalid()
{
    return 0;
}

int sys_set_interrupt_handler(int source, void *handler)
{
    int mask;
    int result;

    mask = _builtin_get_imask();
    _builtin_set_imask(14);
    if (source < 12) {
        result = k_sys_int_setters[source](source, handler);
    } else {
        result = sys_int_set_handler_invalid(source, handler);
    }
    _builtin_set_imask(mask);
    return result;
}

int sys_int_get_saved_handler(int source, void **handler)
{
    *handler = g_sys_int_handlers[source];
    return 1;
}

int sys_int_get_vbr_handler(int source, void **handler)
{
    int evt = k_sys_int_vbr_events[source - 4];
    *handler = *(void **)(0x0c0001c0 + evt / 8);
    return 1;
}

int sys_int_get_handler_invalid(int source, void **handler)
{
    *handler = 0;
    return 0;
}

int sys_get_interrupt_handler(int source, void **handler)
{
    int result;

    if (source < 12) {
        result = k_sys_int_getters[source](source, handler);
    } else {
        result = sys_int_get_handler_invalid(0, handler);
    }
    return result;
}

int sys_set_interrupt_priority(int source, int level)
{
    int sr;
    IprField *field;
    volatile unsigned short *reg;
    int mask;

    if (source > 12) {
        return 0;
    }
    if (level < 0 || level > 15) {
        return 0;
    }
    sr = _builtin_get_cr();
    _builtin_set_cr(sr | 0x10000000);
    field = &k_sys_int_priority_fields[source];
    reg = (volatile unsigned short *)0xffd00004;
    reg = (volatile unsigned short *)((char *)reg + field->offset);
    mask = field->mask;
    *reg = (*reg & ~mask) | (level << field->shift);
    *reg;
    _builtin_set_cr(sr);
    return 1;
}

int sys_get_interrupt_priority(int source, int *level)
{
    IprField *field;
    volatile unsigned short *reg;

    if (source > 12) {
        return 0;
    }
    field = &k_sys_int_priority_fields[source];
    reg = (volatile unsigned short *)0xffd00004;
    reg = (volatile unsigned short *)((char *)reg + field->offset);
    *level = (*reg >> field->shift) & 15;
    return 1;
}

int sys_set_wait_vsync_callback_locked(int arg)
{
    int sr;

    _builtin_set_cr((sr = _builtin_get_cr()) | 0x10000000);
    kmSetWaitVsyncCallback(arg, 0);
    _builtin_set_cr(sr);
    return 0;
}

void sys_halt_forever(void)
{
    for (;;) {
    }
}

void sys_set_hsync_line(int line)
{
    kmSetHSyncLine(line);
}

void sys_set_exception_area(void *stack)
{
    g_sy_hw_vbr_base = 0x80000000;
    sygIntStack = stack;
}
