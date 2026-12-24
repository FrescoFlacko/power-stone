/* @unit 0c0ed78c-0c0ed7e4 @fill 00  */
typedef unsigned int Uint32;
struct sy_g2_dma_regs {
    Uint32 g2_adr, root_bus_adr, sz, dir, mode, enable, start, suspend;
};
struct sy_g2_regs {
    struct sy_g2_dma_regs dma[4];
};
struct sy_g2_dma {
    int type;
    Uint32 g2_adr, root_bus_adr, sz, dir, mode;
    int pad_18;
    void (*callback)(void *);
    void *callback_1st_arg;
    int end_chain, open, running, transfer_ended;
};
struct sy_g2_work {
    struct sy_g2_regs *regs;
    struct sy_g2_dma dma[4];
    int mask_interrupts;
    Uint32 pad_d8;
    Uint32 transfers_started[4];
    Uint32 transfers_ended[4];
};
extern struct sy_g2_work *g_tbl6b74;
extern volatile Uint32 *g_syg2_dma_status_reg;
void syG2DmaEndIntrruptHandler(struct sy_g2_dma *dma)
{
    struct sy_g2_dma_regs *regs;
    regs = &g_tbl6b74->regs->dma[dma->type];
    regs->enable = 0;
    dma->running = 0;
    dma->transfer_ended = 1;
    g_tbl6b74->transfers_ended[dma->type]++;
    *g_syg2_dma_status_reg = 1 << (dma->type + 15);
    if (dma->callback) {
        dma->callback(dma->callback_1st_arg);
    }
}
