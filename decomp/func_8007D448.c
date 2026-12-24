/* ball_aim_to_lead_point - Gives the direction from the ball to the spot ahead of a team-mate where a pass should meet him (without kicking). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 a; s32 b; } P;
extern s32 D_800F9428;
void pass_lead_point(P *, u8, s32, s32);
void angle_from_point(s32 *, s32, s32);

void ball_aim_to_lead_point(u8 arg0, s32 arg1, s32 arg2) {
    P p;
    pass_lead_point(&p, arg0, arg1, arg2);
    angle_from_point(&D_800F9428, p.a, p.b);
}
