/* dribble_stop_trap_ball - When the player in control lets go of the direction while running with the ball, he catches up with it, stops it under his foot and comes to a halt. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x18 - 0x0E];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x100 - 0x38];
} Obj;

void func_8002EAC8(u16, void *);
s16 func_8004B5D0(void *, s32, s32);
s32 func_8004B634(void *, s32, s32);
void func_8004B974(void *, u8);
s16 func_8004C9E4(s16, s16, s16);
void func_8004CC2C(u8);
void func_8004CC7C(u8, s16, s32, s32);
void func_8004CCD8(u8, int, int);
void func_8004DD58(void *);
u8 func_8004E1D0(void *);
int func_8001C3F0();
int func_800149AC();
int func_8002E0E8();
int func_80075D48();
int rsin();
int rcos_v3();

extern Obj D_800F7D28[24];
extern Obj D_800F9428;
extern u8 D_800F0EE5;
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];

void func_80030EE4(Obj *arg0, u8 arg1) {
    s32 a[4];
    s32 b[2];
    s16 h;
    s16 t;
    s32 r;
    s32 i;
    s32 q;
    s32 n;

    if (arg0->speed < D_800F7D28[23].speed || arg0->speed > 0x19000) {
        while (1) {
            func_8002EAC8(4, a);
            h = func_8004C9E4(arg0->spin, D_800F9560[arg1], 0x71);
            arg0->heading = h;
            arg0->spin = h;
            if ((a[0] >> 12) * (a[0] >> 12) + (a[1] >> 12) * (a[1] >> 12) < 0x4840) break;
            if (D_800E9780[arg1] < 0x1210) break;
            if (D_800F0EE5 != arg1) return;
            arg0->accel = 0x1000;
            func_800149AC(1);
        }
        func_8001C3F0(arg0, arg1, 0x70, 0x100, 0xE3, func_8004E1D0(arg0) < 0xC);
        arg0->accel = -(arg0->speed / 6);
        func_8002E0E8(b, arg0, 6);
        b[0] -= func_80075D48(rsin(arg0->heading), 0x28F5C);
        b[1] -= func_80075D48(rcos_v3(arg0->heading), 0x28F5C);
        t = func_8004B5D0(&D_800F9428, b[0], b[1]);
        func_8004CC7C(arg1, t, func_8004B634(&D_800F9428, b[0], b[1]) / 6, 0);
        func_800149AC(6);
        func_8004CC2C(arg1);
        func_8004DD58(arg0);
        func_8004B974(arg0, arg1);
        func_8004CC2C(arg1);
        func_800149AC(1);
    } else {
        func_8004CCD8(arg1, D_800F7D28[23].speed, -D_800F7D28[23].speed / 8);
        func_800149AC(1);
        func_8002EAC8(7, a);
        r = func_8004B634(arg0, a[0], a[1]);
        if (r > 0x28F5C) {
            r -= 0x28F5C;
            n = arg0->speed * 8 - r;
            arg0->accel = -(n / 28);
        } else {
            n = arg0->speed;
            arg0->accel = -(n / 7);
        }
        i = 0;
        if (D_800E9780[arg1] >= 0x640) {
            do {
                func_800149AC(1);
                i++;
                if (i >= 7) break;
            } while (D_800E9780[arg1] >= 0x640);
        }
        func_8004B974(arg0, arg1);
        D_800F7D28[23].accel = 0;
        D_800F7D28[23].speed = 0;
    }
}
