/* restart_foul_or_offside - Runs the restart after a foul or offside: shows any card, then sets up a penalty if the foul was inside the area or a free kick otherwise, and waits for the kick. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_800FBE5C;
extern s16 D_800FB536;
extern u8 D_800E9620;
extern u8 D_800F7C70;
extern u16 D_800FB58C;
extern u8 D_800ECDF8;
extern u8 D_800F7CD6;
extern u8 D_800F0F42;
extern u8 D_800F77AC;
extern u8 D_800F0EE5;
extern s16 D_800DF5E8[];
extern u8 D_800ECDC8;
extern s32 D_800F9548[];
extern s32 D_800FB578[];
extern u16 D_800FB586;
extern u16 D_800FB588;
extern u8 D_800FB585;
extern u8 D_800FBE40;

void func_800237AC();
void func_80023EA8();
void func_8008EEB0();
void func_80088870();
void func_80024814();
void func_80044F18();
void func_80023ED4();
int func_80026098();
void func_800248A8();
void func_800149AC();
void func_80024B1C();
int func_80026070();
void func_80026B18();
void func_800740FC();
void func_80074224();
void func_8004ED80();
void func_80025AEC();
void func_80025A88();
void func_80022B14();
void func_80073B94();
void func_80073BF4();
void func_80073AA8();
void func_80073A7C();
void func_80073F70();
void func_80076CD8();
void func_8008BCCC();
void func_8001D744();
void GsSetLsMatrix_v2();
void func_80074010();
void func_8002380C();
void func_80027284();
void func_800265BC();
int func_80023C44();
void func_80022DF0();
void func_80096930();
void func_80022E40();
void func_80072174();
void func_8007436C();
int func_80046050();
void func_80048678();
void func_80076C5C();
void func_80023C10();

void func_80023104(u8 arg0, u8 arg1, u16 arg2) {
    s32 mode;
    s32 home;
    s32 one;
    s32 first;
    s32 r;

    func_800237AC(0);
    func_80023EA8(0xFE400000);
    func_8008EEB0();
    D_800FBE5C = 2;
    D_800FB578[0] = D_800F9548[0];
    D_800FB578[1] = D_800F9548[1];
    if (arg0 != 0x10) {
        func_80088870(2, arg1);
        func_80024814(1);
        func_80044F18(0);
        func_80023ED4();
        mode = func_80026098(arg2) != 1;
        D_800F7C70 = D_800E9620 = arg1;
        D_800FBE40 = 0x14;
        D_800FBE5C = mode + 4;
        func_800248A8((u8)D_800FB586, (u8)D_800FB588);
    } else {
        func_80088870(3, arg1);
        func_80024814(1);
        func_80044F18(0);
        func_80023ED4();
        mode = 2;
        D_800FBE40 = 0x18;
        D_800FBE5C = 6;
        func_800149AC(2);
    }
    one = 1;
    first = 1;
    D_800E9620 = arg1;
    D_800F7C70 = arg1;
    func_80024B1C(1);
    home = arg2 < 11;
loop:
    if (D_800F9548[1] > 0x1222000) {
        D_800F9548[1] = 0x1222000;
    }
    if (D_800F9548[1] < -0x1222000) {
        D_800F9548[1] = -0x1222000;
    }
    if (D_800F9548[0] > 0x1BD70A4) {
        D_800F9548[0] = 0x1BD70A4;
    }
    if (D_800F9548[0] < -0x1BD70A4) {
        D_800F9548[0] = -0x1BD70A4;
    }
    if (mode != 0 && D_800F9548[1] > -0x4B17E3 && D_800F9548[1] < 0x4B17E3) {
        if (func_80026070(arg2) == 0) {
            if (D_800F9548[0] > 0x18CCCC6) {
                D_800F9548[0] = 0x18CCCC6;
                if (D_800F9548[1] < 0) {
                    D_800F9548[1] = -0x4CCCCB;
                } else {
                    D_800F9548[1] = 0x4CCCCB;
                }
            }
        } else {
            if (D_800F9548[0] < -0x18CCCC6) {
                D_800F9548[0] = -0x18CCCC6;
                if (D_800F9548[1] < 0) {
                    D_800F9548[1] = -0x4CCCCB;
                } else {
                    D_800F9548[1] = 0x4CCCCB;
                }
            }
        }
    }
    func_80023ED4();
    func_80026B18();
    func_800740FC(1);
    func_80074224(1);
    func_8004ED80();
    D_800F0F42 = 0x17;
    if (mode == 0) {
        D_800FB536 = 7;
        func_80025AEC(arg2);
        if (home) {
            D_800F0EE5 = D_800F77AC = D_800DF5E8[0];
        } else {
            D_800F0EE5 = D_800F77AC = D_800DF5E8[1] + 11;
        }
        func_80022B14();
        if (home) {
            func_80073B94(D_800F77AC, 11);
            func_800149AC(1);
            func_80073BF4(11, 5);
        } else {
            func_80073BF4(D_800F77AC, 11);
            func_800149AC(1);
            func_80073B94(0, 5);
        }
        func_80073F70(D_800F77AC);
        func_80076CD8(0x2B);
        func_8008BCCC();
        if (first == one) {
            func_80088870(7, arg1);
        }
        func_800149AC(2);
        func_8001D744();
        func_800149AC(2);
        GsSetLsMatrix_v2(4);
        func_80074010();
        func_8002380C(1);
        D_800FBE5C = 7;
    } else {
        if (mode == 1) {
            D_800FB536 = 5;
        } else {
            D_800FB536 = 6;
        }
        func_80025A88(arg2);
        if (home) {
            D_800F0EE5 = D_800F77AC = D_800DF5E8[0];
        } else {
            D_800F0EE5 = D_800F77AC = D_800DF5E8[1] + 11;
        }
        func_80022B14();
        if (home) {
            func_80073B94(D_800F77AC, 12);
            func_80073AA8();
        } else {
            func_80073BF4(D_800F77AC, 12);
            func_80073A7C();
        }
        func_80073F70(D_800F77AC);
        func_80076CD8(0x2C);
        func_8008BCCC();
        if (first == one) {
            func_80088870(4, arg1);
        }
        func_800149AC(2);
        func_8001D744();
        func_800149AC(2);
        GsSetLsMatrix_v2(4);
        func_80074010();
        func_8002380C(1);
        r = 7;
        D_800FBE5C = r;
    }
    first = 0;
    D_800FB585 = one;
    while (1) {
        func_80027284();
        if (home) {
            func_800265BC(12);
        } else {
            func_800265BC(1);
        }
        if ((r = func_80023C44()) != 0) {
            D_800FB58C = r;
            break;
        }
        if (home) {
            if (D_800F77AC != D_800DF5E8[0]) {
                func_80022DF0();
                func_80096930(8);
                func_80024B1C(1);
                func_80022E40();
                D_800ECDC8 = 0;
                goto loop;
            }
        } else {
            if (D_800F77AC != D_800DF5E8[1] + 11) {
                func_80022DF0();
                func_80096930(8);
                func_80024B1C(1);
                func_80022E40();
                D_800ECDC8 = 0;
                goto loop;
            }
        }
        func_800149AC(1);
    }
    func_80072174();
    func_8007436C();
    if (func_80046050() == 0) {
        func_80048678();
    } else {
        func_80076C5C();
    }
    D_800F7CD6 = 1;
    D_800ECDF8 = 1;
    func_80023C10();
    D_800FBE5C = 12;
}
