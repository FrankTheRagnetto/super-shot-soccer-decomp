/* special_shot_f1D_straight - Fires the special shot of family 0x1D: a very fast dead-straight ball at the middle of the goal, with no arc and no gravity. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80079C8C;
extern u8 D_800F9428[];
void func_800921EC(s32, u8);
void func_8007CA80(void);
void func_8007A478(u8, s32, s32);
s32 func_80026070(u8);
s32 func_8004B634(u8 *, s32, s32);
s32 func_8004B5D0(u8 *, s32, s32);
s32 func_80075D64(s32, s32);
void func_8002DB80(void);
void func_80014550(s32 *, s32);

void func_8007AC64(s32 arg0) {
    s32 a;
    s32 v;
    u8 *p;
    s32 mode;
    u8 id;

    id = arg0;
    func_800921EC(8, id);
    mode = 0x01C00000;
    func_8007CA80();
    func_8007A478(id, 4, 0x1D);
    if (func_80026070(id) == 0) {
        mode = 0xFE400000;
    }
    a = func_8004B634(D_800F9428, mode, NULL);
    p = D_800F9428 - 0x1700;
    *(s16 *)(p + 0x1704) = func_8004B5D0(D_800F9428, mode, NULL);
    *(s32 *)(p + 0x1730) = 0x96000;
    v = func_80075D64(a, 0x96000) >> 0xC;
    *(s32 *)(p + 0x1728) = 0;
    *(s32 *)(p + 0x1724) = 0;
    *(s32 *)(p + 0x178C) = mode;
    *(s32 *)(p + 0x1790) = 0;
    *(s32 *)(p + 0x1794) = 0;
    *(s16 *)(p + 0x176C) = v;
    func_8002DB80();
    func_80014550(&D_80079C8C, 0x27);
}
