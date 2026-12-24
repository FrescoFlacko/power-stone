/* @unit 0c0ed7e4-0c0ed8b0 @fill 00 */
/* syG2DmaReset (shinobi sy_g2_dma_reset.c): clear one G2 DMA channel's record and stop its transfer. */
typedef int SYE_G2_ERR;
typedef unsigned int Uint32;
#define FALSE 0
#define NULL 0
#define SYE_G2_ERR_NOTHING 0
struct sy_g2_dma_regs {
    Uint32 g2_adr, root_bus_adr, sz, dir, mode, enable, start, suspend;
};
struct sy_g2_regs {
    struct sy_g2_dma_regs dma[4];
};
struct sy_g2_dma {
    int type;
    Uint32 g2_adr, root_bus_adr, sz, dir, mode;
    int reserved_18;
    void (*callback)(void *);
    void *callback_1st_arg;
    int end_chain, open, running, transfer_ended;
};
struct sy_g2_work {
    volatile struct sy_g2_regs *regs;
    /* four channels; a bound past 16 bits keeps SHC 5.0 from narrowing the index multiply */
    struct sy_g2_dma dma[2000];
};
/* g2_work */
extern struct sy_g2_work *g_tbl6b74;

SYE_G2_ERR syG2DmaReset(struct sy_g2_dma *dma)
{
    volatile struct sy_g2_dma_regs *regs;

    g_tbl6b74->dma[dma->type].type = dma->type;
    g_tbl6b74->dma[dma->type].open = FALSE;
    g_tbl6b74->dma[dma->type].running = FALSE;
    g_tbl6b74->dma[dma->type].transfer_ended = FALSE;
    g_tbl6b74->dma[dma->type].g2_adr = 0;
    g_tbl6b74->dma[dma->type].root_bus_adr = 0;
    g_tbl6b74->dma[dma->type].sz = 0;
    g_tbl6b74->dma[dma->type].dir = 0;
    g_tbl6b74->dma[dma->type].mode = 0;
    g_tbl6b74->dma[dma->type].reserved_18 = 3;
    g_tbl6b74->dma[dma->type].callback = NULL;
    g_tbl6b74->dma[dma->type].callback_1st_arg = NULL;
    regs = (volatile struct sy_g2_dma_regs *)&g_tbl6b74->regs->dma[dma->type].g2_adr;
    regs->enable = 0;
    return SYE_G2_ERR_NOTHING;
}
