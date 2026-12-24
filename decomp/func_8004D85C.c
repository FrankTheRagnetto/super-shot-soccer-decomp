/* ball_give_at_saved_spot_unused - Unused leftover: would put the still ball on a saved spot and hand it to a player; nothing in the game calls it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
#include "m2c_macros.h"

typedef struct {
    u8 pad0[0x18];
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    u8 pad28[8];
    s32 x30;
    s32 x34;
    u8 pad38[0xC8];
} Obj8004D7DC;

extern Obj8004D7DC D_800F7D28[];
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern s32 D_800F78D8[];

void ball_start_still(s32);
void ball_trail_reset(void);

void ball_give_at_saved_spot_unused(u8 arg0) {
    D_800F7D28[23].x20 = 0;
    D_800F7D28[23].x24 = 0;
    D_800F7D28[23].x30 = 0;
    D_800F7D28[23].x34 = 0;
    D_800F0F42 = arg0;
    D_800F0EE5 = arg0;
    D_800F7D28[23].x18 = D_800F78D8[0];
    D_800F7D28[23].x1C = D_800F78D8[1];
    ball_start_still(1);
    ball_trail_reset();
}
