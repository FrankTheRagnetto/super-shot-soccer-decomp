/* special_shot_interrupt - Cuts short the special shot of a player's team (he was knocked down, lost the ball, or the shot was stopped): puts back his normal abilities, plays the interrupted ending if that shot has one, clears the marks, stops the special camera shot and restores the normal colours. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct Obj {
    u16 flags;
    u8  pad02[0x100 - 0x02];
} Obj;

typedef struct Trio {
    u8 a;
    u8 b;
    u8 c;
} Trio;

extern Obj D_800F7D28[24];
extern Trio D_800FC374[2];
extern u8 D_80102940;
extern s8 D_80102974;
extern u8 D_800D16E8[];
extern void D_800515CC();

int func_800147C0(int);
void func_8004B47C(u8, int);
void func_80014644(void *, int, int, int, int);
void func_800147A8(int);
void func_80076C5C(void);
void func_800469C8(void);

void func_80045C30(u8 arg0) {
    s32 slot;
    s32 slot2;
    s32 side;
    s32 ret;
    s32 c;
    s32 v;

    if (arg0 < 11) {
        slot = 10;
        slot2 = 14;
        side = 0;
    } else {
        slot = 11;
        slot2 = 15;
        side = 1;
    }
    v = D_800FC374[side].a;
    if (v != 0x20 && v != 0x1A && v != 0x1F) {
        ret = func_800147C0(slot);
        if (ret == 1) {
            func_8004B47C(arg0, 0x1000);
            c = D_800FC374[side].c;
            D_800F7D28[arg0].flags &= 0xFBFF;
            if (D_800D16E8[c / 3] != 0xFF) {
                func_80014644(D_800515CC, slot, arg0, c, ret);
            }
        }
        D_800FC374[side].a = 0x6A;
        D_800FC374[side].c = 0x6A;
        D_800FC374[side].b |= 0x80;
        func_800147A8(slot2);
    }
    {
        s32 b = D_80102940 >= 11;
        if (b == side && D_80102974 == 1) {
            func_80076C5C();
        }
    }
    func_800469C8();
}
