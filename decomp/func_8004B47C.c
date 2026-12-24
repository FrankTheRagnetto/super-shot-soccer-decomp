/* player_stats_boost - Multiplies two abilities of one player on the pitch by a factor (x1.6 for a power-up, x1.0 to restore). */
#include "m2c_macros.h"
typedef struct { int a; int b; int c; int d; } Tmp;
typedef struct { char pad[0x40]; int f40; char pad2[0x10]; int f54; char pad3[0xA8]; } Player;
extern Player D_800F7D28[];
void func_80078F7C(Tmp *, int);
void func_800790A4(Tmp *, int);
int func_80075D48(int, int);

void func_8004B47C(unsigned char arg0, int arg1) {
    Tmp t;
    Player *p = &D_800F7D28[arg0];
    func_80078F7C(&t, arg0);
    p->f40 = func_80075D48(t.c, arg1);
    func_800790A4(&t, arg0);
    p->f54 = func_80075D48(t.c, arg1);
}
