/* special_pass_release - Kicks the ball of a special pass to the receiver: kinds 3 and 8 send it in an arc to a spot ahead of him toward the goal he attacks, kind 18 fires it fast and flat; the crowd roars. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 pad00[0x30]; s32 speed; u8 pad34[0x100 - 0x34]; } Obj;

extern u8 D_800E9624;
extern u32 D_800EC598[][22];
extern u8 D_800F0EE5;
extern u8 D_800F0F42;
extern u8 D_800F7C71;
extern Obj D_800F7D28[24];

int SquareRoot0_v3(int);
void func_8004EF9C(void *, u8, u8, u8);
void func_8002E9EC(u8, u8, u8);
s16 func_8004B834(Obj *, u8);
int func_80075D48(int, int);
void func_8004B680(Obj *, s32, s32, s32 *);
s32 func_8007BAB8(void *, u8, s32, s32, s32, s32);
s16 func_8007C51C(u8, u8, s32);
void func_8008EE90(void);

s32 func_8004C3B4(void *arg0, u8 arg1, u16 arg2, u16 arg3) {
    s32 pos[2];
    s32 r;
    s32 d;
    u8 cur;
    Obj *o;

    cur = D_800F0F42;
    if (cur == arg1) {
        D_800F7C71 = cur;
        func_8004EF9C(arg0, cur, 0, 0);
        {
            u8 k = 0x17;
            D_800F0EE5 = k;
            D_800F0F42 = k;
            D_800E9624 = 4;
        }
        func_8002E9EC(1, cur, arg2);
        switch (arg3) {
        case 3:
        case 8:
            o = &D_800F7D28[arg2];
            r = func_8004B834(o, arg2);
            d = func_80075D48(SquareRoot0_v3(D_800EC598[arg1][arg2]) << 12, 0x400);
            func_8004B680(o, r, d + 0xCCCCC, pos);
            r = func_8007BAB8(arg0, arg1, pos[0], pos[1], 0xE81B4, arg3);
            break;
        case 18:
            d = func_80075D48(D_800F7D28[arg2].speed, 0x400);
            r = func_8007C51C(cur, arg2, d);
            break;
        }
        func_8008EE90();
        return r;
    }
}
