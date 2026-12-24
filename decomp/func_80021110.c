/* match_period_wait_end - Waits for a half to finish, letting a promising attack go on a little after time is up; with the sudden-death extra time rule it stops as soon as a team is ahead. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u8 pad00[0x18];
    s32 x;
    u8 pad1C[0x100 - 0x1C];
} Obj;
extern Obj D_800F7D28[];
extern u16 D_800E962C;
extern u16 D_800F0E90;
extern u16 D_800F0E92;
extern u8 D_800F0EE5;
extern u16 D_800FB58C;
extern s16 D_800FB592;
extern s16 D_800FB594;
extern u8 D_800FC374[];
int func_80086B04();
void func_800149AC();
void func_800147A8();
int func_8008EEC0();
int func_8008D18C();
int func_80096930();
int func_80026070();

s32 func_80021110(s8 arg0) {
    u16 timer;

    while (func_80086B04() == 1) {
        if (arg0 == 1 && D_800E962C == 2 && D_800FB592 + D_800F0E90 != D_800FB594 + D_800F0E92) {
            while (D_800FB58C != 0) {
                func_800149AC(1);
            }
            func_800147A8(3);
            func_8008EEC0();
            func_8008D18C();
            func_80096930(1);
            return 1;
        }
        func_800149AC(1);
    }
    timer = 0x1C2;
    do {
        if (arg0 == 1 && D_800E962C == 2 && D_800FB592 + D_800F0E90 != D_800FB594 + D_800F0E92) {
            while (D_800FB58C != 0) {
                func_800149AC(1);
            }
            func_800147A8(3);
            func_8008D18C();
            func_8008EEC0();
            func_80096930(1);
            return 1;
        }
        if (D_800FC374[0] < 20 || D_800FC374[3] < 20) {
            if (timer < 0x5A) {
                timer = 0x5A;
            }
        } else if ((D_800FB58C & 0x1F) == 2) {
            if (func_80026070(D_800F0EE5) == 0) {
                if (D_800F7D28[23].x > -0x12147A9) {
                    break;
                }
                timer--;
            } else {
                if (D_800F7D28[23].x <= 0x12147A8) {
                    break;
                }
                timer--;
            }
        } else if (timer < 0x1E) {
            timer = 0x1E;
        }
        func_800149AC(1);
    } while (timer != 0);
    func_8008D18C();
    func_8008EEC0();
    return 0;
}
