/* @unit 0c0ff7e0-0c0ff884 */
/* Shinobi: the SH-4's store queues (sySq.c).
   The structure follows the Sonic Adventure decompilation, checked against this ROM. */
typedef unsigned long Uint32;
typedef long Sint32;

/* the MMU control register, and its bit that enables address translation */
#define MMUCR (*(Uint32 *)0xff000010)
#define MMUCR_AT 1
/* the store queue area registers, and where each keeps its target's area */
#define QACR0 (*(Uint32 *)0xff000038)
#define QACR1 (*(Uint32 *)0xff00003c)
#define QACR_AREA 0x1c
/* UTLB entry 57, in the address and data arrays */
#define UTLB_ADDRESS (*(Uint32 *)0xf6003900)
#define UTLB_DATA (*(Uint32 *)0xf7003900)

void syHwInit_noop_hook(void)
{
}

void syHwFinish_noop_hook(void)
{
}

/* aim the store queues at target; *size is how far they reach */
void *sySqStart(Uint32 *size, void *target)
{
    Uint32 queue = ((Uint32)target & 0x1fffffe0) | 0xe0000000;
    Sint32 area;

    if ((MMUCR & MMUCR_AT) == MMUCR_AT) {
        UTLB_ADDRESS = (queue & 0xfffffc00) | 0x300;
        UTLB_DATA = ((Uint32)target & 0x1ffffc00) | 0x192;
        *size = 0x100000 - (queue & 0xfffff);
    } else {
        area = ((((Sint32)target & 0x1c000000) >> 26) & 7) << 2,
        QACR0 = (QACR0 & ~QACR_AREA) | area;
        QACR1 = (QACR1 & ~QACR_AREA) | area;
        *size = 0x1fffffff;
    }
    return (void *)queue;
}
