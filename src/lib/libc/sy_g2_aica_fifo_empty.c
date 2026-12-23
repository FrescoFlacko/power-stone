/* @unit 0c0ee1fc-0c0ee210 */
extern unsigned REG_688C;

int syG2AicaFifoIsEmpty(int *p)
{
    *p = (REG_688C & 1) ? 0 : 1;
    return 0;
}
