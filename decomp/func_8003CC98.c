/* first_time_shot_move_find - Looks along the ball's predicted flight for the best moment and body move to shoot it first time at goal (volley or header), with different moves near the goal and far from it; gives the move, the frame and the direction, or -1. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u8  pad00[0xA];
    s16 unk0A;
} Obj;

typedef struct {
    u8 pos;
    u8 back;
    u8 unk2;
    u8 fwd;
    u8 pad4[0x10];
} Zone;

extern Zone D_800D23B0[];
extern Zone D_800D2540[];
extern Zone D_800D26F8[];
extern Zone D_800D2478[];
extern Zone D_800D2608[];
extern Zone D_800D27E8[];
extern u8 D_800FC1E8[];

int player_jump_reach_get();
int ball_forecast_rate_touches();
int angle_diff();
int shot_direction_get();
u32 dist2_to_attacked_goal();

int first_time_shot_move_find(Obj *obj, u8 idx, u8 *out) {
    Zone *tbl;
    Zone *e;
    u32 off;
    u32 bestv;
    u8 besti;
    u32 best;
    u16 i;
    u32 val;
    u8 d;
    s16 diff;
    s32 t;
    int ang;
    int r;

    r = player_jump_reach_get(idx);
    ang = shot_direction_get(obj, idx, 0);
    if (ball_forecast_rate_touches(obj, idx, ang, r) == 0) {
        return -1;
    }
    diff = angle_diff(obj->unk0A, ang);
    if (dist2_to_attacked_goal(obj, idx) <= 0x1C6E38U) {
        if (diff < 0x200) {
            tbl = D_800D23B0;
            off = 0;
        } else if (diff < 0x600) {
            tbl = D_800D2540;
            off = 0x10;
        } else {
            tbl = D_800D26F8;
            off = 0x20;
        }
    } else {
        if (diff < 0x200) {
            tbl = D_800D2478;
            off = 0x30;
        } else if (diff < 0x600) {
            tbl = D_800D2608;
            off = 0x40;
        } else {
            tbl = D_800D27E8;
            off = 0x50;
        }
    }
    bestv = 99;
    besti = 0;
    best = 99;
    for (i = 6; i < 0x18; i++) {
        val = D_800FC1E8[i];
        if (val < 10) {
            e = (Zone *)(val * sizeof(Zone) + (u32)tbl);
            if (e->pos < 100) {
                u8 b = e->back;
                t = i - e->pos;
                if (t < 0) {
                    t = -t;
                }
                t = (u8)t;
                if (e->pos - b <= i && e->pos + e->fwd >= i) {
                    if (t < best) {
                        bestv = val;
                        besti = i;
                        best = t;
                    } else if (best == t && val < bestv) {
                        bestv = val;
                        besti = i;
                    }
                }
            }
        }
    }
    if (best >= 99) {
        return -1;
    }
    out[0] = bestv | off;
    out[1] = besti + 1;
    *(s16 *)(out + 2) = ang;
    return 0;
}
