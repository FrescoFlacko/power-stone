/* @unit 0c0658b8-0c065cb4 -extra=a=400 */
#include "game/globals.h"
#include "game/protos.h"

extern void pl_set_hand_face_by_char(Fighter *f, char *p);

void pl_mode15_enter(Fighter *f)
{
    float dist_limit;

    switch (f->step = pl_get_held_item_class(f)) {
    case 11:
        if (f->ground_mode != 2) {
            pl_start_motion(f, 1, 60);
            f->timer = 8;
            f->step2 = 0;
        } else {
            pl_start_motion(f, 2, 225);
            f->timer = 8;
            f->step2 = 1;
        }
        break;
    case 2:
        if (f->ground_mode != 2) {
            pl_start_motion(f, 2, 243);
            f->timer = 10;
            f->count_b = 9;
            f->vel.x = -4.0f;
            f->acc.x = -f->vel.x / f->count_b;
            f->acc.y = 0.0f;
            f->vel.y = 0.0f;
            f->step2 = 0;
        } else {
            pl_start_motion(f, 2, 244);
            f->timer = 10;
            f->count_b = 20;
            f->vel.x = -4.0f;
            f->acc.x = -f->vel.x / f->count_b;
            f->vel.y = 10.0f;
            f->step2 = 1;
        }
        break;
    case 3:
        if (f->ground_mode != 2) {
            pl_start_motion(f, 2, 245);
            pl_held_item_fire(f);
            f->timer = 10;
            f->count_a = 0;
            f->count_c = 30;
            f->step2 = 0;
        } else {
            pl_start_motion(f, 2, 246);
            pl_held_item_fire(f);
            f->vel.x = f->vel.z = f->acc.x = f->acc.z = 0.0f;
            f->vel.y /= 8.0f;
            f->f728c = f->acc.y;
            f->acc.y /= 16.0f;
            f->timer = 7;
            f->count_a = 0;
            f->count_b = 50;
            f->count_c = 30;
            f->step2 = 1;
        }
        break;
    case 4:
    case 16:
        if (f->ground_mode != 2) {
            pl_start_motion(f, 2, 86);
            pl_set_hand_face_by_char(f, k_mode15_enter_hand_faces);
            f->timer = 10;
            f->count_a = 0;
            f->step2 = 0;
        } else {
            pl_start_motion(f, 2, 88);
            pl_set_hand_face_by_char(f, k_mode15_enter_hand_faces);
            f->timer = 10;
            f->count_a = 0;
            f->step2 = 1;
        }
        break;
    case 15:
        if (f->ground_mode != 2) {
            pl_start_motion(f, 2, 119);
            f->timer = 10;
            f->count_a = 0;
            f->count_b = 30;
            f->step2 = 0;
        } else {
            pl_start_motion(f, 2, 121);
            f->timer = 10;
            f->count_a = 0;
            f->count_b = 30;
            f->vel.x = f->vel.z = f->acc.x = f->acc.z = 0.0f;
            f->vel.y /= 8.0f;
            f->f728c = f->acc.y;
            f->acc.y /= 16.0f;
            f->step2 = 1;
        }
        break;
    case 5:
    case 6:
    case 7:
        if (f->ground_mode != 2) {
            pl_start_motion(f, 2, 197);
            f->timer = 13;
            f->count_a = 13;
            f->step2 = 0;
            f->f0c = 0;
            if (f->step == 6) {
                obj_set_record_char((GameObject *)f, 98);
            }
            if (f->step == 7) {
                obj_set_record_char((GameObject *)f, 100);
            }
        } else {
            pl_start_motion(f, 2, 201);
            f->timer = 13;
            f->count_a = 13;
            f->step2 = 1;
            f->f0c = 0;
            if (f->step == 6) {
                obj_set_record_char((GameObject *)f, 99);
            }
            if (f->step == 7) {
                obj_set_record_char((GameObject *)f, 101);
            }
        }
        break;
    case 14:
        if (f->ground_mode != 2) {
            pl_start_motion(f, 2, 74);
            f->timer = 10;
            f->count_a = 13;
            f->step2 = 0;
            f->f0c = 0;
        } else {
            pl_start_motion(f, 2, 101);
            f->timer = 10;
            f->count_a = 13;
            f->step2 = 1;
            f->f0c = 0;
            dist_limit = g_fighter_distance;
            if (200.0f > dist_limit) {
                dist_limit = 200.0f;
            }
            if (dist_limit == 0.0f) {
                dist_limit = 1.0e-4f;
            }
            f->move_speed = f->pos.y - f->opponent->pos.y + -50.0f;
            f->rot.x = math_atan_angle16(f->move_speed / dist_limit);
        }
        break;
    case 8:
        if (f->ground_mode != 2) {
            pl_start_motion(f, 2, 253);
            f->timer = 20;
            f->step2 = 0;
            f->f0c = 0;
        } else {
            pl_start_motion(f, 2, 254);
            f->timer = 20;
            f->step2 = 1;
            f->f0c = 0;
        }
        break;
    case 9:
    case 10:
    case 12:
        if (f->ground_mode != 2) {
            pl_start_motion(f, 2, 235);
            f->timer = 8;
            f->count_a = 10;
            f->step2 = 0;
            f->f0c = 0;
            break;
        } else {
            pl_start_motion(f, 2, 236);
            f->timer = 8;
            if (0U) {
                f->timer = 20;
            }
            f->count_a = 10;
            f->step2 = 1;
            f->f0c = 0;
        }
        break;
    default:
        break;
    }
}
