/* pass_to_receiver_task - Plays a pass: the player kicks the ball to the team-mate already chosen as receiver (ahead of him if he is running into the attacking third), then goes back to normal play. */
#include "m2c_macros.h"
typedef unsigned char u8; typedef signed char s8;
typedef struct { s8 kind; u8 b1; u8 b2; u8 pl; u8 b4; u8 b5; } T;
extern T D_80102850[];
typedef struct { char pad[0x30]; int v; char pad2[0xCC]; } Pl;
extern Pl D_800F7D28[];
int func_8002FC84(int, u8, int);
int func_8007C2C4(u8, int);
void func_8002EED0(int, u8, u8, int);
void func_8002E960(u8);
void func_8002EDB4(int arg0, u8 arg1) {
    int i = arg1 >= 11;
    u8 pl = D_80102850[i].pl;
    int v;
    if (func_8002FC84(arg0, arg1, 0x1210) == 0) {
        v = 0;
        if (D_80102850[i].kind == 1) {
            v = D_800F7D28[pl].v;
        }
        func_8002EED0(arg0, arg1, pl, func_8007C2C4(pl, v));
    }
    func_8002E960(arg1);
}
