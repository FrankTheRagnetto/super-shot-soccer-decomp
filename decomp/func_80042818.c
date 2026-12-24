/* ai_long_ball_choose - Decides whether a computer player sends a long ball to a team-mate well ahead of him, choosing the one with the fewest players close to him. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;              /* 0x00 */
    u8 pad2[0x18 - 0x2];
    s32 unk18;              /* 0x18 */
    u8 pad1C[0x80 - 0x1C];
    s16 unk80;              /* 0x80 */
    u8 pad82[0x100 - 0x82];
} Obj;

typedef struct { s16 angle; u8 pad2; u8 b3; } Out;
typedef struct { u8 pad[4]; u8 b4; } Arg2;

extern Obj D_800F7D28[];
extern u32 D_800E9780[];
extern u8 D_800FC270[];
extern u32 D_800EC598[][22];
extern s16 D_800F9560[];

u8 player_attack_dir();
u8 ai_kick_power_by_distance();
u8 rand_byte();

s32 ai_long_ball_choose(Obj *arg0, u8 arg1, Arg2 *arg2, Out *arg3) {
    u16 start;
    Obj *o;
    u16 n;
    s32 lim;
    u16 i;
    u16 j;
    u16 k;
    u8 cnt;
    u8 best;
    u8 id;
    u8 sel;
    s16 h;
    u8 t;

    start = 12;
    if (arg1 < 11) {
        start = 1;
    }
    o = &D_800F7D28[start];
    n = 0;
    lim = arg0->unk18;
    if (player_attack_dir(arg1) == 0) {
        if (lim > 0x144443F) {
            lim += -0x7FFFFD;
        } else {
            lim += -0x2AAAA9;
        }
        for (i = start; i < start + 10; o++, i++) {
            if (o->flags & 0x8000) {
                if (o->unk18 < lim && D_800E9780[i] > 0x3FF001 && D_800E9780[i] <= 0x15C58E3) {
                    D_800FC270[n++] = i;
                }
            }
        }
    } else {
        if (lim < -0x144443F) {
            lim += 0x7FFFFD;
        } else {
            lim += 0x2AAAA9;
        }
        for (i = start; i < start + 10; o++, i++) {
            if (o->flags & 0x8000) {
                if (lim < o->unk18 && D_800E9780[i] > 0x3FF001 && D_800E9780[i] <= 0x15C58E3) {
                    D_800FC270[n++] = i;
                }
            }
        }
    }
    if (n == 0) {
        return -1;
    }
    t = arg2->b4;
    if (rand_byte() < t) {
        best = 0xFF;
        for (j = 0; j < n; j++) {
            cnt = 0;
            id = D_800FC270[j];
            for (k = 0; k < 10; k++) {
                if (D_800EC598[id][k] <= 0x718E3) {
                    cnt++;
                }
            }
            if (cnt < best) {
                best = cnt;
                sel = id;
            }
        }
        h = D_800F9560[sel] + 0x800;
        arg0->unk80 = h;
        arg3->angle = h;
        arg3->b3 = ai_kick_power_by_distance(arg0, arg1, D_800E9780[sel]);
        return 0;
    }
    return -1;
}
