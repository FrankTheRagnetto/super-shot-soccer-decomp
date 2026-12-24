/* run_straight_move - The shared move that keeps a player without the ball running straight in a given direction for a few frames, stopping if the pad or his orders change. */
typedef signed char s8;   typedef unsigned char u8;
typedef short s16;        typedef unsigned short u16;
typedef int s32;          typedef unsigned int u32;

typedef struct {
    u16 flags;
    u8 unk02;
    u8 unk03;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    u8 pad0E[0x2C - 0x0E];
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
    u8 pad44[0x6E - 0x44];
    u16 unk6E;
    u8 pad70[0x7E - 0x70];
    s16 unk7E;
    s16 unk80;
    u8 pad82[0xC9 - 0x82];
    u8 unkC9;
    u8 padCA[0x100 - 0xCA];
} Obj;

u16 angle_diff(s16, s16);
int run_anim_matching_start_frame();
void player_anim_start_turned();
void task_sleep();

void run_straight_move(Obj *arg0, u8 arg1, s16 arg2, u16 arg3, u16 arg4, u16 arg5, u8 arg6) {
    s16 d;
    u32 v;
    u16 i;

    d = angle_diff(arg0->unk0A, arg2);
    d = d / (arg5 >> 1);
    if (arg0->unk30 < arg0->unk38) {
        arg0->unk30 = arg0->unk38;
    }
    arg0->unk34 = arg0->unk3C;
    arg0->unk2C = arg0->unk40;
    if (arg3 == (arg0->unk6E & 0xFFFE)) {
        arg0->unk7E = d;
    } else {
        v = 0;
        if (arg6 < 100) {
            v = arg6;
        } else if ((u16)(arg0->unk6E - 0x24) < 0x4C) {
            v = run_anim_matching_start_frame(arg0, (s8)arg3);
        }
        player_anim_start_turned(arg0, arg1, arg3, arg4, d, v);
    }
    arg0->unk06 = arg2;
    arg0->unk04 = arg2;
    i = 0;
    while (i < arg5 && (d = angle_diff(arg0->unk80, arg2)) < 0x101 && arg0->unkC9 == 1 && arg0->unk02 == arg0->unk03) {
        task_sleep(1);
        i++;
    }
    arg0->unk0C = 0;
}
