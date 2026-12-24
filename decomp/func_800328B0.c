/* dash_dribble_stride - While the player in control dashes with the ball at speed, he kicks it ahead with a strength that depends on which step of his run he is on. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct Obj {
    u16 flags;       /* 0x00 */
    u8  unk02;       /* 0x02 */
    u8  action;      /* 0x03 */
    s16 heading;     /* 0x04 */
    s16 spin;        /* 0x06 */
    s16 unk08;       /* 0x08 */
    s16 unk0A;       /* 0x0A */
    s16 unk0C;       /* 0x0C */
    u8  pad0E[0x18 - 0x0E];
    s32 x;           /* 0x18 */
    s32 y;           /* 0x1C */
    s32 z;           /* 0x20 */
    s32 vz;          /* 0x24 */
    s32 gravity;     /* 0x28 */
    s32 unk2C;       /* 0x2C */
    s32 speed;       /* 0x30 */
    s32 accel;       /* 0x34 */
    u8  pad38[0x40 - 0x38];
    s32 unk40[8];    /* 0x40..0x5C */
    s16 unk60;       /* 0x60 */
    s16 pad62;
    s16 unk64;       /* 0x64 */
    u8  pad66[0x80 - 0x66];
    s16 unk80;       /* 0x80 */
    u8  pad82[0x100 - 0x82];
} Obj;

extern s32 dribble_catch_up_ball(Obj *, u8, s32, s32, s32);
extern u8 run_cycle_phase(Obj *);
extern void dribble_push_ball_ahead(Obj *, u8, s16, u8, s32, s32);
extern s32 angle_midpoint(s16, s16);
extern void dribble_follow_through(Obj *, u8, s32, s16, s16, u8, s32);

void dash_dribble_stride(Obj *obj, u8 arg1)
{
    s16 dir;
    s16 h;
    u8 v;

    dir = obj->unk80;
    if (dribble_catch_up_ball(obj, arg1, 0x38, 0x1C0, 0x19A1) != -1) {
        h = obj->unk0A;
        obj->spin = dir;
        obj->heading = dir;
        obj->accel = obj->unk40[6];
        obj->unk2C = obj->unk40[7];
        v = run_cycle_phase(obj);
        if (v >= 0xC) {
            v -= 0xC;
        }
        v = 0x2E - v;
        v = v * 0x46 / 100;
        dribble_push_ball_ahead(obj, arg1, dir, v, 0x1000, 0x369D0);
        dribble_follow_through(obj, arg1, 2, dir, (s16)angle_midpoint(dir, h), v, 4);
    }
}
