/* special_shots_cancel - Cancels the special shots running for both teams (all of them, or all but two kinds that must finish), and stops their effects. */
typedef unsigned char u8; typedef int s32;
extern u8 D_800FC374[6];
void func_800147A8(s32);
void func_8005147C(s32);
void func_800469C8(void);
void func_8008E784(s32, s32);

void func_80044F18(s32 all)
{
    s32 i, j;

    if (all == 0) {
        if (D_800FC374[0] != 0x20 && D_800FC374[0] != 0x1A) {
            D_800FC374[0] = 0x6A;
            D_800FC374[2] = 0x6A;
            func_800147A8(0xA);
            func_800147A8(0xE);
            func_8005147C(1);
        }
        if (D_800FC374[3] != 0x20 && D_800FC374[3] != 0x1A) {
            D_800FC374[3] = 0x6A;
            D_800FC374[5] = 0x6A;
            func_800147A8(0xB);
            func_800147A8(0xF);
            func_8005147C(2);
        }
    } else {
        D_800FC374[0] = 0x6A;
        D_800FC374[2] = 0x6A;
        D_800FC374[3] = 0x6A;
        D_800FC374[5] = 0x6A;
        func_800147A8(0xA);
        func_800147A8(0xB);
        func_800147A8(0xE);
        func_800147A8(0xF);
        func_8005147C(1);
        func_8005147C(2);
    }
    func_800469C8();
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 12; j++) {
            func_8008E784(i, j);
        }
    }
}
