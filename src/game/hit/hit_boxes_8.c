/* hit box data converters, per-frame object lists, hit edit draw (0c025958-0c026c7c) */

/* named globals (symbols.txt) */
int stage_point_in_box(int a4, int a5, int a6, int a7);
int hit_lists_record_overlap(int a4, int a5, int a6, int a7);
int hit_lists_push_apart(int a4, int a5, int a6, int a7);
extern char g_obj_list_heads[];
struct o2A8_uchar {
    char p[0x2A8];
    unsigned char v;
};
int hit_refresh_body_volume(int);
float hit_get_body_top_or_bottom(int, int);
int hit_list_calc_displacement(int);
extern int hit_side_sphere_sphere(int, int);
extern int hit_side_sphere_cylinder(int, int);
extern int hit_side_sphere_box(int, int);
extern int hit_side_cylinder_sphere(int, int);
extern int hit_side_cylinder_cylinder(int, int);
extern int hit_side_cylinder_box(int, int);
extern int hit_side_box_sphere(int, int);
extern int hit_side_box_cylinder(int, int);
extern int hit_side_box_box(int, int);
int conv_s16x6_to_f32(int, int);
int conv_s16x5_to_f32(int, int);
int conv_s16x4_to_f32(int, int);
int hit_load_box_world(int, int, int);
int hit_load_cylinder_world(int, int, int);
int hit_load_sphere_world(int, int, int);
struct o10_float {
    char p[0x10];
    float v;
};
struct o4_float {
    char p[0x4];
    float v;
};
struct oC_float {
    char p[0xC];
    float v;
};
int _quick_evn_mvn(int, int);
int _quick_odd_mvn(int, int);
struct float_rec16 {
    float vals[4];
};
struct float_rec20 {
    float vals[5];
};
struct float_rec24 {
    float vals[6];
};
int hit_find_part_entry(int, int, int, int);
int hit_get_sphere_entry(int, int, int);
int hit_get_cylinder_entry(int, int, int);
int hit_get_box_entry(int, int, int);
struct o8_float {
    char p[0x8];
    float v;
};
float math_signed_sqrt(float);
/* hit_test_part_vs_slot takes a fifth argument, the slot record, that the SH-4 passes on the stack (the callers store it at stk[0], the
   outgoing word, just before the call). On the host it travels in a register, so it has to be named in the call. */
#ifdef NATIVE_PORT
int hit_test_part_vs_slot(int, int, int, int, int);
#define CALL_hit_test_part_vs_slot(a, b, c, d) hit_test_part_vs_slot(a, b, c, d, *(int *)((int)stk + 0))
#else
int hit_test_part_vs_slot(int, int, int, int);
#define CALL_hit_test_part_vs_slot(a, b, c, d) hit_test_part_vs_slot(a, b, c, d)
#endif
struct o14_float {
    char p[0x14];
    float v;
};

int hit_dispatch_shape_pair(int kind, int subkind, int arg_c, int arg_d);

int hit_record_object_contact(int a4, int a5)
{
    register int t0;

    hit_refresh_body_volume(a4);
    hit_refresh_body_volume(a5);
    if ((int)(*(signed char *)((a4 + 0x2A8))) < (int)0x5) {
        *(unsigned char *)((((*(signed char *)((a4 + 0x2A8))) + (0x2A9 + a4)) + 0x0)) =
            (*(signed char *)((a5 + 0x248)));
        *(unsigned int *)(((((*(signed char *)((a4 + 0x2A8))) << 2) + (0x280 + a4)) + 0x0)) =
            (0x264 + a5);
        t0 = *(signed char *)((a4 + 0x2A8));
        (((struct o2A8_uchar *)(a4))->v) = (t0 + 0x1);
        *(unsigned int *)(((((signed char)((t0 + 0x1) - 1) << 2) + (0x294 + a4)) + 0x0)) = a5;
    }
    if ((int)(*(signed char *)((a5 + 0x2A8))) < (int)0x5) {
        *(unsigned char *)((((*(signed char *)((a5 + 0x2A8))) + (0x2A9 + a5)) + 0x0)) =
            (*(signed char *)((a4 + 0x248)));
        *(unsigned int *)(((((*(signed char *)((a5 + 0x2A8))) << 2) + (0x280 + a5)) + 0x0)) =
            (0x264 + a4);
        t0 = *(signed char *)((a5 + 0x2A8));
        (((struct o2A8_uchar *)(a5))->v) = (t0 + 0x1);
        *(unsigned int *)(((((signed char)((t0 + 0x1) - 1) << 2) + (0x294 + a5)) + 0x0)) = a4;
    }
    return 0x2A8;
}

int hit_is_new_contact(int a4, int a5)
{
    register int t0;
    register int t1;

    t0 = (a4 + 0x294);
    t1 = 0x0;
    for (;;) {
        if ((*(int *)((t0 + 0x0))) == a5) {
            break;
        }
        t1 = (t1 + 0x1);
        t0 = (t0 + 0x4);
        if ((int)t1 >= (int)0x5) {
            return 0x1;
        }
    }
    return 0x0;
}


int hit_world_calc_displacement(void)
{
    hit_list_calc_displacement(0xC7E40C4); /* the players, then the object classes' lists */
    hit_list_calc_displacement(*(int *)0xC7E4074);
    hit_list_calc_displacement(*(int *)0xC7E4078);
    hit_list_calc_displacement(*(int *)0xC7E407C);
    return hit_list_calc_displacement(*(int *)0xC7E4080);
}

int hit_dispatch_shape_pair(int kind, int subkind, int arg_c, int arg_d)
{
    switch (kind & 15) {
    case 0:
        switch (subkind & 15) {
        case 0:
            kind = hit_side_sphere_sphere(arg_c, arg_d);
            break;
        case 1:
            kind = hit_side_sphere_cylinder(arg_c, arg_d);
            break;
        case 2:
            kind = hit_side_sphere_box(arg_c, arg_d);
            break;
        }
        break;
    case 1:
        switch (subkind & 15) {
        case 0:
            kind = hit_side_cylinder_sphere(arg_c, arg_d);
            break;
        case 1:
            kind = hit_side_cylinder_cylinder(arg_c, arg_d);
            break;
        case 2:
            kind = hit_side_cylinder_box(arg_c, arg_d);
            break;
        }
        break;
    case 2:
        switch (subkind & 15) {
        case 0:
            kind = hit_side_box_sphere(arg_c, arg_d);
            break;
        case 1:
            kind = hit_side_box_cylinder(arg_c, arg_d);
            break;
        case 2:
            kind = hit_side_box_box(arg_c, arg_d);
            break;
        }
        break;
    }
    return kind;
}

int hit_get_object_contact_side(int a4, int a5)
{
    return hit_dispatch_shape_pair((*(signed char *)((a4 + 0x248))),
                                   (*(signed char *)((a5 + 0x248))), (a4 + 0x24C), (a5 + 0x24C));
}

float hit_get_raw_volume_top(int a4, int a5, int a6)
{
    int stk[15];
    register float u27;
    register float u17;
    register float u7;

    if (((signed char)a4 & 0xF) != 0) {
        if (((signed char)a4 & 0xF) != 1) {
            if (((signed char)a4 & 0xF) != 2) {
            } else {
                conv_s16x6_to_f32((((int)stk + 0) + 0x14), a5);
                hit_load_box_world(a6, (((int)stk + 0) + 0x14), (((int)stk + 0) + 0x14));
                u7 = ((*(float *)(((int)stk + 24))) + (*(float *)(((int)stk + 36))));
            }
            u17 = u7;
        } else {
            conv_s16x5_to_f32(((int)stk + 0), a5);
            hit_load_cylinder_world(a6, ((int)stk + 0), ((int)stk + 0));
            u17 = ((*(float *)(((int)stk + 4))) + (*(float *)(((int)stk + 16))));
        }
        u27 = u17;
    } else {
        conv_s16x4_to_f32((((int)stk + 0) + 0x2C), a5);
        hit_load_sphere_world(a6, (((int)stk + 0) + 0x2C), (((int)stk + 0) + 0x2C));
        u27 = ((*(float *)(((int)stk + 48))) + (*(float *)(((int)stk + 56))));
    }
    return u27;
}

float hit_get_volume_top(int a4, int a5)
{
    int stk[15];
    register float u27;
    register float u17;
    register float u7;

    if (((signed char)a4 & 0xF) != 0) {
        if (((signed char)a4 & 0xF) != 1) {
            if (((signed char)a4 & 0xF) != 2) {
            } else {
                {
                    struct mv6 {
                        int w[6];
                    };
                    *(struct mv6 *)((((int)stk + 0) + 0x14)) = *(struct mv6 *)(a5);
                }
                u7 = (((((struct o4_float *)((((int)stk + 0) + 0x14)))->v)) +
                      ((((struct o10_float *)((((int)stk + 0) + 0x14)))->v)));
            }
            u17 = u7;
        } else {
            {
                struct mv5 {
                    int w[5];
                };
                *(struct mv5 *)(((int)stk + 0)) = *(struct mv5 *)(a5);
            }
            u17 = (((((struct o4_float *)(((int)stk + 0)))->v)) +
                   ((((struct o10_float *)(((int)stk + 0)))->v)));
        }
        u27 = u17;
    } else {
        {
            struct mv4 {
                int w[4];
            };
            *(struct mv4 *)((((int)stk + 0) + 0x2C)) = *(struct mv4 *)(a5);
        }
        u27 = (((((struct o4_float *)((((int)stk + 0) + 0x2C)))->v)) +
               ((((struct oC_float *)((((int)stk + 0) + 0x2C)))->v)));
    }
    return u27;
}

float hit_get_raw_cylinder_radius(int a4)
{
    int stk[5];

    conv_s16x5_to_f32(((int)stk + 0), a4);
    return (*(float *)(((int)stk + 12)));
}

float hit_get_raw_volume_bottom(int a4, int a5, int a6)
{
    int stk[15];
    register float u27;
    register float u17;
    register float u7;

    if (((signed char)a4 & 0xF) != 0) {
        if (((signed char)a4 & 0xF) != 1) {
            if (((signed char)a4 & 0xF) != 2) {
            } else {
                conv_s16x6_to_f32((((int)stk + 0) + 0x14), a5);
                hit_load_box_world(a6, (((int)stk + 0) + 0x14), (((int)stk + 0) + 0x14));
                u7 = ((*(float *)(((int)stk + 24))) - (*(float *)(((int)stk + 36))));
            }
            u17 = u7;
        } else {
            conv_s16x5_to_f32(((int)stk + 0), a5);
            hit_load_cylinder_world(a6, ((int)stk + 0), ((int)stk + 0));
            u17 = ((*(float *)(((int)stk + 4))) - (*(float *)(((int)stk + 16))));
        }
        u27 = u17;
    } else {
        conv_s16x4_to_f32((((int)stk + 0) + 0x2C), a5);
        hit_load_sphere_world(a6, (((int)stk + 0) + 0x2C), (((int)stk + 0) + 0x2C));
        u27 = ((*(float *)(((int)stk + 48))) - (*(float *)(((int)stk + 56))));
    }
    return u27;
}

float hit_get_volume_bottom(int selector, void *rec)
{
    struct float_rec20 rec20;
    struct float_rec24 rec24;
    struct float_rec16 rec16;
    float diff;

    switch ((signed char)selector & 15) {
    case 0:
        rec16 = *(struct float_rec16 *)rec;
        diff = rec16.vals[1] - rec16.vals[3];
        break;
    case 1:
        rec20 = *(struct float_rec20 *)rec;
        diff = rec20.vals[1] - rec20.vals[4];
        break;
    case 2:
        rec24 = *(struct float_rec24 *)rec;
        diff = rec24.vals[1] - rec24.vals[4];
        break;
    }
    return diff;
}

int hit_get_body_entry_and_kind(int a4, int a5)
{
    int stk[15];
    register int t1;
    register int t2;

    t1 = hit_find_part_entry(a5, 0x1, (*(signed char *)((a5 + 0x102))), 0x0);
    t2 = *(signed char *)((t1 + 0x1));
    if ((t2 & 0xF) != 0) {
        if ((t2 & 0xF) != 1) {
            if ((t2 & 0xF) == 2) {
                *(unsigned int *)((a4 + 0x0)) =
                    (hit_get_box_entry(a5, (*(short *)((t1 + 0x2))), (((int)stk + 0) + 0x14)));
            }
        } else {
            *(unsigned int *)((a4 + 0x0)) =
                (hit_get_cylinder_entry(a5, (*(short *)((t1 + 0x2))), ((int)stk + 0)));
        }
    } else {
        *(unsigned int *)((a4 + 0x0)) =
            (hit_get_sphere_entry(a5, (*(short *)((t1 + 0x2))), (((int)stk + 0) + 0x2C)));
    }
    return (*(signed char *)((t1 + 0x1)));
}

float hit_get_body_height(int a4)
{
    register float t0;
    register float t1;

    t0 = hit_get_body_top_or_bottom(a4, 0x0);
    t1 = hit_get_body_top_or_bottom(a4, 0x1);
    return (t0 - t1);
}

int hit_has_any_contact(int a4)
{
    if ((*(signed char *)((a4 + 0x2A8))) == 0) {
        if ((*(signed char *)((a4 + 0x2D8))) != 0) {
            return 0x1;
        }
        return 0x0;
    }
    return 0x1;
}

int hit_get_body_entry_and_shape(int a4, int a5)
{
    int stk[15];
    register int t1;
    register int t2;

    t1 = hit_find_part_entry(a4, 0x1, (*(signed char *)((a4 + 0x102))), 0x0);
    t2 = *(signed char *)((t1 + 0x1));
    if ((t2 & 0xF) != 0) {
        if ((t2 & 0xF) != 1) {
            if ((t2 & 0xF) == 2) {
                *(unsigned int *)((a5 + 0x0)) =
                    (hit_get_box_entry(a4, (*(short *)((t1 + 0x2))), (((int)stk + 0) + 0x14)));
            }
        } else {
            *(unsigned int *)((a5 + 0x0)) =
                (hit_get_cylinder_entry(a4, (*(short *)((t1 + 0x2))), ((int)stk + 0)));
        }
    } else {
        *(unsigned int *)((a5 + 0x0)) =
            (hit_get_sphere_entry(a4, (*(short *)((t1 + 0x2))), (((int)stk + 0) + 0x2C)));
    }
    return ((*(signed char *)((t1 + 0x1))) & 0xF);
}

int hit_get_wall_contact_side(int a4)
{
    int stk[16];
    register int t1;
    register int t2;
    register int t22;
    register int t24;
    register int t31;
    register int t32;
    register int t37;
    register int t19;
    register int t21;
    register int t23;

    t1 = hit_find_part_entry(a4, 0x1, (*(signed char *)((a4 + 0x102))), 0x0);
    t2 = *(signed char *)((t1 + 0x1));
    if ((t2 & 0xF) != 0) {
        if ((t2 & 0xF) != 1) {
            if ((t2 & 0xF) == 2) {
                hit_get_box_entry(a4, (*(short *)((t1 + 0x2))), (((int)stk + 4) + 0x14));
                hit_load_box_world(a4, (((int)stk + 4) + 0x14), (((int)stk + 4) + 0x14));
                t19 = (((int)stk + 4) + 0x14);
            }
        } else {
            hit_get_cylinder_entry(a4, (*(short *)((t1 + 0x2))), ((int)stk + 4));
            hit_load_cylinder_world(a4, ((int)stk + 4), ((int)stk + 4));
            t19 = ((int)stk + 4);
        }
    } else {
        hit_get_sphere_entry(a4, (*(short *)((t1 + 0x2))), (((int)stk + 4) + 0x2C));
        hit_load_sphere_world(a4, (((int)stk + 4) + 0x2C), (((int)stk + 4) + 0x2C));
        t19 = (((int)stk + 4) + 0x2C);
    }
    t22 = t21;
    t24 = 0x0;
    for (;;) {
        if ((int)t24 >= (int)(*(signed char *)((a4 + 0x2A8)))) {
            break;
        }
        t23 = t24;
        t23 = (t23 << 2);
        *(int *)((int)stk + 0) = ((*(int *)((((0x294 + a4) + t23) + 0x0))));
        t22 = (*(signed char *)((t1 + 0x1)));
        t31 = CALL_hit_test_part_vs_slot(t22, (*(signed char *)((((0x2A9 + a4) + t24) + 0x0))), t19,
                                (*(int *)((((0x280 + a4) + t23) + 0x0))));
        t22 = t31;
        if ((int)(signed char)t31 < (int)0x4) {
            t24 = (t24 + 0x1);
            continue;
        }
        return t22;
    }
    t32 = 0x0;
    for (;;) {
        if ((int)t32 >= (int)(*(signed char *)((a4 + 0x2D8)))) {
            return 0x0;
        }
        t37 = hit_dispatch_shape_pair((*(signed char *)((t1 + 0x1))),
                                      (*(signed char *)((((0x2B8 + a4) + t32) + 0x0))), t19,
                                      (*(int *)((((t32 << 2) + (0x2C0 + a4)) + 0x0))));
        if ((int)(signed char)t37 >= (int)0x4) {
            break;
        }
        t32 = (t32 + 0x1);
    }
    return t37;
}

int hit_get_solid_wall_contact_side(int a4)
{
    int stk[16];
    register int t1;
    register int t2;
    int t23;
    register int t25;
    register int t30;
    register int t36;
    register int t37;
    register int t42;
    register int t19;
    register int t21;
    register int t22;
    register int t24;

    t1 = hit_find_part_entry(a4, 0x1, (*(signed char *)((a4 + 0x102))), 0x0);
    t2 = *(signed char *)((t1 + 0x1));
    if ((t2 & 0xF) != 0) {
        if ((t2 & 0xF) != 1) {
            if ((t2 & 0xF) == 2) {
                hit_get_box_entry(a4, (*(short *)((t1 + 0x2))), (((int)stk + 4) + 0x14));
                hit_load_box_world(a4, (((int)stk + 4) + 0x14), (((int)stk + 4) + 0x14));
                t19 = (((int)stk + 4) + 0x14);
            }
        } else {
            hit_get_cylinder_entry(a4, (*(short *)((t1 + 0x2))), ((int)stk + 4));
            hit_load_cylinder_world(a4, ((int)stk + 4), ((int)stk + 4));
            t19 = ((int)stk + 4);
        }
    } else {
        hit_get_sphere_entry(a4, (*(short *)((t1 + 0x2))), (((int)stk + 4) + 0x2C));
        hit_load_sphere_world(a4, (((int)stk + 4) + 0x2C), (((int)stk + 4) + 0x2C));
        t19 = (((int)stk + 4) + 0x2C);
    }
    t23 = t22;
    t25 = 0x0;
    for (;;) {
        if ((int)t25 >= (int)(*(signed char *)((a4 + 0x2A8)))) {
            break;
        }
        t21 = 0x294;
        t23 = t25;
        t23 = (t23 << 2);
        t21 = (t21 + a4);
        t23 = (t23 + t21);
        t23 = (*(int *)((t23 + 0x0)));
        t30 = *(signed char *)((t23 + 0x2));
        t23 = t30;
        if ((t30 != 1) && (t23 != 2)) {
            t25 = (t25 + 0x1);
            continue;
        }
        t21 = 0x294;
        t24 = t25;
        t24 = (t24 << 2);
        t21 = (t21 + a4);
        t21 = (t21 + t24);
        *(int *)((int)stk + 0) = ((*(int *)((t21 + 0x0))));
        t23 = (*(signed char *)((t1 + 0x1)));
        t36 = CALL_hit_test_part_vs_slot(t23, (*(signed char *)((((0x2A9 + a4) + t25) + 0x0))), t19,
                                (*(int *)((((0x280 + a4) + t24) + 0x0))));
        t23 = t36;
        if ((int)(signed char)t36 < (int)0x4) {
            t25 = (t25 + 0x1);
            continue;
        }
        return t23;
    }
    t37 = 0x0;
    for (;;) {
        if ((int)t37 >= (int)(*(signed char *)((a4 + 0x2D8)))) {
            return 0x0;
        }
        t42 = hit_dispatch_shape_pair((*(signed char *)((t1 + 0x1))),
                                      (*(signed char *)((((0x2B8 + a4) + t37) + 0x0))), t19,
                                      (*(int *)((((t37 << 2) + (0x2C0 + a4)) + 0x0))));
        if ((int)(signed char)t42 >= (int)0x4) {
            break;
        }
        t37 = (t37 + 0x1);
    }
    return t42;
}


int stage_point_in_cylinder(int a4, int a5)
{
    register int t0;
    register float u0;
    register float u1;
    register float u2;
    register float u3;
    register float u4;

    u0 = *(float *)((a5 + 0x0));
    u1 = *(float *)((a4 + 0x0));
    u2 = (((struct o8_float *)(a4))->v);
    u3 = (((struct o8_float *)(a5))->v);
    u4 = ((u3 - u2) * (u3 - u2));
    u4 = u4 + ((u0 - u1)) * ((u0 - u1));
    u0 = math_signed_sqrt(u4);
    t0 = 0x0;
    if (!(0.0f > (((((struct oC_float *)(a5))->v)) - u0))) {
        t0 = 0x0;
        if (!((((((struct o4_float *)(a5))->v)) - ((((struct o10_float *)(a5))->v))) >
              ((((struct o4_float *)(a4))->v)))) {
            t0 = 0x0;
            if (!(((((struct o4_float *)(a4))->v)) >
                  (((((struct o4_float *)(a5))->v)) + ((((struct o10_float *)(a5))->v))))) {
                t0 = 0x1;
            }
        }
    }
    return t0;
}

int stage_point_in_sphere(int a4, int a5)
{
    register int t0;
    register float u0;
    register float u1;
    register float u2;
    register float u3;
    register float u4;
    register float u5;
    register float u6;

    u0 = *(float *)((a5 + 0x0));
    u1 = *(float *)((a4 + 0x0));
    u2 = (((struct o4_float *)(a4))->v);
    u3 = (((struct o4_float *)(a5))->v);
    u4 = (((struct o8_float *)(a5))->v);
    u5 = (((struct o8_float *)(a4))->v);
    u6 = ((u3 - u2) * (u3 - u2));
    u6 = u6 + ((u0 - u1)) * ((u0 - u1));
    u0 = u6;
    u0 = u0 + ((u4 - u5)) * ((u4 - u5));
    u1 = math_signed_sqrt(u0);
    t0 = 0x0;
    if (!(0.0f > (((((struct oC_float *)(a5))->v)) - u1))) {
        t0 = 0x1;
    }
    return t0;
}
