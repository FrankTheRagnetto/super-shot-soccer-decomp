/* goal_scorer_resolve - When a goal is scored works out who gets it: the last player to touch the ball, with the distance and the assisting team-mate, or an own goal if he belongs to the other team. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad0[0x18];
    s32 x;
    s32 y;
    u8 pad20[0x100 - 0x20];
} Obj;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
    s32 x;
    s32 y;
} Hit;
extern Obj D_800F7D28[24];
extern Hit D_800E9638[2];
extern u8 D_800FB540;
extern u8 D_800F0F42;

long SquareRoot0_v3();
void own_goal_record();
void goal_scorer_record();

u8 goal_scorer_resolve(u8 arg0) {
    s32 dist;
    s32 dx;
    s32 dy;
    u8 a;
    u8 other;
    u8 c;
    s32 d;

    D_800FB540 = 0;
    if (arg0 == 0) {
        if (D_800F0F42 == 0x17 || D_800F0F42 == 0xB) {
            a = D_800E9638[0].a;
            other = D_800E9638[1].a;
            c = D_800E9638[0].c;
            dx = (D_800F7D28[23].x - D_800E9638[0].x) >> 12;
            dy = (D_800F7D28[23].y - D_800E9638[0].y) >> 12;
            dist = SquareRoot0_v3(dx * dx + dy * dy) << 12;
        } else {
            c = 3;
            dist = 0;
            a = D_800F0F42;
            other = D_800E9638[0].a;
        }
        if (a < 0xB) {
            if (other >= 0xB) {
                other = 0x1F;
            }
            if (a == other) {
                other = 0x1F;
            }
            d = D_800E9638[0].d;
            goal_scorer_record(a, dist, c, other, d);
            return a;
        }
        D_800FB540 = 1;
        own_goal_record(1, dist);
        return a;
    }
    if (D_800F0F42 == 0x17 || D_800F0F42 == 0) {
        a = D_800E9638[0].a;
        other = D_800E9638[1].a;
        c = D_800E9638[0].c;
        dx = (D_800F7D28[23].x - D_800E9638[0].x) >> 12;
        dy = (D_800F7D28[23].y - D_800E9638[0].y) >> 12;
        dist = SquareRoot0_v3(dx * dx + dy * dy) << 12;
    } else {
        c = 3;
        dist = 0;
        a = D_800F0F42;
        other = D_800E9638[0].a;
    }
    if (a >= 0xB) {
        if (other < 0xB) {
            other = 0x1F;
        }
        if (a == other) {
            other = 0x1F;
        }
        d = D_800E9638[0].d;
        goal_scorer_record(a, dist, c, other, d);
    } else {
        D_800FB540 = 1;
        own_goal_record(0xC, dist);
    }
    return a;
}
