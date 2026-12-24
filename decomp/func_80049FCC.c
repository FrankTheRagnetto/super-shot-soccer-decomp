/* special23_barrier_repel - Special move kind 23 (teams 9 and 14): for about 3 seconds a barrier rises at the player's spot; a ball carrier who runs into it is knocked down and the ball bounces back off it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8 unk02;
    u8 action;
    s16 heading;
    s16 spin;
    u8 pad08[0x18 - 0x08];
    s32 x;
    s32 y;
    s32 z;
    s32 vz;
    s32 gravity;
    s32 unk2C;
    s32 speed;
    u8 pad34[0xD0 - 0x34];
    u8 unkD0;
    u8 kick;
    u8 padD2[0x100 - 0xD2];
} Obj;

typedef struct { s32 x, y, z; } Vec;

extern Obj D_800F7D28[24];
extern u8 D_800F7C70;
extern u8 D_800F0F42;
extern u8 D_800F0EE5;
extern u32 D_800E9780[24];
extern s16 D_800F9560[24];
extern Vec D_800FC388;

int func_80035DBC();
int func_80045C30();
int func_8004CB38();
int func_8004CB70();
int func_80075D48();
int func_80079F84();
int func_800149AC();

void func_80049FCC(u8 arg0) {
    Obj *o;
    u8 team;
    s32 n;
    s16 h, b, d, a;
    s32 sp;
    s16 t;

    n = 0;
    team = D_800F7C70;
    o = &D_800F7D28[arg0];
    while (D_800F7C70 == team) {
        D_800FC388.x = o->x;
        D_800FC388.y = o->y;
        if (D_800FC388.z < 0) {
            D_800FC388.z += 0x28F5C;
            if (D_800FC388.z > 0) {
                D_800FC388.z = 0;
            }
        }
        if (D_800E9780[arg0] <= 0x12320 && D_800FC388.z + 0x4CCCCB >= D_800F7D28[23].z) {
            if (D_800F0F42 < 0x17) {
                func_80035DBC(arg0, D_800F0F42, o->spin, 0, 1);
            } else if (D_800F7D28[23].kick != 0x6A) {
                func_80045C30(D_800F7D28[23].unkD0);
            }
            b = D_800F7D28[23].heading + 0x800;
            h = D_800F9560[arg0];
            d = func_8004CB38(h, b);
            if (func_8004CB70(h, b) <= 0) {
                t = h - d;
            } else {
                t = h + d;
            }
            a = t;
            D_800F0EE5 = 0x17;
            D_800F0F42 = 0x17;
            sp = func_80075D48(D_800F7D28[23].speed, 0x1333);
            if (sp < 0x3C000) {
                sp = 0x3C000;
            }
            if (sp > 0xC8000) {
                sp = 0xC8000;
            }
            func_80079F84(a, sp, 0, 0, 0x2000, 1);
            return;
        }
        func_800149AC(1);
        n++;
        if (n >= 0xBA) {
            return;
        }
    }
}
