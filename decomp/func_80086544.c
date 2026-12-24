/* keeper_knocked_back - Throws the goalkeeper backwards off his feet when the ball is too strong to hold, then lets him get back up facing the other way. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 pad[0x1704]; u16 a; u8 pad2[0x2A]; s32 b; } S7D28;
extern S7D28 D_800F7D28;

s32 fixed_mul(s32, s32);
void player_anim_start_turned(void *, u8, s32, s32, s32, s32);
void anim_wait_end(void *);
void task_sleep(s32);
void player_anim_start_add_turn(void *, u8, s32, s32, s32, s32);

void keeper_knocked_back(u16 *arg0, u8 arg1) {
    s32 r;

    *(u16 *)((u8 *)arg0 + 4) = D_800F7D28.a;
    r = fixed_mul(D_800F7D28.b, 0xC00);
    *(s32 *)((u8 *)arg0 + 0x30) = r;
    *(s32 *)((u8 *)arg0 + 0x34) = -(r / 18);
    player_anim_start_turned(arg0, arg1, 8, 0x100, 0xE3, 0);
    anim_wait_end(arg0);
    task_sleep(0x3C);
    player_anim_start_add_turn(arg0, arg1, 0x110, 0x80, 0xE3, 0);
    arg0[5] = arg0[3] += 0x800;
    anim_wait_end(arg0);
}
