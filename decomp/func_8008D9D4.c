/* sound_shutdown - Stops all music and sounds, closes every loaded sound bank and shuts the sound system down (before another program starts). */
typedef signed char s8; typedef short s16; typedef int s32;
extern s16 D_8010C420;
extern s8 D_8010C2F0;
extern s8 D_8010A2B8;
extern s8 D_8010B2C0;
extern s8 D_80109250;
extern s8 D_80109251;
extern s16 D_8010C2FA;
extern s16 D_8010C2F6;
extern s16 D_8010C2F8;
extern s16 D_8010C2F2;
extern s16 D_8010C2F4;
void func_8008E8B8(void);
void func_800C4D8C(s16, s16);
void func_800C3794(s16);
void func_800C8CE4(s16);
void func_800C37C4(void);
void func_800C3954(void);

void func_8008D9D4(void)
{
    s32 i;

    func_8008E8B8();
    for (i = 0; i < 1; i++) {
        func_800C4D8C(D_8010C420, i);
    }
    func_800C3794(D_8010C420);
    if (D_8010C2F0 == 1) {
        func_800C8CE4(D_8010C2FA);
    }
    if (D_8010A2B8 == 1) {
        func_800C8CE4(D_8010C2F6);
    }
    if (D_8010B2C0 == 1) {
        func_800C8CE4(D_8010C2F8);
    }
    if (D_80109250 == 1) {
        func_800C8CE4(D_8010C2F2);
    }
    if (D_80109251 == 1) {
        func_800C8CE4(D_8010C2F4);
    }
    D_80109251 = 0;
    D_80109250 = 0;
    D_8010B2C0 = 0;
    D_8010A2B8 = 0;
    D_8010C2F0 = 0;
    func_800C37C4();
    func_800C3954();
}
