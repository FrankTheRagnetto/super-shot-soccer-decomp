/* memcard_save_competition - Runs the memory-card screen to save the cup, league or knockout in progress, then rebuilds the competition screen so the player can carry on. */
typedef unsigned char u8; typedef short s16; typedef int s32;
extern u8 D_800F77AD;
void func_80013324(s32);
s32 func_800141E8(s16);
void func_80074B04(s32);
int func_80013700();
void func_80017B5C(s16 arg0)
{
    D_800F77AD = 0;
    func_800141E8(arg0);
    func_80013700();
    func_80013324(5);
    func_80074B04(0x192);
    D_800F77AD = 2;
}
