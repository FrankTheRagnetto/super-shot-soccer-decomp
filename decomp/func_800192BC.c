/* squad_prepare_next_match - Between competition matches updates the player's squad: ends served bans, bans players sent off or with three yellow cards, replaces banned starters with reserves, changes everyone's form, and builds the opponent's squad. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;

typedef struct { s8 b0; s8 b1; s8 b2; s8 b3; s8 b4; s8 b5; s8 b6; s8 b7; } Ent;
extern Ent D_800FA298[];
extern u8 D_800FA288[];
extern u8 D_800FA3D8[];
extern u8 D_80104770;
extern u8 D_800F77AE;
extern u8 D_800F7C5E;
extern u8 D_801028FC;
int func_8001A3D4();
int func_80019698();
int func_80019808();
int func_800195AC();
void func_80019528();

void func_800192BC(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 20; i++) {
        D_800FA298[i].b7 = func_8001A3D4(0);
        if (D_800FA298[i].b3 == 1) {
            D_800FA298[i].b3 = 0;
        }
        if (D_800FA298[i].b1 != 0) {
            D_800FA298[i].b4 = 0;
            if (D_800FA298[i].b5 == 2) {
                D_800FA298[i].b5 = 0;
            }
            if (D_800FA298[i].b6 == 3) {
                D_800FA298[i].b6 = 0;
            }
            D_800FA298[i].b3 = 0;
            D_800FA298[i].b1 = 0;
        }
        if (D_800FA298[i].b3 == 3) {
            D_800FA298[i].b3 = 0;
        }
        if (D_800FA298[i].b4 != 0) {
            D_800FA298[i].b1 = 1;
            D_800FA298[i].b3 = 2;
        }
        if (D_800FA298[i].b4 == 0) {
            if (D_800FA298[i].b5 == 1) {
                D_800FA298[i].b5 = 0;
                if (++D_800FA298[i].b6 >= 3) {
                    D_800FA298[i].b1 = 1;
                    D_800FA298[i].b3 = 2;
                }
            }
        }
    }
    for (i = 0; i < 11; i++) {
        if (D_800FA298[i].b3 == 2) {
            for (j = 11; j < 20; j++) {
                if (D_800FA298[j].b3 == 0) {
                    func_80019698(i, j);
                    break;
                }
            }
        }
    }
    func_80019808();
    func_800195AC();
    func_80019528(D_800FA3D8);
    D_80104770 = D_800FA288[0];
    D_800F77AE = D_800FA288[1];
    D_800F7C5E = D_800FA288[2];
    D_801028FC = D_800FA288[6];
}
