/* special_fx_06_setup - Prepares the pieces of the on-screen effect of special-shot kind 6 (shots 0x12-0x14, owned by teams 1, 2 and 5; probably the heavy bouncing shot) for one team. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef unsigned short u16; typedef int s32;
void func_8005C488(void *, u16, u8, u8);
void func_8005ABBC(void *, u16, u8, u8);
void func_8005A508(void *, u16, u8, u8);
void func_8005B810(void *, u16, u8, u8);

void func_80052FD0(s32 *arg0, u8 *arg1, u16 arg2, u8 arg3) {
    *(u16 *)((char *)arg0 + 0xA54) = arg2;
    arg0[0] = 0x1F800000;
    arg0[1] = 0x1F800020;
    arg0[2] = 0x1F800040;
    arg0[3] = 0x1F800050;
    arg0[0x255] = 0x1F80005C;
    arg0[0x262] = 0x1F800080;
    arg0[0x261] = 0x1F8000A0;
    func_8005C488(arg0, *(u16 *)((char *)arg0 + 0xA54), arg1[2], arg3);
    func_8005ABBC(arg0 + 0x255, *(u16 *)((char *)arg0 + 0xA54), arg1[4], arg3);
    func_8005A508(arg0 + 0x1FB, *(u16 *)((char *)arg0 + 0xA54), arg1[3], arg3);
    func_8005B810(arg0 + 0x261, *(u16 *)((char *)arg0 + 0xA54), arg1[5], arg3);
}
