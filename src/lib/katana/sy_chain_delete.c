/* @unit 0c0ff4b4-0c0ff620 @fill 00 @shc 5.1r13 */
typedef unsigned int KMSTATUS;
typedef void (*PKMCALLBACKFUNC)(void *pArgs);
extern KMSTATUS kmSetVSyncCallback(PKMCALLBACKFUNC callback, void *argument);
extern KMSTATUS kmSetHSyncCallback(PKMCALLBACKFUNC callback, void *argument);
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef Sint16 SY_CHAIN_EVENT;
typedef struct SYS_CHAIN_ISR_ {
    void (*usrIsr)(void *);
    struct SYS_CHAIN_ISR_ *next;
    void *arg;
    Uint32 priority;
} SYS_CHAIN_ISR;
typedef Uint32 SYCHAIN;
extern void k_sy_chain_default_isr(void);
extern SYS_CHAIN_ISR g_sy_chain_isrs[256];
extern SYS_CHAIN_ISR *g_sy_chain_heads[((0xc00) >> 4)];
void syChainInit(void);
unsigned long syChainAddHandler(short event, void (*usrIsr)(void *), unsigned long priority,
                                void *arg);
void syChainMasterHandler(short event);
void syChainMasterHandlerPVR_V(void *arg);
void syChainMasterHandlerPVR_H(void *arg);
void syChainClx1Handler(short event);
void syChainDeleteHandler(unsigned long chain);


void syChainDeleteHandler(unsigned long chain)
{
    Uint16 mask = _builtin_get_imask();
    Uint32 i;
    _builtin_set_imask(15);
    for (i = 1; i < 256; i++) {
        if (g_sy_chain_isrs[i].next == &g_sy_chain_isrs[chain] &&
            (g_sy_chain_isrs[i].priority & 0x80000000)) {
            break;
        }
    }
    if (i != 256) {
        g_sy_chain_isrs[i].next = g_sy_chain_isrs[chain].next;
        g_sy_chain_isrs[chain].priority = 0;
    } else {
        for (i = 1; i < ((0xc00) >> 4); i++) {
            if (g_sy_chain_heads[i] == &g_sy_chain_isrs[chain]) {
                g_sy_chain_heads[i] = g_sy_chain_isrs[chain].next;
                g_sy_chain_isrs[chain].priority = 0;
                if (g_sy_chain_heads[i] == ((void *)0)) {
                    if (i == ((0x0900) >> 4)) {
                        kmSetVSyncCallback(((void *)0), ((void *)0));
                    } else if (i == ((0x0920) >> 4)) {
                        kmSetHSyncCallback(((void *)0), ((void *)0));
                    } else {
                        SY_CHAIN_EVENT event = ((i) << 4);
                        if (((event) >> 8) == 0xa) {
                            (*(Uint32 *)0xa05f6920) &= ~(1 << (((Uint8)(event) >> 5) + 12));
                        } else if (((event) >> 8) == 0xb) {
                            (*(Uint32 *)0xa05f6924) &= ~(1 << ((Uint8)(event) >> 5));
                        }
                        (*(Uint32 *)((Uint32)_builtin_get_vbr() + 0x200 +
                                     (((((i) << 4)) - 0x200) >> 3))) =
                            (Uint32)k_sy_chain_default_isr;
                    }
                }
                break;
            }
        }
        if (i == ((0xc00) >> 4)) {
        }
    }
    _builtin_set_imask(mask);
}
