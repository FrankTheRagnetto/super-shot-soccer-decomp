/* players_gather_at_restart_unused - Would send a chosen number of a team's outfield players to places close around the restart spot, perhaps to form a wall or a group at a free kick; left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action;
    u8  pad04[0x18 - 0x04];
    s32 x; s32 y;
    u8  pad20[0x8C - 0x20];
    s32 unk8C; s32 unk90; s32 unk94;
    s32 tx; s32 ty;
    u8  padA0[0x100 - 0xA0];
} Obj;
extern Obj D_800F7D28[24];
extern s32 D_800F78D8[];
extern u16 D_800D1090[][5];
u8 player_attack_dir();
void sort_ids_by_value(u8, u8 *, u32 *);
u8 rand_below(u8);
int ratan2_v4();
int rsin();
int rcos_v3();

void players_gather_at_restart_unused(u16 arg0, u16 arg1) {
    u8 idx[16];
    u32 dist[12];
    u16 i;
    u16 n;
    s16 dx;
    s16 dy;
    s16 ang;
    s16 a;
    s32 sum;
    s32 off;
    u8 j;
    u16 k;
    s32 bx;
    s32 by;

    n = 0;
    bx = D_800F78D8[0] >> 16;
    by = ((s16 *)D_800F78D8)[3];
    for (i = arg0; i < arg0 + 10; i++) {
        if (D_800F7D28[i].flags & 0x8000) {
            dx = bx - (u16)D_800F7D28[i].tx * 16;
            dy = by - (u16)D_800F7D28[i].ty * 16;
            k = n++;
            dist[k] = dx * dx + dy * dy;
            idx[k] = i;
        }
    }
    sort_ids_by_value(n, idx, dist);
    if (player_attack_dir(arg0) == 0) {
        off = D_800F7D28[23].x + 0x1C00000;
    } else {
        off = D_800F7D28[23].x - 0x1C00000;
    }
    ang = ratan2_v4(off, D_800F7D28[23].y);
    for (i = 0; i < arg1; i++) {
        j = idx[i];
        sum = ang + D_800D1090[arg1 - 1][i];
        a = sum;
        D_800F7D28[j].unk02 = 0x12;
        D_800F7D28[j].action = 0x12;
        D_800F7D28[j].unk8C = D_800F78D8[0] + (rsin(a) << 8);
        D_800F7D28[j].unk90 = D_800F78D8[1] - (rcos_v3(a) << 8);
    }
    switch (arg1) {
    case 4:
        rand_below(4);
    case 3:
        rand_below(3);
        break;
    case 5:
        rand_below(5);
        rand_below(4);
        rand_below(3);
        break;
    }
}
