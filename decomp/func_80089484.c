/* prematch_setup_task - Background job that runs the pre-match team setup screen, then applies the substitutions chosen there for both teams and puts players and ball at their kick-off spots. */
typedef int s32; typedef signed char s8; typedef unsigned char u8;
typedef struct { s32 w[6]; } B24;
extern u8 D_801034E9;
void func_80089484(s32 arg0);
void func_800894D8(void);
void func_80019C8C(s32, B24 *);
void func_8002E6C8(s8);
void func_80014AE0(void);
void func_80089484(s32 arg0) {
    B24 a, b;
    func_800894D8();
    func_80019C8C(0, &a);
    func_80019C8C(1, &b);
    func_8002E6C8((s8)arg0);
    D_801034E9 = 0;
    func_80014AE0();
}
