/* dribble_stop_from_sprint - When the player in control lets go of the direction while sprinting with the ball, he brakes hard for six frames keeping the ball at his feet. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    char pad0[4];
    s16 unk4;
    char pad6[4];
    s16 unkA;
    char padC[0x34 - 0xC];
    s32 unk34;
    char pad38[0x6E - 0x38];
    u16 unk6E;
} Obj;
extern u32 D_800E9780[];
s32 func_8004E104();
void func_8001C3F0();
void func_80030580();
void func_80030324();
void func_800149AC();

void func_80031254(Obj *arg0, u8 arg1) {
    u8 i;
    s16 temp_s5;

    arg0->unk34 = -0x2000;
    if ((u16)(arg0->unk6E - 0x24) < 0x4C && (arg0->unk6E & 0xFFFE) == 0x38) {
        func_8001C3F0(arg0, arg1, 0x38, 0x100, 0xE3, func_8004E104(arg0, 0));
    }
    temp_s5 = arg0->unk4;
    for (i = 0; i < 6; i++) {
        func_80030580(arg0, arg1, temp_s5);
        if (D_800E9780[arg1] < 0x640) {
            func_80030324(arg0, arg1, arg0->unkA, 4, 0x1CCC, 0x1B4E8);
        }
        func_800149AC(1);
    }
}
