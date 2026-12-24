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

s16 heading_to_intercept_owner();
int angle_diff();
int stub_return_zero();
int angle_turn_toward();

int human_defend_steer(Obj *obj, u8 idx, s16 ang, u16 pad, s8 force) {
    int ret;
    s16 t;
    s16 d;

    ret = 1;
    if (obj->unkD0) {
        t = heading_to_intercept_owner(obj, idx);
        obj->unk80 = t;
        d = angle_diff(ang, t);
        if (d < 0x400) {
            obj->unkD0 = 0;
        }
    } else {
        if (force == 1 || (D_800F77C0[pad] & D_800F77BC[pad])) {
            if (stub_return_zero(idx) == 0) {
                ret = 2;
            }
        }
        d = angle_diff(D_800F942C, D_800F9560[idx]);
        if (d > 0x400) {
            if (D_800E9780[idx] <= 0xDEA98) {
                t = heading_to_intercept_owner(obj, idx);
                d = angle_diff(ang, t);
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
        if ((u32)angle_diff(obj->unk80, ang) >= 0x239) {
            obj->unk80 = ang;
        } else {
            obj->unk80 = angle_turn_toward(obj->unk80, ang, 0xAA);
        }
    }
    return ret;
}
