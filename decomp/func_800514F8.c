/* special_fx_task - Background task (slot 10 home, 11 away) that plays the on-screen effect of the special shot a team just started, running the effect routine of that shot's kind. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
extern void (*D_800D3A40[])(s32, u16, u8, u8);
extern u16 D_800F9594;
extern u16 D_800FC400[];
void func_800514B0(void);
void func_800514D0(void);
void func_80071A74(u8 *, u16);
s32 func_80071C9C(u16);

void func_800514F8(u8 arg0, u16 arg1, u16 arg2, s32 arg3) {
    u8 sp[2];
    u16 *p;
    u16 *base;

    if (D_800F9594 == 10) {
        arg3 = 0;
    } else if (D_800F9594 == 11) {
        arg3 = 1;
    }
    base = D_800FC400;
    p = base + arg3;
    *p = arg2;
    if (arg2 == 0xFFFF) {
        *p = 0;
    }
    func_800514B0();
    func_80071A74(sp, arg1);
    D_800D3A40[sp[0]](func_80071C9C(arg1), *p, arg0, sp[1]);
    func_800514D0();
}
