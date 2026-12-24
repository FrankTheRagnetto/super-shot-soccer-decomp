/* foul_card_check - After a foul, if it was bad enough, books or sends off the player who made it and plays the matching referee scene, then gets all players ready again. */
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef int s32; typedef unsigned int u32;
extern s8 D_800F7D10;
extern u8 D_800FB550;
extern u16 D_800E9658;
s32 func_8001A130(u8);
s32 func_8001A288(u8);
void func_800149AC();
void func_80014758(s32);
void func_80014728(s32);
void func_800926E0();
void func_8002E844(void);
void func_8002E56C(void);

void func_800248A8(u8 arg0, u8 arg1) {
    s32 r;
    u16 k;

    D_800FB550 = 0;
    if (D_800F7D10 >= 2) {
        if (D_800F7D10 == 2) {
            r = func_8001A130(arg0);
            if (r > 0) {
                D_800FB550 = 1;
                if (r == 1) {
                    func_800149AC(2);
                    k = (D_800E9658 & 1) + 0xA;
                    func_80014758(0xA);
                    func_80014758(0xB);
                    func_800926E0(k, arg0, arg1, 0x2D);
                    func_80014728(0xA);
                    func_80014728(0xB);
                    func_800149AC(1);
                } else {
                    func_800149AC(2);
                    func_80014758(0xA);
                    func_80014758(0xB);
                    k = 0xE;
                    func_800926E0(k, arg0, arg1, 0x2D);
                    func_80014728(0xA);
                    func_80014728(0xB);
                    func_800149AC(1);
                }
            } else {
                func_800149AC(2);
            }
        } else {
            if (func_8001A288(arg0) > 0) {
                D_800FB550 = 1;
                func_800149AC(2);
                k = (D_800E9658 & 1) | 0xC;
                func_800926E0(k, arg0, arg1, 0x2D);
                func_800149AC(1);
            } else {
                func_800149AC(2);
            }
        }
        func_8002E844();
        func_8002E56C();
    } else {
        func_800149AC(2);
    }
    D_800F7D10 = 0;
}
