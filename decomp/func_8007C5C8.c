/* ball_pass_to_player_b - Kicks a pass to a team-mate in the second style (a slightly higher arc, used at set pieces and by the goalkeeper), with or without the kick sound. */
typedef unsigned char u8; typedef short s16; typedef int s32;

typedef struct {
    u8 pad[0x1704];
    s16 unk1704;
    u8 pad1706[0x1728 - 0x1706];
    s32 unk1728;
} Big;

extern Big D_800F7D28;
extern s32 D_800DCD38;
void D_80079C8C(void);

void sfx_play(s32);
void ball_kick_reset(void);
void ball_pass_aim_and_speed(u8, s32, s32);
void task_start(void (*)(void), s32);

s16 ball_pass_to_player_b(u8 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 == 1) {
        sfx_play(9);
    }
    ball_kick_reset();
    D_800F7D28.unk1728 = D_800DCD38;
    ball_pass_aim_and_speed(arg0, arg1, 1);
    task_start(D_80079C8C, 0x27);
    return D_800F7D28.unk1704;
}
