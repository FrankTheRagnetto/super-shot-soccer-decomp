/* ball_kick_curl_soft - Kicks the ball (a pass, not a shot) with one of 8 strengths from the charge bar, high and slowish, bending with the kicker's curve and steered by the stick afterwards. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct Obj {
    u8 pad0[4];
    s16 angle;      /* 0x04 */
    u8 pad6[0x22];
    s32 unk28;      /* 0x28 */
    u8 pad2C[4];
    s32 unk30;      /* 0x30 */
    u8 pad34[0x38];
    u16 unk6C;      /* 0x6C */
    u8 pad6E[0x92];
} Obj;

typedef struct S29C8 {
    s32 unk0;
    s32 unk4;
    u8 pad8[2];
    u16 unkA;
    u16 unkC;
    s16 unkE;
} S29C8;

extern Obj D_800F7D28[];
extern s32 D_80079C8C;
extern s16 D_800DCD14[];
extern s32 D_800DCD54;
extern s32 D_800DCCD4[];
extern S29C8 D_801029C8;
extern u16 D_800F0E98[];

void func_8008DFF0(s32);
void func_8007CA80(void);
void func_8007DFBC(s32);
s32 func_800791CC(s32);
s32 func_80075D9C(s32, s32);
void func_8002DB80(void);
void func_80014550(s32 *, s32);

void func_8007B2F0(u8 arg0, s16 arg1, u16 arg2) {
    u32 i = arg2;

    func_8008DFF0(0xA);
    i >>= 1;
    func_8007CA80();
    D_800F7D28[23].angle = arg1;
    if (i >= 8) {
        i = 7;
    }
    D_800F7D28[23].unk28 = D_800DCD54;
    D_800F7D28[23].unk30 = D_800DCCD4[i];
    func_8007DFBC(D_800DCD14[i]);
    D_801029C8.unk0 = 1;
    D_801029C8.unk4 = D_800F7D28[23].unk6C >> 1;
    D_801029C8.unkC = D_800F0E98[D_801029C8.unkA];
    D_801029C8.unkE = func_80075D9C(func_800791CC(arg0), D_801029C8.unk4);
    func_8002DB80();
    func_80014550(&D_80079C8C, 0x27);
}
