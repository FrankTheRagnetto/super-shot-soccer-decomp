/* run_anim_start_frame - When a running player switches to another running animation, picks the frame to start it on so his stride stays on the same foot. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad[0x6E];
    u16 state;
    u8 pad2[3];
    u8 idx;
} Obj;

extern s8 D_800D2BA8[];
extern s8 D_800D2BC0[];

u8 run_anim_start_frame(Obj *arg0, s8 arg1) {
    s8 ret;
    u8 i;

    ret = 0;
    if ((u16)(arg0->state - 0x24) < 0x4C) {
        i = arg0->idx;
        if (i >= 24) {
            i = 0;
        }
        if (!((arg0->state ^ arg1) & 1)) {
            ret = D_800D2BA8[i];
        } else {
            ret = D_800D2BC0[i];
        }
    } else if ((arg0->state & 0xFFFE) == 0x22 || (arg0->state & 0xFFFE) == 0x1CC) {
        i = arg0->idx >> 1;
        if (i >= 24) {
            i = 0;
        }
        if (!((arg0->state ^ arg1) & 1)) {
            ret = D_800D2BA8[i];
        } else {
            ret = D_800D2BC0[i];
        }
    }
    return ret;
}
