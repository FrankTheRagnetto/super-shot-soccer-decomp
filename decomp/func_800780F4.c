/* camera_free_update - Updates the camera when its own position glides along and it turns to keep looking at its target, during scripted camera moves. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

extern s32 D_801028B0[];
extern s32 D_801028D8[];
extern s32 D_801028F0[];
extern s32 D_80102920[];
extern u8 D_80102906;
extern u8 D_801028EE;

void func_800781C4(s32 *, s32 *, s32 *, s32 *, s32);
void func_80078AC0(void);
void func_80078808(u8, u8);
void func_80078448(void);

void func_800780F4(void) {
    func_800781C4(D_801028B0, D_801028D8, D_801028F0, D_80102920, 0x80);
    func_800781C4(D_801028B0 + 1, D_801028D8 + 1, D_801028F0 + 1, D_80102920 + 1, 0x40);
    func_800781C4(D_801028B0 + 2, D_801028D8 + 2, D_801028F0 + 2, D_80102920 + 2, 0x20);
    func_80078AC0();
    func_80078808(D_80102906, D_801028EE);
    func_80078448();
}
