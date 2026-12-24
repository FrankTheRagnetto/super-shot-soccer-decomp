/* angle_blend_shortest - Gives a direction part of the way from one direction to another, always going round the shorter side; used to move the camera smoothly. */
typedef short s16; typedef unsigned short u16; typedef int s32;

static inline s16 mulfix(s32 x, u16 t) {
    return (x * t) >> 8;
}

s16 angle_blend_shortest(s16 a, s16 b, u16 t) {
    s16 d = (a - b) & 0xFFF;
    s16 r;

    if (d >= 0x800) {
        r = mulfix(0x1000 - d, t);
        r = a + r;
    } else {
        r = mulfix(d, t);
        r = a - r;
    }
    return r & 0xFFF;
}
