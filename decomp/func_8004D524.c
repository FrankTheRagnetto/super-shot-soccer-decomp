/* player_run_to_ball_point - Sets a player running so that a point beside his body meets the ball where it will be in N frames (to collect or touch it on the run). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 x, y, z; } V;

s32 rsin(s32);
s32 rcos_v3(s32);
s32 fixed_mul(s32, s32);
s32 div_or_zero(s32, s32);
void ball_forecast_get(u16, V *);
s32 ratan2_v4(s32, s32);
s32 SquareRoot0_v3(s32);

void player_run_to_ball_point(u8 *arg0, u8 arg1, s16 arg2, s32 arg3) {
    V v;
    s16 a;
    s32 x;
    s32 y;
    s32 r;

    a = arg2 + *(s16 *)(arg0 + 0xA);
    x = *(s32 *)(arg0 + 0x18) - fixed_mul(rsin(a), arg3);
    y = *(s32 *)(arg0 + 0x1C) - fixed_mul(rcos_v3(a), arg3);
    ball_forecast_get(arg1, &v);
    x -= v.x;
    y -= v.y;
    *(s16 *)(arg0 + 4) = ratan2_v4(x, y);
    x >>= 12;
    y >>= 12;
    r = div_or_zero((SquareRoot0_v3(x * x + y * y) << 12) | 0x800, arg1);
    if (r > 0x32000) {
        r = 0x32000;
    }
    *(s32 *)(arg0 + 0x30) = r;
    *(s32 *)(arg0 + 0x2C) = r;
    *(s32 *)(arg0 + 0x34) = 0;
}
