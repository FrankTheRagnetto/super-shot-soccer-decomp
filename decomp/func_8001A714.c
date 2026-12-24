/* match_scene_setup - Prepares the stadium look before play: the waving flags, the weather, the background colour, the light angle for the special setting, the overlays, and normal ball size. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct { u8 r, g, b; } Rgb;
typedef struct { u8 pad[0xC]; u8 r, g, b; } ColBlock;

extern ColBlock D_800DB3E4;
extern Rgb D_800DB3F4[];
extern u8 D_800E965C;
extern u8 D_800F1014;
extern s8 D_800F7851;
extern s32 D_800FA478[3];
extern s8 D_800FA4A6;
extern s8 D_800FA5F8;
extern s8 D_800FA628;
extern u16 D_800FB4F2;

void func_8001BA48(void);
void func_8002AFB4(s32);
void func_80020020(void);
s32 func_8004F690(void);
void func_80086BEC(void);

void func_8001A714(void) {
    func_8001BA48();
    if (D_800F1014 != 0) {
        func_8002AFB4(D_800F1014);
    }
    D_800FA4A6 = 3;
    D_800FA5F8 = 0;
    D_800DB3E4.r = D_800DB3F4[D_800E965C].r;
    D_800DB3E4.g = D_800DB3F4[D_800E965C].g;
    D_800DB3E4.b = D_800DB3F4[D_800E965C].b;
    if (D_800F7851 == 1) {
        D_800FB4F2 = 0x200;
        func_80020020();
    }
    func_8004F690();
    D_800FA628 = 1;
    func_80086BEC();
    D_800FA478[2] = 0x1000;
    D_800FA478[1] = 0x1000;
    D_800FA478[0] = 0x1000;
}
