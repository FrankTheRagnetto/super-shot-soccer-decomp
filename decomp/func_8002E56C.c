/* players_load_abilities - Copies each player's abilities (speed, acceleration, kick power, height...) from his team's data into the player on the pitch; players who are not playing are parked off the pitch. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s32 x, y, z; } Vec3;
typedef struct { s32 a, b; } Vec2;

typedef struct Obj {
    u16 flags;
    u8 pad02[0x18 - 0x02];
    s32 x;      /* 0x18 */
    s32 y;      /* 0x1C */
    u8 pad20[0x2C - 0x20];
    s32 unk2C;  /* 0x2C */
    u8 pad30[0x38 - 0x30];
    Vec3 p38;   /* 0x38 */
    Vec3 p44;   /* 0x44 */
    s32 u50;    /* 0x50 */
    s32 u54;
    s32 u58;
    s32 u5C;
    s32 u60;
    s32 u64;
    u8 b68, b69, b6A, b6B;
    u8 pad6C[0x100 - 0x6C];
} Obj;

extern Obj D_800F7D28[];
extern int func_800794EC(u8);
extern void func_80078F7C(Vec3 *, u8);
extern void func_80078F10(Vec3 *, u8);
extern void func_800790A4(Vec3 *, u8);
extern void func_80079038(Vec3 *, u8);
extern u8 func_80078D68(u8);
extern u8 func_80078DFC(u8);
extern u8 func_80078DD8(u8);
extern u8 func_80078DB0(u8);
extern void func_80078E20(Vec2 *, u8);
extern void func_800208CC(void);
extern void func_8004B1B4(void);

void func_8002E56C(void)
{
    Vec3 v;
    Vec2 w;
    Obj *o;
    u8 i;

    o = D_800F7D28;
    i = 0;
    do {
        if (func_800794EC(i) == 0) {
            o->flags |= 0x8000;
            func_80078F7C(&v, i);
            o->p38.x = v.x;
            o->p38.y = v.y;
            o->p38.z = v.z;
            func_80078F10(&v, i);
            o->p44.x = v.x;
            o->p44.y = v.y;
            o->p44.z = v.z;
            func_800790A4(&v, i);
            o->u50 = v.y;
            o->u54 = v.z;
            func_80079038(&v, i);
            o->u58 = v.y;
            o->u5C = v.z;
            o->b69 = func_80078D68(i);
            o->b68 = func_80078DFC(i);
            o->b6A = func_80078DD8(i);
            o->b6B = func_80078DB0(i);
            func_80078E20(&w, i);
            o->u60 = w.a;
            o->u64 = w.b;
            o->unk2C = o->p38.z;
        } else {
            o->flags = 0x6000;
            o->x = 0;
            o->y = 0x32000;
        }
        o++;
    } while (++i < 0x16);
    func_800208CC();
    func_8004B1B4();
}
