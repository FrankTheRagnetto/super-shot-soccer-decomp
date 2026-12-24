/* ball_pass_constants_init - Works out once, by adding up the ball's shrinking bounces, the two factors later used to give passes the right lift and speed. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_800DCD34[];
extern s32 D_80102A54[];
extern s32 D_80102A58[];
int func_80075D9C();
int func_80075D48();

void func_8007CE50(void) {
    s32 w0, w1, w2, w3, w4, w5;
    s32 x, y, t, s, d0;
    s32 sum;

    w0 = func_80075D9C(0x12000, D_800DCD34[0]);
    x = func_80075D48(0x12000, 0x947);
    w1 = func_80075D9C(x, D_800DCD34[0]) * 2;
    x = func_80075D48(x, 0x947);
    w2 = func_80075D9C(x, D_800DCD34[0]) * 2;
    x = func_80075D48(x, 0x947);
    w3 = func_80075D9C(x, D_800DCD34[0]) * 2;
    x = func_80075D48(x, 0x947);
    w4 = func_80075D9C(x, D_800DCD34[0]) * 2;
    y = func_80075D48(x, 0x947);
    w5 = func_80075D9C(y, D_800DCD34[0]) * 2;
    x = 0x50000;
    d0 = w0 * 2;
    t = d0 * x;
    sum = d0 + w1;
    sum += w2;
    sum += w3;
    sum += w4;
    D_80102A54[0] = func_80075D9C(w0 << 13, sum + w5);
    x = func_80075D48(0x50000, 0xC00);
    s = t + x * w1;
    x = func_80075D48(x, 0xC00);
    s += x * w2;
    x = func_80075D48(x, 0xC00);
    s += x * w3;
    x = func_80075D48(x, 0xC00);
    s += x * w4;
    x = func_80075D48(x, 0xC00);
    s += x * w5;
    D_80102A58[0] = func_80075D9C(t << 4, s >> 8);
}
