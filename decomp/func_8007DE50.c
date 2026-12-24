/* ball_set_lift_for_target - Works out how long the ball will fly to its target and the upward push needed to arrive at the target height. */
#include "m2c_macros.h"
typedef struct {
    char pad0[0x1720];
    int f1720; int f1724; int f1728; char pad172C[4]; int f1730;
    char pad1734[0x38]; unsigned short f176C; char pad176E[0x26];
    int f1794; char pad1798[0x20]; int f17B8;
} Big;
extern Big D_800F7D28;
int SquareRoot0_v3(int);
int div_or_zero(int, int);

void ball_set_lift_for_target(void) {
    Big *p = &D_800F7D28;
    unsigned int h;
    int d;
    p->f176C = div_or_zero(SquareRoot0_v3(p->f17B8) << 12, p->f1730);
    h = p->f176C >> 1;
    if (h == 0) h = 1;
    p->f1724 = p->f1728 * h;
    d = p->f1720 - p->f1794;
    if (d != 0) {
        if (d > 0) {
            p->f1724 -= div_or_zero(d, p->f176C);
        } else {
            p->f1724 += div_or_zero(-d, p->f176C);
        }
    }
}
