/* pad_read_all - Reads both controllers every frame: which buttons are held, which were just pressed, the direction of the d-pad or left stick, and the automatic repeat when a button is kept held. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { u8 stat; u8 type; u8 hi; u8 lo; u8 p4; u8 p5; u8 ax; u8 ay; u8 pad[0x22 - 8]; } Pad;

extern u16 D_800E974E;
extern u16 D_800E97DC;
extern Pad D_800F0EA0[];
extern u16 D_800F0E98[];
extern u8 D_800F0FA4[];
extern u16 D_800D170C[];
extern u16 D_800F77BC[];
extern u16 D_800F0FB0[];
extern u16 D_800F7C48[];
extern u16 D_800E97D8[];
extern u16 D_800F77D0[][32];
extern u16 D_800F7858[][32];
extern u16 D_800F0E7A;
extern u16 D_800F0E7C;
extern u16 D_800F0FA0[];

void pad_clear_history(u8);
int ratan2_v4();

void pad_read_all(void) {
    s32 i;
    s32 j;
    u16 b;
    u16 dir;
    u16 old;
    s32 x;
    s32 y;
    s32 d;
    u16 t;
    s32 n;

    if (++D_800E974E >= D_800E97DC) {
        D_800E974E = 0;
    }
    for (i = 0; i < 2; i++) {
        if (D_800F0EA0[i].stat == 0) {
            D_800F0FA4[i] = 1;
            b = ~((D_800F0EA0[i].hi << 8) | D_800F0EA0[i].lo);
            if (D_800F0EA0[i].type == 0x73) {
                x = ((D_800F0EA0[i].ax - 0x80) << 24) >> 24;
                dir = 0;
                if ((u8)(x + 0x1F) < 0x3F) {
                    x = 0;
                } else {
                    if (x > 0x40) {
                        dir = 0x2000;
                    }
                    if (x < -0x40) {
                        dir |= 0x8000;
                    }
                }
                y = ((D_800F0EA0[i].ay - 0x80) << 24) >> 24;
                if ((u8)(y + 0x1F) < 0x3F) {
                    y = 0;
                } else {
                    if (y > 0x40) {
                        dir |= 0x4000;
                    }
                    if (y < -0x40) {
                        dir |= 0x1000;
                    }
                }
                if (x | y) {
                    D_800F0E98[i] = ratan2_v4(x, -y) & 0xFFF;
                    if (!(b & 0xF000)) {
                        b |= dir;
                    }
                } else {
                    D_800F0E98[i] = D_800D170C[b >> 12];
                }
            } else {
                D_800F0E98[i] = D_800D170C[b >> 12];
            }
            old = D_800F77BC[i];
            D_800F77BC[i] = b;
            D_800F0FB0[i] = b & (b ^ old);
            D_800F7C48[i] |= D_800F0FB0[i];
            D_800E97D8[i] |= b;
            D_800F77D0[i][D_800E974E] = b;
            for (j = 0; j < D_800E97DC; j++) {
                b &= D_800F77D0[i][j];
            }
            n = D_800E974E;
            d = n - D_800F0E7A;
            if (d < 0) {
                d += D_800E97DC;
            }
            t = D_800F7858[i][d];
            d = n - D_800F0E7C;
            if (d < 0) {
                d += D_800E97DC;
            }
            t |= D_800F7858[i][d];
            b = (b & t) | D_800F0FB0[i];
            D_800F0FA0[i] = b;
            D_800F7858[i][n] = b;
        } else {
            pad_clear_history(i);
            D_800F0FB0[i] = D_800F0FA0[i] = 0;
            D_800F77BC[i] = 0;
            D_800F0FA4[i] = 0;
        }
    }
}
