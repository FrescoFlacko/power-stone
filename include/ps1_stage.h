/* ps1_stage.h: stage data. StageRec, the placement record of a stage object, is in ps1_object.h. */
#ifndef PS1_STAGE_H
#define PS1_STAGE_H

#include "../include/ps1_types.h"

/* g_stage_obj_pos_tbl: one entry per stage. */
typedef struct StagePos StagePos;
struct StagePos {
    char _pad000[0x18 - 0x0];
    Vec3 *pos; /* 0x018 both indexed by StageRec.model */
    Rot3 *rot; /* 0x01C */
    char _pad020[0x34 - 0x20];
};

#endif
