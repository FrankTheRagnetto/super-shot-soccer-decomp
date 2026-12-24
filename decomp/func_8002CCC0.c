/* replay_show_current - Would show on the pitch the newest recorded replay frame; the finished game never calls it (left-over). */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct { s16 v; } Word;

extern Word D_800FBE50;
extern u16 D_800FBE52;

void replay_frame_show(Word);

void replay_show_current(void) {
    D_800FBE50.v = D_800FBE52 << 8;
    replay_frame_show(D_800FBE50);
}
