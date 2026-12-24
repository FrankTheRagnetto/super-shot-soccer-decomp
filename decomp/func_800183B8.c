/* group_set_result - Writes a match result into the group table: win 3 points, loss 0, draw 1 each. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u8 pad[0x24];
    u8 grid[8][8];
} Board;

extern char D_80010040[];
void func_800A0FB8(char *);

s32 func_800183B8(Board *arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (arg3) {
    case 0:
        arg0->grid[arg1][arg2] = 3;
        arg0->grid[arg2][arg1] = 0;
        break;
    case 1:
        arg0->grid[arg1][arg2] = 0;
        arg0->grid[arg2][arg1] = 3;
        break;
    case 2:
        arg0->grid[arg1][arg2] = 1;
        arg0->grid[arg2][arg1] = 1;
        break;
    default:
        func_800A0FB8(D_80010040);
        break;
    }
    return 0;
}
