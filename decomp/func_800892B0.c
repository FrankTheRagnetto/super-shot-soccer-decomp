/* pause_quit_confirm - The 'quit the match?' question in the pause menu: No/Yes with the d-pad, Cross on Yes ends the match and goes back to the menus, Triangle or Cross on No returns to the pause menu. */
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;

extern char D_80098B42[];
extern char D_80098B9C[];
extern char D_80098BA8[];
extern char D_80098BC0[];
extern char D_80098A12[];
extern u8 D_800FC1D8;
extern u16 D_800F0FB0[];
extern u8 D_800F0FA6;

void func_80094164();
void func_800149AC();
int func_8008A2F4();
void func_8008DFF0();

void func_800892B0(void)
{
    u16 sel[4];
    u16 pad;

    func_80094164(1, D_80098B42);
    func_800149AC(1);
    func_80094164(1, D_80098B9C);
    sel[0] = 0;
    while (1) {
        if (func_8008A2F4(D_800FC1D8, sel, 2, 1) == 1) {
            switch (sel[0]) {
            case 0:
                func_80094164(1, D_80098B9C);
                break;
            case 1:
                func_80094164(1, D_80098BA8);
                break;
            }
            func_800149AC(4);
        }
        pad = D_800F0FB0[D_800FC1D8];
        if (pad & 0x40) {
            func_8008DFF0(3);
            if (sel[0] != 0) {
                D_800F0FA6 = sel[0];
                func_80094164(2, D_80098BC0);
                func_80094164(1, D_80098A12);
                func_800149AC(0x63);
            }
        } else if (pad & 0x10) {
            func_8008DFF0(4);
        } else {
            func_800149AC(1);
            continue;
        }
        break;
    }
    func_80094164(2, D_80098BC0);
    func_80094164(1, D_80098A12);
    func_800149AC(7);
}
