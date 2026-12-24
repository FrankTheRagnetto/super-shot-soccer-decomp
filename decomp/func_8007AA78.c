/* special_shot_f07_drive - Fires the special shot of family 7: a very fast flat drive at the goal along the given direction, with no lift and no gravity. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct Obj {
    u8 pad0[4];
    s16 angle;      /* 0x04 */
    u8 pad6[0x12];
    s32 x;          /* 0x18 */
    s32 z;          /* 0x1C */
    s32 unk20;      /* 0x20 */
    s32 unk24;      /* 0x24 */
    s32 unk28;      /* 0x28 */
    u8 pad2C[4];
    s32 unk30;      /* 0x30 */
    u8 pad34[0x38];
    s16 unk6C;      /* 0x6C */
    u8 pad6E[0x1E];
    s32 unk8C;      /* 0x8C */
    s32 unk90;      /* 0x90 */
    s32 unk94;      /* 0x94 */
    u8 pad98[0x68];
} Obj;

extern Obj D_800F7D28[];
extern s32 D_80079C8C;

void func_800921EC(s32, s32);
void func_8007CA80(void);
void func_8007A478(s32, s32, s32);
s32 func_8004B908(Obj *, s32);
s32 rsin(s32);
s32 rcos_v3(s32);
s32 func_80075D48(s32, s32);
s32 func_80075D64(s32, s32);
s32 SquareRoot0_v3(s32);
void func_8002DB80(void);
void func_80014550(s32 *, s32);

void func_8007AA78(u8 arg0, s16 arg1) {
    s32 d;
    s32 t;

    func_800921EC(8, arg0);
    func_8007CA80();
    func_8007A478(arg0, 1, 7);
    D_800F7D28[23].angle = arg1;
    D_800F7D28[23].unk20 = 0x1000;
    D_800F7D28[23].unk30 = 0x78000;
    d = func_8004B908(&D_800F7D28[23], arg0);
    D_800F7D28[23].unk8C = D_800F7D28[23].x - func_80075D48(rsin(arg1), d);
    t = func_80075D48(rcos_v3(arg1), d);
    D_800F7D28[23].unk94 = 0;
    D_800F7D28[23].unk24 = 0;
    D_800F7D28[23].unk28 = 0;
    D_800F7D28[23].unk90 = D_800F7D28[23].z - t;
    D_800F7D28[23].unk6C = func_80075D64(SquareRoot0_v3(d) << 12, 0x78000) >> 12;
    func_8002DB80();
    func_80014550(&D_80079C8C, 0x27);
}
