/* ball_mirror_heading_quiet - Turns the ball back sideways (mirrored direction) without any hit effect, used to keep it inside the goal. */
typedef short s16; typedef unsigned short u16;
typedef struct { char pad[0x1704]; u16 a; s16 b; } S;
extern S D_800F7D28;
void ball_mirror_heading_quiet(void) {
    D_800F7D28.b = 0;
    D_800F7D28.a = 0x800 - D_800F7D28.a;
}
