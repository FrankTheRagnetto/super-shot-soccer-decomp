/* group_top_two - Works out which two teams finish first and second in a cup group. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"


extern s32 D_800D0838;
s32 func_80018088(s32 arg0, s32 arg1, s16 *arg2);
s32 func_80018228(s16 *arg0, s16 *arg1, s16 *arg2);
s32 func_8001813C(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3);

s32 func_800182A4(s16 *arg0, s32 arg1, s32 *arg2) {
    s16 sp10[2];
    s16 p[2][2];
    s32 i;

    func_80018088(arg1, 0, p[0]);
    func_80018088(arg1, 1, p[1]);
    for (i = 2; i < D_800D0838; i++) {
        func_80018088(arg1, i, sp10);
        func_80018228(arg0, p[0], p[1]);
        func_8001813C(arg0, p[1], p[1], sp10);
    }
    func_80018228(arg0, p[0], p[1]);
    arg2[0] = p[0][0];
    arg2[1] = p[1][0];
    return 0;
}
