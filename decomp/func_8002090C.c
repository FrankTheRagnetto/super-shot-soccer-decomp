/* match_flow_task - Runs a whole match from start to finish: kick-off scene, two halves, extra time and penalty shoot-out if needed, then the winner or draw scene and the result screen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u16 D_800E9614;
extern u16 D_800E9616;
extern u8 D_800E9620;
extern u16 D_800E962C;
extern u8 D_800E974C;
extern u8 D_800E974D;
extern u16 D_800F0E90;
extern u16 D_800F0E92;
extern u8 D_800F0E96;
extern u8 D_800F0E9C;
extern u8 D_800F0EE4;
extern u8 D_800F0FA7;
extern u8 D_800F7852;
extern s8 D_800F7C18;
extern u8 D_800F7C70;
extern u8 D_800F7C7C;
extern u16 D_800FB534;
extern u8 D_800FB53C;
extern u8 D_800FB53D;
extern u8 D_800FB53E;
extern u8 D_800FB53F;
extern u16 D_800FB542;
extern s32 D_800FB548[2];
extern s8 D_800FB574;
extern s8 D_800FB584;
extern u16 D_800FB590;
extern s16 D_800FB592;
extern s16 D_800FB594;
extern u8 D_80102C98[2][5];

void func_80014550();
void func_800149AC();
void func_80014AE0();
void func_80021070(s8);
s32 func_80021110();
void func_80021388(void);
void func_80021424();
void func_80023774(void);
void func_80023864(s8);
void func_800239BC(void);
void func_80023F3C();
void func_80024338(void);
s32 func_800244AC(void);
void func_80024B1C();
void func_8002BDD4();
void func_8002E844(void);
void func_80088848(s32);
void func_800895E0(void);
void func_8008BC9C(void);
s32 func_8008CFA8(u8, s8);
void func_8008D18C(void);
void func_8008DFF0(s32);
void func_8008EDBC(void);
void func_8008EEC0(void);
s32 func_80092988(u16, u16, u8, u8);
void func_80092BE8(void);
void func_80096930();

static __inline__ void side(s32 v) { D_800E9620 = v; D_800F7C70 = v; }
void func_8002090C(void)
{
    s32 i;
    s32 j;
    s32 k;

    k = 0;
    func_800239BC();
    D_800F0FA7 = 0;
    D_800F0E96 = 0;
    D_800FB548[0] = D_800FB548[1] = 0;
    D_800FB594 = 0;
    D_800FB592 = 0;
    func_80023864(0);
    D_800F7852 = 2;
    D_800E974C = 1;
    D_800E974D = 12;
    D_800F7C70 = D_800E9620 = 0;
    D_800FB584 = 1;
    if (D_800F7C18 != 1) {
        func_8008CFA8(2, 1);
        D_800FB584 = func_80092988(0x12, 0x1E, 0, 1);
        if (D_800FB584 == 1) {
            func_80096930(2);
        } else {
            func_800149AC(2);
        }
        func_8008D18C();
    }
    D_800F7852 = 0;
    func_80024B1C(0);
    func_80014550(func_80021424, 3);
    func_80014550(func_8002BDD4, 4);
    func_80021110(0);
    func_80023774();
    func_80088848(8);
    func_80021070(0);
    D_800F0FA7 = 1;
    D_800FB584 = 1;
    func_80021388();
    side(1);
    D_800F0E96++;
    func_80023864(1);
    D_800F7852 = 0;
    func_8008DFF0(1);
    func_80014550(func_80021424, 3);
    func_80014550(func_8002BDD4, 4);
    func_80021110(0);
    func_8008DFF0(1);
    func_80023774();
    if (D_800F0E90 == D_800F0E92 && D_800E962C + D_800F7C7C != 0) {
        func_80088848(9);
        func_80021070(0);
        if (D_800E962C != 0) {
            D_800F0FA7 = 0;
            func_80021388();
            side(k);
            D_800F0E96++;
            func_80023864(1);
            D_800F7852 = 0;
            func_80014550(func_80021424, 3);
            func_80014550(func_8002BDD4, 4);
            if (func_80021110(1) != 1) {
                func_80023774();
                func_80088848(8);
                func_80021070(0);
                D_800F0FA7 = 1;
                side(1);
                D_800F0E96++;
                func_800149AC(15);
                func_80023864(1);
                D_800F7852 = 0;
                func_80014550(func_80021424, 3);
                func_80014550(func_8002BDD4, 4);
                if (func_80021110(1) != 1) {
                    func_8008DFF0(1);
                    func_80023774();
                }
            }
            if (D_800F0E90 != D_800F0E92 || D_800F7C7C == 0) {
                goto end;
            }
            func_80088848(9);
            func_80021070(0);
        }
        if (D_800F7C7C != 0) {
            D_800F0EE4 = 0x1F;
            D_800F0E9C = 0x1F;
            func_8002E844();
            D_800F7852 = 0;
            func_80014550(func_8002BDD4, 4);
            func_80024338();
            func_800149AC(30);
            func_8008EDBC();
            func_8008CFA8(3, 1);
            D_800FB534 = D_800FB590 = D_800FB542 = 0;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 5; j++) {
                    D_80102C98[i][j] = 0;
                }
            }
            while (1) {
                func_80023864(0);
                D_800F0E96 = 4;
                D_800F0FA7 = 1;
                func_80014550(func_80023F3C, 3);
                while (D_800FB574 != 1) {
                    func_800149AC(1);
                }
                func_80023774();
                if (func_800244AC() == 1) {
                    break;
                }
                func_80023864(0);
                D_800F0E96 = 5;
                D_800F0FA7 = 0;
                func_80014550(func_80023F3C, 3);
                while (D_800FB574 != 1) {
                    func_800149AC(1);
                }
                func_80023774();
                if (func_800244AC() == 1) {
                    break;
                }
                if (D_800FB542 < 4) {
                    D_800FB542++;
                    D_800FB590++;
                } else {
                    D_800FB590 = 0;
                    for (i = 0; i < 2; i++) {
                        for (j = 0; j < 5; j++) {
                            D_80102C98[i][j] = 0;
                        }
                    }
                }
                D_800FB53C++;
                if (D_800FB53C >= D_800FB53E) {
                    D_800FB53C = 0;
                }
                D_800FB53D++;
                if (D_800FB53D >= D_800FB53F) {
                    D_800FB53D = 0;
                }
                D_800FB534++;
            }
            func_80088848(9);
            func_80021070(1);
            func_8008CFA8(2, 0);
            if (D_800E9614 > D_800E9616) {
                goto win;
            }
            goto lose;
        }
    }
end:
    func_80088848(9);
    func_80021070(1);
    if (D_800F0E90 + D_800E9614 == D_800F0E92 + D_800E9616) {
        func_80092988(0x15, 0x1E, D_800F0FA7, 1);
    } else {
        func_8008CFA8(2, 0);
        if (D_800F0E90 + D_800E9614 > D_800F0E92 + D_800E9616) {
        win:
            side(0);
            func_80092988(0x14, 0x1E, D_800F0FA7, 1);
        } else {
        lose:
            side(1);
            func_80092988(0x14, 0x1E, D_800F0FA7 ^ 1, 1);
        }
    }
    func_80092988(0x16, 0x1E, 0, 1);
    D_800F0FA7 = 0;
    func_8008EEC0();
    func_80092988(0x1B, 0x1E, 0, 1);
    func_800895E0();
    func_8008BC9C();
    func_80092BE8();
    func_8008D18C();
    func_80014AE0();
}
