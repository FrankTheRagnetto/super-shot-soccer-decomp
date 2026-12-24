/* keeper_penalty_behaviour - The goalkeeper's behaviour at a penalty: he waits on his goal line while the kicker runs up, a side is chosen with the direction pad or at random for the computer, and then he goes for the save. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern s8 D_800ECDC8;
extern u8 D_800F0E96;
extern u8 D_800F0EE5;
extern u32 D_800E9780[];
extern u16 D_800F77BC[];
s32 func_8002EA64();
s16 func_8004B7AC(s32);
u8 func_80074FF8(void);
void func_800149AC();
int func_8001C3F0();
int func_800825FC();

typedef struct {
    u16 flags;  /* 0x00 */
    u8 pad2[4];
    s16 h6;     /* 0x06 */
    u8 pad8[2];
    s16 hA;     /* 0x0A */
    u8 padC[0xC];
    s32 w18;    /* 0x18 */
    s32 w1C;    /* 0x1C */
    u8 pad20[0x10];
    s32 w30;    /* 0x30 */
    s32 w34;    /* 0x34 */
    u8 pad38[0x48];
    s16 h80;    /* 0x80 */
    u8 pad82[0xA];
    s32 w8C;    /* 0x8C */
    s32 w90;    /* 0x90 */
} Obj;

void func_800815F8(Obj *p, u8 id)
{
    u8 who;
    s32 pad;
    s32 mode;
    s16 v;
    u8 rnd;
    u8 r;

    func_800149AC(1);
    p->w34 = 0;
    p->w30 = 0;
    if (D_800F0E96 >= 4) {
        p->w18 = 0x1B77770;
        p->w1C = 0;
        p->h80 = p->h6 = p->hA = 0x400;
    } else {
        if (p->w8C < 0) {
            p->w18 = -0x1B77770;
        } else {
            p->w18 = 0x1B77770;
        }
        p->w1C = p->w90;
        v = -0x400;
        if (p->w18 > 0) v = 0x400;
        p->h6 = p->hA = v;
    }
    func_8001C3F0(p, id, 0x1B4, 0x100, 0xE3, 0);
    while (D_800ECDC8 != 1) {
        func_800149AC(1);
    }
    who = D_800F0EE5;
    if (p->flags & 4) {
        pad = p->flags & 3;
        p->h80 = 0x400;
        mode = 0;
        while (D_800E9780[D_800F0EE5] > 0xA290) {
            if (D_800F77BC[pad] & 0xF000) {
                p->h80 = func_8004B7AC(pad);
            }
            func_800149AC(1);
        }
    } else {
        while (D_800E9780[D_800F0EE5] > 0x4840) {
            func_800149AC(1);
        }
        rnd = func_80074FF8();
        r = rnd >= 0x55;
        if (rnd >= 0xA9) r++;
        mode = 1;
        switch (r) {
        case 0:
            p->h80 = 0;
            break;
        case 1:
            p->h80 = 0x400;
            break;
        case 2:
            p->h80 = 0x800;
            break;
        }
    }
    func_800825FC(p, id, who, mode);
    while (func_8002EA64(p) == 0) {
        func_800149AC(1);
    }
}
