/* @unit 0c0276c4-0c027b90 -macsave=1 -extra=a=400 */
/* From recognised commands to requests of a fighter. */

#include "game/globals.h"
#include "../include/ps1_constants.h"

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
#define ENTRY_GRP(id) \
    ((EntryGroup *)(g_cmd_entry_groups + (short)((unsigned char)(id) * (short)400)))

static void cmd_input_apply_specials(Fighter *obj);

/* Turns recognised commands into the action requests of a fighter */
void cmd_input_apply_to_fighter(Fighter *fighter)
{
    unsigned char chara = fighter->chara;
    switch (chara) {
    case CHARA_FALCON:
    case CHARA_RYOMA:
    case CHARA_WANGTANG:
    case CHARA_JACK:
    case CHARA_GUNROCK:
    case CHARA_GARUDA:
    case CHARA_AYAME:
    case CHARA_ROUGE:
    case CHARA_KRAKEN:
    case CHARA_VALGAS:
    case CHARA_VALGAS_BOSS:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        cmd_input_apply_specials(fighter);
        break;
    }
}

/* Clears the flag of each recognised command and stores what it asks for. Commands 0 to 7 and 10 set evade_cmd
   (sidestep directions and the counter), 8, 9 and 11 set f7218, 16 to 22 set power_attack_cmd and
   power_attack_val (its button). In the air only Rouge has commands. */
static void cmd_input_apply_specials(Fighter *fighter)
{
    unsigned char id;
    EntryGroup *group;
    EntrySub *entry;

    id = ((unsigned char)fighter->slot);
    fighter->f7218 = fighter->evade_cmd = fighter->power_attack_cmd = 0;

    group = ENTRY_GRP(id);
    if (group->s[12].flag == 1) {
        group->s[12].flag = 0;
    }

    if (group = ENTRY_GRP(id), fighter->ground_mode != GROUND_AIR) {
        if (group->s[0].flag == 1) {
            group->s[0].flag = 0;
            fighter->evade_cmd = 1;
        }
        if (ENTRY_GRP(id)->s[1].flag == 1) {
            ENTRY_GRP(id)->s[1].flag = 0;
            fighter->evade_cmd = 5;
        }
        if (ENTRY_GRP(id)->s[2].flag == 1) {
            ENTRY_GRP(id)->s[2].flag = 0;
            fighter->evade_cmd = 7;
        }
        if (ENTRY_GRP(id)->s[3].flag == 1) {
            ENTRY_GRP(id)->s[3].flag = 0;
            fighter->evade_cmd = 3;
        }
        if (ENTRY_GRP(id)->s[4].flag == 1) {
            ENTRY_GRP(id)->s[4].flag = 0;
            fighter->evade_cmd = 8;
        }
        if (ENTRY_GRP(id)->s[5].flag == 1) {
            ENTRY_GRP(id)->s[5].flag = 0;
            fighter->evade_cmd = 2;
        }
        if (ENTRY_GRP(id)->s[6].flag == 1) {
            ENTRY_GRP(id)->s[6].flag = 0;
            fighter->evade_cmd = 6;
        }
        if (ENTRY_GRP(id)->s[7].flag == 1) {
            ENTRY_GRP(id)->s[7].flag = 0;
            fighter->evade_cmd = 4;
        }
        if (ENTRY_GRP(id)->s[8].flag == 1) {
            ENTRY_GRP(id)->s[8].flag = 0;
            fighter->f7218 = 1;
        }
        if (ENTRY_GRP(id)->s[9].flag == 1) {
            ENTRY_GRP(id)->s[9].flag = 0;
            fighter->f7218 = 2;
        }
        if (ENTRY_GRP(id)->s[10].flag == 1) {
            ENTRY_GRP(id)->s[10].flag = 0;
            fighter->evade_cmd = 9;
        }
        if (ENTRY_GRP(id)->s[11].flag == 1) {
            ENTRY_GRP(id)->s[11].flag = 0;
            fighter->f7218 = 3;
        }
        if (ENTRY_GRP(id)->s[16].flag == 1) {
            (entry = (EntrySub *)((char *)ENTRY_GRP(id) + 160))->flag = 0;
            fighter->power_attack_cmd = 1;
            fighter->power_attack_val = entry->val;
        }
        if (ENTRY_GRP(id)->s[17].flag == 1) {
            (entry = (EntrySub *)((char *)ENTRY_GRP(id) + 170))->flag = 0;
            fighter->power_attack_cmd = 2;
            fighter->power_attack_val = entry->val;
        }
        if (ENTRY_GRP(id)->s[18].flag == 1) {
            (entry = (EntrySub *)((char *)ENTRY_GRP(id) + 180))->flag = 0;
            fighter->power_attack_cmd = 3;
            fighter->power_attack_val = entry->val;
        }
        if (ENTRY_GRP(id)->s[19].flag == 1) {
            (entry = (EntrySub *)((char *)ENTRY_GRP(id) + 190))->flag = 0;
            fighter->power_attack_cmd = 4;
            fighter->power_attack_val = entry->val;
        }
        if (ENTRY_GRP(id)->s[20].flag == 1) {
            (entry = (EntrySub *)((char *)ENTRY_GRP(id) + 200))->flag = 0;
            fighter->power_attack_cmd = 5;
            fighter->power_attack_val = entry->val;
        }
        if (ENTRY_GRP(id)->s[21].flag == 1) {
            (entry = (EntrySub *)((char *)ENTRY_GRP(id) + 210))->flag = 0;
            fighter->power_attack_cmd = 6;
            fighter->power_attack_val = entry->val;
        }
        if (ENTRY_GRP(id)->s[22].flag == 1) {
            (entry = (EntrySub *)((char *)ENTRY_GRP(id) + 220))->flag = 0;
            fighter->power_attack_cmd = 7;
            fighter->power_attack_val = entry->val;
        }
    } else {
        if (fighter->chara == CHARA_ROUGE) {
            if (((EntrySub *)((char *)group + 200))->flag == 1) {
                ((EntrySub *)((char *)group + 200))->flag = 0;
                fighter->evade_cmd = 8;
            }
            if (group = ENTRY_GRP(id), ((EntrySub *)((char *)group + 210))->flag == 1) {
                ((EntrySub *)((char *)group + 210))->flag = 0;
                fighter->evade_cmd = 9;
            }
        }
    }
}
