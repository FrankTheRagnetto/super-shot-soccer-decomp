/* lineup_swap_request - Swaps two players in a team's line-up, to be applied later; bringing on a reserve is refused once the team's three substitutions are used up, and players already substituted or sent off cannot be moved. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 changed; s8 unk1; u8 unk2; u8 slot[0x14]; } Team;
typedef struct { u8 pad0[3]; s8 unk3; u8 pad4[4]; } Player;

extern Team D_800FA258[];
extern Player D_800FA338[][20];

int lineup_subs_used_count(s32);

s32 lineup_swap_request(s32 arg0, u8 a, u8 b) {
    s32 r = -1;
    u8 t;
    u8 t2;

    if (a < 11 && b < 11) {
        t = D_800FA258[arg0].slot[a];
        D_800FA258[arg0].slot[a] = D_800FA258[arg0].slot[b];
        D_800FA258[arg0].slot[b] = t;
        D_800FA258[arg0].changed = 1;
        r = 0;
    } else {
        if (b < a) {
            t = a;
            a = b;
            b = t;
        }
        if (D_800FA258[arg0].unk1 == 0 || lineup_subs_used_count(arg0) < 3 || D_800FA258[arg0].slot[b] < 11) {
            do { r = 0; } while (0);
        }
        t = D_800FA258[arg0].slot[a];
        t2 = D_800FA258[arg0].slot[b];
        if (r == 0 && D_800FA338[arg0][t].unk3 == 0 && D_800FA338[arg0][t2].unk3 == 0) {
            D_800FA258[arg0].slot[a] = t2;
            D_800FA258[arg0].slot[b] = t;
            D_800FA258[arg0].changed = 1;
        }
    }
    return r;
}
