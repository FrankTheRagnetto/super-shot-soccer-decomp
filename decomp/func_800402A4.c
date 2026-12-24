/* ai_offball_control - Runs the computer's key player when he does not have the ball: tackles, blocks or presses the opponent who has it, and when the ball is loose runs to it and plays it first time or uses a special move. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags; u8 action; u8 pad3[0x15]; s32 x, y, z; u8 pad24[0xC]; s32 speed; u8 pad34[0x4C];
    s16 unk80; u8 pad82[0xA]; s32 unk8C, unk90; u8 pad94[0x29]; u8 unkBD; u8 padBE[2]; u8 unkC0, unkC1, unkC2, unkC3, unkC4, unkC5, unkC6, unkC7, unkC8; u8 unkC9; u8 padCA[2]; s32 unkCC;
    u8 unkD0; u8 padD1[7]; s32 unkD8, unkDC; u8 padE0[0x20];
} Obj;
typedef struct { s32 x, y; } V2;
typedef struct { u8 a, b; s16 c; } T;
typedef struct { u8 pad0[0x13]; u8 unk13; s32 unk14, unk18, unk1C; } G;
extern Obj D_800F7D28[];
extern G D_800FC230, D_800FC250;
extern u8 D_800F0E84, D_800F0E8C, D_800FC377, D_800FC374;
extern u8 D_800D1C44[], D_800D1C54[], D_800D1C64[];
extern u8 D_800F0EE5, D_800F0F42, D_800F7C71, D_800F7C5A, D_800F7C5C;
extern s8 D_800FB573;
extern s16 D_800F9560[];
extern u16 D_800E9750[];
u16 func_8004CB38(s16, s16);
void func_800440B8();
s16 func_8004B5D0(void *, s32, s32);
s32 func_8004B634(void *, s32, s32);
u8 func_80026070(short);
u8 func_80040CFC();
u8 func_80041078();
int func_8003F954(void *, u8, u8 *);
int func_80043344();
void func_80043504(void *, u8, void *);
void func_80045608();
int func_80040A2C();
void func_8002E9C0();
void func_800149AC();
void D_80035264();
void D_800344E4();
void D_8003FA58();
void D_80034824();
void func_8003DC1C();
void func_8003CEC8();
void func_8003D5F0();

s32 func_800402A4(Obj *o, u8 id)
{
    V2 pos;
    T t;
    s32 ret;
    G *g;
    void (*fn)();
    s32 ang;
    s32 go;
    s32 c;
    s32 side;
    s32 d;
    s32 sp;
    u16 q;
    u8 n;
    u8 m;
    u8 k;
    u8 lv;
    u8 o1;
    u8 o2;

    ret = 0;
    if (id < 11) {
        g = &D_800FC230;
    } else {
        g = &D_800FC250;
    }
    if (D_800F0F42 < 23) {
        o->flags &= 0xEFFF;
        o->unkC4--;
        if (o->unkC4 == 0xFF && (o->action == 8 || o->action == 0x13)) {
            if (id < 11) {
                n = D_800F0E84;
            } else {
                n = D_800F0E8C;
            }
            o->unkC4 = D_800D1C44[n];
            c = func_80040CFC(o, id, g, &t);
            go = 0;
            if (c != 0) {
                if ((s8)c >= 0) {
                    if (func_8003F954(o, id, &o->unkC0) == 0) {
                        fn = D_8003FA58;
                    } else if (c == 1) {
                        fn = D_80035264;
                    } else {
                        fn = D_800344E4;
                    }
                    go = 1;
                } else {
                    func_80045608(o, id, c & 0x7F);
                }
            } else if (func_80040A2C(o, id) == 0) {
                fn = D_80034824;
                go = 1;
            }
            if (go == 1) {
                o->action = 0x1B;
                func_8002E9C0(fn, o, id);
                o1 = D_800F0EE5;
                o2 = D_800F7C71;
                func_800149AC(1);
                while (o->action == 0x1B && o1 == D_800F0EE5 && o2 == D_800F7C71) {
                    func_800149AC(1);
                }
                ret = 1;
            }
        }
        if (func_80043344(id) == -1 && g->unk13 != 0) {
            g->unk13--;
        }
        if (ret == 0) {
            o->unkC7--;
            if (o->unkC7 == 0xFF) {
                if (id < 11) {
                    n = D_800F0E84;
                } else {
                    n = D_800F0E8C;
                }
                o->unkC7 = D_800D1C64[n];
                func_80043504(o, id, g);
            }
        }
        if (func_80040A2C(o, id) == 0) {
            o->action = 0x1B;
            func_8002E9C0(D_80034824, o, id);
            o1 = D_800F0EE5;
            o2 = D_800F7C71;
            func_800149AC(1);
            while (o->action == 0x1B && o1 == D_800F0EE5 && o2 == D_800F7C71) {
                func_800149AC(1);
            }
            ret = 1;
        }
    } else {
        o->unkC6--;
        if (o->unkC6 == 0xFF) {
            if (id < 11) {
                n = D_800F0E84;
            } else {
                n = D_800F0E8C;
            }
            o->unkC6 = D_800D1C54[n];
            c = func_80041078(o, id, g, &t);
            if (c != 0) {
                switch (c) {
                case 1:
                    fn = func_8003DC1C;
                    break;
                case 2 ... 4:
                    fn = func_8003D5F0;
                    break;
                case 5 ... 6:
                    fn = func_8003CEC8;
                    break;
                case 0x80 ... 0xFF:
                    func_80045608(o, id, c & 0x7F);
                    ret = 1;
                    break;
                }
                if ((s8)c >= 0 && (o->action == 8 || o->action == 0x13)) {
                    o->action = 0x15;
                    func_8002E9C0(fn, o, id);
                    func_800149AC(1);
                    o1 = D_800F0EE5;
                    o2 = D_800F7C71;
                    func_800149AC(1);
                    while (o->action == 0x15 && o1 == D_800F0EE5 && o2 == D_800F7C71 && o->unkC1 != 0) {
                        func_800149AC(1);
                    }
                    ret = 1;
                }
            }
        }
        if ((ret == 0 && D_800F0F42 == 0x17) || D_800FB573 == 1) {
            go = 1;
            side = id < 11;
            g->unk18 = D_800F7D28[23].x;
            g->unk1C = D_800F7D28[23].y;
            if (side) {
                m = D_800F7C5C;
            } else {
                m = D_800F7C5A;
            }
            if (m < 23) {
                pos.x = D_800F7D28[23].unk8C;
                pos.y = D_800F7D28[23].unk90;
                func_8004CB38(D_800F9560[id], D_800E9750[id]);
                if (func_80026070(id) == 0) {
                    if (pos.x < o->x || ang < 0x6AA) {
                        go = 0;
                        pos.x += g->unk14;
                    }
                } else {
                    if (pos.x > o->x || ang < 0x6AA) {
                        go = 0;
                        pos.x -= g->unk14;
                    }
                }
            }
            if (go == 1) {
                func_800440B8(&pos, o, id);
                o->flags |= 0x1000;
                o->unkD8 = pos.x;
                o->unkDC = pos.y;
            } else {
                o->flags &= 0xEFFF;
            }
            o->unk80 = func_8004B5D0(o, pos.x, pos.y);
            d = func_8004B634(o, pos.x, pos.y);
            sp = o->speed;
            if (side) {
                k = D_800FC377;
                lv = 0;
            } else {
                k = D_800FC374;
                lv = 0;
            }
            if (k != 11) {
                if (sp != 0) {
                    q = d / sp;
                    if (o->unkBD == 0) {
                        if (q >= 5) {
                            lv = 1;
                        }
                        if (q >= 9) {
                            lv = 2;
                        }
                    } else {
                        lv = 1;
                    }
                } else {
                    lv = 1;
                }
            }
            o->unkC9 = lv;
        }
    }
    return ret;
}
