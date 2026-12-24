/* special_charge_knockdown - Special kind 15: the player bursts forward with the ball, and for about half a second everyone close to him (except goalkeepers) is knocked over. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u8 pad00[0x30];
    s32 speed;   /* 0x30 */
    s32 accel;   /* 0x34 */
    u8 pad38[0xBF - 0x38];
    u8 unkBF;
    u8 padC0[0xD1 - 0xC0];
    u8 kick;     /* 0xD1 */
    u8 padD2[0x100 - 0xD2];
} Obj;

extern Obj D_800F7D28[];
extern u32 D_800E9780[];
extern int func_8002FC84(Obj *, u8, s32);
extern void func_8002E960(u8);
extern void func_8004CC2C(u8);
extern void func_800459B8(u8, u8);
extern s32 SquareRoot0_v3(s32);
extern void func_8001C3F0(Obj *, u8, s32, s32, s32, s32);
extern void func_8004DD58(Obj *);
extern void func_800145E4(void *, s32, u8, u8);
extern void func_800149AC(s32);
extern void func_800492F0(void);

void func_80049478(Obj *obj, u8 idx)
{
    u8 kick;
    s32 v;
    s32 pri;
    s32 t;
    s32 unused[4];

    kick = obj->kick;
    if (func_8002FC84(obj, idx, 0xB64) == -1) {
        obj->kick = 0x6A;
        func_8002E960(idx);
        return;
    }
    func_8004CC2C(idx);
    func_800459B8(idx, kick);
    v = (SquareRoot0_v3(D_800E9780[idx]) << 12) - 0x28F5C;
    if (v < 0) {
        v = 0;
    }
    t = v / 4;
    obj->speed = t;
    obj->accel = -(t / 8);
    D_800F7D28[23].speed = t;
    D_800F7D28[23].accel = obj->accel;
    func_8001C3F0(obj, idx, 0xDA, 0x100, 0x71, 0);
    func_8004DD58(obj);
    pri = 0xF;
    obj->accel = 0;
    obj->speed = 0;
    obj->unkBF = 1;
    if (idx < 0xB) {
        pri = 0xE;
    }
    func_800145E4(func_800492F0, pri, idx, kick);
    func_800149AC(0x24);
    func_8002E960(idx);
}
