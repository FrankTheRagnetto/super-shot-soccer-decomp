/* camera_orbit_update - Updates the camera when it circles around a fixed point, easing its distance and angles, during scripted camera moves. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

extern u8 D_80102906;
extern u8 D_801028EE;
extern u8 D_801028A8[];
extern u8 D_80102934[];
extern u8 D_80102950[];
extern u8 D_80102968[];
extern u8 D_801029B8[];
extern u8 D_801028CC[];
extern u8 D_801028E8[];
extern u8 D_80102900[];
void func_800789D8(void);
void func_80078808(u8, u8);
void func_800781C4(u8 *, u8 *, u8 *, u8 *, s32);
void func_800782E0(u8 *, u8 *, u8 *, u8 *, s32);
void func_80078448(void);

void func_8007801C(void) {
    func_800789D8();
    func_80078808(D_80102906, D_801028EE);
    func_800781C4(D_801028A8, D_80102934, D_80102950, D_80102968, 0x10);
    func_800782E0(D_801029B8, D_801028CC, D_801028E8, D_80102900, 0x80);
    func_800782E0(D_801029B8 + 2, D_801028CC + 2, D_801028E8 + 2, D_80102900 + 2, 0x40);
    func_80078448();
}
