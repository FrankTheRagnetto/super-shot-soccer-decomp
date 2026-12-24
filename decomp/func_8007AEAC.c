/* ball_strike_loose_at_goal - Sends a loose ball at goal from a first-time strike, with speed and height depending on the kind of strike (ten kinds), the distance to goal and the player's volley power. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u8  pad00[4];
    s16 heading;
    s16 spin;
    u8  pad08[0x28 - 0x08];
    s32 gravity;
    s32 unk2C;
    s32 speed;
    u8  pad34[0x100 - 0x34];
} Obj;

extern Obj D_800F7D28[24];
extern s32 D_80079C8C;
extern s32 D_800DC558[];
extern s16 D_800DC598[];
extern s32 D_800DCD60;
extern s32 D_800DC5B8[];
extern s16 D_800DC5F8[];
extern s32 D_800DCD64;
extern s32 D_800DC618[];
extern s16 D_800DC658[];
extern s32 D_800DCD68;
extern s32 D_800DC678[];
extern s16 D_800DC6B8[];
extern s32 D_800DCD6C;
extern s32 D_800DC6D8[];
extern s16 D_800DC718[];
extern s32 D_800DCD70;
extern s32 D_800DC738[];
extern s16 D_800DC778[];
extern s32 D_800DCD74;
extern s32 D_800DC798[];
extern s16 D_800DC7D8[];
extern s32 D_800DCD78;
extern s32 D_800DC7F8[];
extern s16 D_800DC838[];
extern s32 D_800DCD7C;
extern s32 D_800DC858[];
extern s16 D_800DC898[];
extern s32 D_800DCD80;
extern s32 D_800DC8B8[];
extern s16 D_800DC8F8[];
extern s32 D_800DCD84;

void func_80014550(int, int);
void func_8002DB80(void);
s32 func_8004B908(void *, u8);
int func_8004F4F8(void *, u8);
u8 func_80079184(u8);
s32 func_8007A1BC(u8);
void func_8007CA80(void);
void func_8007CACC(void);
void func_8008DFF0(s32);
void func_8008EE60(void);
void func_800921EC(s32, u8);
void func_8007DFBC(s16);
int SquareRoot0_v3();

void func_8007AEAC(u8 id, u32 kind) {
    s32 s;
    s32 q;
    s32 sp;
    s32 x;

    func_8008DFF0(0xB);
    if (func_8004F4F8(&D_800F7D28[id], id) == 0) {
        func_8008EE60();
        func_800921EC(8, id);
    }
    func_8007CA80();
    D_800F7D28[23].heading = func_8007A1BC(id);
    s = SquareRoot0_v3(func_8004B908(&D_800F7D28[23], id)) >> 9;
    if (s >= 8) {
        s = 7;
    }
    q = func_80079184(id);
    if (q >= 16) {
        q = 15;
    }
    q >>= 2;
    switch (kind) {
    case 0:
        sp = D_800DC558[s + 8] * q;
        x = D_800DC598[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD60;
        sp += D_800DC558[s];
        x += D_800DC598[s];
        break;
    case 1:
        sp = D_800DC5B8[s + 8] * q;
        x = D_800DC5F8[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD64;
        sp += D_800DC5B8[s];
        x += D_800DC5F8[s];
        break;
    case 2:
        sp = D_800DC618[s + 8] * q;
        x = D_800DC658[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD68;
        sp += D_800DC618[s];
        x += D_800DC658[s];
        break;
    case 3:
        sp = D_800DC678[s + 8] * q;
        x = D_800DC6B8[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD6C;
        sp += D_800DC678[s];
        x += D_800DC6B8[s];
        break;
    case 4:
        sp = D_800DC6D8[s + 8] * q;
        x = D_800DC718[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD70;
        sp += D_800DC6D8[s];
        x += D_800DC718[s];
        break;
    case 5:
        sp = D_800DC738[s + 8] * q;
        x = D_800DC778[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD74;
        sp += D_800DC738[s];
        x += D_800DC778[s];
        break;
    case 6:
        sp = D_800DC798[s + 8] * q;
        x = D_800DC7D8[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD78;
        sp += D_800DC798[s];
        x += D_800DC7D8[s];
        break;
    case 7:
        sp = D_800DC7F8[s + 8] * q;
        x = D_800DC838[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD7C;
        sp += D_800DC7F8[s];
        x += D_800DC838[s];
        break;
    case 8:
        sp = D_800DC858[s + 8] * q;
        x = D_800DC898[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD80;
        sp += D_800DC858[s];
        x += D_800DC898[s];
        break;
    case 9:
        sp = D_800DC8B8[s + 8] * q;
        x = D_800DC8F8[s + 8] * q;
        D_800F7D28[23].gravity = D_800DCD84;
        sp += D_800DC8B8[s];
        x += D_800DC8F8[s];
        break;
    default:
        func_8007CACC();
        break;
    }
    D_800F7D28[23].speed = sp;
    func_8007DFBC(x);
    func_8002DB80();
    func_80014550((int)&D_80079C8C, 0x27);
}
