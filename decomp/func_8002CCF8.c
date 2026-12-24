/* pause_requested - Tells whether a human player pressed Start (or pulled out his controller) to pause the match, and remembers whose controller will drive the pause menu. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern s8 D_800FB574;
extern s8 D_800F7C18;
extern u8 D_800E9664;
extern u16 D_800F0FB0[];
extern s8 D_800F0FA4[];
extern u8 D_800FC1D8;

int fade_visible_check();

int pause_requested(void) {
    int ret = 0;

    if (fade_visible_check() == 0 && D_800FB574 == 0 && D_800F7C18 == 0) {
        switch (D_800E9664) {
        case 0:
        case 1:
            if (!(D_800F0FB0[0] & 0x800) && D_800F0FA4[0] != 0) {
                break;
            }
            D_800FC1D8 = 0;
            ret = 1;
            break;
        case 3:
            if ((D_800F0FB0[0] & 0x800) || D_800F0FA4[0] == 0) {
                D_800FC1D8 = 0;
                ret = 1;
            }
            if (!(D_800F0FB0[1] & 0x800) && D_800F0FA4[1] != 0) {
                break;
            }
            D_800FC1D8 = 1;
            ret = 1;
            break;
        }
    }
    return ret;
}
