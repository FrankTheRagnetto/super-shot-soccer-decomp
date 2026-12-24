/* menu_cursor_leftright - Moves a menu value left or right with the d-pad, wrapping around, with a click sound if asked. */
typedef unsigned char u8; typedef unsigned short u16; typedef short s16; typedef int s32;
extern u16 D_800F77BC[2];
extern u16 D_800F0FA0[2];
void func_8008DFF0(s32);

s32 func_8008A430(u8 pad, u16 *val, u16 count, s32 sound)
{
    s32 ret = 0;

    if ((D_800F77BC[pad] & 0xF000) == 0x8000 && (D_800F0FA0[pad] & 0x8000)) {
        if (*val == 0) {
            *val = count - 1;
        } else {
            *val = *val - 1;
        }
        if (sound == 1) {
            func_8008DFF0(5);
        }
        ret = 1;
    }
    if ((D_800F77BC[pad] & 0xF000) == 0x2000 && (D_800F0FA0[pad] & 0x2000)) {
        if (*val < count - 1) {
            *val = *val + 1;
        } else {
            *val = 0;
        }
        if (sound == 1) {
            func_8008DFF0(5);
        }
        ret = 1;
    }
    return ret;
}
