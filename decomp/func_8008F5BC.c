/* cup_menu_new_or_continue - Menu of the Cup (32 teams, groups then knockout): choose New to pick a team and start, or Continue to load the saved cup from the memory card; Back returns. */
typedef unsigned char u8;
typedef unsigned short u16;

extern char D_8009C954[];
extern char D_8009CC3A[];
extern char D_8009CC46[];
extern char D_8009C4F8[];
extern char D_8009C74A[];
extern u16 D_800F0FB0[];
extern u8 D_800E9664;

void func_80094164();
void func_800149AC();
int func_8008A2F4();
void func_8008DFF0();
int func_8008FC18();
int func_8008FD9C();
void func_80093F7C();

int func_8008F5BC(void)
{
    u16 sel;
    int r;

    func_80094164(0, D_8009C954);
    func_800149AC(1);
    func_80094164(1, D_8009CC3A);
    sel = 0;
    while (1) {
        if (func_8008A2F4(0, &sel, 2, 1) == 1) {
            if (sel == 0) {
                func_80094164(1, D_8009CC3A);
            } else {
                func_80094164(1, D_8009CC46);
            }
            func_800149AC(4);
        }
        if (D_800F0FB0[0] & 0x40) {
            func_8008DFF0(3);
            D_800E9664 = 1;
            if (sel == 0) {
                r = func_8008FC18(1);
            } else {
                r = func_8008FD9C(1);
            }
            if (r == 0) {
                return 0;
            }
            func_80094164(0, D_8009C954);
            func_800149AC(1);
            if (sel == 0) {
                func_80094164(1, D_8009CC3A);
            } else {
                func_80094164(1, D_8009CC46);
            }
        }
        if (D_800F0FB0[0] & 0x10) {
            break;
        }
        func_800149AC(1);
    }
    func_8008DFF0(4);
    func_80093F7C(D_8009C4F8, 1);
    func_800149AC(1);
    func_80094164(1, D_8009C74A);
    return -1;
}
