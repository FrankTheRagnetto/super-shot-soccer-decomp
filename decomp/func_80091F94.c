/* goal_scorer_record - Records a goal with its scorer for the captions and the goal list: team, scorer's number, kind of shot, period, minute, distance and assisting player. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    s32 f8;
} Unk8010C768;

extern Unk8010C768 D_8010C768;
extern u8 D_800FA338[][20][8];
extern u8 D_800F0E96;
extern u16 D_800F0FAE;

void goal_list_add(void);

void goal_scorer_record(u8 arg0, s32 arg1, u8 arg2, u8 arg3, u8 arg4) {
    s32 side;
    u32 a;
    s32 b;

    if (arg0 < 11) {
        side = 0;
        a = arg0;
        b = arg3;
    } else {
        side = 1;
        a = arg0 - 11;
        b = arg3 - 11;
    }
    D_8010C768.f0 = side;
    D_8010C768.f1 = D_800FA338[side][a][0];
    D_8010C768.f2 = arg2;
    D_8010C768.f6 = arg4;
    D_8010C768.f8 = arg1;
    D_8010C768.f3 = D_800F0E96;
    D_8010C768.f4 = D_800F0FAE >> 8;
    goal_list_add();
    if (arg3 == 31) {
        D_8010C768.f5 = arg3;
    } else {
        D_8010C768.f5 = D_800FA338[side][b][0];
    }
}
