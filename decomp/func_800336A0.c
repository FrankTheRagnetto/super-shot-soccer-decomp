/* dash_curve_run - The shared move that makes a dashing player without the ball bend his run round to a new direction over a given number of frames, stopping if the pad or his orders change. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct {
    char pad0[2];
    u8 unk2;
    u8 unk3;
    s16 unk4;
    s16 unk6;
    char pad8[2];
    s16 unkA;
    s16 unkC;
    char padE[0x2C - 0xE];
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    char pad38[0x50 - 0x38];
    s32 unk50;
    s32 unk54;
    char pad58[0x6E - 0x58];
    u16 unk6E;
    char pad70[0x7E - 0x70];
    s16 unk7E;
    s16 unk80;
    char pad82[0xC9 - 0x82];
    u8 unkC9;
} Obj;

u16 angle_diff(s16, s16);
s16 angle_sub_signed(s16, s16);
s32 run_anim_matching_start_frame();
s16 angle_turn_toward(s16, s16, s16);
void player_anim_start_turned();
void task_sleep();

void dash_curve_run(Obj *arg0, u8 arg1, s16 arg2, u16 arg3, u16 arg4) {
    s16 q;
    s16 temp_s3;
    u16 half;
    u16 rest;
    s32 v;
    u16 i;
    s32 flag;

    temp_s3 = arg0->unk80;
    arg0->unk34 = arg0->unk50;
    arg0->unk2C = arg0->unk54;
    q = angle_diff(arg0->unkA, temp_s3);
    half = arg4 >> 1;
    rest = arg4 - half;
    q = q / arg4;
    if (angle_sub_signed(arg0->unk6, temp_s3) > 0) {
        flag = 0;
        v = arg2;
    } else {
        flag = 1;
        v = (s16)-arg2;
    }
    if (arg3 == (arg0->unk6E & 0xFFFE)) {
        arg0->unk7E = q;
    } else {
        if ((u16)(arg0->unk6E - 0x24) < 0x4C) {
            flag = run_anim_matching_start_frame(arg0, 0);
        }
        player_anim_start_turned(arg0, arg1, arg3, 0x1D9, q, flag);
    }
    arg0->unk6 = temp_s3;
    ((void (*)(s16, s16))angle_sub_signed)(arg0->unkC, v);
    arg0->unk4 = arg0->unkA;
    for (i = 0; i < half; i++) {
        arg0->unk4 = angle_turn_toward(arg0->unk4, temp_s3, 0x100);
        if (arg0->unk3 == 7) {
            return;
        }
        task_sleep(1);
    }
    arg0->unk4 = temp_s3;
    for (i = 0; i < rest; i++) {
        arg0->unk4 = arg0->unkA;
        q = (s16)angle_diff(arg0->unk80, temp_s3);
        if (q > 0x100) {
            return;
        }
        if (arg0->unkC9 != 2) {
            return;
        }
        if (arg0->unk2 != arg0->unk3) {
            return;
        }
        task_sleep(1);
    }
}
