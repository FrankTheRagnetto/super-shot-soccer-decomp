/* dribble_push_ball_ahead_dir - Like dribble_push_ball_ahead but for a direction the player is not facing yet: taps the ball there without turning him and gives back the spot it will reach. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj { u16 flags; u8 unk02; u8 action; s16 heading; u8 pad06[0x18 - 6]; s32 x; s32 y; u8 pad20[0x100 - 0x20]; } Obj;
typedef struct Vec2 { s32 x; s32 y; } Vec2;
extern u8 D_800F0F42;
extern Obj D_800F9428;
Vec2 func_8002E0E8(Obj *, u16);
s32 rsin(s32);
s32 rcos_v3(s32);
s32 func_80075D48(s32, s32);
s16 func_8004B5D0(Obj *, s32, s32);
s32 func_8004B634(Obj *, s32, s32);
s32 func_8004D7DC(s32, s32, u16);
void func_8004CCD8(u8, s32, s32);

Vec2 func_80030434(Obj *obj, u8 owner, s16 angle, u16 arg5, s32 arg6, s32 arg7)
{
    Vec2 p;
    u8 cur = D_800F0F42;
    s16 saved;

    if (cur == owner) {
        saved = obj->heading;
        obj->heading = angle;
        p = func_8002E0E8(obj, arg5);
        p.x -= func_80075D48(rsin(angle), arg7);
        p.y -= func_80075D48(rcos_v3(angle), arg7);
        D_800F9428.heading = func_8004B5D0(&D_800F9428, p.x, p.y);
        func_8004CCD8(cur, func_8004D7DC(func_8004B634(&D_800F9428, p.x, p.y), arg6, arg5), -arg6);
        obj->heading = saved;
    } else {
        p.x = obj->x;
        p.y = obj->y;
    }
    return p;
}
