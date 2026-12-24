/* offside_players_mark - When a pass or shot is made, lists the kicker's team-mates who are beyond the offside line at that moment, with their positions. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8 pad02[0x18 - 0x02];
    s32 x;
    s32 y;
    u8 pad20[0xD1 - 0x20];
    u8 unkD1;
    u8 padD2[0x100 - 0xD2];
} Obj;
extern Obj D_800F7D28[];
extern u8 D_800ECD28[];
extern s32 D_800F0E80;
typedef struct { s32 x; s32 y; } Pt;
extern Pt D_800F1018[];
extern u8 D_800F7908;
extern s32 D_800F7C1C;
extern u16 D_800FB532;
extern s32 D_800E9658;
u8 player_attack_dir();

void offside_players_mark(u8 arg0, u8 arg1) {
    Obj *p;
    u16 i;
    s32 x;
    s32 y;
    s32 lim;

    if (D_800FB532 - 1 < 3U) {
        return;
    }
    if (D_800F7D28[23].unkD1 == 3) {
        return;
    }
    if (D_800F7D28[23].unkD1 == 8) {
        return;
    }
    if (D_800F7D28[23].unkD1 == 0x12) {
        return;
    }
    D_800F7908 = 0;
    p = &D_800F7D28[arg0];
    if (player_attack_dir(arg0) == 0) {
        lim = D_800F7C1C - 0x28F5C;
        for (i = arg0; i < arg0 + 10; p++, i++) {
            if (!(p->flags & 0x8000)) continue;
            if (i == arg1) continue;
            if (!(p->x < lim)) continue;
            x = p->x;
            y = p->y;
            if (!(x > -0x1C00000 && x < 0x1C00000)) continue;
            if (!(y > -0x1222000)) continue;
            if (!(y < 0x1222000)) continue;
            D_800ECD28[D_800F7908] = i;
            D_800F1018[D_800F7908].x = x;
            D_800F1018[D_800F7908].y = y;
            D_800F7908++;
        }
    } else {
        lim = D_800F7C1C + 0x28F5C;
        for (i = arg0; i < arg0 + 10; p++, i++) {
            if (!(p->flags & 0x8000)) continue;
            if (i == arg1) continue;
            if (!(lim < p->x)) continue;
            x = p->x;
            y = p->y;
            if (!(x > -0x1C00000 && x < 0x1C00000)) continue;
            if (!(y > -0x1222000)) continue;
            if (!(y < 0x1222000)) continue;
            D_800ECD28[D_800F7908] = i;
            D_800F1018[D_800F7908].x = x;
            D_800F1018[D_800F7908].y = y;
            D_800F7908++;
        }
    }
    D_800F0E80 = D_800E9658;
}
