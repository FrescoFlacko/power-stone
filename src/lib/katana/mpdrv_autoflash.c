/* @unit 0c111c9c-0c111cb8 @fill EE */
/* Maple driver work-area accessors (shinobi maple API): mpdrv_nopcount, mpdrv_get_swapmode. */
struct mpdrv_work {
    char pad[0xFBC];
    long value;
};

/* mpdrv_work: the driver's work-area pointer */
extern struct mpdrv_work *mpdrv_work;

void mpdrv_autoflash(long value)
{
    mpdrv_work->value = value;
}

long mpdrv_get_autoflash(void)
{
    return mpdrv_work->value;
}
