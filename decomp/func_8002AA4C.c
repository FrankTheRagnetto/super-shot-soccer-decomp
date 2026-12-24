/* pitch_stadium_draw - Each frame sets the camera view and draws the 3D pitch, its lines and the stadium models into the current screen buffer. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct { s32 a; s32 b; void *c; s32 pad[3]; } S18;
typedef struct { s32 a[2]; } S8;
typedef struct { u8 a[0x2000]; } S2000;
extern S18 D_800E97E0[];
extern S2000 D_800ECE78[];
extern S8 D_800F7C20[];
extern s32 D_800F7C98;
extern s8 D_800FA628;
extern u16 D_800FBE18;
void func_800ACA88(s32 *);
void func_800AD578(s32, u16 *);
void func_800ABFF8(u16 *);
void func_8002AB24(s32);
void func_8001C0D0(void *, s32, void *, s32);

void func_8002AA4C(s32 arg0) {
    s32 buf[8];
    S18 *p;
    S2000 *q;

    p = D_800E97E0;
    func_800ACA88(&D_800F7C98);
    func_800AD578(p->b, &D_800FBE18);
    func_800ABFF8(&D_800FBE18);
    if (D_800FA628 != 0) {
        func_8002AB24(arg0);
        func_8001C0D0(&D_800F7C20[arg0], arg0, p->c, 1);
        p++;
        q = &D_800ECE78[arg0];
        func_8001C0D0(q, arg0, p->c, 0xB);
        func_8001C0D0(q, arg0, p[1].c, 0xB);
    }
}
