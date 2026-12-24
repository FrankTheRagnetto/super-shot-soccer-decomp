/* special_offball_steer_loop - Keeps a player moving while his no-ball special (kinds 23 and 28) is running: a human steers him with the d-pad, a computer player follows his own plan and, in kind 28, also lunges at the ball by himself. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u16 D_800E9750[];
extern u8 D_800F0EE5;
extern u8 D_800F7C71;
extern void D_80034824();
int func_800147C0();
void func_800149AC();
int func_8003E9E4();
int func_8004B7AC();
int func_8004CE6C();
int func_8003E82C();
int func_8001A4BC();
int func_80040A2C();
int func_8002E9C0();

void func_800465B0(u16 *arg0, u8 arg1, s32 arg2, s32 arg3) {
    s32 r;
    s32 r2;
    s32 a;
    s32 res;
    u16 k;
    u8 e;
    u8 c;
    s32 buf[2];

    if (arg0[0] & 4) {
        k = arg0[0] & 3;
        while ((r = func_800147C0(arg2)) == 1) {
            res = 0;
            if (arg3 == 0x1C) {
                func_8003E9E4(arg0, arg1, (u8)k, 0);
            } else {
                a = func_8004B7AC(k);
                func_8004CE6C(arg0, arg1, 0x88888, a, buf);
                if ((u32)(buf[1] + 0x15DDBB9) < 0x2BBB773 && a >= 0) {
                    res = func_8003E82C(arg0, arg1, a, k, r);
                }
                ((u8 *)arg0)[0xC9] = res;
            }
            func_800149AC(1);
        }
    } else {
        while ((r2 = func_800147C0(arg2)) == 1) {
            arg0[0x40] = D_800E9750[arg1];
            if (func_8001A4BC(arg1) == 0) {
                ((u8 *)arg0)[0xC9] = 2;
            } else {
                ((u8 *)arg0)[0xC9] = r2;
            }
            if (arg3 == 0x1C && func_80040A2C(arg0, arg1) == 0) {
                ((u8 *)arg0)[2] = 0x1B;
                func_8002E9C0(D_80034824, arg0, arg1);
                e = D_800F0EE5;
                c = D_800F7C71;
                func_800149AC(1);
                while (((u8 *)arg0)[2] == 0x1B && e == D_800F0EE5 && c == D_800F7C71) {
                    func_800149AC(1);
                }
            }
            func_800149AC(1);
        }
    }
}
