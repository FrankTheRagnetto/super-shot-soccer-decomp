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
void sound_all_keys_off(void);
void SsSepStop(s16, s16);
void SsSepClose(s16);
void SsVabClose(s16);
void SsEnd(void);
void SsQuit(void);

void sound_shutdown(void)
{
    s32 i;

    sound_all_keys_off();
    for (i = 0; i < 1; i++) {
        SsSepStop(D_8010C420, i);
    }
    SsSepClose(D_8010C420);
    if (D_8010C2F0 == 1) {
        SsVabClose(D_8010C2FA);
    }
    if (D_8010A2B8 == 1) {
        SsVabClose(D_8010C2F6);
    }
    if (D_8010B2C0 == 1) {
        SsVabClose(D_8010C2F8);
    }
    if (D_80109250 == 1) {
        SsVabClose(D_8010C2F2);
    }
    if (D_80109251 == 1) {
        SsVabClose(D_8010C2F4);
    }
    D_80109251 = 0;
    D_80109250 = 0;
    D_8010B2C0 = 0;
    D_8010A2B8 = 0;
    D_8010C2F0 = 0;
    SsEnd();
    SsQuit();
}
