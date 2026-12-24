/* knockout_bracket_screen - Runs the bracket screen of the Knockout competition: shows who has gone through, left and right switch between the two halves, and the menu offers play the match, save or quit. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_8009FEF8[];
extern u8 D_8009FF00[];
extern u8 D_800F9550;
extern u8 D_800F77AD;
extern u8 D_8009FBEC[];
extern u8 D_8009FC06[];
extern u8 D_8009FC28[];
extern u16 D_800F0FB0;
extern u8 D_800F9AE8;
extern u8 D_800F0FA6;
void func_80016424(); int func_80093F7C(); void func_800149AC(); int func_80016560(); int func_80094164();
void func_800169E4(); int func_800165B8(); int func_8008A2F4(); int func_80015B0C(); int func_8008A430();
void func_800964EC(); int func_8008DFF0(); int func_800942A8(); int func_800941E0(); int func_80017B5C();
void func_8008CFA8(); void func_80016A44(); int func_80074B04(); int func_800941A0();

void func_80016F74(void) {
    u16 a;
    u16 b;
    u16 first;
    s32 i;
    s32 done;

    func_80074B04(0x192);
    D_800F77AD = 2;
    func_80016424();
    func_8008CFA8(1, 1);
loop:
    if (D_800F9550 == 0) {
        func_80093F7C(D_8009FEF8, 1);
    } else {
        func_80093F7C(D_8009FF00, 1);
    }
    func_800149AC(1);
    a = 0;
    first = func_80016560();
    b = first;
    if (b == 1) {
        func_80094164(1, D_8009FBEC);
    }
    func_800149AC(8);
    done = 0;
    func_800169E4();
    func_800165B8(b);
    i = 0;
    while (1) {
        if (func_8008A2F4(0, &a, 3, 1) == 1) {
            func_80015B0C(a);
        }
        if (i >= 0x10 && func_8008A430(0, &b, 2, 1) == 1) {
            func_800964EC(D_800F9AE8);
            if (b == 0) {
                func_80094164(1, D_8009FC06);
            } else {
                func_80094164(1, D_8009FC28);
            }
            func_800149AC(0x10);
            if (b != first && done == 0) {
                func_800149AC(8);
                done = 1;
                func_800165B8(b);
            }
        }
        if (D_800F0FB0 & 0x40) {
            func_8008DFF0(3);
            if (a == 0) {
                goto end;
            }
            if (a == 1) {
                func_800942A8(1);
                func_800941E0(8);
                func_800149AC(0xA);
                func_80017B5C(7);
                func_800149AC(1);
                func_8008CFA8(1, 1);
                goto loop;
            }
            D_800F0FA6 = 2;
            goto end;
        }
        func_80016A44();
        if (i < 0x3C) {
            i++;
        }
        func_800149AC(1);
    }
end:
    func_800941A0();
}
