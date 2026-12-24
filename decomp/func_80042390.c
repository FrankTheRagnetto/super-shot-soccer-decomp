/* ai_cross_into_box - Lets a computer player with the ball loft a charged kick into the area in front of the goal he attacks when a team-mate is waiting there, choosing the least crowded of nine landing spots (or, when still far away, a long kick toward that area). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u8 pad00[0x80];
    s16 unk80;
    u8 pad82[0x100 - 0x82];
} Obj;
typedef struct { u8 pad[6]; u8 unk6; } Arg2;
typedef struct { s16 h; u8 b2; u8 b3; } Arg3;
typedef struct { s16 a; s16 b; } Pair;
extern s32 D_800D15E4[][2];
extern u16 D_800D162C[][2];
extern s32 D_800E9658;
u8 player_attack_dir();
u8 ai_kick_power_by_distance(void *, s32, u32);
u8 percent_scale_u8(u8, u16);
s16 angle_from_point(void *, s32, s32);
s32 obj_dist2_to_point(void *, s32, s32);
s16 angle_from_attacked_goal(void *, u8);
int teammate_in_box();
u8 players_in_box_list(u8, u8, s32, s32, s32, s32);
s32 opponents_block_direction(u8, s16, s16, u32);
u8 rand_byte(void);
s32 player_past_attack_line(void *, u8);

s32 ai_cross_into_box(Obj *o, u8 id, Arg2 *arg2, Arg3 *out) {
    s32 x;
    u32 d;
    s32 w;
    u8 n;
    s32 kind;
    u8 best;
    u16 bi;
    u16 i;
    s32 px;
    s32 py;
    u8 v;
    s32 r;

    r = player_attack_dir(id);
    x = 0x1592C5A;
    if (r == 0) {
        x = -0x1592C5A;
    }
    d = obj_dist2_to_point(o, x, 0);
    w = 0x3BBBBA;
    if (d > 0x3FF001) {
        w = 0x4CCCCA;
    }
    if (d > 0xB1BE39) {
        w += 0x111110;
    }
    r = teammate_in_box(id, x, 0, w + 0x88888, w);
    n = arg2->unk6;
    if (r != 0) {
        return -1;
    }
    if (opponents_block_direction(id, angle_from_attacked_goal(o, id), 0x155, 0x48C84) == 0) {
        n = percent_scale_u8(n, 0x46);
    }
    if (rand_byte() < n) {
    if (player_past_attack_line(o, id) == 0) {
        kind = 1;
        w >>= 1;
        if (id < 11) {
            kind = 12;
        }
        best = 0xFF;
        bi = 0xFF;
        for (i = 0; i < 9; i++) {
            px = D_800D15E4[i][0] + x;
            py = D_800D15E4[i][1];
            if (teammate_in_box(id, px, py, w, w) == 0) {
                v = players_in_box_list(kind, 0x1F, px, py, w, w);
                if (v < best) {
                    best = v;
                    bi = i;
                }
            }
        }
        if (bi < 9) {
            out->h = o->unk80 = D_800D162C[bi][0];
            out->b3 = (D_800E9658 & 7) + 9;
        } else {
            o->unk80 = -0x8000;
            out->h = -0x8000;
            out->b3 = (D_800E9658 & 7) + 7;
        }
    } else {
        s16 h;
        h = angle_from_point(o, x, 0);
        o->unk80 = h;
        out->h = h;
        out->b3 = ai_kick_power_by_distance(o, id, obj_dist2_to_point(o, x, 0));
    }
    return 0;
    }
    return -1;
}
