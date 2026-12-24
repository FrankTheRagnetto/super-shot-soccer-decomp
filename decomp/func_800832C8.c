/* keeper_nearest_ball_frame - Looks through the ball's predicted path for the moment when it passes nearest to the goalkeeper, counting balls above his reach as further away. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 x; s32 z; s32 h; s32 pad; } Pt;
extern Pt D_800F7918[];
u8 player_attack_dir(short);
int fixed_mul();

typedef struct { u8 pad[0x18]; s32 x; s32 z; u8 pad2[0x34]; s32 u54; } Obj;

u16 keeper_nearest_ball_frame(Obj *arg0, u8 arg1, s32 arg2) {
    u16 best;
    u32 bestd;
    s32 px, pz;
    u16 i;
    s32 dh, dx, v, dz, lim;
    s32 d;
    s32 step, r;
    s32 f;
    s32 g;

    best = 0;
    bestd = -1;
    px = arg0->x;
    pz = arg0->z;
    if (player_attack_dir(arg1) == 0) {
        f = D_800F7918[0].x <= 0x1BA06D3;
        for (i = 1; i < 0x30; i++) {
            if (D_800F7918[i].h < arg2) {
                dh = 0;
            } else {
                dh = ((D_800F7918[i].h - arg2) * 4) >> 12;
            }
            lim = 0x1AEEEF0;
            v = D_800F7918[i].x;
            dx = px - v;
            if (v > lim) {
                dx = dx - lim + v;
            }
            if (!(f && v > 0x1BA06D3)) {
                dx >>= 12;
                dz = (pz - D_800F7918[i].z) >> 12;
                d = dx * dx + dz * dz + dh * dh;
                if ((u32)d < bestd) {
                    bestd = d;
                    best = i;
                }
            }
        }
    } else {
        g = (s32)0xFE45F92C < D_800F7918[0].x;
        for (i = 1; i < 0x30; i++) {
            if (D_800F7918[i].h < arg2) {
                dh = 0;
            } else {
                dh = ((D_800F7918[i].h - arg2) * 4) >> 12;
            }
            lim = (s32)0xFE511110;
            v = D_800F7918[i].x;
            dx = px - v;
            if (v < lim) {
                dx = dx + lim - v;
            }
            if (!(g && v <= (s32)0xFE45F92C)) {
                dx >>= 12;
                dz = (pz - D_800F7918[i].z) >> 12;
                d = dx * dx + dz * dz + dh * dh;
                if ((u32)d < bestd) {
                    bestd = d;
                    best = i;
                }
            }
        }
    }
    if (best >= 0x17) {
        step = fixed_mul(arg0->u54, 0xB33);
        dh = step * best;
        for (i = best; i >= 0x17; i--) {
            if (D_800F7918[i].h < arg2) {
                dx = (px - D_800F7918[i].x) >> 12;
                dz = (pz - D_800F7918[i].z) >> 12;
                d = dh >> 12;
                if ((u32)(dx * dx + dz * dz) < (u32)(d * d)) {
                    best = i;
                }
            }
            dh -= step;
        }
    }
    return best;
}
