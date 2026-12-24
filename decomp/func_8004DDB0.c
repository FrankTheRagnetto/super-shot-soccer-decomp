/* anim_wait_frame - Waits until a player's animation reaches a given frame. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

void func_800149AC(int);

typedef struct {
    u8 pad[0x73];
    u8 f73;
} Obj73;

typedef struct {
    u8 pad[0x2C];
    s32 f2C;
    s32 f30;
    s32 f34;
} Obj2C;

void func_8004DDB0(Obj73 *arg0, u8 arg1) {
    func_800149AC(1);
    while (arg0->f73 < arg1) {
        func_800149AC(1);
    }
}

