/* ball_pass_constants_init - Works out once, by adding up the ball's shrinking bounces, the two factors later used to give passes the right lift and speed. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s32 D_800DCD34[];
extern s32 D_80102A54[];
extern s32 D_80102A58[];
int div_or_zero();
int fixed_mul();

void ball_pass_constants_init(void) {
    s32 w0, w1, w2, w3, w4, w5;
    s32 x, y, t, s, d0;
    s32 sum;

    w0 = div_or_zero(0x12000, D_800DCD34[0]);
    x = fixed_mul(0x12000, 0x947);
    w1 = div_or_zero(x, D_800DCD34[0]) * 2;
    x = fixed_mul(x, 0x947);
    w2 = div_or_zero(x, D_800DCD34[0]) * 2;
    x = fixed_mul(x, 0x947);
    w3 = div_or_zero(x, D_800DCD34[0]) * 2;
    x = fixed_mul(x, 0x947);
    w4 = div_or_zero(x, D_800DCD34[0]) * 2;
    y = fixed_mul(x, 0x947);
    w5 = div_or_zero(y, D_800DCD34[0]) * 2;
    x = 0x50000;
    d0 = w0 * 2;
    t = d0 * x;
    sum = d0 + w1;
    sum += w2;
    sum += w3;
    sum += w4;
    D_80102A54[0] = div_or_zero(w0 << 13, sum + w5);
    x = fixed_mul(0x50000, 0xC00);
    s = t + x * w1;
    x = fixed_mul(x, 0xC00);
    s += x * w2;
    x = fixed_mul(x, 0xC00);
    s += x * w3;
    x = fixed_mul(x, 0xC00);
    s += x * w4;
    x = fixed_mul(x, 0xC00);
    s += x * w5;
    D_80102A58[0] = div_or_zero(t << 4, s >> 8);
}
