/* set_piece_wait_kick - During a corner keeps the teams moving into shape and waits for the kicker to pass, kick or shoot, but gives up if the kicker is changed so the corner can be set up again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u16 D_800DF5E8[];
extern u8 D_800F77AC;
void func_80027284(void);
s32 func_80023A10(u16, u16, u16);
void func_800149AC(s32);

s32 func_80023B44(u16 arg0, u16 arg1, u16 arg2, s32 arg3) {
    s32 ret;
    u16 val;

    for (;;) {
        func_80027284();
        ret = func_80023A10(arg0, arg1, arg2);
        if (ret != 0) {
            return ret;
        }
        if (arg3 == 0) {
            val = D_800DF5E8[0];
        } else {
            val = D_800DF5E8[1] + 11;
        }
        if (D_800F77AC != val) {
            return 0;
        }
        func_800149AC(1);
    }
}
