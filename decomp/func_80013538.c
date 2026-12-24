/* soft_reset_combo_check - Watches for the reset combination (hold Select, then press Start and hold both about 2 seconds) and says when to go back to the start of the game. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_80104F98;
extern s8 D_800F7D08;
extern u8 D_800E9718;
extern u16 D_800F0FB0;
extern u16 D_800F77BC;
extern u8 D_800F9551;
extern u16 D_800ECE70;

s32 soft_reset_combo_check(void) {
    s32 r;

    r = 0;
    if (D_80104F98 == 0 && D_800F7D08 == 1) {
        switch (D_800E9718) {
        case 0:
            if (D_800F0FB0 & 0x100) {
                D_800E9718 = 1;
            }
            break;
        case 1:
            if (D_800F77BC & 0x100) {
                D_800F9551 = 0;
                if (D_800F0FB0 & 0x800) {
                    D_800E9718++;
                }
            } else {
                D_800E9718 = 0;
            }
            break;
        case 2:
            if ((D_800F77BC & 0x900) == 0x900) {
                D_800F9551++;
                if (D_800F9551 * D_800ECE70 >= 0x78) {
                    r = 1;
                }
            } else {
                D_800E9718 = 0;
            }
            break;
        }
    } else {
        D_800E9718 = 0;
    }
    return r;
}
