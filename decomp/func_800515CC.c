/* special_fx_followup_task - Background task that plays the after-effect of a team's special shot when it finishes, if that shot has one. */
typedef unsigned char u8;
typedef unsigned short u16;
extern u8 D_800D9508[][2];
extern void (*D_800D3A40[])(int, int, u8, u8);
void func_800514B0(void);
void func_800514D0(void);
void func_80071FA0(int);
int func_80071C9C(u8);
void func_80071AA0(u8 *, u16, u8);
void func_800515CC(u8 arg0, u16 arg1, u16 arg2) {
    u8 buf[2];
    int h;
    func_800514B0();
    if (arg0 >= 11) {
        func_80071FA0(2);
    } else {
        func_80071FA0(1);
    }
    if (arg2 != 0) {
        h = func_80071C9C(D_800D9508[arg1][1]);
    } else {
        h = func_80071C9C(D_800D9508[arg1][0]);
    }
    if (arg1 != 0x6A) {
        func_80071AA0(buf, arg1, arg2);
        if (buf[0] != 0x22) {
            D_800D3A40[buf[0]](h, 0, arg0, buf[1]);
        }
    }
    func_800514D0();
}
