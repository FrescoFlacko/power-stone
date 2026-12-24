/* @unit 0c0eb238-0c0eb400 @fill 00 @shc 5.1r13 */
/* syG2SysInit (shinobi): place and clear the G2 work block, reset the four DMA channels, open the protection window and hook the transfer-end interrupts. */
typedef unsigned int U32;
typedef unsigned char U8;

typedef struct {
    int id;
    int state[5];
    int mode;
    int count[2];
    U32 handler;
    int status[3];
} G2Channel;

typedef struct {
    U32 registers;
    G2Channel channel[4];
    int enabled;
    U32 suspended;
    int pending[4];
    int done[4];
    int error[4];
    int total[2];
} G2Work;

/* g2_work */
extern G2Work *g_tbl6b74;
/* g2 suspended flag */
extern int g_flag_d608;
/* the work block, before alignment */
extern U8 g_syg2_work_buf[];
extern void *memset(void *, int, unsigned int);
extern int syG2DmaReset(G2Channel *);
extern int syG2DmaSetProtect(U32, U32);
extern void syG2DmaEndIntrruptHandler(void *);
extern U32 syChainAddHandler(short, void (*)(void *), U32, void *);

U32 syG2SysInit(void)
{
    int i;

    g_tbl6b74 = (G2Work *)(((U32)g_syg2_work_buf + 31) & ~31);
    memset(g_tbl6b74, 0, sizeof(G2Work));
    g_tbl6b74->registers = 0xa05f7800;
    g_tbl6b74->enabled = 1;
    if (0U) {
    } /* splits the block: gives the ROM registers for the loop constants */
    g_tbl6b74->suspended = 0;
    for (i = 0; i < 4; i++) {
        g_tbl6b74->channel[i].id = i;
        g_tbl6b74->channel[i].status[0] = 0;
        g_tbl6b74->channel[i].status[1] = 0;
        g_tbl6b74->channel[i].status[2] = 0;
        g_tbl6b74->channel[i].state[0] = 0;
        g_tbl6b74->channel[i].state[1] = 0;
        g_tbl6b74->channel[i].state[2] = 0;
        g_tbl6b74->channel[i].state[3] = 0;
        g_tbl6b74->channel[i].state[4] = 0;
        g_tbl6b74->channel[i].mode = 3;
        g_tbl6b74->channel[i].count[0] = 0;
        g_tbl6b74->channel[i].count[1] = 0;
        syG2DmaReset(&g_tbl6b74->channel[i]);
        g_tbl6b74->pending[i] = 0;
        g_tbl6b74->error[i] = 0;
        g_tbl6b74->done[i] = 0;
    }
    g_tbl6b74->total[0] = 0;
    g_tbl6b74->total[1] = 0;
    syG2DmaSetProtect(0x0c000000, 0x0cffffff);
    g_tbl6b74->enabled = 1;
    g_tbl6b74->channel[0].handler =
        syChainAddHandler(0xa60, syG2DmaEndIntrruptHandler, 96, &g_tbl6b74->channel[0]);
    g_tbl6b74->channel[1].handler =
        syChainAddHandler(0xa80, syG2DmaEndIntrruptHandler, 96, &g_tbl6b74->channel[1]);
    g_tbl6b74->channel[2].handler =
        syChainAddHandler(0xaa0, syG2DmaEndIntrruptHandler, 96, &g_tbl6b74->channel[2]);
    g_tbl6b74->channel[3].handler =
        syChainAddHandler(0xac0, syG2DmaEndIntrruptHandler, 96, &g_tbl6b74->channel[3]);
    g_flag_d608 = 0;
    return 0;
}
