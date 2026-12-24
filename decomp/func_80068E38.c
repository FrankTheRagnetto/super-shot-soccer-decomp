/* fx27_column_init - Prepares the upright flickering column of special-move kind 27 on the player's spot: gets its five picture strips ready for both screen buffers and sets its start frame. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 sub[4];
    u8 c[3];
    u8 pad7[0x28 - 7];
} Item;

typedef struct {
    Item it[5];
} Grp;

typedef struct {
    union {
        struct { u8 pad0[0x38]; Grp g[2]; } a;
        struct {
            u8 pad0[0x1C8];
            s16 x1C8;
            s16 x1CA;
            s16 x1CC;
            u8 pad1CE[0x1DA - 0x1CE];
            u16 x1DA;
            u8 pad1DC[2];
            u8 x1DE;
        } s;
    } u;
} Obj;

typedef struct {
    u8 pad0[0x18];
    s32 x18;
    s32 x1C;
    u8 pad20[0x100 - 0x20];
} Plr;

typedef struct {
    u8 pad0[0xC];
    s32 xC;
    u8 pad10[0x1C - 0x10];
} T1C;

extern Plr D_800F7D28[];
extern T1C D_800D505C[];

int func_800AACD8();
int func_800AAC88();

void func_80068E38(Obj *arg0, u16 arg1, u8 arg2) {
    s32 i;
    s32 j;
    s32 n;
    Plr *pl;
    T1C *t;

    for (i = 0; i < 2; i = n) {
        s32 off;
        u8 *b;
        u8 *p;
        n = i + 1;
        off = i * 200;
        b = (u8 *)(off + (s32)arg0);
        p = (u8 *)arg0 + (off + 0x38);
        for (j = 0; j < 5; j++) {
            func_800AACD8(p);
            func_800AAC88(p, 1);
            b[0x3E] = 0xFF;
            b[0x3D] = 0xFF;
            b[0x3C] = 0xFF;
            b += 0x28;
            p += 0x28;
        }
    }
    arg0->u.s.x1DA = arg1;
    t = &D_800D505C[arg2];
    pl = &D_800F7D28[arg0->u.s.x1DE];
    arg0->u.s.x1C8 = pl->x18 >> 12;
    arg0->u.s.x1CA = -t->xC >> 12;
    arg0->u.s.x1CC = pl->x1C >> 12;
}
