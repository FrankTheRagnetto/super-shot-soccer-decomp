/* special_barrier_wall_task - Background job for the specials that put something on the pitch or guard the goal: runs the barrier (kind 23), the two walls (kinds 24 and 25) or the goalkeeper's wall (kind 31), then ends the special. */
typedef unsigned char u8; typedef int s32;
void func_80045ADC(u8);
void func_80049FCC(u8);
void func_80049DCC(u8);
void func_8004A22C(u8 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void func_80014AE0(void);

void func_80049A68(u8 arg0, u8 arg1) {
    switch ((u8)(arg1 / 3)) {
    case 0x17:
        func_80049FCC(arg0);
        func_80045ADC(arg0);
        break;
    case 0x1F:
        func_80049DCC(arg0);
        func_80045ADC(arg0);
        break;
    case 0x18:
        func_8004A22C(arg0, arg1, 0x1DDDDD, 0, 0x2000, 0x2000);
        func_80045ADC(arg0);
        break;
    case 0x19:
        func_8004A22C(arg0, arg1, 0x7FFFFD, 0x111110, 0, 0xA000);
        func_80045ADC(arg0);
        break;
    }
    func_80014AE0();
}
