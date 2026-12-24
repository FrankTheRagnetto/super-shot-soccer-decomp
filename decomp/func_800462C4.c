/* ball_special_cannot_be_trapped - Tells whether the ball is flying as one of the special shots that players must not try to bring under control (kinds 0, 1, 2, 4 and 7). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_800F94F9;
s32 ball_special_cannot_be_trapped(void) {
    s32 r = 0;
    s32 v = D_800F94F9;
    if (v != 0x6A) {
        switch (v) {
        default:
            break;
        case 0:
        case 1:
        case 2:
        case 4:
        case 7:
            r = 1;
            break;
        }
    }
    return r;
}
