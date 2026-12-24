/* offside_line_compute - Finds the offside line: the outfield player of the given team deepest towards his own goal (or the ball if deeper). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u16 flags;
    u8 pad[0x16];
    s32 y;
    u8 pad2[0xE4];
} Obj;

extern Obj D_800F7D28[];
extern u8 D_800F0F42;
extern s32 D_800F7C1C;
s32 player_attack_dir(u8);

void offside_line_compute(u8 arg0) {
    Obj *p;
    u16 i;

    D_800F7C1C = D_800F7D28[D_800F0F42].y;
    p = &D_800F7D28[arg0];
    if (player_attack_dir(arg0) == 0) {
        for (i = arg0; i < arg0 + 10; p++, i++) {
            if (p->flags & 0x8000) {
                if (D_800F7C1C < p->y) {
                    D_800F7C1C = p->y;
                }
            }
        }
    } else {
        for (i = arg0; i < arg0 + 10; p++, i++) {
            if (p->flags & 0x8000) {
                if (D_800F7C1C > p->y) {
                    D_800F7C1C = p->y;
                }
            }
        }
    }
}
