/* player_pass_at_restart - Passes the ball to a chosen team-mate without checking that the player has it, in the normal or the slightly higher style; used at the throw-in and by the goalkeeper. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"
typedef struct { u8 pad[0x30]; s32 unk30; u8 pad2[0xCC]; } Ent100;
extern u8 D_800F7C71;
extern char D_800F0F42;
extern char D_800F0EE5;
extern char D_800E9624;
extern Ent100 D_800F7D28[];
void func_8004EF9C(s32, s32, s32, s32);
void func_8002E9EC(int, unsigned char, int);
s32 func_80075D48(s32, s32);
void func_8007C2E8(s32, s32);
void func_8007C5C8(s32, s32, s32, s32);

void func_8004BCA0(s32 arg0, u8 arg1, u8 arg2, u16 arg3, s32 arg4) {
    s32 v;

    D_800F7C71 = arg1;
    func_8004EF9C(arg0, arg1, 0, 0);
    D_800F0F42 = 0x17;
    D_800F0EE5 = 0x17;
    D_800E9624 = 4;
    func_8002E9EC(1, arg1, arg2);
    v = func_80075D48(D_800F7D28[arg2].unk30, 0xE66);
    switch (arg3) {
    case 0:
        func_8007C2E8(arg2, v);
        break;
    case 3:
    case 4:
        func_8007C5C8(arg2, v, 0, arg4);
        break;
    }
}
