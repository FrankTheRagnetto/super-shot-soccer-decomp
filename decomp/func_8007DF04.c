/* ball_aim_at_target - Points the ball at its target spot and works out the distance and flight time. */
#include "m2c_macros.h"
int SquareRoot0_v3(int);
short ratan2_v4(int, int);
short div_or_zero(int, int);
extern char D_800F7D28[];
#define F32(o) (*(int *)(p + (o)))
#define F16(o) (*(short *)(p + (o)))

void ball_aim_at_target(void) {
    char *p = D_800F7D28;
    int dx, dy, d;
    dx = F32(0x178C) - F32(0x1718);
    dy = F32(0x1790) - F32(0x171C);
    F16(0x1704) = ratan2_v4(-dx, -dy);
    dx >>= 12;
    dy >>= 12;
    d = dx * dx + dy * dy;
    if (d < 900) d = 900;
    if (d > 0xC400000) d = 0xC400000;
    F32(0x17B8) = d;
    F16(0x176C) = div_or_zero(SquareRoot0_v3(d) << 12, F32(0x1730));
}
