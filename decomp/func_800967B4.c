/* fade_in_white - Starts a fade from white back to the picture over N frames; present in the game but never reached. */
typedef int s32; typedef unsigned char u8;
extern s32 D_801165D0, D_801165DC, D_801165C8, D_801165B8;
extern u8 D_801165CC;
void fade_in_white(s32 arg0) {
    D_801165DC = 0;
    D_801165C8 = -D_801165D0 / arg0;
    D_801165B8 = 0x50000000;
    D_801165CC = 1;
}
void fade_out_white(s32 arg0) {
    D_801165DC = 0xFF000;
    D_801165C8 = (0xFF000 - D_801165D0) / arg0;
    D_801165B8 = 0x50000000;
    D_801165CC = 0xFF;
}
