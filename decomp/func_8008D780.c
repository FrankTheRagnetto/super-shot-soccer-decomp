/* sound_common_banks_load - Loads the game's three shared sound banks from the disc and starts sound playback with reverb. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

s16 sound_bank_load(s32 a, s32 b, void *buf, s32 size);
void SsStart(void);
void SsSetMVol(s32 a, s32 b);
void SsSepSetVol(s16 a, s16 b, s32 c, s32 d);
void SsUtReverbOn(void);
void SsUtSetReverbDepth(s32 a, s32 b);
void ambient_slots_clear(void);
void sfx_slots_clear(void);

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

void sound_common_banks_load(void) {
    s32 i;

    D_8010C2FA = sound_bank_load(0x141, 0x142, D_8010B2F0, 0x1000);
    D_8010C2F0 = 1;
    D_8010C2F6 = sound_bank_load(0x143, 0x144, D_801092B8, 0x1000);
    D_8010A2B8 = 1;
    D_8010C2F8 = sound_bank_load(0x145, 0x146, D_8010A2C0, 0x1000);
    D_8010B2C0 = 1;
    SsStart();
    SsSetMVol(0x7F, 0x7F);
    for (i = 0; i < 1; i++) {
        SsSepSetVol(D_8010C420, i, 0x7F, 0x7F);
    }
    SsUtReverbOn();
    SsUtSetReverbDepth(0x10, 0x10);
    D_8010B2E8 = D_800DDC1C[D_800DDB38];
    ambient_slots_clear();
    sfx_slots_clear();
}
