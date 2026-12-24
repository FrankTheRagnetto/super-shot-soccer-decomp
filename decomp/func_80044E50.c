/* ball_low_meeting_frame - Looks along the ball's predicted path for the first moment when it will be low and at a distance the player can cover by then, and gives how many frames away it is (0 if never). */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;

typedef struct { s32 x; s32 y; s32 r; s32 pad; } Spot;
typedef struct { u8 pad[0x18]; s32 x; s32 y; } Arg;
extern Spot D_800F7918[30];

s32 ball_low_meeting_frame(Arg *a) {
    s32 unused[4];
    s32 i;
    s32 lim;
    s32 a3v;
    s32 a2v;
    s32 ax;
    s32 ay;
    s32 dx;
    s32 dy;
    u32 dist;
    u32 lo;
    u32 hi;

    i = 0xC;
    lim = 0x88887;
    a3v = 0xAA;
    a2v = 0x63;
    ax = a->x;
    ay = a->y;
    for (; i < 0x1E; a3v += 0xAA, a2v += 0x63, i++) {
        if (D_800F7918[i].r <= lim) {
            dx = (ax - D_800F7918[i].x) >> 12;
            dy = (ay - D_800F7918[i].y) >> 12;
            dist = (u32) (dx * dx) + (u32) (dy * dy);
            lo = a2v * a2v;
            hi = a3v * a3v;
            if (lo < dist && dist < hi) {
                return i + 1;
            }
        }
    }
    return 0;
}
