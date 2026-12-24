/* percent_scale_u8 - Scales a 0-255 value by a percentage (e.g. 150 = one and a half times), capped at 255. */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
u8 percent_scale_u8(u8 a, u16 b) {
    u32 v = a * b;
    v /= 100;
    if (v > 0x100) {
        v = 0xFF;
    }
    return v;
}
