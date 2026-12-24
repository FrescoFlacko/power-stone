/* @unit 0c0ed970-0c0ed9ac */
struct G {
    int pad[67];
    int cnt;
};
extern struct G *g_tbl6b74;
int syG2FifoIsEmpty(int *);
int syG2FifoWaitEmpty(void)
{
    int v;
    do {
        do {
            syG2FifoIsEmpty(&v);
        } while (v != 1);
        g_tbl6b74->cnt++;
    } while (v != 1);
    return 0;
}
