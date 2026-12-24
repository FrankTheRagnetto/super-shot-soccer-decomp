/* slide_tackle_fall_roll - Rolls the dice for how the tackled player goes down after a sliding tackle, depending on the kind of slide, the angle it came from and whether he was running. */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;

typedef struct Obj {
    u8 pad00[0xA];
    s16 unk0A;
    u8 pad0C[0x6E - 0xC];
    u16 unk6E;
    u8 pad70[0x100 - 0x70];
} Obj;

extern Obj D_800F7D28[24];

int func_8004CB38();
u32 func_80074FF8();

int func_800355CC(Obj *self, s32 arg1, u8 idx, u16 kind)
{
    Obj *base = D_800F7D28;
    Obj *o = (Obj *)((idx << 8) + (u32)base);
    s16 a;
    u32 d;
    u8 ret;

    a = (s16)func_8004CB38(self->unk0A, o->unk0A);
    d = func_80074FF8();
    if (kind == 0xDE) {
        if (a > 0x600) {
            if (o->unk6E >= 0x24 && o->unk6E < 0x70) {
                ret = d >= 0x19;
            } else {
                ret = d >= 0x26;
            }
        } else if (a > 0x200) {
            if (o->unk6E >= 0x24 && o->unk6E < 0x70) {
                ret = d >= 0x19;
            } else if (d < 0x33) {
                ret = 0;
            } else {
                ret = 2;
                if (d < 0xCC) ret = 1;
            }
        } else if (o->unk6E >= 0x24 && o->unk6E < 0x70) {
            if (d < 0x19) {
                ret = 0;
            } else {
                ret = 3;
                if (d < 0xCC) ret = 1;
            }
        } else if (d < 0x19) {
            ret = 0;
        } else {
            ret = 2;
            if (d < 7) ret = 1;
        }
    } else if (a > 0x600) {
        if (o->unk6E >= 0x24 && o->unk6E < 0x70) {
            if (d < 0xC) {
                ret = 0;
            } else {
                ret = 3;
                if (d < 0xCC) ret = 1;
            }
        } else {
            ret = 1;
        }
    } else if (a > 0x200) {
        if (o->unk6E >= 0x24 && o->unk6E < 0x70) {
            ret = 3;
            if (d < 0xCC) ret = 1;
        } else {
            ret = 2;
            if (d < 0xB3) ret = 1;
        }
    } else if (o->unk6E >= 0x24 && o->unk6E < 0x70) {
        ret = 3;
        if (d < 0xCC) ret = 1;
    } else {
        ret = 2;
    }
    return ret;
}
