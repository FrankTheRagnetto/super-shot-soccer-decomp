/* restart_goal_kick - Runs a goal kick: stops play, cancels special shots, puts the ball at the corner of the goal area, gives the goalkeeper control, shows the goal-kick caption and camera, then lets play restart when he kicks. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

typedef struct {
    u8 pad0[0x30];
    s32 speed;
    u8 pad34[0x100 - 0x34];
} Obj;

extern Obj D_800F7D28[24];
extern u8 D_800FBE5C;
extern s16 D_800FB536;
extern u8 D_800E9620;
extern u8 D_800F7C70;
extern s16 D_800FB58C;
extern u8 D_800ECDF8;
extern u8 D_800F7CD6;

void func_800237AC();
void func_80023EA8();
void func_80024814();
void func_80044F18();
void func_80024B1C();
void func_80023ED4();
void func_80026B18();
void func_800740FC();
void func_800259EC();
void func_8002EB60();
void func_80073B94();
void func_80073BF4();
void func_8002E960();
void func_80076CD8();
void func_8008BCCC();
void func_80088870();
void func_800149AC();
void func_8001D744();
void GsSetLsMatrix_v2();
void func_80074010();
void func_8002380C();
void func_800721C4();
int func_80023ADC();
void func_8007219C();
void func_8007436C();

void func_800228BC(u8 arg0, u16 arg1)
{
    func_800237AC(0);
    func_80023EA8(0xFE400000);
    D_800FBE5C = 7;
    func_80024814(0);
    func_80044F18(0);
    func_80024B1C(1);
    D_800FB536 = 3;
    D_800E9620 = arg0;
    D_800F7C70 = arg0;
    func_80023ED4();
    func_80026B18();
    func_800740FC(1);
    func_800259EC(arg1);
    func_8002EB60();
    if (arg1 < 11) {
        func_80073B94(0, 15);
    } else {
        func_80073BF4(11, 15);
    }
    func_8002E960(0);
    func_8002E960(11);
    func_80076CD8(0x29);
    func_8008BCCC();
    func_80088870(5, arg0);
    func_800149AC(2);
    func_8001D744();
    GsSetLsMatrix_v2(4);
    func_80074010();
    func_800149AC(15);
    while (D_800F7D28[arg1].speed > 0) {
        func_800149AC(1);
    }
    func_8002380C(1);
    if (arg1 < 11) {
        func_800721C4();
        D_800FB58C = func_80023ADC(7, 5, 0);
        func_8007219C();
    } else {
        func_8007219C();
        D_800FB58C = func_80023ADC(0x27, 0x25, 0);
        func_800721C4();
    }
    func_8007436C();
    D_800ECDF8 = 1;
    D_800F7CD6 = 1;
    D_800FBE5C = 12;
}
