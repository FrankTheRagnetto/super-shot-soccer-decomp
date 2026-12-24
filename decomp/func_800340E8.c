/* player_steer_to_ball_trail - While dribbling, steers the player toward where the ball will be a few steps ahead so he catches up with his own touch, or uses a fallback touch if that needs too sharp a turn. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    u8  pad0C[0x18 - 0x0C];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x100 - 0x38];
} Obj;

typedef struct { s32 x; s32 y; s32 z; s32 w; } TrailPoint;

int rsin();
int rcos_v3();
int fixed_mul();
void ball_forecast_get();
int ratan2_v4();
int angle_diff();
int SquareRoot0_v3();
int div_or_zero();
void dribble_push_ball_ahead_dir();

void player_steer_to_ball_trail(Obj *arg0, u8 arg1, u8 arg2, s16 arg3, s32 arg4) {
    TrailPoint pt;
    s32 buf[2];
    s16 a;
    s32 dx;
    s32 dy;
    s16 ang;
    s32 v;

    a = arg3 + arg0->unk0A;
    dx = arg0->x - fixed_mul(rsin(a), arg4);
    dy = arg0->y - fixed_mul(rcos_v3(a), arg4);
    ball_forecast_get(arg2, &pt);
    dx -= pt.x;
    dy -= pt.y;
    ang = ratan2_v4(dx, dy);
    if ((s16)angle_diff(arg0->unk0A, ang) < 0x600) {
        arg0->heading = ang;
        v = div_or_zero((SquareRoot0_v3((dx >> 12) * (dx >> 12) + (dy >> 12) * (dy >> 12)) << 12) | 0x800, arg2);
        if (v > 0x32000) {
            v = 0x32000;
        }
        arg0->speed = v;
        arg0->unk2C = v;
        arg0->accel = 0;
    } else {
        dribble_push_ball_ahead_dir(buf, arg0, arg1, arg0->unk0A, arg2, 0x1CCC, arg4);
    }
}
