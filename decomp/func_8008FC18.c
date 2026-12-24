/* tournament_new_start - Starts a new competition: the player picks his team, then the draw is made, the first opponent chosen and both squads set up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_800F9550;
extern u16 D_800E971E;
extern u8 D_8010C558[];
extern char D_8009D00E[];
extern char D_8009D05A[];
extern char D_8009D0AE[];

int func_80090250();
int func_80014348();
void func_80018C9C();
int func_80018CD0();
void func_8008FAC0();
void func_80018E90();
int func_80019000();
void func_80018E08();
int func_80018E50();
void func_80019244();
void func_80094164();
void func_800149AC();

s32 func_8008FC18(s32 arg0) {
    s32 ret;
    s32 t;

    ret = func_80090250();
    if (ret == 0) {
        D_800F9550 = 0;
        t = func_80014348();
        switch (arg0) {
        case 1:
            func_80018C9C(t);
            D_800E971E = func_80018CD0(t, 0);
            break;
        case 2:
            func_8008FAC0(8);
            func_80018E90(t, D_8010C558);
            D_800E971E = func_80019000(t, 0);
            break;
        case 3:
            func_8008FAC0(0x10);
            func_80018E08(t, D_8010C558);
            D_800E971E = func_80018E50(t, 0);
            break;
        }
        func_80019244();
        return ret;
    }
    switch (arg0) {
    case 1:
        func_80094164(0, D_8009D00E);
        break;
    case 2:
        func_80094164(0, D_8009D05A);
        break;
    case 3:
        func_80094164(0, D_8009D0AE);
        break;
    }
    func_800149AC(1);
    return ret;
}
