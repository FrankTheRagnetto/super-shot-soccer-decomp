/* skip_button_pressed - Tells whether a human player is pressing Start or Cross to skip a banner, a goal caption or a replay, using the right controller for the game mode. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s8 D_800F7C18;
extern u8 D_800E9664;
extern u8 D_800F7C70;
extern s8 D_800F955C;
extern s8 D_800F955D;
extern u16 D_800F0FB0[];
s32 fade_visible_check(void);

s32 skip_button_pressed(u8 arg0) {
    s32 a;
    s32 b;

    if (D_800F7C18 == 0) {
        if (fade_visible_check() == 0) {
            switch (D_800E9664) {
            case 0:
                b = 0;
                a = 0;
                break;
            case 3:
                if (arg0 == 0) {
                    if (D_800F7C70 == 0) {
            case 1:
                        a = D_800F955C;
                        b = a;
                    } else {
            two:
                        a = D_800F955D;
                        b = a;
                    }
                } else {
                    b = D_800F955C;
                    a = D_800F955D;
                }
                break;
            case 2:
                goto two;
            }
            if (D_800F0FB0[b] & 0x840) {
                return 1;
            }
            if (D_800F0FB0[a] & 0x840) {
                return 1;
            }
        }
    }
    return 0;
}
