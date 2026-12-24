/* line_cross_segment_unused - Checks whether two points lie on opposite sides of a line and if so finds the crossing point; leftover code the shipped game never calls. */
typedef int s32;

s32 func_80075D48(s32, s32);
void func_8005A164(s32 *, s32 *, s32);
void func_8005A05C(s32 *arg0, s32 *arg1, s32 *arg2);

void func_8005A05C(s32 *arg0, s32 *arg1, s32 *arg2);

s32 func_8005A09C(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3) {
    s32 tmp[3];
    s32 a;
    s32 b;

    a = func_80075D48(arg0[0], arg1[0]);
    a += func_80075D48(arg0[1], arg1[1]);
    b = func_80075D48(arg0[0], arg2[0]);
    if (func_80075D48(a, b + func_80075D48(arg0[1], arg2[1])) >= 0) {
        return 0;
    }
    func_8005A05C(tmp, arg1, arg2);
    func_8005A164(arg0, tmp, arg3);
    return 1;
}
