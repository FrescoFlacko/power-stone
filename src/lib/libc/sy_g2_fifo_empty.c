/* @unit 0c0ee288-0c0ee29c */
extern unsigned REG_688C;
int syG2FifoIsEmpty(int *p)
{
    *p = (REG_688C & 32) ? 0 : 1;
    return 0;
}
