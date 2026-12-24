/* @unit 0c0ed92c-0c0ed970 @fill 00 */
/* syG2DmaSuspendAll (shinobi): suspend every G2 DMA channel and set the global suspend flag to 1. */
typedef unsigned int U32;
typedef struct {
    U32 words[13];
} G2Channel;
typedef struct {
    U32 reserved;
    G2Channel channel[4];
} G2Work;
/* g2_work */
extern G2Work *g_tbl6b74;
/* g2 suspended flag */
extern U32 g_flag_d608;
extern int syG2DmaSuspend(G2Channel *);

int syG2DmaSuspendAll(void)
{
    unsigned int offset;
    G2Channel *ch;
    for (offset = 0; offset < 0xd0; offset += 0x34) {
        ch = (G2Channel *)((char *)g_tbl6b74->channel + offset);
        syG2DmaSuspend(ch);
    }
    g_flag_d608 = 1;
    return 0;
}
