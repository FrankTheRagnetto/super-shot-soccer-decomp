/* keeper_save_move_pick - Picks the goalkeeper's save move and its moment: a clean catch if possible, otherwise a parry, or a late attempt when the ball is already too close, matching the ball's predicted path to what each move can reach. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u8  pad00[6];
    s16 spin;
    u8  pad08[0x30 - 0x08];
    s32 speed;
    u8  pad34[0xCC - 0x34];
    u32 unkCC;
    u8  padD0[0x100 - 0xD0];
} Obj;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} TrailPoint;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 pad[0x14 - 4];
} Zone;

extern Obj D_800F7D28[24];
extern TrailPoint D_800F7918[];
extern u8 D_800FC1E8[];
extern Zone D_800D2C38[];
extern Zone D_800D2D64[];
extern s16 D_800F9560[];

void ball_forecast_get(u16, void *);
s16 angle_from_point(void *, s32, s32);
u16 angle_diff(s16, s16);
u8 rand_byte(void);
u8 keeper_catch_chance_get(u8);
s32 keeper_attackers_far(u8, u32);
int keeper_ball_reach_zones_fill();

s8 keeper_save_move_pick(void *p, u8 id, u8 *out, s32 *idx, s32 a4, s32 a5) {
    s32 v[4];
    u8 best;
    u8 dist;
    u8 flag;
    u8 r;
    u8 t;
    u8 d;
    u8 lim;
    u16 i;
    s32 c;
    s32 b;
    s16 a;

    best = 0x63;
    if (keeper_ball_reach_zones_fill(p, id, a4, a5) != 0) {
        dist = 0x63;
        *out = 0;
        *idx = 0;
        flag = D_800F7D28[23].spin < 1;
        if (D_800F7D28[23].speed > 0x46000 && D_800F7D28[23].unkCC < 0x28) {
            r = rand_byte();
            if (keeper_catch_chance_get(id) < r) {
                flag = 0;
            }
        }
        if (flag == 1) {
            for (i = 0; i < 20; i++) {
                t = D_800FC1E8[i];
                if (t < 15) {
                    Zone *e = &D_800D2C38[t];
                    if (e->b0 < 100) {
                        c = e->b0;
                        if (D_800F7918[i].x >= -0x1BC962F && D_800F7918[i].x <= 0x1BC962F
                            && i >= c - e->b1 && i <= c + e->b3) {
                            d = __builtin_abs(i - c);
                            if (d < dist) {
                                best = t;
                                *idx = i;
                                dist = d;
                            } else if (dist == d && t < best) {
                                best = t;
                                *idx = i;
                            }
                        }
                    }
                }
            }
        }
        if (dist == 0x63) {
            *out = 1;
            if (keeper_attackers_far(id, 0xDEA99) == 0) {
                lim = 0x12;
            } else {
                lim = 0x11;
            }
            for (i = 0; i < 20; i++) {
                t = D_800FC1E8[i];
                if (t < lim) {
                    Zone *e = &D_800D2D64[t];
                    if (e->b0 < 100) {
                        c = e->b0;
                        b = e->b1;
                        d = __builtin_abs(i - c);
                        if (i >= c - b && i <= c + e->b3) {
                            if (d < dist) {
                                best = t;
                                *idx = i;
                                dist = d;
                            } else if (dist == d && t < best) {
                                best = t;
                                *idx = i;
                            }
                        }
                    }
                }
            }
            if (dist == 0x63) {
                ball_forecast_get(0x14, v);
                a = angle_from_point(p, v[0], v[1]);
                if ((s16)angle_diff(a, D_800F9560[id]) >= 0x556) {
                    *out = 2;
                    for (i = 0; i < 8; i++) {
                        t = D_800FC1E8[i];
                        if (t < 0x63) {
                            Zone *e = &D_800D2D64[t];
                            if (e->b0 < 100 && (c = e->b0, i < c - e->b1)) {
                                d = __builtin_abs(i - c);
                                if (d < dist) {
                                    best = t;
                                    *idx = i;
                                    dist = d;
                                } else if (dist == d && t < best) {
                                    best = t;
                                    *idx = i;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return best;
}
