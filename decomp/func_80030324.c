/* dribble_push_ball_ahead - Taps the ball (only if the player has it) so it rolls to a spot a set distance ahead of where the player will be after a few frames, so he meets it again while dribbling. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct Obj {
    u8 pad0[4];
    s16 angle;      /* 0x04 */
    u8 pad6[0x2E];
    s32 unk34;      /* 0x34 */
    u8 pad38[0xC8];
} Obj;

typedef struct Vec2 {
    s32 x;
    s32 z;
} Vec2;

extern Obj D_800F7D28[];
extern u8 D_800F0F42;

void obj_predict_position(Vec2 *, Obj *, s32);
s32 rsin(s32);
s32 rcos_v3(s32);
s32 fixed_mul(s32, s32);
s16 angle_from_point(Obj *, s32, s32);
s32 obj_dist_to_point(Obj *, s32, s32);
s32 start_speed_for_distance(s32, s32, s32);
void ball_push_keep_dir_if_owner(s32, s32, s32);

void dribble_push_ball_ahead(Obj *arg0, u8 arg1, s16 arg2, u16 arg3, s32 arg4, s32 arg5) {
    Vec2 pos;
    u8 team;
    s32 neg;
    s32 t;

    team = D_800F0F42;
    if (team == arg1) {
        arg0->angle = arg2;
        obj_predict_position(&pos, arg0, arg3);
        pos.x -= fixed_mul(rsin(arg2), arg5);
        pos.z -= fixed_mul(rcos_v3(arg2), arg5);
        D_800F7D28[23].angle = angle_from_point(&D_800F7D28[23], pos.x, pos.z);
        t = obj_dist_to_point(&D_800F7D28[23], pos.x, pos.z);
        neg = -arg4;
        D_800F7D28[23].unk34 = neg;
        ball_push_keep_dir_if_owner(team, start_speed_for_distance(t, arg4, arg3), neg);
    }
}
