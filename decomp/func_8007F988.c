/* ball_keep_inside_net - Keeps a ball that is inside the goal between the two side nets, bouncing it back sideways if it touches one. */
typedef int s32;
typedef struct { char pad[0x171C]; s32 z; } G;
extern G D_800F7D28;
void ball_mirror_heading_quiet();
void ball_keep_inside_net(void) {
    G *g = &D_800F7D28;
    if (g->z > 0x1E8CA0) {
        g->z = 0x1D44F2;
        ball_mirror_heading_quiet();
    }
    if (g->z < -0x1E8CA0) {
        g->z = -0x1D44F2;
        ball_mirror_heading_quiet();
    }
}
