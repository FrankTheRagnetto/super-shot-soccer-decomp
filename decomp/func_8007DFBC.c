/* ball_set_launch_angle - Launches the ball up or down at a given angle: splits its speed into forward and upward parts and works out when and where it will land. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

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
    u8  pad34[0x6C - 0x34];
    u16 unk6C;
    u8  pad6E[0x8C - 0x6E];
    s32 unk8C;
    s32 unk90;
    s32 unk94;
    u8  pad98[0x100 - 0x98];
} Obj;
extern Obj D_800F7D28[24];

int rcos_v3();
int rsin();
int SquareRoot0_v3();
int func_80075D48();
int func_80075D9C();

void func_8007DFBC(s16 arg0) {
    s32 t;
    s32 s;
    s32 a;

    s = D_800F7D28[23].speed;
    a = rcos_v3(arg0);
    D_800F7D28[23].speed = func_80075D48(a, s);
    t = 0;
    D_800F7D28[23].vz = func_80075D48(rsin(arg0), s);
    s = 0;
    if (D_800F7D28[23].vz > 0) {
        t = func_80075D9C(D_800F7D28[23].vz, D_800F7D28[23].gravity);
        a = (t * t + t) >> 1;
        s = D_800F7D28[23].vz * t;
        s -= D_800F7D28[23].gravity * a;
        s += D_800F7D28[23].z;
    }
    if (D_800F7D28[23].vz < 0) {
        a = func_80075D9C(D_800F7D28[23].vz < 0 ? -D_800F7D28[23].vz : D_800F7D28[23].vz, D_800F7D28[23].gravity);
        t = (a * a + a) >> 1;
        s = D_800F7D28[23].gravity * t;
        t = SquareRoot0_v3(func_80075D9C(s + D_800F7D28[23].z, D_800F7D28[23].gravity) * 2) - a;
        s = 0;
    }
    if (s > 0) {
        t += SquareRoot0_v3(func_80075D9C(s, D_800F7D28[23].gravity) * 2);
    }
    D_800F7D28[23].unk6C = t;
    s = (u16)D_800F7D28[23].unk6C * D_800F7D28[23].speed;
    D_800F7D28[23].unk8C = func_80075D48(rsin(D_800F7D28[23].heading), s);
    a = func_80075D48(rcos_v3(D_800F7D28[23].heading), s);
    D_800F7D28[23].unk94 = 0;
    D_800F7D28[23].unk8C = D_800F7D28[23].x - D_800F7D28[23].unk8C;
    D_800F7D28[23].unk90 = D_800F7D28[23].y - a;
}
