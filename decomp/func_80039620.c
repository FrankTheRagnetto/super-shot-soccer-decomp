/* throwin_take - Behaviour 9: the player taking a throw-in holds the ball on the sideline, aims (with the pad, or by the computer's choice) and throws it short to a team-mate, short into space, long with extra power from the button, or as a special throw. */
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
    u8  pad0C[0x18 - 0x0C];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    s32 accel;
    u8  pad38[0x73 - 0x38];
    u8  unk73;
    u8  pad74[0x80 - 0x74];
    s16 unk80;
    u8  pad82[0xC0 - 0x82];
    u8  shot_power;
    u8  padC1[0x100 - 0xC1];
} Obj;

extern Obj D_800F7D28[24];
extern u32 D_800EC598[][22];
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800FBE5C;
extern u16 D_800F77BC[];
extern u16 D_800F77C4[];
extern u16 D_800F7D0C[];

void func_8001C3F0();
void func_8002EB78();
void func_800149AC();
void func_80077188();
int func_8003BF44();
void func_80077194();
s32 func_80039C10(Obj *, u8, s16, s32);
int func_8003C128(Obj *, u8, u8, u16 *, s16);
void func_8004DB44();
int func_80075118();
s16 func_8003C3FC(Obj *, u8, u16 *, s16);
int func_8003C058(Obj *, s16, s16);
int func_80074FF8();
void func_80076C5C();
int func_80075D48();
int func_8007C5A4();
void func_8004DDB0();
void func_8002EBB4();
void func_8004BCA0();
void func_8004BD78();
void func_8004BF44();
void func_80045078();
s32 func_8004C090(Obj *, u8, s32, s32, s32, s32);
void func_8004DD58();
int func_8002EA64();

void func_80039620(Obj *arg0, u8 arg1) {
    u16 out;
    s16 ang;
    s16 tgt;
    u16 i;
    s32 k;
    s32 r;
    u8 pad;
    s32 h;
    u8 mask;

    arg0->x = D_800F7D28[23].x;
    arg0->y = D_800F7D28[23].y;
    ang = (D_800F7D28[23].y < 0) ? 0x800 : 0;
    arg0->speed = arg0->accel = 0;
    arg0->spin = arg0->unk0A = ang;
    func_8001C3F0(arg0, arg1, 0x12, 0x100, 0xE3, 0);
    func_8002EB78(arg1, 0);
    D_800F0F42 = D_800F0EE5 = arg1;
    arg0->unk80 = 0;
    func_800149AC(1);
    func_80077188(0);
    r = 0;
    if (arg0->flags & 4) {
        arg0->shot_power = 1;
        i = 0;
        while (1) {
            if (func_8003BF44(arg0, 0x38E) == 1 && i >= 0xF1) {
                i = 0xF0;
            }
            func_80077194(arg0->unk80);
            r = func_80039C10(arg0, arg1, ang + arg0->unk80, r);
            k = func_8003C128(arg0, arg1, 0, &out, ang + arg0->unk80);
            if (k != 0) {
                break;
            }
            func_800149AC(1);
            i++;
            if (i >= 300) {
                k = 3;
                break;
            }
        }
    } else {
        func_8004DB44(arg0, arg1);
        func_800149AC(func_80075118(0x1E) + 0xF);
        tgt = func_8003C3FC(arg0, arg1, &out, ang);
        for (i = 0; i < 30; i++) {
            k = func_8003C058(arg0, 0x38E, tgt - ang);
            func_80077194((s16)(ang + arg0->unk80));
            r = func_80039C10(arg0, arg1, ang + arg0->unk80, r);
            func_800149AC(1);
            if (k == 0) {
                break;
            }
        }
        if (out < 0x17) {
            k = 1;
        } else {
            k = 3;
        }
        arg0->shot_power = (func_80074FF8() & 7) + 9;
    }
    D_800FBE5C = 10;
    arg0->heading = arg0->spin = ang + arg0->unk80;
    switch (k) {
    case 1:
        func_80076C5C();
        {
            s32 off = out << 8;
            Obj *p = D_800F7D28;
            do { p = (Obj *)((s32)p - -off); } while (0);
            arg0->spin = func_8007C5A4((u8)out, func_80075D48(p->speed, 0x800));
        }
        if (D_800EC598[arg1][out] <= 0x28F0A3) {
            func_8001C3F0(arg0, arg1, 0x122, 0x100, 0xE3, 0);
            func_8004DDB0(arg0, 6);
        } else {
            func_8001C3F0(arg0, arg1, 0x124, 0x100, 0xE3, 0);
            func_8004DDB0(arg0, 0x12);
        }
        func_8002EBB4(arg1);
        func_8004BCA0(arg0, arg1, (u8)out, 3, 0);
        break;
    case 2:
        func_80076C5C();
        func_8001C3F0(arg0, arg1, 0x122, 0x100, 0xE3, 0);
        func_8004DDB0(arg0, 4);
        arg0->shot_power = 8;
        func_8002EBB4(arg1);
        func_8004BD78(arg0, arg1, arg0->spin, 1);
        break;
    case 3:
        func_80076C5C();
        func_8001C3F0(arg0, arg1, 0x126, 0x100, 0xE3, 0);
        while (arg0->unk73 < 0x12) {
            if (arg0->flags & 4) {
                pad = arg0->flags & 3;
                if (k == 3) {
                    mask = D_800F77C4[pad];
                } else {
                    mask = D_800F7D0C[pad];
                }
                if ((mask & D_800F77BC[pad]) > 0) {
                    arg0->shot_power++;
                }
            }
            func_800149AC(1);
        }
        func_8002EBB4(arg1);
        func_8004BF44(arg0, arg1, arg0->spin & 0xFFF, 3);
        break;
    case 0xBC:
    case 0xBD:
    case 0xBE:
        func_80045078(arg0, arg1, (k + 0x80) & 0xFF);
        arg0->heading = arg0->spin = arg0->unk80;
        func_8001C3F0(arg0, arg1, 0x18, 0x100, 0xE3, 0);
        func_8004DDB0(arg0, 0x2A);
        func_8002EBB4(arg1);
        {
            s32 x = D_800F7D28[out].x;
            s32 y = D_800F7D28[out].y;
            arg0->spin = func_8004C090(arg0, arg1, x, y, 0x6D3A0, 0);
        }
        break;
    }
    func_8004DD58(arg0);
    while (func_8002EA64(arg0) != 1) {
        func_800149AC(3);
    }
}
