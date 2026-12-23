/* ps1_types.h: the small types every module shares.

   The layouts in include/ were recovered from the code: a field is named only where a matched unit reads or writes it, and the
   bytes nothing is known about stay `_pad`. All of them are 4-byte aligned and have the size the game's own arithmetic uses. */
#ifndef PS1_TYPES_H
#define PS1_TYPES_H

typedef struct Vec2 {
    float x, y;
} Vec2;

typedef struct Vec3 {
    float x, y, z;
} Vec3;

/* binary angles: 0x10000 = 360 degrees */
typedef struct Rot3 {
    int x, y, z;
} Rot3;

/* a colour as the renderer takes it, 0.0 to 1.0 */
typedef struct Color {
    float a, r, g, b;
} Color;

/* compile-time check: a negative array size when cond is false */
#define GAME_CHECK(name, cond) typedef char name[(cond) ? 1 : -1]

#endif
