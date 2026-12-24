/* throwin_turn_to_aim - While a player waits to take a throw-in, turns him with a side-step animation toward where he is aiming, then puts him back in the standing pose. (name and description are a best reading, not yet confirmed) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

u16 func_8004CB38(s16, s16);
s32 func_8004CB70(s16, s16);
u8 func_8001C828(void *);
void func_8001C3F0(void *, u8, u16, s32, s32, s32);
void func_8001C598(void *, u8, s32, s32, s32, s32);

s32 func_80039C10(u8 *arg0, u8 arg1, s16 arg2, s8 arg3) {
    s16 d;
    s32 r;
    s32 f;

    r = arg3;
    d = func_8004CB38(*(s16 *)(arg0 + 6), arg2);
    if (r == 0) {
        if (d > 0x100) {
            if (func_8004CB70(*(s16 *)(arg0 + 6), arg2) > 0) {
                *(s16 *)(arg0 + 6) = arg2 + 0x200;
                f = 1;
            } else {
                *(s16 *)(arg0 + 6) = arg2 - 0x200;
                f = 0;
            }
            d = d / func_8001C828(arg0);
            func_8001C3F0(arg0, arg1, 0x1BE, 0x100, d, f);
            r = 1;
        }
    } else if (*(u8 *)(arg0 + 0x70) & 0x80) {
        func_8001C598(arg0, arg1, 0x12, 0x100, 0xE3, 0);
        r = 0;
        *(s16 *)(arg0 + 6) = arg2;
    }
    return r;
}
