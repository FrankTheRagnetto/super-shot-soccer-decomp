/* dribble_keep_ball_at_feet - While dribbling, keeps the ball glued just in front of the player in the direction he runs; if the ball has drifted to the side he turns toward it instead. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad0[4];
    s16 x4;
    s16 x6;
    u8 pad8[0x18 - 0x8];
    s32 x18;
    s32 x1C;
    u8 pad20[0x30 - 0x20];
    s32 x30;
} Obj;

typedef struct {
    u8 pad0[0x1704];
    s16 x1704;
    u8 pad1706[0x1718 - 0x1706];
    s32 x1718;
    s32 x171C;
    u8 pad1720[0x1730 - 0x1720];
    s32 x1730;
} Big;

extern s16 D_800F9560[];
extern u32 D_800E9780[];
extern u8 D_800F0F42;
extern Big D_800F7D28;

int func_8004CB38();
int func_80075D48();
int rsin();
int rcos_v3();

void func_80030580(Obj *arg0, u8 arg1, s16 arg2) {
    s16 r;

    r = func_8004CB38(arg2, D_800F9560[arg1]);
    if (D_800E9780[arg1] >= 0x2DA && r < 0x400) {
        u16 t = D_800F9560[arg1];
        arg0->x6 = t;
        arg0->x4 = t;
        return;
    }
    if (D_800F0F42 == arg1) {
        D_800F7D28.x1718 = arg0->x18 - func_80075D48(rsin(arg2), 0x28F5C);
        D_800F7D28.x171C = arg0->x1C - func_80075D48(rcos_v3(arg2), 0x28F5C);
        D_800F7D28.x1704 = arg2;
        if (D_800F7D28.x1730 < arg0->x30) {
            D_800F7D28.x1730 = arg0->x30;
        }
    }
}
