/* ball_stick_to_feet_facing - If the player has the ball, keeps it at his feet moving at his own speed in the way he is facing (carrying the ball). (name and description are a best reading, not yet confirmed) */
typedef int s32; typedef short s16; typedef unsigned char u8;
typedef struct { char pad[0xA]; s16 a; char pad2[0x24]; s32 b; } O;
typedef struct { char pad[0x1730]; s32 x; s32 y; } G;
extern G D_800F7D28;
extern u8 D_800F0F42;
void ball_stick_to_feet(O *, u8, s32, s16);
void ball_stick_to_feet_facing(O *arg0, u8 arg1, s32 arg2) {
    u8 v = D_800F0F42;
    if (v == arg1) {
        G *g = &D_800F7D28;
        g->x = arg0->b;
        g->y = -arg0->b;
        ball_stick_to_feet(arg0, v, arg2, arg0->a);
    }
}
