/* player_stats_boost - Multiplies two abilities of one player on the pitch by a factor (x1.6 for a power-up, x1.0 to restore). */
#include "m2c_macros.h"
typedef struct { int a; int b; int c; int d; } Tmp;
typedef struct { char pad[0x40]; int f40; char pad2[0x10]; int f54; char pad3[0xA8]; } Player;
extern Player D_800F7D28[];
void player_speed_get_8f7c(Tmp *, int);
void player_speed_get(Tmp *, int);
int fixed_mul(int, int);

void player_stats_boost(unsigned char arg0, int arg1) {
    Tmp t;
    Player *p = &D_800F7D28[arg0];
    player_speed_get_8f7c(&t, arg0);
    p->f40 = fixed_mul(t.c, arg1);
    player_speed_get(&t, arg0);
    p->f54 = fixed_mul(t.c, arg1);
}
