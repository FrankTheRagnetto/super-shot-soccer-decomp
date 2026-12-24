/* special19_pass_chain - Special kind 19: a chain of automatic quick passes, each to the nearest team-mate further up the pitch; a human must press the pass button each time to keep it going, and it stops when nobody is ahead or a pass does not arrive. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u8 pad0[2];
    u8 unk2;
    u8 pad3[0xBF - 3];
    u8 unkBF;
    u8 padC0[0x100 - 0xC0];
} Obj;
typedef struct { u8 a, b, c, d, e, f; } Link6;
extern u8 D_800E9664;
extern u8 D_800F0F42;
extern u16 D_800F0FB0[];
extern u16 D_800F7910[];
extern Obj D_800F7D28[];
extern Link6 D_80102850[];
#define D_80102854 ((u8 (*)[6])0x80102854)
#define D_80102855 ((u8 (*)[6])0x80102855)
void func_8002E9C0(s32, s32, u8);
void func_8002E9EC(u8, u8, u8);
void func_8002EDB4(int, u8);
void func_80045ADC(u8);
void func_80048A98(void *, unsigned char);
s32 func_8004E218(u32);
void func_800149AC();
void func_80014AE0();
u8 func_80046A20();

void func_80048B38(Obj *obj, u8 id) {
    s32 pidx;
    s32 side;
    u8 nw;
    s32 flag;
    s32 t;
    s32 i;

    if (id < 11) {
        pidx = -1;
        if (D_800E9664 & 1) {
            pidx = 0;
        }
        side = 0;
    } else {
        pidx = -1;
        if (D_800E9664 & 2) {
            pidx = 1;
        }
        side = 1;
    }
    while ((nw = func_80046A20(id)) != 0x1F) {
        obj->unkBF = 0;
        obj->unk2 = 8;
        func_8002E9C0((s32)func_80048A98, (s32)&D_800F7D28[nw], nw);
        D_80102850[side].a = 0;
        D_80102850[side].b = 0;
        D_80102850[side].c = id;
        D_80102850[side].d = nw;
        D_80102850[side].e = D_80102850[side].f = 0;
        obj->unk2 = 0x16;
        func_8002E9C0((s32)func_8002EDB4, (s32)obj, id);
        func_8002E9EC(0, id, nw);
        while (id == D_800F0F42) {
            if (func_8004E218(id) == -1) {
                goto end;
            }
            func_800149AC(1);
        }
        flag = 0;
        if (D_800F0F42 == 0x17) {
            do {
                if (pidx >= 0) {
                    do { do { do { do { t = D_800F0FB0[pidx]; } while (0); } while (0); } while (0); t &= D_800F7910[pidx]; } while (0);
                    if (t == 0) {
                        goto skip;
                    }
                }
                flag = 1;
            skip:
                if (func_8004E218(id) == -1) {
                    goto end;
                }
                func_800149AC(1);
            } while (D_800F0F42 == 0x17);
        }
        if (nw != D_800F0F42) {
            break;
        }
        i = 0;
        if (!flag) {
            for (; i < 15; i++) {
                if (func_8004E218(id) == -1) {
                    goto end;
                }
                if (pidx >= 0 && (D_800F0FB0[pidx] & D_800F7910[pidx])) {
                    flag = 1;
                    break;
                }
                func_800149AC(1);
            }
            if (!flag) {
                break;
            }
        }
id = nw; do { } while (0); obj = &D_800F7D28[id];
    }
end:
    func_80045ADC(id);
    func_80014AE0();
    nw = 0;
}
