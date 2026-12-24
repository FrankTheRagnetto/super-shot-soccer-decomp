/* rain_init - Before a rainy match it sets up the falling rain: 80 streaks, a new one every 4 frames, falling fast, with random starting places. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1C[0xE4];
} Obj;

extern Obj D_800F7D28[];
extern u8 D_800F0F42;
extern s32 D_800FB658;
extern s32 D_800FB65C;
extern u16 D_800FB660;
extern s32 D_800FBDEC;
extern s32 D_800FBDF0;
extern s32 D_800FBDF4;
extern u16 D_800FBDF8;
extern u16 D_800FBDFA;
extern s32 D_800FBDFC;
extern s32 D_800FBE04;
extern s32 D_800FBE08;
extern s32 D_800FBE0C;
extern s32 D_800FBE10;
extern u16 D_800FBE14;
s32 func_80074FF8(void);
s32 rsin(s32);
s32 rcos_v3(s32);

void func_8002AFB4(u8 arg0) {
    D_800FBDF8 = 0;
    D_800FBDFA = 0x50;
    D_800FBE08 = func_80074FF8() - 0x80000;
    D_800FBDEC = (func_80074FF8() & 0x7F) + 0x50000;
    D_800FB658 = 0;
    D_800FB65C = D_800F7D28[D_800F0F42].unk18;
    if (arg0 == 1) {
        D_800FBDFC = 0x4000;
        D_800FBE10 = 0x199;
        D_800FBDF0 = 0x4000;
        D_800FBE0C = 0x199;
        D_800FB660 = 4;
        D_800FBE14 = 4;
    } else {
        D_800FBDFC = 0x1000;
        D_800FBE10 = 0x28;
        D_800FBDF0 = 0x1000;
        D_800FBE0C = 0;
        D_800FB660 = 0xC;
        D_800FBE14 = 0xC;
    }
    D_800FBE04 = rsin(-0x100);
    D_800FBDF4 = rcos_v3(-0x100);
}
