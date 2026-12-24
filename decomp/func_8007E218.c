/* ball_landing_point_set - Works out how long the ball will stay in the air with its present speed and lift, and the spot where it will land. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u8 pad0[0x1704];
    s16 angle;     /* 0x1704 */
    u8 pad1[0x12];
    s32 x;         /* 0x1718 */
    s32 y;         /* 0x171C */
    s32 h;         /* 0x1720 */
    s32 vz;        /* 0x1724 */
    s32 g;         /* 0x1728 */
    s32 pad2;
    s32 speed;     /* 0x1730 */
    u8 pad3[0x38];
    s16 t;         /* 0x176C */
    u8 pad4[0x1E];
    s32 tx;        /* 0x178C */
    s32 ty;        /* 0x1790 */
} G;

extern G D_800F7D28;
s32 func_80075D9C(s32, s32);
s32 func_80075D48(s32, s32);
s32 SquareRoot0_v3(s32);
s32 rsin(s32);
s32 rcos_v3(s32);

void func_8007E218(void) {
    s32 var_s0;
    s32 var_s1;
    s32 temp_a0;
    s32 a;

    if (D_800F7D28.vz > 0) {
        var_s1 = func_80075D9C(D_800F7D28.vz, D_800F7D28.g);
        a = var_s1 * var_s1;
        a += var_s1;
        a >>= 1;
        var_s0 = D_800F7D28.vz * var_s1;
        var_s0 -= D_800F7D28.g * a;
    } else {
        var_s0 = 0;
        var_s1 = 0;
    }
    var_s0 += D_800F7D28.h;
    if (var_s0 > 0) {
        var_s1 += SquareRoot0_v3(func_80075D9C(var_s0, D_800F7D28.g) * 2);
    }
    D_800F7D28.t = var_s1;
    a = (u16)D_800F7D28.t;
    var_s0 = a * D_800F7D28.speed;
    D_800F7D28.tx = func_80075D48(rsin(D_800F7D28.angle), var_s0);
    temp_a0 = D_800F7D28.y - func_80075D48(rcos_v3(D_800F7D28.angle), var_s0);
    D_800F7D28.tx = D_800F7D28.x - D_800F7D28.tx;
    D_800F7D28.ty = temp_a0;
}
