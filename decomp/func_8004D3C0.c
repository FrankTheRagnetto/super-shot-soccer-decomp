/* obj_launch_to_ball_forecast_unused - Would set a player moving (and jumping if needed) so that in a given number of frames he reaches the ball's future position, stopping a set distance short of it; left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u8 pad0[4];
    s16 heading;
    u8 pad6[0xA - 6];
    u16 unkA;
    u8 padC[0x18 - 0xC];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
} Obj;
typedef struct TrailPoint {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} TrailPoint;
s32 SquareRoot0_v3(s32);
s16 ratan2_v4(s32, s32);
s32 rcos_v3(s32);
s32 rsin(s32);
s32 fixed_mul();
void ball_forecast_get();

void obj_launch_to_ball_forecast_unused(Obj *arg0, s32 arg1_, s16 arg2, s32 arg3, s32 arg4) {
    TrailPoint sp10;
    s32 arg1;
    s32 dx;
    s32 dy;
    s32 h;
    s32 sp;
    s32 a;
    s16 ang;

    arg1 = arg1_ & 0xFF;
    ang = arg2 + *(s16 *)&arg0->unkA;
    dx = arg0->x - fixed_mul(rsin(ang), arg3);
    dy = arg0->y - fixed_mul(rcos_v3(ang), arg3);
    ball_forecast_get(arg1, &sp10);
    h = 0;
    dx -= sp10.x;
    dy -= sp10.y;
    if (arg4 < sp10.z) {
        h = sp10.z - arg4;
    }
    arg0->heading = ratan2_v4(dx, dy);
    sp = (SquareRoot0_v3((dx >> 12) * (dx >> 12) + (dy >> 12) * (dy >> 12)) << 12) / arg1;
    arg0->speed = sp;
    arg0->unk2C = sp;
    arg0->accel = 0;
    if (h > 0) {
        a = h / (s32)((u32)(arg1 * arg1 + arg1) >> 1);
        arg0->gravity = a;
        arg0->vz = a * arg1;
    }
}
