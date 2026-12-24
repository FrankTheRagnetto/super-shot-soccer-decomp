/* menu_cursor_updown - Moves a menu choice up or down with the d-pad, wrapping around, with a click sound if asked. */
typedef unsigned char u8; typedef unsigned short u16;
extern u16 D_800F77BC[]; extern u16 D_800F0FA0[];
void func_8008DFF0(int);

int func_8008A2F4(u8 arg0, u16 *arg1, u16 arg2, int arg3) {
    int ret = 0;
    if ((D_800F77BC[arg0] & 0xF000) == 0x1000 && (D_800F0FA0[arg0] & 0x1000)) {
        if (*arg1 == 0) {
            *arg1 = arg2 - 1;
        } else {
            *arg1 = *arg1 - 1;
        }
        if (arg3 == 1) {
            func_8008DFF0(5);
        }
        ret = 1;
    }
    if ((D_800F77BC[arg0] & 0xF000) == 0x4000 && (D_800F0FA0[arg0] & 0x4000)) {
        if (*arg1 < arg2 - 1) {
            *arg1 = *arg1 + 1;
        } else {
            *arg1 = 0;
        }
        if (arg3 == 1) {
            func_8008DFF0(5);
        }
        ret = 1;
    }
    return ret;
}
