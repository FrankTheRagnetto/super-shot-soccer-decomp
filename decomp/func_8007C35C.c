/* special19_pass_to_player - During special move kind 19, passes the ball very fast and dead straight to a team-mate, aiming ahead of him if he is running. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    u8  pad08[0x18 - 0x08];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x6C - 0x38];
    s16 unk6C;
    u8  pad6E[0x8C - 0x6E];
    s32 unk8C;
    s32 unk90;
    u8  pad94[0x100 - 0x94];
} Obj;

extern Obj D_800F7D28[24];
extern void D_8007B4F0();

void func_8008DFF0(int);
void func_800561AC(u8);
void func_8007CA80(void);
u32 func_8004B634(Obj *, s32, s32);
int func_80075D64(int, int);
int func_80075D48(int, int);
int rsin(int);
int rcos_v3(int);
void func_8004B600(Obj *, s32, s32);
int func_8004B5D0(Obj *, s32, s32);
void func_8002DB80(void);
void func_80014550(void *, int);

s16 func_8007C35C(u8 arg0, u8 arg1) {
    s32 x;
    s32 y;
    s16 heading;
    u32 d;
    s32 n;
    s32 sp;

    func_8008DFF0(9);
    func_800561AC(arg0);
    func_8007CA80();
    if (D_800F7D28[23].z <= 0) {
        D_800F7D28[23].z = 0x1000;
    }
    D_800F7D28[23].vz = 0;
    D_800F7D28[23].gravity = 0;
    x = D_800F7D28[arg1].x;
    y = D_800F7D28[arg1].y;
    if (D_800F7D28[arg1].speed > 0xA000) {
        heading = D_800F7D28[arg1].heading;
        sp = func_80075D48(D_800F7D28[arg1].speed, func_80075D64(func_8004B634(&D_800F7D28[23], x, y), 0x64000));
        x -= func_80075D48(rsin(heading), sp);
        y -= func_80075D48(rcos_v3(heading), sp);
    }
    D_800F7D28[23].unk8C = x;
    D_800F7D28[23].unk90 = y;
    func_8004B600(&D_800F7D28[23], x, y);
    sp = 0x78000;
    d = func_8004B634(&D_800F7D28[23], x, y);
    n = func_80075D64(d, 0x78000) >> 12;
    if (n < 0xC) {
        n = 0xC;
        sp = d / 0xC;
    }
    D_800F7D28[23].unk6C = n;
    D_800F7D28[23].speed = sp;
    heading = func_8004B5D0(&D_800F7D28[23], x, y) & 0xFFF;
    D_800F7D28[23].heading = heading;
    func_8002DB80();
    func_80014550(D_8007B4F0, 0x27);
    return heading;
}
