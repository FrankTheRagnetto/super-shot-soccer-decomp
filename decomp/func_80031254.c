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
s32 run_anim_start_frame();
void player_anim_start_turned();
void dribble_keep_ball_at_feet();
void dribble_push_ball_ahead();
void task_sleep();

void dribble_stop_from_sprint(Obj *arg0, u8 arg1) {
    u8 i;
    s16 temp_s5;

    arg0->unk34 = -0x2000;
    if ((u16)(arg0->unk6E - 0x24) < 0x4C && (arg0->unk6E & 0xFFFE) == 0x38) {
        player_anim_start_turned(arg0, arg1, 0x38, 0x100, 0xE3, run_anim_start_frame(arg0, 0));
    }
    temp_s5 = arg0->unk4;
    for (i = 0; i < 6; i++) {
        dribble_keep_ball_at_feet(arg0, arg1, temp_s5);
        if (D_800E9780[arg1] < 0x640) {
            dribble_push_ball_ahead(arg0, arg1, arg0->unkA, 4, 0x1CCC, 0x1B4E8);
        }
        task_sleep(1);
    }
}
