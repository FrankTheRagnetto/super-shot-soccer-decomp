/* predict_position_from - Forecasts where a player will be after a number of frames if he speeds up from his current speed with his own acceleration and top speed, for a special-shot move. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    s32 x;
    s32 y;
} Vec2;

typedef struct {
    s16 a;
    s16 b;
    s16 angle;
} Ang;

s32 rsin(s32);
s32 rcos_v3(s32);
s32 fixed_mul(s32, s32);

Vec2 predict_position_from(Ang *arg1, u16 n, s32 pos, s32 step, s32 max, Vec2 v) {
    s32 s;
    s32 c;
    s32 next;
    s32 i;

    i = 0;
    s = rsin(arg1->angle);
    c = rcos_v3(arg1->angle);
    for (; i < n; i++) {
        next = pos + step;
        if (max < next) {
            if (step < next - max) {
                if (step > 0) {
                    next -= step * 2;
                }
            } else {
                next = max;
            }
        } else if (next < 0) {
            break;
        }
        v.x -= fixed_mul(s, pos);
        v.y -= fixed_mul(c, pos);
        pos = next;
    }
    return v;
}
