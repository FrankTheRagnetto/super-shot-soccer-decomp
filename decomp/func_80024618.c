/* camera_aim_nudge_by_owner_unused - Would shift the camera's aim point a little along the pitch depending on where the ball carrier is on screen and which team is asked; left-over code the shipped game never calls. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct { s16 x, y, z; } SVec;

extern u8 D_800F0E96;
extern u16 D_800FB542;
extern u16 D_800E9614;
extern u16 D_800E9616;
extern u8 D_800F0F42;
extern u8 D_800F9530[];
extern u8 D_800F0FA7;
extern SVec D_800ECD38[];
extern s32 D_801029A8;

s32 shootout_is_decided(void) {
    s32 d;

    if (D_800F0E96 == 4) {
        if (D_800FB542 == 3) {
            d = D_800E9614 - D_800E9616;
            if (d < 0) {
                d = -d;
            }
            if (d >= 3) {
                return 1;
            }
            if (D_800E9614 + 1 < D_800E9616) {
                return 1;
            }
        }
        if (D_800FB542 == 4) {
            d = D_800E9614 - D_800E9616;
            if (d < 0) {
                d = -d;
            }
            if (d >= 2) {
                return 1;
            }
            if (D_800E9614 < D_800E9616) {
                return 1;
            }
        }
    } else {
        if (D_800FB542 == 2) {
            d = D_800E9614 - D_800E9616;
            if (d < 0) {
                d = -d;
            }
            if (d >= 3) {
                return 1;
            }
        }
        if (D_800FB542 == 3) {
            d = D_800E9614 - D_800E9616;
            if (d < 0) {
                d = -d;
            }
            if (d >= 2) {
                return 1;
            }
        }
        if (D_800FB542 >= 4 && D_800E9614 != D_800E9616) {
            return 1;
        }
    }
    return 0;
}

void camera_aim_nudge_by_owner_unused(u8 arg0) {
    if (D_800F0F42 != 0x17 && D_800F9530[D_800F0F42] == 1) {
        if (arg0 == D_800F0FA7) {
            if (D_800ECD38[D_800F0F42].x >= -0x103) {
                D_801029A8 += 0x2000;
            }
            if (D_800ECD38[D_800F0F42].x >= -0x13F) {
                D_801029A8 += 0x2000;
            }
        } else {
            if (D_800ECD38[D_800F0F42].x < 0x104) {
                D_801029A8 -= 0x2000;
            }
            if (D_800ECD38[D_800F0F42].x < 0x140) {
                D_801029A8 -= 0x2000;
            }
        }
    }
}
