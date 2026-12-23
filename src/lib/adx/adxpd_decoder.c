/* @unit 0c115a48-0c115c70 @fill 00 -cpu=sh3 -extra=a=400 */
/* CRI ADX: PCM decoder slots (ADXPD). */
typedef struct {
    int occupied, index, mode, state;
    int counter, channels, input, count, left, right;
    short history[2][2];
    short coefficients[2];
} AdxpdSlot;

extern int adxpd_internal_error;
extern AdxpdSlot adxpd_obj[8];
extern void *memset(void *, int, unsigned int);
extern void ADX_GetCoefficient(int, int, short *, short *);
extern int ADX_DecodeMono2(unsigned char *, int, short *, short *, short, short);
extern int ADX_DecodeSteFloat(unsigned char *, int, short *, short *, short *, short *, short, short);

void ADXPD_Init(void)
{
    memset(adxpd_obj, 0, sizeof(AdxpdSlot) * 8);
}
AdxpdSlot *ADXPD_Create(void)
{
    int i;
    AdxpdSlot *slot;
    for (i = 0; i < 8; ++i) {
        if (!adxpd_obj[i].occupied)
            break;
    }
    if (i == 8)
        return 0;
    slot = &adxpd_obj[i];
    memset(slot, 0, sizeof(*slot));
    slot->occupied = 1;
    slot->index = i;
    slot->mode = 0;
    slot->state = 0;
    ADX_GetCoefficient(500, 44100, &slot->coefficients[0], &slot->coefficients[1]);
    memset(slot->history, 0, sizeof(slot->history));
    return slot;
}

void ADXPD_SetCoef(AdxpdSlot *slot, int rate, int cutoff)
{
    ADX_GetCoefficient(cutoff, rate, &slot->coefficients[0], &slot->coefficients[1]);
}

void ADXPD_Destroy(AdxpdSlot *slot)
{
    if (slot != 0) {
        slot->occupied = 0;
        memset(slot, 0, sizeof(*slot));
    }
}

void ADXPD_SetMode(AdxpdSlot *slot, int mode)
{
    slot->mode = mode;
}

int ADXPD_GetStat(AdxpdSlot *slot)
{
    return slot->state;
}

int ADXPD_EntryMono(AdxpdSlot *slot, int input, int count, int left)
{
    if (!slot->state) {
        slot->channels = 1;
        slot->input = input;
        slot->count = count;
        slot->left = left;
        slot->right = 0;
        return 1;
    } else return 0;
}

int ADXPD_EntrySte(AdxpdSlot *slot, int input, int count, int left, int right)
{
    if (!slot->state) {
        slot->channels = 2;
        slot->input = input;
        slot->count = count;
        slot->left = left;
        slot->right = right;
        return 1;
    } else return 0;
}

void ADXPD_Start(AdxpdSlot *slot)
{
    if (slot->state == 0) {
        slot->counter = 0;
        slot->state = 1;
    }
}

void ADXPD_Stop(AdxpdSlot *slot)
{
    slot->state = 0;
    memset((void *)slot->history, 0, sizeof(slot->history));
    return;
}

void ADXPD_Reset(AdxpdSlot *slot)
{
    if (slot->state == 3)
        slot->state = 0;
}

int ADXPD_GetNumBlk(AdxpdSlot *slot)
{
    return slot->counter;
}

void adxpd_error(void)
{
    adxpd_internal_error = 1;
}

void ADXPD_ExecHndl(AdxpdSlot *slot)
{
    if (slot->state == 1)
        slot->state = 2;
    if (slot->state == 2) {
        if (slot->channels == 1) {
            slot->counter = ADX_DecodeMono2((unsigned char *)slot->input, slot->count,
                                         (short *)slot->left, slot->history[0],
                                         slot->coefficients[0], slot->coefficients[1]);
        } else {
            slot->counter = ADX_DecodeSteFloat((unsigned char *)slot->input, slot->count,
                                         (short *)slot->left, slot->history[0],
                                         (short *)slot->right, slot->history[1],
                                         slot->coefficients[0], slot->coefficients[1]);
            if (slot->counter % 2 == 1)
                adxpd_error();
        }
        slot->state = 3;
    }
}

void ADXPD_ExecServer(void)
{
    int i;
    for (i = 0; i < 8; ++i) {
        if (adxpd_obj[i].occupied == 1)
            ADXPD_ExecHndl(&adxpd_obj[i]);
    }
}
