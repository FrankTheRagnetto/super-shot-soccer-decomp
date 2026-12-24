/* ball_scale_set - Sets how big the ball is drawn; used to make the ball swell for a few frames at the start of the fast straight special shot. */
typedef int s32;
typedef struct { s32 a; s32 b; s32 c; } S;
extern S D_800FA478;
void ball_scale_set(s32 arg0) {
    D_800FA478.c = arg0;
    D_800FA478.b = arg0;
    D_800FA478.a = arg0;
}
