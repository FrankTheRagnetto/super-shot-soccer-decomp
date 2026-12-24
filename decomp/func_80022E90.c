/* restart_corner - Runs a corner kick: stops play, places the ball at the corner, picks the kicker, shows the caption and camera, then waits for the kick; sets it all up again if the kicker is changed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;

extern u8 D_800FBE5C;
extern s16 D_800FB536;
extern u8 D_800E9620;
extern u8 D_800F7C70;
extern u16 D_800FB58C;
extern u8 D_800ECDF8;
extern u8 D_800F7CD6;
extern u8 D_800F0F42;
extern u8 D_800F77AC;
extern u8 D_800F0EE5;
extern u8 D_800DF5E8[];
extern u8 D_800ECDC8;

void func_800237AC();
void func_80023EA8();
void func_80024814();
void func_80044F18();
void func_80024B1C();
void func_80023ED4();
void func_80026B18();
void func_800740FC();
void func_80074224();
void func_80025794();
void func_80022B14();
void func_80073B94();
void func_80073BF4();
void func_80073F70();
void func_80076CD8();
void func_8004ED80();
void func_8008BCCC();
void func_80088870();
void func_800149AC();
void func_8001D744();
void GsSetLsMatrix_v2();
void func_80074010();
void func_8002380C();
void func_800721C4();
int func_80023B44();
void func_8007219C();
void func_8007436C();
char func_80076C5C();
void func_80022DF0();
void func_80096930();
void func_80022E40();

void func_80022E90(u8 arg0, u16 arg1)
{
    s32 home;

    func_800237AC(0);
    func_80023EA8(0xFE400000);
    D_800FBE5C = 7;
    func_80024814(0);
    func_80044F18(0);
    func_80024B1C(1);
loop:
        D_800FB536 = 2;
        D_800F7C70 = D_800E9620 = arg0;
        func_80026B18();
        home = arg1 < 11;
        func_80023ED4();
        func_800740FC(1);
        func_80074224(1);
        func_80025794(arg1);
        if (home) {
            D_800F0EE5 = D_800F77AC = D_800DF5E8[0];
        } else {
            D_800F0EE5 = D_800F77AC = D_800DF5E8[2] + 11;
        }
        func_80022B14();
        D_800F0F42 = 0x17;
        if (home) {
            func_80073B94(D_800F77AC, 10);
        } else {
            func_80073BF4(D_800F77AC, 10);
        }
        func_80073F70(D_800F77AC);
        func_800149AC(2);
        func_80076CD8(0x27);
        func_8004ED80();
        func_8008BCCC();
        func_80088870(6, arg0);
        func_800149AC(2);
        func_8001D744();
        GsSetLsMatrix_v2(4);
        func_80074010();
        func_8002380C(1);
        if (home) {
            func_800721C4();
            if ((D_800FB58C = func_80023B44(5, 7, 8, 0)) != 0) {
                func_8007219C();
                goto end;
            }
        } else {
            func_8007219C();
            if ((D_800FB58C = func_80023B44(0x25, 0x27, 0x28, 1)) != 0) {
                goto exit2;
            }
        }
        func_80022DF0();
        func_80096930(8);
        func_80024B1C(1);
        func_80022E40();
        D_800ECDC8 = 0;
        goto loop;
exit2:
    func_800721C4();
end:
    func_8007436C();
    D_800ECDF8 = 1;
    D_800F7CD6 = 1;
    func_80076C5C();
    D_800FBE5C = 12;
}
