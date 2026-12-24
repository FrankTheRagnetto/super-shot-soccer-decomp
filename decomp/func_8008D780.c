/* sound_common_banks_load - Loads the game's three shared sound banks from the disc and starts sound playback with reverb. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

s16 func_8008E8D8(s32 a, s32 b, void *buf, s32 size);
void func_800C3CB4(void);
void func_800C3A34(s32 a, s32 b);
void func_800C537C(s16 a, s16 b, s32 c, s32 d);
void func_800C5D24(void);
void func_800C5BF4(s32 a, s32 b);
void func_8008DB14(void);
void func_8008DB48(void);

extern u8 D_8010B2F0[];
extern u8 D_801092B8[];
extern u8 D_8010A2C0[];
extern s16 D_8010C2FA;
extern s16 D_8010C2F6;
extern s16 D_8010C2F8;
extern u8 D_8010C2F0;
extern u8 D_8010A2B8;
extern u8 D_8010B2C0;
extern s16 D_8010C420;
extern s32 D_800DDB38;
extern u8 D_800DDC1C[];
extern s32 D_8010B2E8;

void func_8008D780(void) {
    s32 i;

    D_8010C2FA = func_8008E8D8(0x141, 0x142, D_8010B2F0, 0x1000);
    D_8010C2F0 = 1;
    D_8010C2F6 = func_8008E8D8(0x143, 0x144, D_801092B8, 0x1000);
    D_8010A2B8 = 1;
    D_8010C2F8 = func_8008E8D8(0x145, 0x146, D_8010A2C0, 0x1000);
    D_8010B2C0 = 1;
    func_800C3CB4();
    func_800C3A34(0x7F, 0x7F);
    for (i = 0; i < 1; i++) {
        func_800C537C(D_8010C420, i, 0x7F, 0x7F);
    }
    func_800C5D24();
    func_800C5BF4(0x10, 0x10);
    D_8010B2E8 = D_800DDC1C[D_800DDB38];
    func_8008DB14();
    func_8008DB48();
}
