/* @unit 0c108b50-0c108b60 @fill 00 */
/* SJRBF_GetXtrSize (middleware/sj_rbf.c): the ring buffer's extra (overrun) area size. */
struct sjrbf {
    void *vtbl;
    int used;
    void *uuid;
    int ndata;
    int nfree;
    int free_pos;
    int data_pos;
    char *buf;
    int bsize;
    int xsize;
};

int SJRBF_GetXtrSize(void *sj)
{
    struct sjrbf *rbf = (struct sjrbf *)sj;

    return rbf->xsize;
}
