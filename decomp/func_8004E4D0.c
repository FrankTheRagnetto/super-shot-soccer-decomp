/* most_advanced_teammate_find - Finds the outfield team-mate who is furthest up the pitch among those more than a given distance away from a player; used to choose who receives a special pass. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  pad02[0x18 - 0x02];
    s32 x;
    u8  pad1C[0x100 - 0x1C];
} Obj;
extern Obj D_800F7D28[24];
extern u32 D_800EC598[][22];

int player_attack_dir();

u8 most_advanced_teammate_find(u8 idx, u32 thr) {
    u16 start;
    s32 best;
    Obj *o;
    u16 i;
    s32 bx;

    start = 12;
    if (idx < 11) {
        start = 1;
    }
    best = start;
    o = &D_800F7D28[start];
    if (player_attack_dir(idx) == 0) {
        bx = 0x1C00000;
        for (i = start; i < start + 10; o++, i++) {
            if ((o->flags & 0xA000) == 0x8000 && idx != i && thr < D_800EC598[idx][i] && o->x < bx) {
                bx = o->x;
                best = i;
            }
        }
    } else {
        bx = -0x1C00000;
        for (i = start; i < start + 10; o++, i++) {
            if ((o->flags & 0xA000) == 0x8000 && idx != i && thr < D_800EC598[idx][i] && o->x > bx) {
                bx = o->x;
                best = i;
            }
        }
    }
    return best;
}
