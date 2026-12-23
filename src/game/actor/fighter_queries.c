/* @unit 0c09b7a4-0c09c974 -macsave=1 -extra=a=400 */

#define OWN_g_players
#include "game/globals.h"

typedef struct {
    unsigned short motion;
    unsigned char frame;
    signed char a, b, c;
} VibEnt;

typedef struct {
    unsigned char v[1];
} VibByte;

typedef struct {
    float near, mid, far;
} DistRec;

extern Fighter g_players[2];
extern VibByte k_vib_preset_byte_a;
extern VibByte k_vib_preset_byte_b;
extern VibByte k_vib_custom_byte_a;
extern VibByte k_vib_custom_byte_b;
extern short g_pl_hit_freeze_timer;
extern DistRec k_pl_distance_ranges_by_char[];

extern int vib_port_has_vibration(int h);
extern int game_is_battle_active(void);
extern void pdVibSetStopTime(int h, char *a, char *b, int n);
extern void pdVibStart(int h, signed char *a, int n);
extern void pdVibMxStop(int h);
extern void obj_clear_slot_contact(int id);
extern void obj_collect_slot_contacts(Fighter *p);
extern void pl_change_state(Fighter *p, int st, int f);
extern void fx_spawn_ground_burst(Vec3 *pos, int n);
extern void fx_spawn_eight_point_effect(int id, Vec3 *pos);
extern void snd_play_floor_land_se(int id, int n);
extern void fx_spawn_double_ring(int id, Vec3 *pos);
extern void snd_play_floor_impact_se(int id, int n);
extern void fxslot_start_dim(int n);
extern void fx_spawn_hit_freeze_sprites(GameObject *, signed char);
extern void snd_play_side_se(int id, int se);
extern float math_cos_angle16(int a);
extern float math_sin_angle16(int a);

void pl_vib_start_preset(register Fighter *p, char n)
{
    struct {
        VibByte b, p1[3];
        VibByte a, p5[3];
    } w;
    int i = 0;
    unsigned char *pb;

    w.a = k_vib_preset_byte_a;
    pb = (unsigned char *)&w;
    w.b = k_vib_preset_byte_b;
    if (!g_vib_disabled && game_is_battle_active() && !p->cpu_controlled) {
        if (vib_port_has_vibration(g_vib_handles[p->slot][i]) == 0) {
            i++;
            if (vib_port_has_vibration(g_vib_handles[p->slot][i]) == 0) {
                return;
            }
        }
        p->f72b4[0] = 1;
        p->f72b4[1] = 1;
        p->f72b4[2] = k_vib_presets[n][0];
        p->f72b4[3] = k_vib_presets[n][1];
        p->f72b4[4] = 0;
        *pb = k_vib_presets[n][2];
        pdVibSetStopTime(g_vib_handles[p->slot][i], (char *)&w.a, (char *)pb, 1);
        p->f72b2 = 2;
        p->f72b3 = k_vib_presets[n][2];
    }
}

void pl_vib_start_custom(Fighter *p, char x, char y, char t)
{
    struct {
        VibByte b, p1[3];
        VibByte a, p5[3];
    } w;
    int i = 0;
    unsigned char *pb;

    w.a = k_vib_custom_byte_a;
    pb = (unsigned char *)&w;
    w.b = k_vib_custom_byte_b;
    if (!g_vib_disabled && !p->cpu_controlled) {
        if (vib_port_has_vibration(g_vib_handles[p->slot][i]) == 0) {
            i++;
            if (vib_port_has_vibration(g_vib_handles[p->slot][i]) == 0) {
                return;
            }
        }
        p->f72b4[0] = 1;
        p->f72b4[1] = 1;
        p->f72b4[2] = x;
        p->f72b4[3] = y;
        p->f72b4[4] = 0;
        *pb = 255;
        pdVibSetStopTime(g_vib_handles[p->slot][i], (char *)&w.a.v[0], (char *)pb, 1);
        p->f72b2 = 2;
        p->f72b3 = t;
    }
}

void pl_vib_update(Fighter *p)
{
    int i = 0;

    if (p->f72b2) {
        if ((unsigned char)--p->f72b2 == 0 && p->cpu_controlled == 0) {
            if (vib_port_has_vibration(g_vib_handles[p->slot][i]) == 0) {
                i++;
                if (vib_port_has_vibration(g_vib_handles[p->slot][i]) == 0) {
                    return;
                }
            }
            if (g_vib_disabled == 0) {
                pdVibStart(g_vib_handles[p->slot][i], p->f72b4, 1);
            }
        }
    }
    if (p->f72b3) {
        if ((unsigned char)--p->f72b3 == 0 && p->cpu_controlled == 0) {
            if (vib_port_has_vibration(g_vib_handles[p->slot][i]) == 0) {
                i++;
                if (vib_port_has_vibration(g_vib_handles[p->slot][i]) == 0) {
                    return;
                }
            }
            pdVibMxStop(g_vib_handles[p->slot][i]);
        }
    }
}

void pl_vib_stop(Fighter *p)
{
    int i = 0;

    if (p->cpu_controlled == 0) {
        if (vib_port_has_vibration(g_vib_handles[p->slot][i]) == 0) {
            i++;
            if (vib_port_has_vibration(g_vib_handles[p->slot][i]) == 0) {
                return;
            }
        }
        pdVibMxStop(g_vib_handles[p->slot][i]);
    }
}

void vib_stop_all(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (vib_port_has_vibration(g_vib_handles[i][0])) {
            pdVibMxStop(g_vib_handles[i][0]);
        }
        if (vib_port_has_vibration(g_vib_handles[i][1])) {
            pdVibMxStop(g_vib_handles[i][1]);
        }
    }
}

int vib_is_any_active(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        if (vib_port_has_vibration(g_vib_handles[i][0])) {
            return 1;
        }
        if (vib_port_has_vibration(g_vib_handles[i][1])) {
            return 1;
        }
    }
    return 0;
}

void pl_apply_part_changes_by_motion(Fighter *p, VibEnt *t)
{
    int i;

    for (i = 0; t[i].motion != 0x999; i++) {
        if (t[i].motion == (p->motion_bank << 8) + p->motion_id) {
            if (t[i].frame == p->motion_frame) {
                p->effect_flag_b = t[i].a;
                p->effect_flag_c = t[i].b;
                if (p->power_form == 0) {
                    p->effect_flag_a = t[i].c;
                }
            }
        }
    }
}

void pl_set_hand_face_by_char(Fighter *p, signed char (*t)[3])
{
    p->effect_flag_a = t[p->chara][0];
    p->effect_flag_b = t[p->chara][1];
    p->effect_flag_c = t[p->chara][2];
}

void pl_set_hand_face_by_char_at_frame(Fighter *p, char frame, signed char (*t)[3])
{
    if (p->motion_frame >= frame) {
        p->effect_flag_a = t[p->chara][0];
        p->effect_flag_b = t[p->chara][1];
        p->effect_flag_c = t[p->chara][2];
    }
}

void pl_update_hand_face_by_motion(Fighter *p)
{
    switch ((p->motion_bank << 8) + p->motion_id) {
    case 0x24E:
    case 0x24F:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_motion_24e);
        break;
    case 0x250:
    case 0x251:
    case 0x252:
    case 0x253:
    case 0x254:
    case 0x255:
    case 0x256:
    case 0x257:
    case 0x258:
    case 0x259:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_motion_250);
        break;
    case 0x236:
    case 0x237:
    case 0x238:
    case 0x239:
    case 0x23A:
    case 0x23B:
    case 0x25A:
    case 0x25B:
    case 0x25C:
    case 0x25D:
    case 0x25E:
    case 0x25F:
    case 0x267:
    case 0x268:
    case 0x269:
    case 0x26A:
    case 0x26B:
    case 0x26D:
    case 0x26E:
    case 0x271:
    case 0x272:
    case 0x276:
    case 0x277:
    case 0x278:
    case 0x279:
    case 0x27A:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_motion_236);
        break;
    case 0x21A:
    case 0x21E:
    case 0x21F:
    case 0x220:
    case 0x242:
    case 0x243:
    case 0x244:
    case 0x248:
    case 0x249:
    case 0x24A:
    case 0x264:
    case 0x265:
    case 0x266:
    case 0x2C2:
    case 0x2C3:
    case 0x2C4:
    case 0x2C5:
    case 0x2C6:
    case 0x2C7:
    case 0x2C8:
    case 0x2C9:
    case 0x2CA:
    case 0x2CB:
    case 0x2CC:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_motion_21a);
        break;
    case 0x2CF:
    case 0x2D0:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_motion_2cf);
        break;
    case 0x2D1:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_motion_2d1);
        pl_set_hand_face_by_char_at_frame(p, 19, k_hand_faces_motion_2d1_frame19);
        pl_set_hand_face_by_char_at_frame(p, 38, k_hand_faces_motion_2d1_frame38);
        pl_set_hand_face_by_char_at_frame(p, 39, k_hand_faces_motion_2d1);
        break;
    case 0x2D3:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_motion_2d3);
        break;
    case 0x2D4:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_motion_2d4);
        break;
    case 0x2D7:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_motion_2d7);
        pl_set_hand_face_by_char_at_frame(p, 7, k_hand_faces_motion_2d7_frame7);
        pl_set_hand_face_by_char_at_frame(p, 10, k_hand_faces_motion_2d7_frame10);
        break;
    case 0x2D8:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_motion_2d8);
        break;
    case 0x2D9:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_motion_2d9);
        pl_set_hand_face_by_char_at_frame(p, 1, k_hand_faces_motion_2d9_frame1);
        pl_set_hand_face_by_char_at_frame(p, 12, k_hand_faces_motion_2d9_frame12);
        pl_set_hand_face_by_char_at_frame(p, 13, k_hand_faces_motion_2d9_frame13);
        break;
    case 0x2DA:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_motion_2da);
        pl_set_hand_face_by_char_at_frame(p, 1, k_hand_faces_motion_2da_frame1);
        pl_set_hand_face_by_char_at_frame(p, 12, k_hand_faces_motion_2da_frame12);
        pl_set_hand_face_by_char_at_frame(p, 13, k_hand_faces_motion_2da_frame13);
        break;
    case 0x2DB:
    case 0x2DC:
    case 0x2DD:
    case 0x2DE:
    case 0x2DF:
    case 0x2E0:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_motion_2db);
        break;
    case 0x2E5:
    case 0x2E6:
    case 0x2E7:
    case 0x2E8:
    case 0x2E9:
    case 0x2EA:
    case 0x2EB:
    case 0x2EC:
    case 0x2ED:
    case 0x2EE:
    case 0x2EF:
    case 0x2F0:
    case 0x2F1:
    case 0x2F2:
    case 0x2F3:
    case 0x2F4:
    case 0x2F5:
    case 0x2F6:
    case 0x2F7:
    case 0x2F8:
    case 0x2F9:
    case 0x2FA:
    case 0x2FB:
    case 0x2FC:
    case 0x2FD:
    case 0x2FE:
    case 0x2FF:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_motion_2e5);
        break;
    case 0x0:
    case 0x3:
    case 0x4:
    case 0x6:
    case 0x9:
    case 0x19:
    case 0x1B:
    case 0x1C:
        pl_set_hand_face_by_char_at_frame(p, 0, k_hand_faces_default);
        break;
    }
}

int pl_is_any_in_throw(void)
{
    if (g_players[0].ctrl == 2) {
        return 1;
    }
    if (g_players[0].ctrl == 3) {
        return 1;
    }
    if (g_players[1].ctrl == 2) {
        return 1;
    }
    if (g_players[1].ctrl == 3) {
        return 1;
    }
    return 0;
}

void pl_refresh_climbing_fighters(void)
{
    if (g_players[0].state_id == 36 || g_players[0].state_id == 39) {
        g_players[0].pos.y += 3.0f;
    }
    if (g_players[1].state_id == 36 || g_players[1].state_id == 39) {
        g_players[1].pos.y += 3.0f;
    }
    if (g_players[0].state_id == 34) {
        obj_clear_slot_contact(g_players[0].slot);
        obj_collect_slot_contacts(&g_players[0]);
        pl_change_state(&g_players[0], 34, 1);
    }
    if (g_players[1].state_id == 34) {
        obj_clear_slot_contact(g_players[1].slot);
        obj_collect_slot_contacts(&g_players[1]);
        pl_change_state(&g_players[1], 34, 1);
    }
}

int pl_is_attack_button_pressed(Fighter *p, int mask)
{
    int x = p->f71fc | p->buttons_buffered | p->pressed;
    if (x & 4) {
        return 0;
    }
    if ((p->pressed & mask) & 0x600) {
        return 1;
    }
    return 0;
}

void pl_spawn_hit_effect_with_se(Fighter *p)
{
    if (p->surface_type == 2) {
        fx_spawn_ground_burst(&p->pos, 1);
    } else {
        fx_spawn_eight_point_effect(p->slot, &p->pos);
    }
    snd_play_floor_land_se(p->slot, p->surface_type);
}

void pl_spawn_floor_impact(Fighter *p)
{
    if (p->surface_type == 2) {
        fx_spawn_ground_burst(&p->pos, 2);
    } else {
        fx_spawn_double_ring(p->slot, &p->pos);
    }
    snd_play_floor_impact_se(p->slot, p->surface_type);
}

void pl_start_hit_freeze(Fighter *p)
{
    p->f7232 = 1;
    p->opponent->f7232 = 1;
    g_pl_hit_freeze_timer = 40;
    fxslot_start_dim(40);
    fx_spawn_hit_freeze_sprites((GameObject *)p, p->ground_mode == 2 ? 1 : 0);
    snd_play_side_se(p->slot, 41);
    p->power_gauge = 0;
    pl_vib_start_preset(p, 11);
}

void pl_reset_combo_counter(Fighter *p)
{
    if (p->opponent->combo_count > 10) {
        p->opponent->combo_count = 10;
    }
    p->opponent->combo_count = 0;
}

void pl_start_extra_pushback(Fighter *p)
{
    int i = 0;

    if (p->state_id == 11) {
        p->f7225 = 0;
        return;
    }
    if (p->f7294) {
        p->f72a8 = p->f72a8 - (int)(p->f7212 * 737280.0f / 360.0f);
    } else {
        p->f72a8 = p->rot.y - (int)(p->f7212 * 737280.0f / 360.0f);
    }
    p->f72a8 &= 0xFFFF;
    while (k_pl_extra_pushback_speeds[p->f7213][i] > 0.0f) {
        i++;
    }
    if (p->hitstop >= i) {
    }
    p->f7225 = 1;
    p->f7226 = 64;
    p->f7228 = 5;
}

int pl_step_extra_pushback(Fighter *p)
{
    if (p->f7225) {
        if (k_pl_extra_pushback_speeds[p->f7213][p->f7225 - 1] > 0.0f) {
            p->pos.x +=
                3.0f * (math_cos_angle16(0x14000 - p->f72a8) * k_pl_extra_pushback_speeds[p->f7213][p->f7225]);
            p->pos.z +=
                3.0f * (math_sin_angle16(0x14000 - p->f72a8) * k_pl_extra_pushback_speeds[p->f7213][p->f7225]);
            p->f7225++;
            return 1;
        }
        p->f7225 = 0;
        pl_reset_combo_counter(p);
    }
    return 0;
}

int pl_get_held_item_class(Fighter *p)
{
    if (p->held_obj) {
        if (p->held_obj->kind == 1)
            return 1;
        if (p->held_obj->kind == 6) {
            switch (p->held_obj->item_kind) {
            case 0:
                return 2;
            case 1:
                return 3;
            case 2:
                return 4;
            case 3:
                return 5;
            case 4:
                return 6;
            case 5:
                return 7;
            case 6:
                return 8;
            case 7:
                return 9;
            case 8:
                return 10;
            case 9:
                return 11;
            case 10:
                return 12;
            case 11:
                return 13;
            case 12:
                return 14;
            case 13:
                return 15;
            case 14:
                return 16;
            case 15:
                return 17;
            case 16:
                return 18;
            case 17:
                return 19;
            }
        }
    }
    return 0;
}

int pl_can_release_held_item(Fighter *p)
{
    if (p->held_obj) {
        if (p->held_obj->kind == 1) {
            if (p->held_obj->mode == 5) {
                return 0;
            }
        }
        if (p->held_obj->kind == 6) {
            if (p->held_obj->count_c) {
                return 0;
            }
        }
    }
    return 1;
}

void pl_mash_reduce_counter(Fighter *p, unsigned char *c)
{
    if (0x6C4 & p->pressed) {
        if ((*c) != 0) {
            (*c)--;
        }
    }
    if (0x30 & p->pressed) {
        if (*c > 1) {
            *c -= 2;
        }
    }
    if ((0xF0 & p->held) == 0 && (p->released & 0xF0) && (*c) != 0) {
        (*c)--;
    }
}

void pl_update_distance_flags(Fighter *p)
{
    if (g_fighter_distance >= k_pl_distance_ranges_by_char[p->chara].near) {
        p->f72ad = 0;
    } else {
        p->f72ad = 1;
    }
    if (g_fighter_distance < k_pl_distance_ranges_by_char[p->chara].mid) {
        p->f72ae = 1;
    } else {
        p->f72ae = 0;
    }
    if (g_fighter_distance > k_pl_distance_ranges_by_char[p->chara].far) {
        p->f72af = 0;
    } else {
        p->f72af = 1;
    }
}

signed char pl_get_hit_count_of_opponent(Fighter *p)
{
    signed char i;

    for (i = 0; i < p->nhits; i++) {
        if (p->hits[i] == &g_players[1 - p->slot]) {
            return p->hit_count;
        }
    }
    return 0;
}

Fighter *pl_find_opponent_in_hit_list(Fighter *p)
{
    signed char i;

    for (i = 0; i < p->nhits; i++) {
        if (p->hits[i] == &g_players[1 - p->slot]) {
            return p->hits[i];
        }
    }
    return 0;
}

Fighter *pl_find_opponent_in_target_list(Fighter *p)
{
    signed char i;

    for (i = 0; i < p->ncontacts; i++) {
        if (p->contacts[i] == &g_players[1 - p->slot]) {
            return p->contacts[i];
        }
    }
    return 0;
}
