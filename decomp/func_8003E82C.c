/* human_defend_steer - Turns a human-controlled player without the ball toward the pad direction, bending it onto a course that cuts off the ball carrier when he is close and in nearly the same direction; also says whether he runs or sprints. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct Obj {
    u8  pad00[0x80];
    s16 unk80;
    u8  pad82[0xD0 - 0x82];
    u8  unkD0;
    u8  padD1[0x100 - 0xD1];
} Obj;
extern u16 D_800F77C0[];
extern u16 D_800F77BC[];
extern s16 D_800F942C;
extern s16 D_800F9560[];
extern u32 D_800E9780[];

s16 func_8004F194();
int func_8004CB38();
int func_8001A4BC();
int func_8004C9E4();

int func_8003E82C(Obj *obj, u8 idx, s16 ang, u16 pad, s8 force) {
    int ret;
    s16 t;
    s16 d;

    ret = 1;
    if (obj->unkD0) {
        t = func_8004F194(obj, idx);
        obj->unk80 = t;
        d = func_8004CB38(ang, t);
        if (d < 0x400) {
            obj->unkD0 = 0;
        }
    } else {
        if (force == 1 || (D_800F77C0[pad] & D_800F77BC[pad])) {
            if (func_8001A4BC(idx) == 0) {
                ret = 2;
            }
        }
        d = func_8004CB38(D_800F942C, D_800F9560[idx]);
        if (d > 0x400) {
            if (D_800E9780[idx] <= 0xDEA98) {
                t = func_8004F194(obj, idx);
                d = func_8004CB38(ang, t);
                if (D_800E9780[idx] <= 0x48C83) {
                    if (d < 0x238) {
                        ang = t;
                    }
                } else {
                    if (d < 0x155) {
                        ang = t;
                    }
                }
            }
        }
        if ((u32)func_8004CB38(obj->unk80, ang) >= 0x239) {
            obj->unk80 = ang;
        } else {
            obj->unk80 = func_8004C9E4(obj->unk80, ang, 0xAA);
        }
    }
    return ret;
}
