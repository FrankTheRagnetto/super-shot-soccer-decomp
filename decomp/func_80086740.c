/* keeper_try_parry - The goalkeeper pushes a loose ball away with his hands in a partly random direction and at least a minimum speed; if the shot is too strong to stop he is thrown back instead. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u16 flags; u8 unk02; u8 action; s16 heading; s16 spin; s16 unk08; s16 unk0A;
    u8 pad0C[0x18 - 0x0C];
    s32 x; s32 y; s32 z; s32 vz; s32 gravity; s32 unk2C; s32 speed; s32 accel;
    u8 pad38[0x6E - 0x38];
    u16 unk6E;
    u8 pad70[0x100 - 0x70];
} Obj;

extern Obj D_800F7D28[24];
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u8 D_800E9624;

int func_80046084(u8);
u8 func_80074FF8(void);
void func_8002E9EC(u8, u8, u8);
int func_80075D48(int, int);
void func_8007C91C(s32, s16, s16);
void func_80086544(Obj *, u8);

int func_80086740(Obj *o, u8 side) {
    s16 ang;
    s16 h;
    s16 t;
    s32 v;

    if (D_800F0F42 == 0x17) {
        if (func_80046084(side) == 0 || D_800F0F42 < 0x17) {
            t = (func_80074FF8() * 0x20000 - 0x1000000) >> 16;
            ang = t + o->unk0A;
            t = func_80074FF8();
            if ((o->unk6E & 0xFFFE) == 0x15A) {
                ang += 0x800;
                h = t + 0x4F;
            } else {
                h = t;
            }
            {
                u8 k = 0x17;
                D_800F0EE5 = k;
                D_800F0F42 = k;
                D_800E9624 = 4;
            }
            func_8002E9EC(10, side, 0);
            t = func_80074FF8() + 0x100;
            v = func_80075D48(D_800F7D28[23].speed, t * 10);
            D_800F7D28[23].vz = 0;
            if (v < 0x50000) {
                v = 0x50000;
            }
            func_8007C91C(v, h, ang);
            return 0;
        }
        func_80086544(o, side);
        return -1;
    }
    return 0;
}
