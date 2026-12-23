/* @unit 0c0f2bb0-0c0f2cc8 @fill 00 */

/* Adapted from the corresponding SA2 Shinobi SDK translation unit. */

void syChainInit(void);

int syG2SysInit(void *prm_ptr);

void syCacheInit_P2_(unsigned long form);

void syTmrInit(void);

extern void *sygIntStack;

void syIntInit(unsigned long mode, void *stack);

void syHwInit_noop_hook(void);

void syHwFinish_noop_hook(void);

struct register_setting {
    unsigned long address;
    unsigned long value;
};

void p2_cache_set(void);

void hwInit(void);

void syHwCacheFinish(void);

extern const unsigned long k_sy_hw_cache_mode;

extern const unsigned long g_sy_hw_vbr_base;

extern void *sygIntStack;

extern const struct register_setting k_sy_hw_register_settings[];

void syHwInit(void)
{
    hwInit();
    syIntInit(g_sy_hw_vbr_base, sygIntStack);
    syHwInit_noop_hook();
    ((void (*)(unsigned long))((unsigned long)syCacheInit_P2_ | 0xa0000000))(k_sy_hw_cache_mode);
    syTmrInit();
}

void syHwInit2(void)
{
    syChainInit();
    syG2SysInit(((void *)0));
}

void syHwFinish(void)
{
    long mask;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    syHwFinish_noop_hook();
    syHwCacheFinish();
    _builtin_set_imask(mask);
}

void syHwCacheFinish(void)
{
    void (*func)(void) = p2_cache_set;
    void (*uncached)(void) = (void (*)(void))((unsigned long)(func) | 0xa0000000);
    uncached();
}

void p2_cache_set(void)
{
    long a;
    (*(volatile unsigned long *)0xff00001c) = 0;
    for (a = 0xf4000000; a < 0xf4004000; a += 32) {
        *(volatile unsigned long *)a = 0;
    }
    (*(volatile unsigned long *)0xff00001c) = 0x800;
    (*(volatile unsigned long *)0xff00001c) = 0;
}

void hwInit(void)
{
    const struct register_setting *setting;
    (*(volatile unsigned short *)0xffd00000) = 0;
    (*(volatile unsigned short *)0xffd00004) = 0;
    (*(volatile unsigned short *)0xffd00008) = 0;
    (*(volatile unsigned short *)0xffd0000c) = 0;
    for (setting = k_sy_hw_register_settings;; setting++) {
        if (setting->address == 0) {
            break;
        }
        *(volatile unsigned long *)setting->address = setting->value;
    }
}
