/* special_pass_windup_and_pass - The job of a player doing the special passes (kinds 3, 8 and 18): he picks the most advanced team-mate as receiver, charges for half a second (a full second for kind 3), then kicks the special ball to him. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  unk02;
    u8  action;
    s16 heading;
    s16 spin;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    u8  pad0E[0x18 - 0x0E];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x7E - 0x38];
    s16 unk7E;
    u8  pad80[0xD1 - 0x80];
    u8  kick;
    u8  padD2[0x100 - 0xD2];
} Obj;

typedef struct {
    s32 a;
    s16 b;
    u8 c;
    u8 pad7;
    u16 d;
    u16 e;
} S2AAC;

extern Obj D_800F7D28[24];
extern S2AAC D_800D2AAC;
extern s16 D_800F9560[24];

int func_8002FC84();
int func_8002E960();
void func_800459B8();
void func_8008EE80();
int func_8004CB70();
int func_8001C7E4();
void func_8001C3F0();
void func_8004CD60();
void func_800149AC();
int func_8004CB38();
void func_8003426C();
u8 func_8001C7B4();
void func_8004C3B4();
int func_8004E4D0();
int func_8002E9C0();
int func_80046FC0();
int func_8004B708();
void func_8002E9EC();
void func_8004DD58();
void func_8001C598();

typedef struct { u8 a; u8 b; u8 c; u8 d; u8 e; u8 f; } Rec6;
extern Rec6 D_80102850[2];

void func_8004703C(Obj *arg0, u8 arg1) {
    u8 kick;
    s16 head;
    s32 v;
    u16 n;
    u16 when;
    u16 i;
    u32 neg;
    u16 s6;
    s16 s4;
    s32 fp;
    u16 ang;
    s16 m;
    s32 team;
    s16 t;

    kick = arg0->kick;
    if (func_8002FC84(arg0, arg1, 0xB64) == -1) {
        arg0->kick = 0x6A;
        func_8002E960(arg1);
        return;
    }
    func_800459B8(arg1, kick);
    func_8008EE80();
    n = 30;
    kick = kick / 3;
    if (kick == 3) {
        n = 60;
    }
    v = func_8004E4D0(arg1, 0xDEA99);
    team = arg1 >= 11;
    m = team;
    func_8002E9C0(func_80046FC0, &D_800F7D28[v], (u8)v);
    D_80102850[m].b = 0;
    D_80102850[m].c = arg1;
    D_80102850[m].d = v;
    D_80102850[m].f = 0;
    D_80102850[m].e = 0;
    arg0->spin = head = func_8004B708(arg0, (u8)v);
    D_800F7D28[23].accel = arg0->accel = -(arg0->speed / 12);
    D_800F7D28[23].speed = arg0->speed;
    D_800F7D28[23].heading = arg0->heading;
    neg = func_8004CB70(arg0->unk0A, head) < 0;
    func_8001C3F0(arg0, arg1, 0xC, func_8001C7E4(0xC, n), 0x71, neg);
    switch (kick) {
    case 3:
        when = 1;
        break;
    case 8:
        when = n - 20;
        break;
    case 18:
        when = n - 10;
        break;
    }
    for (i = 0; i < n; i++) {
        func_8004CD60(arg0, arg1, 0x28F5C, arg0->unk0A);
        if (i == when) {
            D_80102850[team].a = 1;
            func_8002E9EC(0, arg1, (u8)v);
        }
        func_800149AC(1);
    }
    m = D_800D2AAC.c;
    s6 = D_800D2AAC.d;
    s4 = D_800D2AAC.b;
    fp = D_800D2AAC.a;
    if (neg) {
        s32 e;
        s6 ^= 1;
        s4 = -s4;
        e = D_800D2AAC.e;
        ang = (head + e) & 0xFFF;
    } else {
        ang = (head - D_800D2AAC.e) & 0xFFF;
    }
    m = (u8)(m - 12);
    if (m == 0) {
        m = 1;
    }
    func_8001C3F0(arg0, arg1, s6, 0x100, 0x71, 0x18);
    arg0->unk7E = (s16)func_8004CB38(ang, arg0->unk0A) / m;
    func_8003426C(arg0, arg1, m, head, (s16)(ang + s4), fp, 1);
    arg0->spin = ang;
    arg0->vz = 0;
    arg0->gravity = 0x1000;
    func_800149AC(m);
    arg0->unk2C = arg0->speed = 0x23000;
    arg0->accel = -arg0->speed / (u8)((func_8001C7B4(s6) >> 1) + 1);
    func_8004C3B4(arg0, arg1, v, kick);
    func_8004DD58(arg0);
    t = D_800F9560[arg1];
    func_8001C598(arg0, arg1, s6 & 1, 0x100, 0xE3, 0);
    arg0->spin = t;
    func_800149AC(2);
    arg0->kick = 0x6A;
    func_8002E960(arg1);
}
