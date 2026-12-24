/* onside_target_x - If a player of the attacking team is beyond the offside line, gives him a spot just back on the right side of it, so his off-ball runs do not leave him offside. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    s32 pad[6];
    s32 unk18;
} Obj;

extern u8 D_800F7C70;
extern u8 D_800F0FA7;
extern s32 D_800F7C1C;

s32 onside_target_x(Obj *arg0, u8 arg1, s32 *arg2) {
    s32 t;

    if (arg1 < 11) {
        if (D_800F7C70 == 0) {
            if (D_800F0FA7 == 0) {
                t = D_800F7C1C;
                if (arg0->unk18 < t) {
                    *arg2 = t + 0x199999;
                    return 1;
                }
            } else {
                if (D_800F7C1C < arg0->unk18) {
                    *arg2 = D_800F7C1C - 0x199999;
                    return 1;
                }
            }
        }
    } else if (D_800F7C70 == 1) {
        if (D_800F0FA7 != 0) {
            t = D_800F7C1C;
            if (arg0->unk18 < t) {
                *arg2 = t + 0x199999;
                return 1;
            }
        } else {
            if (D_800F7C1C < arg0->unk18) {
                *arg2 = D_800F7C1C - 0x199999;
                return 1;
            }
        }
    }
    return 0;
}
