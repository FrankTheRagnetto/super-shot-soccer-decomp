/* main_menu_run - Runs the main menu (Friendly, Cup, League, Knockout, Options) with its music until the player has chosen and set up a game mode. */
typedef unsigned char u8;
typedef unsigned short u16;

extern char D_8009C4F8[];
extern char D_8009C6CA[];
extern char D_8009C74A[];
extern char D_8009C7CA[];
extern char D_8009C84A[];
extern char D_8009C8CA[];
extern u16 D_800F0FB0[];
extern u8 D_800ECDF9;

void func_80074B04();
void func_80093F7C();
void func_800149AC();
void func_8008CFA8();
void func_80094164();
int func_8008A2F4();
void func_8008DFF0();
int func_8008FE6C();
int func_8008F5BC();
int func_8008F768();
int func_8008F914();
void func_8009018C();
void func_800941A0();

void func_8008F3B4(void)
{
    u16 sel;
    int r;

    func_80074B04(0x191);
    func_80093F7C(D_8009C4F8, 1);
    func_800149AC(1);
    func_8008CFA8(1, 1);
    func_80094164(1, D_8009C6CA);
    r = -1;
    sel = 0;
    do {
        if (func_8008A2F4(0, &sel, 5, 1) == 1) {
            switch (sel) {
            case 0:
                func_80094164(1, D_8009C6CA);
                break;
            case 1:
                func_80094164(1, D_8009C74A);
                break;
            case 2:
                func_80094164(1, D_8009C7CA);
                break;
            case 3:
                func_80094164(1, D_8009C84A);
                break;
            case 4:
                func_80094164(1, D_8009C8CA);
                break;
            }
            func_800149AC(4);
        }
        if (D_800F0FB0[0] & 0x40) {
            func_8008DFF0(3);
            switch (sel) {
            case 0:
                D_800ECDF9 = 0;
                r = func_8008FE6C();
                break;
            case 1:
                D_800ECDF9 = 1;
                r = func_8008F5BC();
                break;
            case 2:
                D_800ECDF9 = 2;
                r = func_8008F768();
                break;
            case 3:
                D_800ECDF9 = 3;
                r = func_8008F914();
                break;
            case 4:
                func_8009018C();
                break;
            }
        }
        func_800149AC(1);
    } while (r == -1);
    func_800941A0();
}
