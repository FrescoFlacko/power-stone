/* @unit 0c0ed8f4-0c0ed92c @fill 00 */
/* syG2DmaSetProtect (shinobi): program the G2 DMA protection window and keep a mirror of it. */
typedef unsigned int U32;
/* g2_dma_protect_mirror */
extern U32 g_syg2_dma_protect;

int syG2DmaSetProtect(unsigned int start, unsigned int end)
{
    U32 upper = (start & 0x07f00000) >> 20;
    U32 lower = (end & 0x07f00000) >> 20;
    *(volatile U32 *)0xa05f78bc = ((upper << 8) | lower) | 0x46590000;
    g_syg2_dma_protect = ((upper << 8) | lower) | 0x46590000;
    return 0;
}
