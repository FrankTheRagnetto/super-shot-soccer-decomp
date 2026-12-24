/* sound_bank_load - Loads a sound bank (header and samples, two archive files) into the sound chip, retrying until it works. */
typedef int s32; typedef unsigned short u16;

void func_80014B7C(s32, s32, s32);
void func_800149AC(s32);
s32 func_80014C04(s32);
s32 func_800C8D94(s32, s32);
s32 func_800C9294(s32, s32);
s32 func_8008E9E0(void);
void func_8008D710(void);

s32 func_8008E8D8(u16 arg0, u16 arg1, s32 arg2, s32 arg3) {
    s32 i;
    s32 r;
    s32 h;

    for (;;) {
        func_80014B7C(arg0, arg2, arg3);
        func_800149AC(1);
        i = 0;
        while ((r = func_800C8D94(arg2, -1)) < 0) {
            if (i++ > 100) {
                func_8008D710();
                i = 0;
            }
        }
        func_800149AC(1);
        h = func_80014C04(arg1);
        i = 0;
        while (r != func_800C9294(h, r)) {
            if (i++ > 100) {
                goto fail;
            }
        }
        if (func_8008E9E0() != -1) {
            return r;
        }
fail:
        func_8008D710();
    }
}
