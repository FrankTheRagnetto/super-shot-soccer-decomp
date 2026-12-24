/* ambient_fade_to - Makes a playing background sound slide to a new loudness over a number of frames. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    s16 id;
    s16 n;
    s32 pos;
    s32 step;
} Chan;

extern s32 D_8010B2E8;
extern Chan D_8010C428[];
void func_800C5784(s32, s32, s32, s16);

void func_8008E288(s32 arg0, s32 arg1, s32 arg2) {
    s32 vol;
    s32 cur;
    s16 id;

    vol = (D_8010B2E8 * arg1 << 8) >> 16;
    if (vol >= 0x80) {
        vol = 0x7F;
    }
    id = D_8010C428[arg0].id;
    if (arg2 == 0) {
        arg2 = 1;
    }
    if (id < 0x18) {
        cur = (D_8010C428[arg0].pos << 4) >> 16;
        func_800C5784(id, cur, vol, arg2);
        D_8010C428[arg0].n = arg2;
        D_8010C428[arg0].step = ((vol - cur) << 12) / arg2;
    }
}
