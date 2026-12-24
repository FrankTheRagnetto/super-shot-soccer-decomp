/* players_in_box_list - Lists the players of a group (except one) standing inside a rectangle on the pitch and says how many. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u16 flags;
    u8 pad2[0x16];
    s32 x;
    s32 y;
    u8 pad20[0xE0];
} Obj;

extern Obj D_800F7D28[];
extern u8 D_800FC3B8[];

u8 players_in_box_list(u8 start, u8 skip, s32 x, s32 y, s32 w, s32 h) {
    u16 n;
    u16 i;
    s32 xmax, xmin, ymin, ymax;

    n = 0;
    xmax = x + w;
    xmin = x - w;
    ymin = y - h;
    ymax = y + h;
    for (i = start; i < start + 10; i++) {
        if (!(D_800F7D28[i].flags & 0x2000)) {
            if (i != skip) {
                if (D_800F7D28[i].x < xmax && xmin < D_800F7D28[i].x) {
                    if (D_800F7D28[i].y < ymax && ymin < D_800F7D28[i].y) {
                        D_800FC3B8[n] = i;
                        n++;
                    }
                }
            }
        }
    }
    return n;
}
