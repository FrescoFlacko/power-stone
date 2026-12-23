/* @unit 0c101920-0c1019b8 @fill 00 */
/* VMS file-descriptor metadata (shinobi vmsfs): set the name and comment, and the time stamp. */
typedef struct {
    char gap0[44];
    char name[13];
    char gap39[3];
    char comment[13];
    char gap49[35];
    unsigned char time[8];
    char gap74[12];
} VmsDesc;

extern void *memcpy(void *, const void *, unsigned int);
/* descriptor table */
extern VmsDesc vmsfs_workers[];
void vmsfs_c_setfname(int fd, const char *name, const char *comment) {
    register VmsDesc *d = &vmsfs_workers[fd];
    register char *p;
    char *q;
    register const char *s;
    const char *t;
    {
        register char zero = 0;
        p = d->name;
        do
            *p = zero;
        while (++p < d->name + 13);
        p = d->comment;
        do
            *p = zero;
        while (++p < d->comment + 13);
    }
    for (s = name, t = name, q = d->name; s < (12 + name); ++s) {
        if (!(*s))
            break;
        *(q++) = *(t++);
    }
    {
        register const char *check = comment;
        const char *source = comment;
        char *dest = d->comment;
        comment += 12;
        for (; check < comment; check++, dest++) {
            if (*check != 0) {
                *dest = *source++;
            } else {
                break;
            }
        }
    }
}

void vmsfs_c_settime(int fd, const void *time) {
    VmsDesc *d = &vmsfs_workers[fd];
    memcpy((void *) d->time, time, 8);
}
