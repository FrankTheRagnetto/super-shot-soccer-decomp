/* anim_frames_left - Tells how many frames a player's current animation still needs at its speed (at least 1), so a move can wait for it to finish. */
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad0[0x71];
    u8 f71;
    u8 pad72;
    u8 f73;
    u16 f74;
    u8 pad76[4];
    u8 f7A;
    u8 f7B;
    s16 f7C;
} A;

u8 anim_frames_left(A *a) {
    s16 r = a->f71 - a->f73;
    if (a->f74 != 0) {
        r = (r << 8) / a->f74;
    }
    if (r <= 0) {
        r = 1;
    }
    return r;
}

void player_anim_queue(A *a, s32 unused, s16 x, u8 y) {
    a->f7C = x;
    a->f7B = y;
    a->f7A = 1;
}
