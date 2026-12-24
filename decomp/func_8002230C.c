/* goal_celebration_run - After a goal stops play, makes the crowd cheer, shows the goal banner with the scorer and plays a celebration scene, with a different version for own goals. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
extern u8 D_800E9620;
extern u8 D_800ECDF8;
extern u8 D_800F0E96;
extern u8 D_800F7C70;
extern u16 D_800FB586;
extern u16 D_800FB58E;
extern u8 D_800FBE5C;
extern u8 D_800F0F42;
extern VECTOR D_800E9638;
extern u16 D_800F0FAE;
extern u16 D_800F0E90;
extern u16 D_800F0E92;
void func_80023EA8();
void func_800237AC(u8);
int func_80026070();
u16 func_80026B70(s32, s32, s32, s32, s32, s32);
void func_80044F18(s32);
u8 func_80075118(u8);
void func_80076C5C(void);
void func_8008A930(void);
void func_8008A958(void);
void func_8008BC44(void);
void func_8008BC6C(void);
void func_8008EE70(void);
void func_800149AC();
void func_800926E0();

void func_8002230C(u8 id, u8 mode) {
    s32 x;
    s32 z;
    s32 nz;
    s32 k;

    D_800F7C70 = D_800E9620 = id;
    D_800ECDF8 = 0;
    func_80023EA8(-0x1D11110);
    func_800237AC(0);
    func_8008EE70();
    D_800FBE5C = 2;
    func_800149AC(0xA);
    if (D_800F0F42 == D_800FB586) {
        D_800FB58E = 9;
    } else {
        x = D_800E9638.vy;
        z = D_800E9638.vz;
        nz = -z;
        if (func_80026070(D_800FB586) != 1) {
            x = -x;
            nz = z;
        }
        D_800FB58E = func_80026B70(x, nz, 0x111110C, 0x17FFFF9, -0xAAAAA7, 0xAAAAA7);
    }
    if (mode == 0) {
        func_8008A930();
        func_800149AC(0x32);
        func_80044F18(1);
        k = func_80075118(8);
        if (D_800F0FAE > 0x2800 && D_800F0E96 != 0) {
            if (id == 0 && D_800F0E90 <= D_800F0E92) {
                k = 8;
            }
            if (id == 1 && D_800F0E90 >= D_800F0E92) {
                k = 8;
            }
        }
        if (id == 0) {
            if (D_800FB586 >= 0x17) {
                D_800FB586 = 1;
            }
            if (D_800FB586 == 0) {
                k = 3;
            }
            func_800926E0(k, (u8)D_800FB586, 0, 0xA);
        } else {
            if (D_800FB586 >= 0x17) {
                D_800FB586 = 0xC;
            }
            if (D_800FB586 == 0xB) {
                k = 3;
            }
            func_800926E0(k, (u8)D_800FB586, 0xB, 0xA);
        }
        func_8008A958();
    } else {
        func_8008BC44();
        func_800149AC(0x32);
        func_80044F18(1);
        if (id == 0) {
            if (D_800FB586 >= 0x17) {
                D_800FB586 = 0xC;
            }
            func_800926E0(9, (u8)D_800FB586, 0xB, 0xA);
        } else {
            if (D_800FB586 >= 0x17) {
                D_800FB586 = 1;
            }
            func_800926E0(9, (u8)D_800FB586, 0, 0xA);
        }
        func_8008BC6C();
        D_800E9620 = id;
        D_800F7C70 = id;
    }
    func_800149AC(1);
    D_800FBE5C = 3;
    func_800149AC(1);
    func_80076C5C();
}
