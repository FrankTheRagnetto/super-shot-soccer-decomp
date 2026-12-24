/* num_to_2digits_5a24 - Writes a number as two printable digit characters (e.g. 07) for on-screen text. */
typedef unsigned char u8; typedef int s32;
s32 int_to_bcd(s32);
/* second function at 80075A24, merged into bcd_to_int by the split */
void num_to_2digits_5a24(s32 arg0, u8 *arg1) {
    s32 v = int_to_bcd(arg0);
    arg1[0] = ((v & 0xF0) >> 4) + 0x30;
    arg1[1] = (v & 0xF) + 0x30;
}
