/* dash_dribble_turn_start - When the player in control presses dash with the ball from almost standing toward a wide angle, he plays a turning touch, pushes the ball the new way and sprints after it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    char pad0[4];
    s16 unk4;
    s16 unk6;
    char pad8[2];
    s16 unkA;
    char padC[0x2C - 0xC];
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    char pad38[0x44 - 0x38];
    s32 unk44;
    s32 unk48;
    char pad4C[0x5C - 0x4C];
    s32 unk5C;
    char pad60[0x80 - 0x60];
    s16 unk80;
} Obj;
s32 func_8004CB70();
s32 func_8004CA70();
void func_800340E8();
void func_8001C3F0();
void func_8004DDB0();
void func_8004DD58();
void func_80030324();
void func_800306B0();

void func_8003274C(Obj *arg0, u8 arg1) {
    s16 temp_s1;
    s16 temp_s5;
    s32 temp_s2;

    temp_s1 = arg0->unk80;
    temp_s5 = arg0->unkA;
    temp_s2 = func_8004CB70(arg0->unk6, temp_s1) > 0;
    func_8001C3F0(arg0, arg1, 0x62, 0x180, 0xE3, temp_s2);
    func_800340E8(arg0, arg1, 6, 0, 0x1B4E8);
    func_8004DDB0(arg0, 6);
    arg0->unk4 = arg0->unk6 = temp_s1;
    arg0->unk30 = arg0->unk44 >> 1;
    arg0->unk34 = arg0->unk48;
    arg0->unk2C = arg0->unk5C;
    func_80030324(arg0, arg1, temp_s1, 0xE, 0x1CCC, 0x369D0);
    func_8004DD58(arg0);
    func_8001C3F0(arg0, arg1, 0x38, 0x180, 0xE3, temp_s2 + 8);
    arg0->unk4 = arg0->unk6 = temp_s1;
    func_800306B0(arg0, arg1, 2, temp_s1, (s16)func_8004CA70(temp_s1, temp_s5), 8, 8);
}
