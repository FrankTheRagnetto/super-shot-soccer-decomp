/* shot_incoming_at_keeper - Tells whether a fast ball is flying towards a goalkeeper close enough for him to deal with it, so no outfield team-mate tries to trap it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#include "m2c_macros.h"

typedef struct {
    u16 flags;
    u8 pad2[2];
    s16 unk4;
    u8 pad6[0x2A];
    s32 unk30;
    u8 pad34[0xCC];
} Obj;

extern Obj D_800F7D28[];
extern u32 D_800E9780[];
extern s16 D_800F9560[];

s32 angle_diff(s16, s16);

s32 shot_incoming_at_keeper(u8 arg0) {
    s16 r;

    if (D_800F7D28[arg0].flags & 0x800) {
        return 1;
    }
    if (D_800F7D28[23].unk30 > 0x3C000) {
        if (D_800E9780[arg0] <= 0xDEA98) {
            r = angle_diff(D_800F9560[arg0], D_800F7D28[23].unk4);
            if (r > 0x600) {
                return 1;
            }
        } else if (D_800E9780[arg0] <= 0x37B950) {
            r = angle_diff(D_800F9560[arg0], D_800F7D28[23].unk4);
            if (r >= 0x6AB) {
                return 1;
            }
        }
    }
    return 0;
}
