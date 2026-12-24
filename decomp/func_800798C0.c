#include "m2c_macros.h"
typedef unsigned char u8;
u8 *func_800795C0(u8, u8);
int func_80079650(u8, u8);
u8 func_800798C0(u8 a, u8 b) {
    u8 *p;
    u8 r;
    p = func_800795C0(a, b);
    switch (func_80079650(a, b)) {
    case 0:
        r = p[0x10];
        break;
    case 1:
    case 2:
        r = p[9];
        if (r < p[10]) {
            r = p[10];
        }
        break;
    case 3:
        r = p[9];
        break;
    }
    return r;
}
