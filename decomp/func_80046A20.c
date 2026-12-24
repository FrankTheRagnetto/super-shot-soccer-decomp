/* nearest_teammate_ahead_find - Finds the closest outfield team-mate who is further up the pitch than a player and not too near him, to receive the next pass of the automatic pass-chain special; answers "nobody" if there is none. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u16 flags; u8 pad[0x16]; s32 x; u8 pad2[0xE4]; } Obj;
extern Obj D_800F7D28[];
extern u32 D_800EC598[][22];
u8 player_attack_dir(short);

s32 nearest_teammate_ahead_find(u8 arg0) {
    u8 buf[16];
    s32 x;
    u16 start;
    Obj *p;
    u16 n;
    u16 i;
    u32 best, d;
    s32 res;

    x = D_800F7D28[arg0].x;
    start = 0xC;
    if (arg0 < 0xB) start = 1;
    p = &D_800F7D28[start];
    n = 0;
    if (player_attack_dir(arg0) == 0) {
        for (i = start; i < start + 10; p++, i++) {
            if ((p->flags & 0xA000) == 0x8000 && arg0 != i) {
                if (p->x < x) buf[n++] = i;
            }
        }
    } else {
        for (i = start; i < start + 10; p++, i++) {
            if ((p->flags & 0xA000) == 0x8000 && arg0 != i) {
                if (p->x > x) buf[n++] = i;
            }
        }
    }
    res = 0x1F;
    if (n != 0) {
        best = 0xAE38290;
        for (i = 0; i < n; i++) {
            start = buf[i];
            d = D_800EC598[arg0][start];
            if (d > 0x12321 && d < best) {
                best = d;
                res = start;
            }
        }
    }
    return res;
}
