/* title_intro_skippable - Plays the title animation with the first music track at start-up; after one second Start or Cross jumps straight to its end; says whether it was skipped. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
#include "m2c_macros.h"

extern s32 D_80096B58;
extern s32 D_80096B60;
extern u16 D_800F0FB0;
extern u8 D_800F77AD;
void func_80013300(s32, s32, s32);
void func_80074B04(s32);
void func_80093F7C(s32 *, s32);
void func_8008D18C(void);
void func_8008CFA8(s32, s32);
s32 func_80093FAC(void);
void func_8008DFF0(s32);
void func_800941A0(void);
void func_80094080(s32 *, s32);
void func_800149AC(s32);

s32 func_800178B0(void) {
    s32 i;

    func_80013300(0, 0, 0);
    func_80074B04(0x190);
    D_800F77AD = 1;
    func_80093F7C(&D_80096B58, 1);
    i = 0;
    func_8008D18C();
    func_8008CFA8(0, 1);
    while (func_80093FAC() == 1) {
        if (i > 60 && (D_800F0FB0 & 0x840)) {
            func_8008D18C();
            func_8008DFF0(3);
            func_800941A0();
            func_80094080(&D_80096B60, 1);
            return 1;
        }
        if (i < 1000) {
            i++;
        }
        func_800149AC(1);
    }
    func_8008D18C();
    return 0;
}
