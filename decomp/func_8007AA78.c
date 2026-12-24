/* special_shot_f07_drive - Fires the special shot of family 7: a very fast flat drive at the goal along the given direction, with no lift and no gravity. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct Obj {
    u8 pad0[4];
    s16 angle;      /* 0x04 */
    u8 pad6[0x12];
    s32 x;          /* 0x18 */
    s32 z;          /* 0x1C */
    s32 unk20;      /* 0x20 */
    s32 unk24;      /* 0x24 */
    s32 unk28;      /* 0x28 */
    u8 pad2C[4];
    s32 unk30;      /* 0x30 */
    u8 pad34[0x38];
    s16 unk6C;      /* 0x6C */
    u8 pad6E[0x1E];
    s32 unk8C;      /* 0x8C */
    s32 unk90;      /* 0x90 */
    s32 unk94;      /* 0x94 */
    u8 pad98[0x68];
} Obj;

extern Obj D_800F7D28[];
extern s32 D_80079C8C;

void match_stats_count_shot(s32, s32);
void ball_kick_reset(void);
void ball_set_kicker(s32, s32, s32);
s32 dist2_to_attacked_goal(Obj *, s32);
s32 rsin(s32);
s32 rcos_v3(s32);
s32 fixed_mul(s32, s32);
s32 fixed_div(s32, s32);
s32 SquareRoot0_v3(s32);
void ball_path_refresh(void);
void task_start(s32 *, s32);

void special_shot_f07_drive(u8 arg0, s16 arg1) {
    s32 d;
    s32 t;

    match_stats_count_shot(8, arg0);
    ball_kick_reset();
    ball_set_kicker(arg0, 1, 7);
    D_800F7D28[23].angle = arg1;
    D_800F7D28[23].unk20 = 0x1000;
    D_800F7D28[23].unk30 = 0x78000;
    d = dist2_to_attacked_goal(&D_800F7D28[23], arg0);
    D_800F7D28[23].unk8C = D_800F7D28[23].x - fixed_mul(rsin(arg1), d);
    t = fixed_mul(rcos_v3(arg1), d);
    D_800F7D28[23].unk94 = 0;
    D_800F7D28[23].unk24 = 0;
    D_800F7D28[23].unk28 = 0;
    D_800F7D28[23].unk90 = D_800F7D28[23].z - t;
    D_800F7D28[23].unk6C = fixed_div(SquareRoot0_v3(d) << 12, 0x78000) >> 12;
    ball_path_refresh();
    task_start(&D_80079C8C, 0x27);
}
