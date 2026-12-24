/* ball_shoot_with_stats - Shoots the ball in a given direction with speed and lift set by his team's build-up counter and his shooting power, plus his personal curve. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; u8 pad06[0x28 - 0x06];
    s32 gravity; s32 unk2C; s32 speed; u8 pad34[0x6C - 0x34];
    u16 unk6C; u8 pad6E[0x100 - 0x6E];
} Obj;
typedef struct { s32 unk0; u32 unk4; s32 unk8; s16 unkC; s16 unkE; } Shot;
extern Obj D_800F7D28[24];
extern s16 D_800DC538[];
extern s32 D_800DC4F8[];
extern s32 D_800DCD4C;
extern Shot D_801029C8;
extern void D_80079C8C(void);
extern void func_8008DFF0(s32);
extern void func_8008EE60(void);
extern void func_800921EC(s32, u8);
extern void func_8007CA80(void);
extern s32 func_80087958(u8);
extern s32 func_80079160(u8);
extern s32 func_8007A21C(s32, u32, s32);
extern void func_8007DFBC(s16);
extern s32 func_800791CC(u8);
extern s16 func_80075D9C(s32, u32);
extern void func_8002DB80(void);
extern void func_80014550(void *, s32);

void func_8007AD48(u8 arg0, s16 arg1) {
    u32 idx;
    u32 k;
    s32 a;
    s32 b;
    u32 j;

    func_8008DFF0(0xB);
    func_8008EE60();
    func_800921EC(8, arg0);
    func_8007CA80();
    D_800F7D28[23].heading = arg1 & 0xFFF;
    idx = (u16)func_80087958(arg0) * 0x33U >> 7;
    j = idx + 8;
    k = (u16)func_80079160(arg0);
    a = D_800DC538[j] * k;
    b = D_800DC4F8[j] * k;
    D_800F7D28[23].gravity = D_800DCD4C;
    b += D_800DC4F8[idx];
    a += D_800DC538[idx];
    D_800F7D28[23].speed = func_8007A21C(b, idx, 0xA000);
    func_8007DFBC((s16)a);
    D_801029C8.unk0 = 1;
    D_801029C8.unk4 = D_800F7D28[23].unk6C >> 1;
    D_801029C8.unkE = func_80075D9C(func_800791CC(arg0), D_801029C8.unk4);
    func_8002DB80();
    func_80014550(D_80079C8C, 0x27);
}
