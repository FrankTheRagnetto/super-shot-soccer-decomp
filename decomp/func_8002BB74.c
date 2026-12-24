/* players_separate_overlapping - Each frame measures the distance between every pair of players and gently pushes apart any two who are standing on top of each other. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8 pad02[0x18 - 0x02];
    s32 x;
    s32 y;
    u8 pad20[0x100 - 0x20];
} Obj;

extern Obj D_800F7D28[];
extern u32 D_800EC598[22][22];

int ratan2_v4();
int rsin();
int rcos_v3();
int fixed_mul();

void players_separate_overlapping(void) {
    u16 i;
    u16 j;
    Obj *a;
    Obj *b;
    s32 ax;
    s32 ay;
    s32 bx;
    s32 by;
    s32 dx;
    s32 dy;
    s32 mx;
    s32 my;
    s16 ang;

    a = D_800F7D28;
    for (i = 0; i < 21; i++, a++) {
        ax = a->x >> 12;
        ay = a->y >> 12;
        b = a + 1;
        for (j = i + 1; j < 22; b++, j++) {
            bx = b->x;
            dx = ax - (bx >> 12);
            by = b->y;
            dy = ay - (by >> 12);
            D_800EC598[j][i] = D_800EC598[i][j] = dx * dx + dy * dy;
            if (D_800EC598[i][j] < 0x1210 && !((a->flags | b->flags) & 0x4000)) {
                mx = (a->x + bx) / 2;
                my = (a->y + by) / 2;
                ang = ratan2_v4(a->x - bx, a->y - by);
                dx = fixed_mul(rsin(ang), 0x22222);
                dy = fixed_mul(rcos_v3(ang), 0x22222);
                a->x = mx + dx;
                a->y = my + dy;
                b->x = mx - dx;
                b->y = my - dy;
            }
        }
    }
}
