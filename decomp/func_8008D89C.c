/* sound_set_sfx_volume - Sets the sound-effects volume level chosen in the options and works out the real loudness from a table. */
typedef unsigned char u8; typedef int s32;
extern s32 D_800DDB38; extern u8 D_800DDC1C[]; extern s32 D_8010B2E8;
void sound_set_sfx_volume(s32 arg0) {
    D_800DDB38 = arg0;
    D_8010B2E8 = D_800DDC1C[arg0];
}
