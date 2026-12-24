typedef int s32;

void func_8005A05C(s32 *arg0, s32 *arg1, s32 *arg2);

void func_8005A05C(s32 *arg0, s32 *arg1, s32 *arg2) {
    arg0[0] = arg2[1] - arg1[1];
    arg0[1] = arg1[0] - arg2[0];
    arg0[2] = arg2[0] - arg1[0];
}

