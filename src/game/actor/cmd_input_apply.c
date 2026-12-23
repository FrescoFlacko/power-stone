/* @unit 0c0276c4-0c027b90 -macsave=1 -extra=a=400 */

#include "game/globals.h"

typedef struct {
    char p0[4];
    unsigned char flag;
    unsigned char val;
    char p6[4];
} EntrySub;

typedef struct {
    EntrySub s[40];
} EntryGroup;

extern char g_cmd_entry_groups[];
#define ENTRY_GRP(id) ((EntryGroup *)(g_cmd_entry_groups + (short)((unsigned char)(id) * (short)400)))

static void cmd_input_apply_specials(Fighter *obj);

void cmd_input_apply_to_fighter(Fighter *obj)
{
    unsigned char s = obj->chara;
    switch (s) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        cmd_input_apply_specials(obj);
        break;
    }
}

static void cmd_input_apply_specials(Fighter *obj)
{
    unsigned char id;
    EntryGroup *g;
    EntrySub *p;

    id = ((unsigned char)obj->slot);
    obj->f7218 = obj->f7221 = obj->f7222 = 0;

    g = ENTRY_GRP(id);
    if (g->s[12].flag == 1) {
        g->s[12].flag = 0;
    }

    if (g = ENTRY_GRP(id), obj->ground_mode != 2) {
        if (g->s[0].flag == 1) {
            g->s[0].flag = 0;
            obj->f7221 = 1;
        }
        if (ENTRY_GRP(id)->s[1].flag == 1) {
            ENTRY_GRP(id)->s[1].flag = 0;
            obj->f7221 = 5;
        }
        if (ENTRY_GRP(id)->s[2].flag == 1) {
            ENTRY_GRP(id)->s[2].flag = 0;
            obj->f7221 = 7;
        }
        if (ENTRY_GRP(id)->s[3].flag == 1) {
            ENTRY_GRP(id)->s[3].flag = 0;
            obj->f7221 = 3;
        }
        if (ENTRY_GRP(id)->s[4].flag == 1) {
            ENTRY_GRP(id)->s[4].flag = 0;
            obj->f7221 = 8;
        }
        if (ENTRY_GRP(id)->s[5].flag == 1) {
            ENTRY_GRP(id)->s[5].flag = 0;
            obj->f7221 = 2;
        }
        if (ENTRY_GRP(id)->s[6].flag == 1) {
            ENTRY_GRP(id)->s[6].flag = 0;
            obj->f7221 = 6;
        }
        if (ENTRY_GRP(id)->s[7].flag == 1) {
            ENTRY_GRP(id)->s[7].flag = 0;
            obj->f7221 = 4;
        }
        if (ENTRY_GRP(id)->s[8].flag == 1) {
            ENTRY_GRP(id)->s[8].flag = 0;
            obj->f7218 = 1;
        }
        if (ENTRY_GRP(id)->s[9].flag == 1) {
            ENTRY_GRP(id)->s[9].flag = 0;
            obj->f7218 = 2;
        }
        if (ENTRY_GRP(id)->s[10].flag == 1) {
            ENTRY_GRP(id)->s[10].flag = 0;
            obj->f7221 = 9;
        }
        if (ENTRY_GRP(id)->s[11].flag == 1) {
            ENTRY_GRP(id)->s[11].flag = 0;
            obj->f7218 = 3;
        }
        if (ENTRY_GRP(id)->s[16].flag == 1) {
            (p = (EntrySub *)((char *)ENTRY_GRP(id) + 160))->flag = 0;
            obj->f7222 = 1;
            obj->f7224 = p->val;
        }
        if (ENTRY_GRP(id)->s[17].flag == 1) {
            (p = (EntrySub *)((char *)ENTRY_GRP(id) + 170))->flag = 0;
            obj->f7222 = 2;
            obj->f7224 = p->val;
        }
        if (ENTRY_GRP(id)->s[18].flag == 1) {
            (p = (EntrySub *)((char *)ENTRY_GRP(id) + 180))->flag = 0;
            obj->f7222 = 3;
            obj->f7224 = p->val;
        }
        if (ENTRY_GRP(id)->s[19].flag == 1) {
            (p = (EntrySub *)((char *)ENTRY_GRP(id) + 190))->flag = 0;
            obj->f7222 = 4;
            obj->f7224 = p->val;
        }
        if (ENTRY_GRP(id)->s[20].flag == 1) {
            (p = (EntrySub *)((char *)ENTRY_GRP(id) + 200))->flag = 0;
            obj->f7222 = 5;
            obj->f7224 = p->val;
        }
        if (ENTRY_GRP(id)->s[21].flag == 1) {
            (p = (EntrySub *)((char *)ENTRY_GRP(id) + 210))->flag = 0;
            obj->f7222 = 6;
            obj->f7224 = p->val;
        }
        if (ENTRY_GRP(id)->s[22].flag == 1) {
            (p = (EntrySub *)((char *)ENTRY_GRP(id) + 220))->flag = 0;
            obj->f7222 = 7;
            obj->f7224 = p->val;
        }
    } else {
        if (obj->chara == 7) {
            if (((EntrySub *)((char *)g + 200))->flag == 1) {
                ((EntrySub *)((char *)g + 200))->flag = 0;
                obj->f7221 = 8;
            }
            if (g = ENTRY_GRP(id), ((EntrySub *)((char *)g + 210))->flag == 1) {
                ((EntrySub *)((char *)g + 210))->flag = 0;
                obj->f7221 = 9;
            }
        }
    }
}
