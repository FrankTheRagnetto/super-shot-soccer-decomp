/* pass_target_scan - Looks through ten team-mates and picks the best one to receive a pass in a given direction: free to take control, not too close and not too far from the ball, roughly in that direction, the nearest and most in line winning. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u16 flags; u8 b2; u8 state; u8 pad[0xFC]; } Player;
extern Player D_800F7D28[];
extern u32 D_800E9780[];
extern s16 D_800F9560[];
extern u8 D_8010285C;
extern u8 D_8010285D;
int func_800734D4();
int func_8004CB38();
int SquareRoot0_v3();

u8 func_80074420(u8 self, s16 ang, u16 start) {
    u16 i;
    u32 v;
    u32 r;
    u32 *p;
    s32 sel = 0x1F;
    u32 best = -1;
    u32 hi = 0x71B8E4;
    u32 lo = 0x28D71;

    for (i = start; i < start + 10; i++) {
        if (i != self) {
            if (func_800734D4(&D_800F7D28[i]) == 0) {
                p = &D_800E9780[i];
                if (*p < hi) {
                    if (*p > lo) {
                        v = func_8004CB38(ang, D_800F9560[i]);
                        if (v > 0x600) {
                            r = SquareRoot0_v3(*p) / (s32)(v * 10 - 0x3B00);
                            if (r < best) {
                                best = r;
                                sel = i;
                            }
                        }
                    }
                }
            }
        }
    }
    return sel;
}

void func_80074590(u8 n) {
    Player *p = &D_800F7D28[n];
    D_8010285C = n;
    p->state = 6;
    p->flags &= 0xFFF8;
}

void func_800745C4(u8 n) {
    Player *p = &D_800F7D28[n];
    D_8010285D = n;
    p->state = 6;
    p->flags &= 0xFFF8;
}
