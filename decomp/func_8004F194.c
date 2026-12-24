/* heading_to_intercept_owner - Gives the direction a player should run to cut off the ball carrier (aiming where he will be), except when a human carrier is in the middle of a special move: then he keeps his current direction. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct { u16 flags; u8 pad[0xFE]; } Obj;
extern Obj D_800F7D28[];
extern u8 D_800E974C;
extern u8 D_800E974D;
extern u8 D_800F0F42;
s16 intercept_heading_get(void *, u8, s32, s32, s32, s32, s32);

s16 heading_to_intercept_owner(u8 *arg0, u8 arg1) {
    s32 ok;
    s16 r;

    ok = 1;
    if (arg1 != 0 && arg1 != 0xB) {
        if (D_800E974C == D_800F0F42) {
            if (D_800F7D28[D_800E974C].flags & 0x400) ok = 0; else ok = 1;
        }
        if (D_800E974D == D_800F0F42 && (D_800F7D28[D_800E974D].flags & 0x400)) {
            ok = 0;
        }
    }
    if (ok == 0) {
        r = M2C_FIELD(arg0, s16 *, 6);
    } else {
        r = intercept_heading_get(arg0, D_800F0F42, M2C_FIELD(arg0, s32 *, 0x30), M2C_FIELD(arg0, s32 *, 0x34), M2C_FIELD(arg0, s32 *, 0x2C), 0x369D0, 0x1E);
    }
    return r;
}
