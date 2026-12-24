/* match_options_apply - Before each match decides weather, day or night, golden-goal extra time, penalty shoot-out and vibration: from the Options in a friendly, by the rules of the Cup, League or Knockout otherwise. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u8 D_800ECDF9;
extern u8 D_800F9550;
extern u16 D_800E962C;
extern u8 D_800F7C7C;
extern u8 D_801028FC;
extern u8 D_8010C538[];
extern u8 D_800F7C56[];
extern u8 D_800E9664;
extern u8 D_800F7C4D;

int func_8008ED20();
u32 func_80074FF8();
void func_8008EC30(int, int);

void func_8008EAA8(void)
{
    int a;
    int b;

    if (D_800ECDF9 != 0) {
        switch (D_800ECDF9) {
        case 1:
            if (D_800F9550 < 3) {
                goto zero;
            }
            D_800E962C = 2;
            D_800F7C7C = 1;
            break;
        case 2:
        zero:
            D_800E962C = 0;
            D_800F7C7C = 0;
            break;
        case 3:
            D_800E962C = 2;
            D_800F7C7C = 1;
            break;
        }
        a = func_8008ED20();
        b = func_80074FF8() >= 0xB3;
    } else {
        D_801028FC = 1;
        b = D_8010C538[9] & 1;
        a = D_8010C538[10] & 1;
        D_800F7C7C = (D_8010C538[12] & 1) ^ 1;
        D_800E962C = ((D_8010C538[11] & 1) ^ 1) << 1;
    }
    func_8008EC30(a, b);
    D_800F7C56[1] = 0;
    D_800F7C56[0] = 0;
    if (D_8010C538[13] == 0) {
        if (D_800E9664 & 1) {
            D_800F7C56[0] = 1;
        }
        if (D_800E9664 & 2) {
            D_800F7C56[1] = 1;
        }
    }
    D_800F7C4D = 0;
}
