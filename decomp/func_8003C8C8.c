/* first_time_pass_move_find - Looks along the ball's predicted flight for the best moment and body move (volley, chest or header type) to pass it first time to a team-mate, or in the pad direction; gives the move, the frame and the direction, or -1 if none fits. */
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

extern Zone D_800D1E9C[];
extern Zone D_800D1F64[];
extern Zone D_800D202C[];
extern u8 D_800FC1E8[];
typedef struct { u8 pad0[0x30]; int unk30; u8 pad34[0x100 - 0x34]; } Plr;
extern Plr D_800F7D28[];

int player_jump_reach_get();
int ball_forecast_rate_touches();
int angle_diff();
int pad_direction_or_facing();
int fixed_mul();
int ball_dir_to_lead_point();

int first_time_pass_move_find(Obj *obj, u8 idx, u8 pl, u8 *out, int arg4) {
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
    if (pl != 0x1F) {
        ang = ball_dir_to_lead_point(pl, fixed_mul(D_800F7D28[pl].unk30, arg4));
    } else {
        ang = pad_direction_or_facing(obj);
    }
    if (ball_forecast_rate_touches(obj, idx, ang, r) == 0) {
        return -1;
    }
    diff = angle_diff(obj->unk0A, ang);
    if (diff < 0x200) {
        tbl = D_800D1E9C;
        off = 0;
    } else if (diff < 0x600) {
        tbl = D_800D1F64;
        off = 0x10;
    } else {
        tbl = D_800D202C;
        off = 0x20;
    }
    bestv = 99;
    besti = 0;
    best = 99;
    for (i = 6; i < 0x18; i++) {
        val = D_800FC1E8[i];
        if (val < 5) {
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
