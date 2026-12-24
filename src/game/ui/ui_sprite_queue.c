/* @unit 0c027f90-0c028030 -macsave=1 */
/* The sprite queue: emptied every frame, filled with the requests the renderer draws */
#include "game/globals.h"
#include "game/protos.h"

typedef struct {
    int a[14];
} S56;
typedef struct {
    char mode;
    char flip;
    short pad;
    int frame;
    S56 s;
} E;
extern E g_ui_sprite_queue[];
void ui_sprite_queue_reset(void)
{
    g_ui_sprite_queue_count = g_ui_sprite_queue_aux = 0;
    memset((void *)g_ui_sprite_queue, 0, 0x3000);
}
void ui_sprite_queue_add(S56 *sprite, int *table, short idx, int frame, char flip, char mode)
{
    int base = ((int *)table[2])[idx];
    if (g_ui_sprite_queue_count < 192) {
        g_ui_sprite_queue[g_ui_sprite_queue_count].mode = mode;
        g_ui_sprite_queue[g_ui_sprite_queue_count].flip = flip;
        g_ui_sprite_queue[g_ui_sprite_queue_count].s = *sprite;
        g_ui_sprite_queue[g_ui_sprite_queue_count].frame = frame * 28 + base;
        g_ui_sprite_queue_count++;
    }
}
