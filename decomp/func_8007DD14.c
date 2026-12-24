/* ball_set_speed_lift_dist - Sets the ball's speed for a given distance and the upward push it needs to land at its target height. */
typedef int s32; typedef unsigned short u16; typedef unsigned int u32;
typedef struct { char pad[0x1720]; s32 a; s32 b; s32 c; s32 pad2; s32 d; char pad3[0x38]; u16 e; char pad4[0x26]; s32 f; } G;
extern G D_800F7D28;
s32 div_or_zero(s32, u16);
void ball_set_speed_lift_dist(s32 arg0) {
    G *g = &D_800F7D28;
    u32 n;
    s32 diff;
    g->d = div_or_zero(arg0, g->e);
    n = g->e >> 1;
    if (n == 0) {
        n = 1;
    }
    g->b = g->c * n;
    diff = g->a - g->f;
    if (diff != 0) {
        if (diff > 0) {
            g->b -= div_or_zero(diff, g->e);
        } else {
            g->b += div_or_zero(-diff, g->e);
        }
    }
}
