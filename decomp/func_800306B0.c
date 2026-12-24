/* dribble_follow_through - After a dribbling touch, keeps the player running with the ball at his feet for a few frames, ending early if he loses it, changes direction or changes between running and dashing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800F0F42;
extern s16 D_800F9560[];
extern u32 D_800E9780[];
extern s32 D_800F9458;
int func_8004CB38();
short func_8004CB70();
void func_8002E340();
short func_8004C9E4();
void func_8004CCD8();
void func_80030580();
void func_800149AC();

s32 func_800306B0(u8 *arg0, u8 arg1, u8 arg2, s16 arg3, s16 arg4, u16 arg5, u16 arg6) {
    u16 i;
    u16 half;
    u32 lim;
    s32 a, b, c;
    s16 t;
    s32 v;

    half = arg5 >> 1;
    lim = arg6;
    i = arg5;
    if (arg5 > 12) {
        i = 12;
    }
    v = (s16)func_8004CB38(arg4, arg3);
    if (v < 0x71) {
        i = 0;
    } else {
        func_8002E340(arg0, half);
        a = func_8004CB70(arg4, arg3);
        b = func_8004CB38(*(s16 *)(arg0 + 0xC), 0) / i;
        c = func_8004CB70(*(s16 *)(arg0 + 0xC), 0) / i;
        i = 0;
    }
    if (arg5 != 0) do {
        if (D_800F0F42 != arg1) {
            return -1;
        }
        if (i >= half && arg2 == 2) {
            t = func_8004C9E4(*(s16 *)(arg0 + 6), D_800F9560[arg1], 0x71);
            *(s16 *)(arg0 + 4) = t;
            *(s16 *)(arg0 + 6) = t;
        }
        if (i >= lim) {
            v = D_800E9780[arg1];
            if ((u32)v < 0x19A1 && arg2 != arg0[0xC9]) {
                break;
            }
            if ((u32)v < 0x1210) {
                v = (s16)func_8004CB38(*(s16 *)(arg0 + 0x80), arg3);
                if (v > 0x100) {
                    if (arg1 == D_800F0F42) {
                        func_8004CCD8(arg1, D_800F9458, -D_800F9458 / 15);
                        return 0;
                    }
                    break;
                }
            }
        }
        func_80030580(arg0, arg1, arg3);
        func_800149AC(1);
        i++;
    } while (i < arg5);
    return 0;
}
