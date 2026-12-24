/* ai_shot_choose - Decides whether a computer player with the ball shoots now, and if so to which side of the goal (looking at where the goalkeeper stands or if he is down) and how strongly. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8 pad02[0x100 - 0x02];
} Obj;
typedef struct B4 {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} B4;
extern Obj D_800F7D28[24];
extern s16 D_800F9560[24];
extern u32 D_800EC598[][22];
extern u32 D_800E9658;
int func_80079440(); u32 func_80074FF8(); int func_8004B834(); int func_8004CB38(); int func_8004CB70();
u32 func_8004B908(); void func_800432DC(); int func_80026070(); int func_8004B5D0(); int func_80075118();
u32 func_8004407C(); int func_80043198(); int func_8004EC00();

s32 func_80041D74(s32 arg0, u8 arg1, B4 *arg2, B4 *arg3) {
    u32 r;
    u32 now;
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
    if (func_80074FF8() < r) {
        d = func_8004B834(arg0, arg1);
        now = func_80074FF8();
        lt = arg1 < 0xB;
        k = 0;
        if (lt) {
            k = 0xB;
        }
        h = D_800F9560[k] + 0x800;
        base = D_800F7D28;
        p = (Obj *)((k << 8) + (u32)base);
        if (p->flags & 0x2000) {
            if (now < func_8004407C(arg2->unk2, 0xC8)) {
                func_800432DC(arg0, arg1, 2);
                arg3->unk3 = func_80043198(arg0, arg1);
                return 0;
            }
        } else {
            t = func_8004CB38(d, h);
            if (t >= 0xE4) {
                if (now < func_8004407C(arg2->unk2, 0xC8)) {
                    if (func_8004CB70(d, h) > 0) {
                        func_800432DC(arg0, arg1, 4);
                    } else {
                        func_800432DC(arg0, arg1, 0);
                    }
                    arg3->unk3 = func_80043198(arg0, arg1);
                    return 0;
                }
            } else {
                r2 = func_8004B908(arg0, arg1);
                o = 0xB;
                if (lt) {
                    o = 0;
                }
                if (r2 < func_8004B908(p, o)) {
                    func_800432DC(arg0, arg1, 2);
                    arg3->unk3 = func_80043198(arg0, arg1);
                    return 0;
                }
                if (D_800EC598[arg1][k] <= 0xFF800) {
                    if (now < func_8004407C(arg2->unk2, 0xC8)) {
                        if (!(D_800E9658 & 1)) {
                            func_800432DC(arg0, arg1, 0);
                        } else {
                            func_800432DC(arg0, arg1, 4);
                        }
                        arg3->unk3 = func_80043198(arg0, arg1);
                        return 0;
                    }
                }
            }
        }
        if (func_8004EC00(arg1, d, 0x155, 0x48C84) == 0) {
            func_8004407C(arg2->unk2, 0x46);
        }
        if (func_80074FF8() < arg2->unk2) {
            x = (func_80026070(arg1) == 0) ? -0x1C00000 : 0x1C00000;
            y = func_8004B5D0(arg0, x, -0x21E098);
            z = func_8004B5D0(arg0, x, 0x21E098);
            t = func_8004CB38(h, y);
            if (func_8004CB38(h, z) < t) {
                func_800432DC(arg0, arg1, 0);
            } else {
                func_800432DC(arg0, arg1, 4);
            }
            arg3->unk3 = func_80043198(arg0, arg1);
            return 0;
        }
    }
    if (func_80074FF8() < arg2->unk2) {
        func_800432DC(arg0, arg1, (u8)func_80075118(5));
        arg3->unk3 = func_80043198(arg0, arg1);
        return 0;
    }
    return -1;
}
