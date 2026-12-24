/* pad_read_set_piece_command - Reads what the human player chooses at a throw-in, corner, free kick, goal kick or with the ball in the goalkeeper's hands: pass, charged kick, shot, or (with L1) the team's set-piece special. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct Obj {
    u16 flags;
    u8 pad02[0x30 - 0x02];
    s32 speed;
    u8 pad34[0x80 - 0x34];
    s16 unk80;
    u8 pad82[0x100 - 0x82];
} Obj;
extern Obj D_800F7D28[];
extern s8 D_800ECDC8;
extern u16 D_800F77BC[];
extern u16 D_800F0FB0[];
extern u16 D_800F7910[];
extern u16 D_800F77C4[];
extern u16 D_800F7D0C[];
extern u16 D_800FB536;
s16 func_8004B708(void *, u8);
u16 func_800743DC();
int func_8007C2C4(u8, u8 *);
void func_800878B4(u8);
s32 func_800878F0(u8);
u8 func_8004478C();
u8 func_8004E4D0();
u8 *func_80075D48();

u8 func_8003C128(Obj *o, u8 id, u8 mode, u16 *out, s16 arg4) {
    s32 pad;
    u8 r;
    u16 t;

    if (D_800ECDC8 != 1) {
        return 0;
    }
    pad = o->flags & 3;
    if (D_800F77BC[pad] & 4) {
        switch (mode) {
        case 0:
            if (D_800F0FB0[pad] & 0x80) {
                r = func_8004478C(id, 6, 1);
                if ((u8)(r / 3U) == 20) {
                    t = func_8004E4D0(id, 0xB1BE39);
                    *out = t;
                    o->unk80 = func_8004B708(o, t);
                    return r | 0x80;
                }
            }
            break;
        case 2:
            if (D_800F0FB0[pad] & 0x10) {
                r = func_8004478C(id, 6, 1);
                if ((u8)(r / 3U) == 7) {
                    return r | 0x80;
                }
            }
            break;
        case 3:
            if (D_800F0FB0[pad] & 0x40) {
                r = func_8004478C(id, 6, 1);
                if ((u8)(r / 3U) == 0x1D) {
                    return r | 0x80;
                }
            }
            break;
        default:
            return 0;
        }
        return 0;
    }
    if (D_800F0FB0[pad] & D_800F7910[pad]) {
        t = func_800743DC(o, id, arg4);
        if (t < 0x17) {
            *out = t;
            o->unk80 = func_8007C2C4(t, func_80075D48(D_800F7D28[t].speed, 0x800));
            return 1;
        }
        return 2;
    }
    if (D_800F0FB0[pad] & D_800F77C4[pad]) {
        return 3;
    }
    if (mode != 0) {
        if (D_800F0FB0[pad] & D_800F7D0C[pad]) {
            if (D_800FB536 != 3 && D_800FB536 != 4) {
                func_800878B4(id);
                func_800878F0(id);
            }
            return 4;
        }
    }
    return 0;
}
