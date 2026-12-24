/* prematch_setup_start - While the match is loading, starts as background job 7 the pre-match team setup (formation, style, substitutions for both players) and then puts everyone on the pitch. */
typedef int s32; typedef signed char s8; typedef unsigned char u8;
typedef struct { s32 w[6]; } B24;
extern u8 D_801034E9;
void func_80089484(s32 arg0);
void func_80014590(void (*)(s32), s32, s32);
void func_8008944C(s32 arg0) {
    D_801034E9 = 1;
    func_80014590(func_80089484, 7, arg0);
}
