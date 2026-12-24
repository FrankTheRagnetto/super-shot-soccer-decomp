/* keeper_run_with_lean - Keeps a goalkeeper walking, jogging or running to his spot, tilting his body into the turn as he sets off, until the wanted move changes, the direction is too different or he must react to the ball. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A; s16 unk0C;
    u8 pad0E[0x6E - 0x0E];
    u16 unk6E;
    u8 pad70[0x7E - 0x70];
    s16 unk7E;
    u8 pad80[0x100 - 0x80];
} Obj;
int func_800149AC(); int func_8004CB38(); int func_8004CB70(); int func_800380E8(); s16 func_8004B598();
int func_800824B8(); int func_800818E0();

void func_80081B70(Obj *o, u8 arg1, u8 arg2, u16 arg3, s16 arg4, s16 arg5) {
    u16 i;
    u16 a;
    u16 b;
    s16 d;

    func_800149AC(1);
    a = 1;
    d = func_8004CB38(o->unk0A, arg4);
    if (o->unk7E > 0) {
        a = (d / o->unk7E) >> 1;
    }
    if (a == 0) {
        a = 1;
    }
    b = a;
    if (func_8004CB70(o->unk0A, arg4) > 0) {
        arg4 = arg5;
    } else {
        arg4 = -arg5;
    }
    d = ((s16)func_8004CB38(o->unk0C, arg4) * d) >> 12;
    d = d / a + 0x16;
    if (func_8004CB70(o->unk0C, arg4) > 0) {
        d = -d;
    }
    for (i = 0; i < arg2; i++) {
        if (a != 0) {
            a--;
            { s32 v2 = d + *(u16 *)&o->unk0C; o->unk0C = v2; }
            if (a == 0) {
                d >>= 2;
            }
        } else if (b != 0) {
            b--;
            { s32 v2 = d + *(u16 *)&o->unk0C; o->unk0C = v2; }
        }
        o->heading = o->unk0A;
        if ((u32)func_800380E8(o, arg1, 0) < 0x4840 || func_800824B8(o, arg1, 1) == 1) {
            return;
        }
    }
    while (1) {
        u32 t;
        t = func_800380E8(o, arg1, 0);
        arg4 = func_8004B598(o);
        if ((u32)func_8004CB38(arg4, o->spin) > 0x400) {
            return;
        }
        if (func_800818E0(o, arg1, t, arg4) != arg3) {
            return;
        }
        do {
            if (o->unk02 != o->action) {
                return;
            }
        } while (0);
        if (a != 0) {
            a--;
            { s32 v2 = d + *(u16 *)&o->unk0C; o->unk0C = v2; }
            if (a == 0) {
                d >>= 2;
            }
        } else if (b != 0) {
            b--;
            { s32 v2 = d + *(u16 *)&o->unk0C; o->unk0C = v2; }
        }
        o->heading = o->unk0A;
        if (func_800824B8(o, arg1, 1) == 1) {
            return;
        }
    }
}
