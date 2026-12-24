/* player_place_around_ball - Puts a player at a set angle and distance from the ball (for corners and other set pieces), side-stepping him round to face that way. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u8 pad0[6];
    s16 angle6;
    u8 pad8[0x10];
    s32 x;
    s32 z;
    u8 pad20[0x6C];
    s32 x8C;
    s32 z90;
    u8 pad94[0x6C];
} Obj;

extern Obj D_800F7D28[];

s32 rsin(s32);
s32 rcos_v3(s32);
s32 func_80075D48(s32, s32);
s32 func_8004B598(Obj *);
u32 func_8004CB38(s32, s32);
void func_8004B974(Obj *, u8);
void func_8004CB70(s32, s32);
void func_8001C3B0(Obj *, u8, s32, s32, s32, s32);

void func_8003C7BC(Obj *arg0, u8 arg1, s16 arg2, s32 arg3) {
    s32 temp;

    arg0->x8C = D_800F7D28[23].x + func_80075D48(rsin(arg2), arg3);
    arg0->z90 = D_800F7D28[23].z + func_80075D48(rcos_v3(arg2), arg3);
    temp = func_8004B598(arg0);
    if (func_8004CB38(arg0->angle6, arg2) < 0xD) {
        func_8004B974(arg0, arg1);
    } else {
        func_8004CB70(arg0->angle6, temp);
        func_8001C3B0(arg0, arg1, 0x1BC, 0x166, 0xE3, 0);
    }
    arg0->angle6 = arg2;
    arg0->x = arg0->x8C;
    arg0->z = arg0->z90;
}
