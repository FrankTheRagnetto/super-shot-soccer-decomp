/* ai_first_time_shot_aim - Aims a computer player's first-time shot at goal: usually to the side the goalkeeper leaves open, or straight if the goalkeeper is down or beaten, otherwise in a random direction. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8 pad02[0x100 - 0x02];
} Obj;
extern Obj D_800F7D28[24];
extern s16 D_800F9560[24];
extern u32 D_800EC598[][22];
extern u32 D_800E9658;
int func_80079440(); u32 func_80074FF8(); int func_8004B834(); int func_8004CB38(); int func_8004CB70();
u32 func_8004B908(); void func_800432DC(); int func_80026070(); int func_8004B5D0(); int func_80075118();

void func_80042120(s32 arg0, u8 arg1, s32 arg2) {
    u32 r;
    s32 k;
    s16 h;
    Obj *p;
    Obj *base;
    s32 d;
    s32 x;
    s32 y;
    s32 z;
    s32 o;
    u32 r2;
    s16 t;
    u8 lt;

    r = func_80079440(arg1);
    if (func_80074FF8() < r || arg2 == 1) {
        d = func_8004B834(arg0, arg1);
        func_80074FF8();
        lt = arg1 < 0xB;
        k = 0;
        if (lt) {
            k = 0xB;
        }
        h = D_800F9560[k] + 0x800;
        base = D_800F7D28;
        p = (Obj *)((k << 8) + (u32)base);
        if (p->flags & 0x2000) {
            func_800432DC(arg0, arg1, 2);
            return;
        }
        t = func_8004CB38(d, h);
        if (t >= 0xE4) {
            if (func_8004CB70(d, h) > 0) {
                func_800432DC(arg0, arg1, 4);
                return;
            }
            func_800432DC(arg0, arg1, 0);
            return;
        }
        r2 = func_8004B908(arg0, arg1);
        o = 0xB;
        if (lt) {
            o = 0;
        }
        if (r2 < func_8004B908(p, o)) {
            func_800432DC(arg0, arg1, 2);
            return;
        }
        if (D_800EC598[arg1][k] <= 0xFF800) {
            if (!(D_800E9658 & 1)) {
                func_800432DC(arg0, arg1, 0);
                return;
            }
            func_800432DC(arg0, arg1, 4);
            return;
        }
        x = (func_80026070(arg1) == 0) ? -0x1C00000 : 0x1C00000;
        y = func_8004B5D0(arg0, x, -0x21E098);
        z = func_8004B5D0(arg0, x, 0x21E098);
        t = func_8004CB38(h, y);
        if (func_8004CB38(h, z) < t) {
            func_800432DC(arg0, arg1, 0);
            return;
        }
        func_800432DC(arg0, arg1, 4);
        return;
    }
    func_800432DC(arg0, arg1, (u8)func_80075118(5));
}
