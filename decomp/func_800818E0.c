/* keeper_position_move_pick - Chooses the goalkeeper's next positioning move: stand still, turn to face the ball, a small, medium or long step depending on how far his spot is and how far the ball is, a side-step, or a backpedal when the spot is behind him. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    char pad0[0xA];
    s16 unkA;
    char padC[0x6E - 0xC];
    u16 unk6E;
} Obj;

extern u32 D_800E9780[];
extern s16 D_800F9560[];
int angle_diff();

u16 keeper_position_move_pick(Obj *arg0, u8 arg1, u32 arg2, s16 arg3) {
    u16 ret;
    s32 mode;
    s16 d;

    ret = 0;
    if (D_800E9780[arg1] < 0xA3C290) {
        if (arg2 > 0x1210) {
            ret = 0x20;
        }
        if (arg2 > 0x12321) {
            ret += 0x10;
        }
        if (arg2 > 0x28D71) {
            ret += 0x10;
        }
        mode = 0;
    } else if (D_800E9780[arg1] < 0x1709C29) {
        if (arg2 > 0x1210) {
            ret = 0x20;
        }
        if (arg2 > 0x12321) {
            ret += 0x10;
        }
        if (arg2 > 0x28D71) {
            ret += 0x10;
        }
        mode = 1;
    } else {
        if (arg2 > 0x1210) {
            ret = 0x10;
        }
        if (arg2 > 0x12321) {
            ret += 0x10;
        }
        if (arg2 > 0x48C84) {
            ret += 0x10;
        }
        if (arg2 > 0xDEA99) {
            ret += 0x10;
        }
        mode = 2;
    }
    if (ret == 0) {
        if ((arg0->unk6E & 0xFFFE) == 0x1B4 || (arg0->unk6E & 0xFFFE) == 0) {
            d = angle_diff(arg0->unkA, D_800F9560[arg1]);
            if (d > 0x100) {
                ret = 2;
            }
        } else if (mode != 0) {
            ret = 1;
        }
    } else {
        d = angle_diff(arg3, D_800F9560[arg1]);
        if (d < 0x600) {
            if (d > 0x200) {
                ret++;
            }
        } else {
            ret = 0x28;
        }
    }
    return ret;
}
