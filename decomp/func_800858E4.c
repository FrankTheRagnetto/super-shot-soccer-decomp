/* keeper_nearest_to_loose_ball - Tells the goalkeeper whether he is the best placed player to get a loose ball: nobody is closer to it and, if it is rolling fast, it is not running away from him. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u16 flags; u8 u2, action; s16 heading; u8 p6[0x30 - 6]; s32 speed; u8 p34[0xCC]; } Obj;
extern Obj D_800F7D28[24];
extern s16 D_800F9560[24];
extern u32 D_800E9780[24];
u16 angle_diff(s16, s16);

s32 keeper_nearest_to_loose_ball(s32 arg0, u8 arg1) {
    s16 h;
    u32 best;
    u32 d;
    u16 i;
    u16 r;

    h = D_800F7D28[23].heading;
    best = D_800E9780[arg1];
    r = angle_diff(D_800F9560[arg1], h);
    if (D_800F7D28[23].speed > 0x28000) {
        if (r < 0x400) return -1;
        r = (r >> 8) + 8;
        best = best / r;
        for (i = 1; i < 0x15; i++) {
            if (i != 0xB && (D_800F7D28[i].flags & 0xA000) == 0x8000) {
                d = D_800E9780[i];
                r = (angle_diff(D_800F9560[i], h) >> 8) + 8;
                if (d / r < best) return -1;
            }
        }
    } else {
        for (i = 1; i < 0x15; i++) {
            if (i != 0xB && (D_800F7D28[i].flags & 0xA000) == 0x8000) {
                d = D_800E9780[i];
                if (d < best) return -1;
            }
        }
    }
    return 0;
}
