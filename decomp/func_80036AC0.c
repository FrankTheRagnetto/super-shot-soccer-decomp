/* move_situation_class - Sorts a computer-moved player's situation into a class, from how far his target spot is, how far he is from the ball and how much he must turn; this class decides whether he stands, turns, walks, jogs or runs. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad00[0xA];
    s16 uA;         /* 0x0A */
    u8 pad0C[0x62];
    u16 u6E;        /* 0x6E */
    u8 pad70[0x5A];
    u8 uCA;         /* 0xCA */
} Obj;

extern u32 D_800E9780[];
extern s16 D_800F9560[];
u16 func_8004CB38(s16, s16);

u16 func_80036AC0(Obj *o, u8 id, u32 dist, s16 ang) {
    u16 r;
    s32 mode;
    u16 t;
    s16 d;

    r = 0;
    if (o->uCA == 1 || o->uCA == 3) {
        if (dist >= 0x19A2) {
            r = 0x30;
        }
        if (dist > 0x28D71) {
            r += 0x10;
        }
        mode = 0;
    } else if (D_800E9780[id] <= 0x1C6E38) {
        if (dist >= 0x19A2) {
            r = 0x20;
        }
        if (dist > 0x28D71) {
            r += 0x10;
        }
        if (dist > 0x28F0A4) {
            r += 0x10;
        }
        mode = 0;
    } else if (D_800E9780[id] <= 0x899A98) {
        if (dist > 0xA290) {
            r = 0x10;
        }
        if (dist > 0x15F90) {
            r += 0x10;
        }
        if (dist > 0x1C6E39) {
            r += 0x10;
        }
        if (dist > 0xA3C290) {
            r += 0x10;
        }
        mode = 1;
    } else {
        if (dist > 0x12321) {
            r = 0x10;
        }
        if (dist > 0xA3C29) {
            r += 0x10;
        }
        if (dist > 0x37B951) {
            r += 0x10;
        }
        if (dist > 0x1234321) {
            r += 0x10;
        }
        mode = 2;
    }
    switch (r) {
    case 0:
        t = o->u6E & 0xFFFE;
        if (t == 0x14 || t == 0) {
            d = func_8004CB38(o->uA, D_800F9560[id]);
            if (d > 0x100) {
                r = 2;
            }
        } else if (mode != 0) {
            r = 1;
        }
        break;
    case 0x10:
        d = func_8004CB38(ang, D_800F9560[id]);
        if (d < 0x700) {
            if (d > 0x200) {
                r = 0x11;
            }
        } else {
            r = 0x28;
        }
        break;
    case 0x20:
        d = func_8004CB38(ang, D_800F9560[id]);
        if (d < 0x700) {
            if (d > 0x200) {
                r = 0x21;
            }
        } else {
            r = 0x28;
        }
        break;
    case 0x30:
        d = func_8004CB38(o->uA, D_800F9560[id]);
        if (d > 0x200) {
            r = 0x31;
        }
        break;
    case 0x40:
        d = func_8004CB38(ang, D_800F9560[id]);
        if (d > 0x200) {
            r = 0x41;
        }
        break;
    }
    return r;
}
