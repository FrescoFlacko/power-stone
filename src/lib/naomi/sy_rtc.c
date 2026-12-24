/* @unit 0c0e4af0-0c0e50ec @data 0c155b84-0c155c14 @fill 00 @shc 5.1r13 */
typedef unsigned int SYCHAIN;
extern SYCHAIN syChainAddHandler(int event, void (*handler)(void *), unsigned int priority,
                                 void *arg);
extern void syChainDeleteHandler(SYCHAIN chain);
extern int sys_strided_copy_masked(void *address, void *buffer, int width, int count,
                                   int source_mode, int dest_mode);
extern int sys_strided_copy_blocks(void *buffer, void *address, int width, int count,
                                   int source_mode, int dest_mode);
#define SYD_CHAIN_EVENT_IML6_VBLANK 0x0900
#define SYE_G2_DATA_WIDTH_32BIT 4
#define SYE_G2_ADR_MODE_ADD 1
#define SYE_G2_ADR_MODE_FIX 0
#define NULL ((void *)0)
typedef struct {
    unsigned int days[12];
} RtcMonthTable;
extern const RtcMonthTable k_rtc_month_days;
extern const RtcMonthTable k_rtc_month_days_leap;

int syRtcInit(void);
void syRtcFinish(void);
#define SYD_RTC_ERR_OK 0
#define SYD_RTC_ERR_FATAL (-1)
#define SYD_RTC_STAT_ACTIVE 0
#define SYD_RTC_STAT_PASSIVE 1
#define RTC_STAT_FORCE 2
#define RTC_STAT_LOG 8
void syRtcExecServer(void);
void syRtcSetServerMode(int mode);
int syRtcGetStat(void);

typedef struct {
    unsigned short year;
    unsigned char month;
    unsigned char day;
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    unsigned char dayofweek;
    unsigned char ageofmoon;
} SYS_RTC_DATE;

int syRtcGetDate(SYS_RTC_DATE *date);
int syRtcSetDate(const SYS_RTC_DATE *date);
int syRtcCompareDate(const SYS_RTC_DATE *date1, const SYS_RTC_DATE *date2);
#define SYD_RTC_FIRSTYEAR 1950
void syRtcDateToCount(const SYS_RTC_DATE *date, unsigned int *count);
void syRtcCountToDate(unsigned int count, SYS_RTC_DATE *date);


#define RTC_HI ((void *)0xa0710000)
#define RTC_LO ((void *)0xa0710004)
#define RTC_WRITE_ENABLE ((void *)0xa0710008)
#define RTC_HALF_BITS 16
#define RTC_HALF_MASK 0xffff

#define SERVER_PRI 92

#define NEW_MOON 0x5cb417d1
#define LUNAR_MONTH 0x26ee7f
#define DAY_SECONDS 86400
#define YEARS_PAST_LEAP 2
#define CENTURY_TERMS (-15)
#define FORCE_RETRIES 50
#define FORCE_READINGS 3
#define CHECK_READINGS 2

const char *const sygRtcBuild = "\nsyRtc Ver 1.02 Build:Mar 02 1999 19:03:33\n";
extern volatile unsigned int g_sy_rtc_count;
extern volatile int g_sy_rtc_stat;
extern SYCHAIN g_sy_rtc_chain;
extern unsigned int *g_sy_rtc_log_pos;
extern unsigned int *g_sy_rtc_log_end;
unsigned int syRtcGetAndCheckCount(unsigned int previous);
unsigned int syRtcGetCountForce(void);
int syRtcAicaGetCount(unsigned int *count);
int syRtcAicaSetWriteFlag(void);
int syRtcAicaSetDateLo(unsigned int value);
int syRtcAicaSetDateHi(unsigned int value);
unsigned char syRtcMakeDayOfWeek(unsigned short year, unsigned char month, unsigned char day);
unsigned char syRtcMakeAgeOfMoon(SYS_RTC_DATE *date);
void syRtcDbgSetLogAddr(unsigned int begin, unsigned int limit);
void syRtcDbgWriteLog(unsigned int value);

int syRtcInit(void)
{
    g_sy_rtc_count = syRtcGetCountForce();
    g_sy_rtc_stat = SYD_RTC_STAT_ACTIVE;
    syRtcExecServer();
    g_sy_rtc_chain = syChainAddHandler(SYD_CHAIN_EVENT_IML6_VBLANK,
                                       (void (*)(void *))syRtcExecServer, SERVER_PRI, NULL);
    return SYD_RTC_ERR_OK;
}

void syRtcFinish(void)
{
    g_sy_rtc_count = 0;
    syChainDeleteHandler(g_sy_rtc_chain);
}

void syRtcExecServer(void)
{
    if (!(g_sy_rtc_stat & SYD_RTC_STAT_PASSIVE)) {
        g_sy_rtc_count = syRtcGetAndCheckCount(g_sy_rtc_count);
    }
    if (g_sy_rtc_stat & RTC_STAT_FORCE) {
        g_sy_rtc_count = syRtcGetCountForce();
    }
}

int syRtcGetDate(SYS_RTC_DATE *date)
{
    unsigned int count;

    if ((g_sy_rtc_stat & SYD_RTC_STAT_PASSIVE) == SYD_RTC_STAT_PASSIVE) {
        count = syRtcGetCountForce();
        syRtcCountToDate(count, date);
        g_sy_rtc_count = count;
    } else {
        syRtcCountToDate(g_sy_rtc_count, date);
    }
    date->dayofweek = syRtcMakeDayOfWeek(date->year, date->month, date->day);
    date->ageofmoon = syRtcMakeAgeOfMoon(date);
    return g_sy_rtc_stat;
}

int syRtcSetDate(const SYS_RTC_DATE *date)
{
    unsigned int count;
    int err;
    unsigned int read;

    syRtcDateToCount(date, &count);
    err = syRtcAicaSetWriteFlag();
    if (err == SYD_RTC_ERR_OK) {
        err = syRtcAicaSetDateLo(count & RTC_HALF_MASK);
        if (err == SYD_RTC_ERR_OK) {
            err = syRtcAicaSetDateHi((count >> RTC_HALF_BITS) & RTC_HALF_MASK);
            if (err == SYD_RTC_ERR_OK) {
                read = syRtcGetCountForce();
                if (read == count || read == count + 1) {
                    g_sy_rtc_count = read;
                    err = SYD_RTC_ERR_OK;
                } else {
                    err = SYD_RTC_ERR_FATAL;
                }
            }
        }
    }
    return err;
}

void syRtcSetServerMode(int mode)
{
    g_sy_rtc_stat = mode;
}

int syRtcGetStat(void)
{
    return g_sy_rtc_stat;
}

int syRtcCompareDate(const SYS_RTC_DATE *date1, const SYS_RTC_DATE *date2)
{
    unsigned int count1;
    unsigned int count2;
    int order;

    syRtcDateToCount(date1, &count1);
    syRtcDateToCount(date2, &count2);
    if (count1 == count2) {
        order = 0;
    } else if (count1 > count2) {
        order = 1;
    } else {
        order = -1;
    }
    return order;
}

void syRtcDateToCount(const SYS_RTC_DATE *date, unsigned int *count)
{
    unsigned int years;
    unsigned int days;
    unsigned int days_before[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};

    years = date->year - SYD_RTC_FIRSTYEAR;
    days = (years * 365) + ((years + YEARS_PAST_LEAP) / 4);
    if ((years + YEARS_PAST_LEAP) % 4 == 0 && date->month <= 2) {
        days--;
    }
    days += days_before[date->month - 1];
    days += date->day - 1;
    *count = ((((((days * 24) + date->hour) * 60) + date->minute) * 60) + date->second);
}

void syRtcCountToDate(register unsigned int count, register SYS_RTC_DATE *date)
{
    unsigned int years;
    register unsigned int leap_days;
    register unsigned int month;
    unsigned int days;
    unsigned int days_before[12] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};

    date->second = count % 60;
    count /= 60;
    date->minute = count % 60;
    count /= 60;
    date->hour = count % 24;
    count /= 24;
    years = count / 365;
    days = count % 365;
    leap_days = (years + YEARS_PAST_LEAP - 1) / 4;
    if (leap_days <= days) {
        days -= leap_days;
        date->year = years + SYD_RTC_FIRSTYEAR;
    } else {
        date->year = years + SYD_RTC_FIRSTYEAR - 1;
        days += 365 - leap_days;
        if (date->year % 4 == 0) {
            days++;
        }
    }
    month = 1;
    if (date->year % 4 == 0) {
        if (days >= days_before[1]) {
            for (month = 2; month < 12; month++) {
                if (days < days_before[month] + 1) {
                    break;
                }
            }
        }
    } else {
        for (month = 1; month < 12; month++) {
            if (days < days_before[month]) {
                break;
            }
        }
    }
    date->month = month;
    date->day = days - days_before[month - 1] + 1;
    if (date->year % 4 == 0 && date->month > 2) {
        date->day--;
    }
    date->dayofweek = syRtcMakeDayOfWeek(date->year, date->month, date->day);
    date->ageofmoon = syRtcMakeAgeOfMoon(date);
}

unsigned int syRtcGetAndCheckCount(unsigned int previous)
{
    unsigned int readings[CHECK_READINGS];
    unsigned int count;
    int i;
    int changed;

    count = previous;
    for (i = 0; i < CHECK_READINGS; i++) {
        if (syRtcAicaGetCount(&readings[i]) != 0) {
            readings[i] = previous;
        }
    }
    changed = 0;
    for (i = 1; i < CHECK_READINGS; i++) {
        if (readings[i - 1] != readings[i]) {
            changed = 1;
            break;
        }
    }
    if (changed == 0) {
        count = readings[0];
    }
    return count;
}

unsigned int syRtcGetCountForce(void)
{
    unsigned int first;
    unsigned int next;
    int ready;
    int result;
    int stable;
    int i;

    ready = 0;
    do {
        result = syRtcAicaGetCount(&first);
        if (result == 0) {
            ready = 1;
        }
    } while (ready == 0);
    if (ready == 0) {
        return -1;
    }
    stable = 0;
    do {
        for (i = 0; i < FORCE_READINGS; i++) {
            if (syRtcAicaGetCount(&next) != 0 || first != next) {
                break;
            }
            first = next;
        }
        if (i == FORCE_READINGS) {
            stable = 1;
        }
    } while (stable == 0);
    return next;
}

int syRtcAicaGetCount(unsigned int *count)
{
    unsigned int halves[2];

    if (sys_strided_copy_masked(RTC_HI, halves, SYE_G2_DATA_WIDTH_32BIT, 2, SYE_G2_ADR_MODE_ADD,
                                SYE_G2_ADR_MODE_ADD) != 0) {
        return -1;
    }
    *count = ((halves[0] << RTC_HALF_BITS) & ~RTC_HALF_MASK) | (halves[1] & RTC_HALF_MASK);
    syRtcDbgWriteLog(halves[0]);
    syRtcDbgWriteLog(halves[1]);
    return 0;
}

int syRtcAicaSetWriteFlag(void)
{
    unsigned short enable;

    enable = 1;
    sys_strided_copy_blocks(&enable, RTC_WRITE_ENABLE, SYE_G2_DATA_WIDTH_32BIT, 1,
                            SYE_G2_ADR_MODE_FIX, SYE_G2_ADR_MODE_FIX);
    return 0;
}

int syRtcAicaSetDateLo(unsigned int value)
{
    sys_strided_copy_blocks(&value, RTC_LO, SYE_G2_DATA_WIDTH_32BIT, 1, SYE_G2_ADR_MODE_FIX,
                            SYE_G2_ADR_MODE_FIX);
    return 0;
}

int syRtcAicaSetDateHi(unsigned int value)
{
    sys_strided_copy_blocks(&value, RTC_HI, SYE_G2_DATA_WIDTH_32BIT, 1, SYE_G2_ADR_MODE_FIX,
                            SYE_G2_ADR_MODE_FIX);
    return 0;
}

unsigned char syRtcMakeDayOfWeek(unsigned short year, unsigned char month, unsigned char day)
{
    if (month <= 2) {
        year--;
        month += 12;
    }
    return ((year / 4) + (((month * 13) + 8) / 5) + year + day + CENTURY_TERMS) % 7;
}

unsigned char syRtcMakeAgeOfMoon(SYS_RTC_DATE *date)
{
    unsigned int count;
    unsigned int phase;

    syRtcDateToCount(date, &count);
    if (count >= NEW_MOON) {
        phase = count - NEW_MOON;
        phase %= LUNAR_MONTH;
    } else {
        phase = NEW_MOON - count;
        phase %= LUNAR_MONTH;
        phase = LUNAR_MONTH - phase;
    }
    return phase / DAY_SECONDS;
}

void syRtcDbgSetLogAddr(unsigned int begin, unsigned int limit)
{
    if (g_sy_rtc_stat & RTC_STAT_LOG) {
        g_sy_rtc_log_pos = (unsigned int *)begin;
        g_sy_rtc_log_end = (unsigned int *)limit;
    }
}

void syRtcDbgWriteLog(unsigned int value)
{
    if (g_sy_rtc_stat & RTC_STAT_LOG) {
        if (g_sy_rtc_log_pos < g_sy_rtc_log_end) {
            *g_sy_rtc_log_pos = value;
            g_sy_rtc_log_pos++;
        }
    }
}
