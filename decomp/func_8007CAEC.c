/* special_shot_on_bounce - When a kicked ball hits the ground, ends a special shot's effect (or, for the bouncing shot kind 6, counts its bounces) and restores normal gravity for shots that flew without it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad0[6];
    s16 unk6;
    u8 pad8[0x20];
    s32 unk28;
    u8 pad2C[4];
    s32 unk30;
    u8 pad34[0x9C];
    u8 unkD0;
    u8 unkD1;
    u8 unkD2;
    u8 padD3[0x2D];
} Obj;

extern Obj D_800F7D28[];
extern u8 D_800F0EE5;
void special_shot_finish();
void bounce_shot_hit_mark(s32 arg0);
void bounce_shot_fx_stop(void);

s32 special_shot_on_bounce(void) {
    s32 ret = 0;
    u8 st;

    st = D_800F7D28[23].unkD1;
    if (st != 0x6A) {
    switch (st) {
    case 4:
        D_800F0EE5 = 0x17;
    case 1:
    case 2:
    case 3:
    case 8:
    case 20:
        D_800F7D28[23].unk28 = 0x2000;
        special_shot_finish(D_800F7D28[23].unkD0);
        D_800F7D28[23].unk6 = 0;
        break;
    case 6:
        if (D_800F7D28[23].unkD2 >= 2) {
            D_800F7D28[23].unkD2--;
            bounce_shot_hit_mark(3 - D_800F7D28[23].unkD2);
        } else {
            bounce_shot_fx_stop();
        }
        if (D_800F7D28[23].unk30 < 0x20000) {
            D_800F7D28[23].unkD2 = 0;
            D_800F7D28[23].unkD1 = 0x6A;
            special_shot_finish(0);
        }
        ret = 1;
        break;
    default:
        if (D_800F7D28[23].unk28 == 0) {
            D_800F7D28[23].unk28 = 0x2000;
        }
        break;
    }
    }
    return ret;
}
