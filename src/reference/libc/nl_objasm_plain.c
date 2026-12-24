/* REFERENCE ONLY, not built: C of behaviour for functions whose matching unit is elsewhere or still assembly */
/* nl object draw (plain vertex format) and its helpers (0c0e7240-0c0e8340) */

int nl_objasm_draw_obj(int, int, float);

int nl_objasm_draw_obj_opaque(int a4, int a5)
{
    return nl_objasm_draw_obj(a4, a5, 1.0f);
}
