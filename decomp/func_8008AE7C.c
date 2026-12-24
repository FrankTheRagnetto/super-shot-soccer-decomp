/* goal_scene_task - The background job of the goal celebration: plays the goal jingle, flies the 3D pieces in, lines them up and sends them off, then drops in the new score and the scorer's details and keeps them on screen until the job is stopped. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
extern u8 D_800F7C70;
extern s8 D_801034E8;
extern u16 D_800F0E90;
extern u16 D_800F0E92;
void func_8008BCEC(s32);
void func_8008BD3C(int);
void func_8008CFA8(u8, s8);
void func_800149AC();
int func_8008B5D0();
void func_80062768();
int func_80029F64();
void func_8002A488();
int func_8008BD8C();
void func_8002A0DC();
void func_8002A4F8();
int func_8008A9BC();

void func_8008AE7C(void)
{
    s32 r;
    s32 i;

    func_800149AC(1);
    func_8008CFA8(4, 0);
    func_8008B5D0(0);
    func_80062768();
    func_80029F64(D_800F0E90, D_800F0E92);
    if (D_800F7C70 == 0) {
        func_8002A488(0);
    } else {
        func_8002A488(1);
    }
    D_801034E8 = 0;
    func_8008BCEC(1);
    func_8008BD3C(0);
    func_8008BD8C();
    func_800149AC(1);
    do {
        r = func_8008B5D0(1);
        func_8008BD8C();
        func_800149AC(1);
    } while (r != 0);
    func_8008B5D0(2);
    do {
        r = func_8008B5D0(3);
        func_8008BD8C();
        func_800149AC(1);
    } while (r != 0);
    i = 0xE;
    do {
        i--;
        func_8008BD8C();
        func_800149AC(1);
    } while (i >= 0);
    do {
        r = func_8008B5D0(4);
        func_8008BD8C();
        func_800149AC(1);
    } while (r != 0);
    D_801034E8 = 1;
    func_8008BCEC(0);
    func_8008BD3C(1);
    func_8008B5D0(5);
    do {
        r = func_8008B5D0(6);
        func_8002A0DC(1);
        func_8002A4F8(1);
        func_8008A9BC();
        func_8008BD8C();
        func_800149AC(1);
    } while (r != 0);
    while (1) {
        func_8002A0DC(0);
        func_8002A4F8(0);
        func_8008A9BC();
        func_8008BD8C();
        func_800149AC(1);
    }
}

void D_8008B024(void)
{
    s32 r;
    s32 i;

    func_8008CFA8(4, 0);
    func_8008B5D0(7);
    func_80062768();
    func_80029F64(D_800F0E90, D_800F0E92);
    D_801034E8 = 0;
    func_8008BCEC(1);
    func_8008BD3C(0);
    func_8008BD8C();
    func_800149AC(1);
    func_8008B5D0(2);
    do {
        r = func_8008B5D0(3);
        func_8008BD8C();
        func_800149AC(1);
    } while (r != 0);
    i = 0x3B;
    do {
        i--;
        func_8008BD8C();
        func_800149AC(1);
    } while (i >= 0);
    do {
        r = func_8008B5D0(8);
        func_8008BD8C();
        func_800149AC(1);
    } while (r != 0);
    D_801034E8 = 1;
    func_8008BCEC(0);
    func_8008BD3C(1);
    func_8008B5D0(5);
    do {
        r = func_8008B5D0(6);
        func_8002A0DC(1);
        func_8008A9BC();
        func_8008BD8C();
        func_800149AC(1);
    } while (r != 0);
    while (1) {
        func_8002A0DC(0);
        func_8008A9BC();
        func_8008BD8C();
        func_800149AC(1);
    }
}
