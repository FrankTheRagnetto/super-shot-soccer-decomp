/* special12_charge_run - The running part of special kind 12: the player gathers himself for half a second, then bursts forward with the ball for up to a second along the steered direction, stopping early if an opponent is right in front of him. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;      /* 0x00 */
    u16 pad02;
    s16 rotY;       /* 0x04 */
    s16 dir;        /* 0x06 */
    u16 pad08;
    u16 unkA;       /* 0x0A */
    u8 pad0C[0x2C - 0x0C];
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    u8 pad38[0x5C - 0x38];
    s32 unk5C;
    u8 pad60[0x74 - 0x60];
    u16 unk74;
    u8 pad76[0x80 - 0x76];
    s16 unk80;
    u8 pad82[0xD1 - 0x82];
    u8 unkD1;
    u8 padD2[0x100 - 0xD2];
} Obj;
extern u32 D_800E9780[];
extern u8 D_800F0F42;
extern Obj D_800F7D28[];
extern s32 D_800F9458;
extern s16 D_800F9560[];
void func_8002E960(u8);
s16 func_8004C9E4(s16, s16, s16);
u16 func_8004CB38(s16, s16);
void func_8004CC2C(u8);
void func_8004CD60(void *, u8, s32, s16);
void func_8001C3F0();
void func_800149AC();
int SquareRoot0_v3();

void func_80049748(Obj *o, u8 id) {
    u32 d;
    u16 v;
    s32 i;
    u8 home;
    s32 start;
    s32 found;
    s32 j;

    func_8004CC2C(id);
    o->unk34 = 0;
    o->unk30 = 0;
    o->rotY = o->dir = D_800F9560[id];
    d = SquareRoot0_v3(D_800E9780[id]) << 12;
    if (d <= 0x5F92B) {
        D_800F9458 = (0x5F92C - d) / 30;
    } else {
        o->unk30 = (d - 0x5F92C) / 30;
    }
    v = 0;
    func_8001C3F0(o, id, 0x38, 0, 0xE3, 0);
    for (i = 0; i < 30; i++) {
        home = id < 11;
        v += 0x22;
        o->unk74 = v;
        func_800149AC(1);
    }
    o->unk74 = 0x280;
    o->unk2C = 0x3C000;
    o->unk34 = (0x3C000 - o->unk30) / 10;
    start = 0;
    if (home) {
        start = 11;
    }
    found = 0;
    i = 0;
    do {
        for (j = start; j < start + 11; j++) {
            if ((o->flags & 0xA000) == 0x8000 && D_800E9780[j] <= 0x378C8
                && (s16)func_8004CB38(o->dir, D_800F9560[j]) >= 0x78F) {
                found = 1;
                break;
            }
        }
        if (found == 1) {
            break;
        }
        o->dir = func_8004C9E4(o->dir, o->unk80, 0x44);
        i++;
        o->rotY = o->unkA;
        func_8004CD60(o, id, 0x5F92C, o->rotY);
        func_800149AC(1);
    } while (i < 60);
    o->dir = o->rotY = D_800F9560[id];
    if (id == D_800F0F42) {
        D_800F7D28[23].unk34 = -(D_800F7D28[23].unk30 / 10);
    }
    o->unkD1 = 0x6A;
    o->unk2C = o->unk5C;
    func_8002E960(id);
}
