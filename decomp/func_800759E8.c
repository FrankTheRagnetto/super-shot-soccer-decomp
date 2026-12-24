/* bcd_to_int - Turns a number stored digit-by-digit (up to 8 digits) back into an ordinary number. */
typedef unsigned char u8; typedef int s32;
s32 bcd_to_int(s32 arg0) {
    s32 r = arg0 & 0xF;
    s32 m = 10;
    s32 i;
    for (i = 0; i < 7; i++) {
        arg0 >>= 4;
        r += (arg0 & 0xF) * m;
        m *= 10;
    }
    return r;
}
/* second function at 80075A24, merged into bcd_to_int by the split */
