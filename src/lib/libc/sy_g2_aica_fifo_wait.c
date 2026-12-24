/* @unit 0c0ed750-0c0ed78c */
struct G {
    int pad[68];
    int cnt;
};
extern struct G *g_tbl6b74;
int syG2AicaFifoIsEmpty(int *);
int syG2AicaFifoWaitEmpty(void)
{
    int v;
    do {
        do {
            syG2AicaFifoIsEmpty(&v);
        } while (v != 1);
        g_tbl6b74->cnt++;
    } while (v != 1);
    return 0;
}
